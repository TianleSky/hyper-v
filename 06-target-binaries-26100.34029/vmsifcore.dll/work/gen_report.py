# -*- coding: utf-8 -*-
"""Generate entry-list.md for vmsifcore.dll"""
import struct, re

BIN = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\vmsifcore.dll"
DUMP = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\work\dump_entries.txt"
OUT = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\entry-list.md"

data = open(BIN, "rb").read()
IMG = 0x180000000

def read_wstr(off):
    end = data.index(b"\x00\x00", off)
    if end % 2: end += 1
    return data[off:end].decode("utf-16le", errors="replace")

def ctl(code):
    return f"dev={code>>16:#x},func={(code>>2)&0xFFF},meth={code&3},acc={(code>>14)&3}"

# ---- extract 113 IOCTL entries
entries = []
base = 0x1b040
idx = 0
while True:
    off = base + idx * 0x18
    a, b, nameptr, flags = struct.unpack_from("<IIQQ", data, off)
    if not (0x180010000 <= nameptr < 0x180020000):
        break
    entries.append((idx, IMG + off, a, b, flags, read_wstr(nameptr - IMG)))
    idx += 1
assert len(entries) == 113, len(entries)

# ---- count functions / categories from dump (only between ALL FUNCTIONS and EXTERNAL ENTRY POINTS)
funcs = []
in_funcs = False
for line in open(DUMP, encoding="utf-8"):
    if "=== ALL FUNCTIONS ===" in line:
        in_funcs = True
        continue
    if "=== EXTERNAL ENTRY POINTS ===" in line:
        in_funcs = False
        continue
    if in_funcs:
        m = re.match(r"^([0-9a-f]{9})\t([^\t]+)", line)
        if m:
            funcs.append((m.group(1), m.group(2)))
total_funcs = len(funcs)
biz = [f for f in funcs if re.match(r"^(VmsIf|VmsIfp|VmsIoctl|LibIoctl|NvLib)", f[1])]
nbiz = len(biz)

EXC_IOCTL = "排除（guest 无可达路径：需宿主侧管理进程调用本 DLL 后才可能发起，guest 不能触发；见 §排除清单）"
EXC_SHORT = "排除（同 #21：需宿主侧管理进程触发，guest 无可达路径）"

L = []
A = L.append

A("# vmsifcore.dll — Hyper-V 赏金入口清单")
A("")
A("- 目标文件：`vmsifcore.dll`（148,864 字节，x64 用户态 DLL，ImageBase `0x180000000`，PE 入口 `+0x1640`）")
A("- 来源：赏金靶机 `MSRC-WS2025-HVHost`（Windows Server 2025 Datacenter 26100.34029）在用文件，与 `vmsifcore.pdb` 配对（已校验）")
A("- 工具：Ghidra 12.1.4 headless（项目 `ghidra-proj/HVEntry`）+ PDB Universal 分析器（符号已加载，314/314 函数为真实 PDB 名）")
A("- 生成日期：2026-12-10")
A("")
A("## 二进制判定（入口模型）")
A("")
A("**模型 5：普通 DLL（导出表 = 入口）**，且角色是 **宿主侧管理平面客户端库**：")
A("")
A("- PDB 源路径：`d:\\os\\obj\\amd64fre\\onecore\\vm\\dv\\net\\nvsp\\ifdll\\coredll\\`（vmsifcore.obj / vmsifcaps.obj / vmsifcoredata.obj / vmsifcoreenumerator.obj / vmsifhandle.obj / vmsifutil.obj），静态链接 `nvlib\\ioctl\\user\\LibIoctlUm.lib`、`nvlib\\caps\\user\\NvLibCapsUm.lib`、`nvsp\\ioctl\\user\\NvspIoctlUm.lib` → **NVSP（Hyper-V 网络虚拟化服务提供方）的 vmswitch 用户态接口库**")
A("- 排除其他模型：导入表无 `storport.sys`（非迷你端口）、无 `vmbkmclr.sys`（非 VMBus VSP）、无 COM 注册导出（非 COM DLL）、无 MajorFunction/IRP 分发（非内核驱动，Subsystem=3 用户态）")
A("- 唯一设备：`\\\\.\\VmSwitch`（vmswitch.sys 控制设备，宽字符串 @`0x180010de8`，被 `VmsIfDriverOpen`/`VmsIfDriverOpenWithFileName`/`VmsIfDriverOpenRaw` 引用）")
A("- 全部 I/O 为**出站** `CreateFileW` + `DeviceIoControl`（导入表无套接字/RPC/ALPC/命名管道监听）→ 本 DLL 从不**接收**外部会话，只是把宿主管理进程的请求编组后发给内核驱动，并把内核应答反序列化回调用方")
A("- 调用方 = 宿主用户态管理组件（Hyper-V 网络管理栈 / WMI 提供方 / vmmqctrl 类管理工具——能力字符串 'Can address default object by management tools (e.g. vmmqctrl)' @`0x180012b40` 提及管理工具消费方；具体加载进程**未确认**，本机无该文件无法核实）")
A("")
A("**I/O 主干（阶段 2 定位用）**：调用方进程 → `VmsIfCoreInitialize`（登记出站 trace/能力变更回调）→ `VmsIfDriverOpen*`（`CreateFileW(L\"\\\\.\\VmSwitch\")`，内部先以遗留码 `0x22207c`=ENUM_PROC_COUNT 探测，再 `VmsIfpInitialQueryVmswitchCapabilities` 查能力并初始化 LibIoctl 分发表）→ `VmsIfIoPrepareEx`/`VmsIfIoEnumeratorPrepareEx`（IOCTL 码在 `0x18001b040` 的 113 项分发表中匹配，`VmsIfpIoPrepareEx2`@`0x18000a224`）→ `LibIoctl*` 按**遗留/版本化**两种协议编组输入记录 → `LibIoctlPrivSendIoctl`@`0x18000bf58` → `DeviceIoControl`（调用点 `0x18000c03b/c101/c233`）→ vmswitch.sys → 应答缓冲 → `LibIoctlGetRecord*`/`LibIoctlHelper*` 反序列化 → 返回调用方")
A("")
A("## 入口清单")
A("")
A("| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |")
A("|---|---|---|---|---|---|---|")

# ---- exports (export-table order)
exports = [
 ("1800025a0","VmsIfCapsFindCapability","按 capability id 在已解析能力库中查找记录（转调 NvLibCapsFindCapability）","导出","无","排除（需宿主侧管理进程触发，guest 无可达路径）","导出表 Entry Point EXTERNAL；callee NvLibCapsFindCapability@18000ac54（callers.txt）"),
 ("180002620","VmsIfCapsGetCapability","读取能力记录内容","导出","无","排除（同 #1）","导出表 Entry Point EXTERNAL"),
 ("180002680","VmsIfCapsInitializeLibrary","反序列化内核返回的 vmswitch 能力 blob（NvLib TLV 解析）+ 无能力时按 OS 版本推断（GetVersionExW 回退表 @18001c768/18001c780）","导出","无","排除（同 #1）","导出表；caller VmsIfpCoreQueryVmswitchCapabilities@180008f8c；GetVersionExW@1800026c9"),
 ("180002860","VmsIfCapsIsFeaturePresent","能力 Feature 查询","导出","无","排除（同 #1）","导出表；caller VmsIfpInitialQueryVmswitchCapabilities@180009038（查 feature 8）"),
 ("1800028a0","VmsIfCapsIsFixPresent","能力 Fix 查询","导出","无","排除（同 #1）","导出表 Entry Point EXTERNAL"),
 ("1800028e0","VmsIfCapsQueryCapabilities","发送专用能力查询 IOCTL 0x223050（两段式：先取所需大小再取完整 blob）","导出","无","排除（同 #1）","导出表；caller VmsIfpCoreQueryVmswitchCapabilities@180008f8c；DeviceIoControl@18000293e/1800029b5"),
 ("18000a3c0","VmsIfCoreDeinitialize","反初始化（释放能力 blob、删临界区）","导出","无","排除（同 #1）","导出表 Entry Point EXTERNAL；DeleteCriticalSection@18000a3e8"),
 ("18000a400","VmsIfCoreInitialize","初始化：登记调用方**出站**回调（VmsIfCoreTrace / VmsIfCoreCapabilitiesChanged）+ 建临界区；非入站入口","导出","无","排除（同 #1）","导出表 Entry Point EXTERNAL；InitializeCriticalSection@18000a423"),
 ("180009d40","VmsIfDriverClose",r"关闭 \\.\VmSwitch 句柄（CloseHandle + 句柄计数下溢检查 + 能力变更通知）","导出","无","排除（同 #1）","导出表；CloseHandle@180009d9d；'Underflow VmsIfOutstanding handle count!'@180010e10"),
 ("180009df0","VmsIfDriverOpen","打开 \\\\.\\VmSwitch（转发 VmsIfDriverOpenRaw）","导出","无","排除（同 #1）","导出表；引用 L\"\\\\.\\VmSwitch\"@180010de8（xref 180009df9）；callee VmsIfDriverOpenRaw@180008db8"),
 ("180009e30","VmsIfDriverOpenWithFileName","打开 \\\\.\\VmSwitch\\{UNKNOWN|PORT|SWITCH|NIC}\\{对象名}（按调用方对象名拼路径）","导出","无","排除（同 #1）","导出表；类型名表由 dynamic_initializer@180001010 填入 18001ef80..18001efe0"),
 ("18000a640","VmsIfIoEnumeratorExecuteEx","枚举类 IOCTL 执行循环（LibIoctlDeviceIoControl + GetRecord/ArrayRecord 系列取结果）","导出","无","排除（同 #1）","导出表；callee LibIoctlDeviceIoControl@18000b4c0、LibIoctlGetRecordEx@18000b670"),
 ("18000a920","VmsIfIoEnumeratorPrepareEx","枚举类 IOCTL 操作上下文准备","导出","无","排除（同 #1）","导出表；callee LibIoctlPrivInitializeOperation@18000bcc8"),
 ("18000a440","VmsIfIoExecuteEx","IOCTL 执行（122/234 缓冲重试；0x1ac6→重查能力，对应能力 'ReloadSensitiveIoctls'；成功后 GetRecordEx 带版本校验）","导出","无","排除（同 #1）","导出表；LibIoctlDeviceIoControl 循环 + LibIoctlGetRecordEx@18000a70d 一带；EnterCriticalSection@18000a4d3"),
 ("18000a590","VmsIfIoFinalize","结束/释放操作上下文（LibIoctlDeinitializeOperation）","导出","无","排除（同 #1）","导出表；callee LibIoctlDeinitializeOperation@18000b404"),
 ("18000a5d0","VmsIfIoPrepareEx","IOCTL 操作准备（薄包装 → VmsIfpIoPrepareEx2：113 项分发表匹配）","导出","无","排除（同 #1）","导出表；callee VmsIfpIoPrepareEx2@18000a224"),
 ("180002560","VmsIfMemFree","库内堆释放（HeapFree/GetProcessHeap）","导出","无","排除（同 #1）","导出表；HeapFree@180002582、GetProcessHeap@180002569"),
 ("180009f80","VmsIfRegisterHandle","把调用方已有内核句柄封装为 VMSIF_HANDLE（位编码：bit1=遗留协议标志）","导出","无","排除（同 #1）","导出表 Entry Point EXTERNAL；句柄位运算 @180009f80（param_1&~1|2）；临界区 @180009fb7"),
]

for i, (addr, name, role, typ, path, tier, ev) in enumerate(exports, start=1):
    A(f"| {i} | 0x{addr} | {name} — {role} | {typ} | {path} | {tier} | {ev} |")

n = len(exports)
# 19: entry/DllMain
A(f"| {n+1} | 0x180001640 / 0x180001ca4 | entry → dllmain_dispatch → DllMain（CRT 启动链；DllMain 仅 DisableThreadLibraryCalls，无业务逻辑） | 入口点(DllMain) | 无（进程加载时由加载器触发；不构成 guest 攻击面） | 排除（标准 CRT 流程，无业务入口语义） | entry@180001640；DllMain：DisableThreadLibraryCalls@180001cb7 |")
n += 1
# 20: VmsIfDriverOpenRaw
A(f"| {n+1} | 0x180008db8 | VmsIfDriverOpenRaw — 打开设备 + 能力探测（CreateFileW \\\\.\\VmSwitch、DeviceIoControl 0x22207c 探测、初始能力查询）；仅由 #10/#11 调用 | 内部入口 | 无（仅宿主进程经 #10/#11 间接调用） | 排除（需宿主侧管理进程触发） | CreateFileW@180008e30/180008ede；DeviceIoControl(0x22207c)@180008e88；caller VmsIfDriverOpen@180009df0、VmsIfDriverOpenWithFileName@180009e30 |")
n += 1
# 21: caps ioctl
A(f"| {n+1} | 0x223050（码）@发送点 0x18000293e/0x1800029b5 | IOCTL 0x223050 — 专用『vmswitch 能力查询』命令码（不在 113 项分发表内；对应能力名 VmsCapabilityFeatureQueryCapabilitiesIoctl）；接收端=内核 vmswitch.sys，本 DLL 仅为发送方 | 命令码 | 无（由 #6 在宿主进程内发送） | {EXC_IOCTL} | VmsIfCapsQueryCapabilities@1800028e0 反编译（两次 DeviceIoControl，func=0xc14, dev=0x22, METHOD_BUFFERED） |")
n += 1

first_ioctl_no = n + 1
for (i, eva, c1, c2, flags, name) in entries:
    note = ""
    if i == 26:
        note = "；另被 VmsIfDriverOpenRaw@180008e88 用作能力探测码"
    A(f"| {n+1+i} | 0x{eva:x}（表项） | {name} — 版本化码 `0x{c1:08x}` / 遗留码 `0x{c2:08x}`（{ctl(c1)}），表项含协议门控标志字节 +0x10/+0x12（0x{flags:x}） | 命令码（IOCTL，接收端=vmswitch.sys，本 DLL 为发送方） | 无（宿主管理进程发起；guest 流量走 vmswitch.sys 数据面，不经本 DLL） | {EXC_SHORT}{note} | 分发表 0x18001b040[{i}]×0x18（{name} 字符串 @名字指针）；匹配循环 VmsIfpIoPrepareEx2@18000a224（0x71=113 项）；发送 LibIoctlPrivSendIoctl@18000bf58→DeviceIoControl@18000c03b/c101/c233 |")
n += 113

deser = [
 ("18000b670","LibIoctlGetRecordEx","反序列化（内核应答→记录）：按 RecordType/版本从应答缓冲提取记录；版本不足返回 0xd","caller VmsIfIoExecuteEx@18000a440、VmsIfIoEnumeratorExecuteEx@18000a640"),
 ("18000c838","LibIoctlGetArrayRecordInfoEx","反序列化：数组记录头信息（数量/大小）","caller VmsIfIoEnumeratorExecuteEx@18000a640、LibIoctlGetRecordEx@18000b670"),
 ("18000c5f8","LibIoctlGetArrayRecordElementEx","反序列化：数组记录单个元素","caller 同上两个"),
 ("18000d8fc","LibIoctlHelperPrivGetRecordInfoFromLegacyBuffer","反序列化（遗留协议缓冲）：遍历旧式数据库记录（越界检查含 'record offset (%d) exceeds bufferSize' 日志 @0x180015ee0 字符串）","caller LibIoctlGetArrayRecordElementEx@18000c5f8、LibIoctlGetArrayRecordInfoEx@18000c838"),
 ("18000dc28","LibIoctlHelperPrivGetVersionedArrayRecordInfo","反序列化（版本化协议缓冲）：数组记录信息","caller 同上两个"),
 ("18000cb98","LibIoctlHelperCalculateSizeInLegacyBuffer","遗留缓冲尺寸计算（编组/反编组共用）","caller LibIoctlHelperCopyRecordToLegacyBuffer@18000d080、LibIoctlPrivAllocateLegacyInputBuffer@18000b850"),
 ("18000de7c","LibIoctlValidateLegacyInfo","遗留 IOCTL 数据库（g_VmsIoctlLegacyInfo@≈0x18001c7e0，84 项×100 字节）整表校验（VmsIfpInitialQueryVmswitchCapabilities 0x54 项循环）","caller VmsIfpInitialQueryVmswitchCapabilities@180009038"),
 ("18000ddf0","LibIoctlHelperPrivValidateLegacyBufferInfo","遗留缓冲描述符校验（输入/输出 FixedSize/VariableBufferSize/NumElements）","caller LibIoctlValidateLegacyInfo@18000de7c"),
 ("18000ac54","NvLibCapsFindCapability","能力 blob（内核应答）TLV 遍历/查找（最小头 0x14 字节校验）","caller VmsIfCapsInitializeLibrary@180002680、VmsIfCapsFindCapability@1800025a0、NvLibCapsGetEffectiveCapability@18000acb8 等 7 处"),
 ("18000abbc","NvLibCapsFillFromInferenceDb","能力推理库（静态表 .data 0x18001bae0 起 Feature/Fix 表）填充","caller NvLibCapsGetEffectiveCapability@18000acb8"),
]
A(f"| {n+1} | 0x{deser[0][0]} | {deser[0][1]} — {deser[0][2]} | 反序列化 | 无（解析的缓冲来自内核驱动对**宿主管理 IOCTL** 的应答；触发需宿主管理操作） | 排除（需宿主侧管理进程触发；内容虽部分反映 guest 状态如学习 MAC，但触发方是宿主） | {deser[0][3]} |")
n += 1
for addr, name, role, ev in deser[1:]:
    A(f"| {n+1} | 0x{addr} | {name} — {role} | 反序列化 | 无（同 #135） | 排除（同 #135） | {ev} |")
    n += 1

nrows = n
A("")
A(f"共 {nrows} 行：18 导出 + 1 DllMain/CRT 入口 + 1 内部 I/O 核心 + 114 命令码（1 能力查询 + 113 分发表） + 10 反序列化/校验入口。")

A("")
A("## 排除清单")
A("")
A("| 入口 | 排除原因 | 官方条款 |")
A("|---|---|---|")
A("| #1–18 全部导出（VmsIf* API） | 触发前提是宿主侧管理进程（Hyper-V 网络管理栈/WMI 提供方/vmmqctrl 类工具）加载并调用本 DLL。guest 内攻击者没有任何通道能让宿主进程执行这些导出：DLL 无监听套接字/RPC/管道（导入表仅出站 CreateFileW+DeviceIoControl），也不经 VMBus 接收 guest 消息 | 第 2 条：需宿主侧代码执行才能触发（出范围） |")
A("| #19 DllMain/CRT 启动链 | 标准 CRT 流程，无业务逻辑；且触发（进程加载）在宿主侧 | 第 2 条（亦不构成 Critical/Important 攻击面） |")
A("| #20 VmsIfDriverOpenRaw | 非导出内部函数，仅由 #10/#11 调用，触发链同 #1–18 | 第 2 条 |")
A("| #21–134 全部 114 个命令码（113 分发表项 + 能力查询 0x223050） | 这些 IOCTL 的**接收端**是内核 vmswitch.sys，本 DLL 只是**发送方**（管理平面客户端）。guest 可达的 VMSwitch 攻击面是 vmswitch.sys 的**数据面**（包解析，在内核驱动内）；本管理面的任何 IOCTL 都需宿主管理进程发起。即便个别应答内容（学习 MAC、端口状态）部分反映 guest 行为，触发与调度仍在宿主侧 | 第 2 条（需宿主侧代码执行才能触发）。注：『VMSwitch 例外』指网络数据面（vmswitch.sys/扩展）在范围内，与本用户态管理 DLL 无关 |")
A("| #135–144 反序列化/校验函数 | 解析对象是内核对宿主管理 IOCTL 的应答缓冲；触发需宿主管理操作（第 2 条）。若此类解析存在缺陷，根因危害（内核→宿主管理进程）的可达性仍以宿主侧动作为前提，guest 无法自主触发；赏金表中亦无对应档位（不跨 guest→host 边界的自含缺陷） | 第 2 条（触发前提出范围） |")

A("")
A("## 完整性声明")
A("")
A("- **函数总数**：314（Ghidra FunctionManager）。**314/314 均为真实 PDB 符号名，0 个 `FUN_` 默认名**。其中业务函数（`VmsIf*`/`VmsIfp*`/`VmsIoctl*`/`LibIoctl*`/`NvLib*`）共 " + str(nbiz) + " 个，其余 " + str(total_funcs - nbiz) + " 个为支撑代码（CRT 启动链、WIL（Windows Implementation Library）错误/特性跟踪、C++ std:: 模板实例、CFG/thunk/eh 处理块），无独立入口语义，全量清单见 `work\\dump_entries.txt`")
A("- **已覆盖入口层**：")
A("  - 导出函数：**18/18**（PE 导出表全量；PE 外部入口点共 19 = 18 导出 + CRT `entry`@0x180001640，后者已单列为 #19）")
A("  - 命令码（IOCTL）：**114**（`0x18001b040` 分发表 113 项逐一列出 + 专用能力查询码 0x223050；另有 `g_VmsIoctlLegacyInfo` 遗留数据库 84 项与表项的遗留码一一对应，为同一命令码层的遗留编码，未重复计数）")
A("  - 反序列化入口：**10**（内核应答缓冲/能力 blob 的解析与校验函数）")
A("  - 回调：**0 个入站回调**。本 DLL 无 VMBus/内核回调注册（非 VSP 模型）；`VmsIfCoreInitialize`@18000a400 登记的 `VmsIfCoreTrace`/`VmsIfCoreCapabilitiesChanged` 是**出站**回调（指向调用方进程的代码）；`.data` 头部 `0x18001b000/0x18001b008` 的 `VmsIfpCoreNotifyCapabilityChangeFn`/`VmsIfpCoreLogFn` 为内部空实现默认值。LibIoctl 分发表（`g_VmsIoctlDispatchTable`，含 alloc/free/log/getLegacyInfo 函数指针，于 @180009038 填充）同为内部出站指针")
A("  - 消息类型：不适用（非 VMBus VSP，无消息队列模型）")
A("- **符号状态**：**已加载**。`vmsifcore.pdb`（266,240 字节，与二进制同目录配对）经 Ghidra 12 PDB Universal 分析器成功应用（日志：'PDB analyzer parsing file … vmsifcore.pdb'，'PDB Function Internals Processing Terminated Normally'）；函数名、函数签名、结构体类型（`_VMSIF_HANDLE`/`_LIB_IOCTL_CONTEXT`/`_VMS_IOCTL_RECORD_TYPE`）与源文件对象名（vmsifcore.obj/vmsifcaps.obj/vmsifcoredata.obj/vmsifcoreenumerator.obj/vmsifhandle.obj/vmsifutil.obj、NvLibCapsUm.lib/LibIoctlUm.lib/NvspIoctlUm.lib）均为 PDB 实据")
A("- **未覆盖部分及原因**：无未覆盖入口层。支撑函数（" + str(total_funcs - nbiz) + " 个）未逐个建行——它们不是入口（无导出、无命令码、无反序列化职责，仅被上述入口调用），阶段 2 如需可从 `work\\dump_entries.txt` 取全量地址清单；各入口**内部**的字段级逻辑（协议门控标志字节语义、遗留/版本化记录布局细节、`VmsCapabilityFeature*`/`Fix*` 推理表逐项 @.data 0x18001bae0 起）按任务约束未展开，属阶段 2")
A(r"- **判定为排除的总体依据**：本 DLL 是宿主用户态**管理平面**客户端库（对 \\.\VmSwitch 控制设备的出站 IOCTL 编组器），guest 内攻击者不存在任何触达通道（无监听端点、无 VMBus 入站、无 COM）；赏金 4 档位要求的『guest 内动作 → 跨 guest→host 边界』在本 DLL 的任何入口上都不成立。guest 可达的 vmswitch 攻击面在 vmswitch.sys（内核数据面），不在本二进制")
A("")
A("## 证据文件（work\\）")
A("")
A("| 文件 | 内容 |")
A("|---|---|")
A("| `dump_entries.txt` | 314 函数全清单（地址+PDB 名+thunk 关系）、18 导出、导入表与调用点、能力字符串 |")
A("| `ioctl_codes.txt` | 113 项分发表提取（表项地址、版本化码/遗留码 + CTL_CODE 解码、名称）、表头/表尾原始 qword |")
A("| `caps_db.txt` | 能力推理库数据区（.data 0x18001b900–0x18001c600）带字符串注解 dump |")
A("| `decomp.txt` / `decomp_extra.txt` | 66+4 个函数的 Ghidra 反编译（入口/核心/编组/反序列化） |")
A("| `callers.txt` | 导出与解析函数的完整 caller 列表 |")
A("| `strings_raw.txt` / `ghidra_import.log` | 原始字符串（含全部 IOCTL 名与能力描述）、Ghidra 分析日志（PDB 加载证据） |")

open(OUT, "w", encoding="utf-8", newline="\n").write("\n".join(L) + "\n")
print(f"WROTE {OUT}: {nrows} entry rows, {total_funcs} funcs, {nbiz} business funcs")
