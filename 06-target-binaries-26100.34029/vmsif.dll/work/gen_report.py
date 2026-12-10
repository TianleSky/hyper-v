# -*- coding: utf-8 -*-
"""Generate entry-list.md for vmsif.dll from Ghidra dumps."""
import re, os

WORK = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsif.dll\work"
OUT  = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsif.dll\entry-list.md"
IB   = 0x180000000

def read(p):
    with open(p, encoding='utf-8') as f: return f.read()

exports_txt = read(os.path.join(WORK, "exports_full.txt"))
dump4 = read(os.path.join(WORK, "ghidra_dump4.txt"))
dump5 = read(os.path.join(WORK, "ghidra_dump5.txt"))

exports = []
for line in exports_txt.splitlines():
    m = re.match(r'^0x([0-9A-Fa-f]+)\t(\d+)\t(\S+)$', line)
    if m: exports.append((int(m.group(1),16), int(m.group(2)), m.group(3)))

ioctluse = {}
for line in dump4.splitlines():
    m = re.match(r'^IOCTLUSE ([0-9a-f]+) (\S+) -> (0x22[0-9a-fA-F]{4})$', line)
    if m: ioctluse[m.group(2)] = m.group(3)

descs = []
for line in dump5.splitlines():
    m = re.match(r'^\[(\d+)\] v1=0x([0-9A-Fa-f]+) v2=0x([0-9A-Fa-f]+) name="(.*)"$', line)
    if m: descs.append((int(m.group(1)), int(m.group(2),16), int(m.group(3),16), m.group(4)))

DESC_BASE = 0x1800430D0

SUSPECT_SUBS = ["GetStats","GetInternalStats","CollectInternalStats","GetInfo","GetAddresses",
    "GetStatus","GetVmqInfo","GetVrssEntryCount","GetVrssInfo","GetDropReasons","ProcGetStats",
    "ProcGetProfilerStats","PortGetStats","GetHandleCount","GetEncapInfo","GetVlanSettings",
    "GetRequiredExtensions","GetInitState","GlobalParameterQuery","Enumerate","FeatureStatusQuery",
    "PropertyQuery","PropertyEnumerate","ExtensionEnumerate","VmqGroupsEnumerate","CallerAuditEnumerate",
    "ValidateLearnedMacAddress","RelearnMac","ListenIcmpEcho","SendIcmpEcho","ExecMonitorOps",
    "ExecMonitorPending","LearnedMac","GetVlanId"]

def is_suspect(name):
    return any(s in name for s in SUSPECT_SUBS)

TIER_PLAIN   = "排除（guest 不可达：入口仅宿主管理进程可调用，guest 内无触发路径）"
TIER_SUSPECT = "排除（疑似：回读数据可受 guest 网络行为影响，但触发/解析均由宿主管理进程发起，guest 无法到达入口）"

def esc(s): return s.replace("|", "\\|")

rows = []
rn = 0
def add2(addr, name, typ, path, tier, ev):
    global rn
    rn += 1
    rows.append((rn, addr, name, typ, path, tier, ev))

# ---------- layer 1: PE entry / DllMain ----------
add2("0x180003850", "entry（PE 入口）→ dllmain_dispatch → DllMain@0x180004D50", "入口/回调",
     "宿主管理进程加载本 DLL 时执行初始化（VmsIfLiteInitialize：注册 TraceLogging 提供者、安装库内回调指针、首次打开 \\\\.\\VmSwitch 握手）；非 guest 可触发",
     TIER_PLAIN,
     "decomp entry@0x180003850：`if (param_2==1){__security_init_cookie();} dllmain_dispatch(...)`；DllMain@0x180004D50 ATTACH→VmsIfLiteInitialize（ghidra_dump2）")
add2("0x180004D50", "DllMain（真实 DLL 主函数，PDB 符号）", "回调",
     "同上：仅宿主进程加载/卸载时执行；无 guest 路径", TIER_PLAIN,
     "decomp DllMain@0x180004D50（ghidra_dump2）：ATTACH→VmsIfLiteInitialize@0x18000E7D8 / DETACH→VmsIfDeinitializeCapsLib@0x180004DBC+EventUnregister")

# ---------- layer 2: exports ----------
byaddr = {}
for rva, ord_, name in exports:
    byaddr.setdefault(rva, []).append((ord_, name))

for rva in sorted(byaddr):
    syms = sorted(byaddr[rva])
    names = " / ".join(n for _, n in syms)
    if rva == 0x7040:
        names += "（导出名 VmsIfMemFree；PDB 符号 FreeProcessHeap，同一函数）"
    ords  = ",".join(str(o) for o, _ in syms)
    base  = rva
    va = "0x%X" % (IB + rva)
    code = ioctluse.get(syms[0][1])
    suspect = is_suspect(names)
    tier = TIER_SUSPECT if suspect else TIER_PLAIN
    path = "宿主管理进程（推断 vmcompute/vmms/HNS 组件）发起的 vmswitch 管理操作；guest 内无任何触发路径"
    if suspect:
        path = "宿主管理进程发起的查询/诊断；回读的 vmswitch 数据（计数器/学习 MAC/状态等）可受 guest 行为影响，但 guest 无法发起调用"
    if base == 0x1F310:
        path = "宿主管理进程初始化 COM 事件服务器（创建 VmsManagementEventsServer、经 IContextCallback 注册进程内 COM 类对象）"
        tier = TIER_PLAIN
    elif base == 0x1F3E0:
        path = "宿主管理进程关闭 COM 事件服务器"
        tier = TIER_PLAIN
    elif base == 0x11D60:
        path = "宿主诊断：等待内核回送 ICMP echo 数据（overlapped）；回送内容可受 guest 侧网络影响，触发为宿主"
        tier = TIER_SUSPECT
    elif base == 0x12BD0:
        path = "宿主诊断：经 vmswitch 发 ICMP echo（0x13C 字节固定头部输入）；响应可受 guest 侧影响，触发为宿主"
        tier = TIER_SUSPECT
    if code:
        d = next((x for x in descs if x[1] == int(code,16) or x[2] == int(code,16)), None)
        if d:
            ev = "导出序号 %s；Ghidra EXPORT %s；发送 IOCTL %s（目录名 %s；VmsIfIoExecuteEx@0x18000BD1C 调用点）" % (ords, va, code, d[3])
        else:
            ev = "导出序号 %s；Ghidra EXPORT %s；发送 IOCTL %s（**不在 113 项目录内**——见「未列入目录」行；VmsIfIoExecuteEx@0x18000BD1C 调用点）" % (ords, va, code)
    else:
        ev = "导出序号 %s；Ghidra EXPORT %s" % (ords, va)
    add2(va, names, "导出", path, tier, ev)

# ---------- layer 3: COM event server + callbacks ----------
add2("0x180015964", "VmsManagementEventsServer::Connect（内部）", "回调/COM",
     "VmsIfInitializeEventServer 内部调用：CoCreateInstance(CLSID_ContextSwitcher, IID_IContextCallback) 并把 ConnectCallback 挂为 COM 上下文回调；仅宿主进程内",
     TIER_PLAIN,
     "decomp Connect@0x180015964（ghidra_dump5）：CoCreateInstance + vtbl+0x18(ConnectCallback,…) ")
add2("0x180015A80 / 0x180015A34", "VmsManagementEventsServer::ConnectCallback（IContextCallback 回调 / 私有实现）", "回调",
     "COM 上下文回调：执行 AtlComModuleRegisterClassObjects → CoRegisterClassObject 注册 ComVmsManagementEventsServer 类对象；仅宿主进程内",
     TIER_PLAIN,
     "decomp ConnectCallback@0x180015A34（ghidra_dump5）调用 AtlComModuleRegisterClassObjects；CALLERS OF AtlComModuleRegisterClassObjects → 180015A34（ghidra_dump3/4）")
add2("0x1800151AC", "ATL::AtlComModuleRegisterClassObjects", "回调/COM",
     "遍历 _AtlComModule@0x180044670 的 ObjectMap@0x18003FA60（pclsid@0x180043010）注册类对象；仅宿主进程内",
     TIER_PLAIN,
     "ghidra_dump4 ATL OBJECT MAP 节：_AtlComModule@180044670、ObjMapPtr=0x18003FA60、entry0 pclsid=0x180043010")
add2("0x180014E08 等", "IConnectionPointImpl<ComVmsManagementEventsServer, IID_IVmsManagementEvents>::Advise/Unadvise/EnumConnections/FindConnectionPoint（连接点面）", "回调/COM",
     "宿主进程内订阅者经连接点注册/注销 IVmsManagementEvents 事件槽；guest 不可达", TIER_PLAIN,
     "符号 Advise@0x180014E08、Unadvise@0x18001C63C、EnumConnections@0x1800163D0、FindConnectionPoint@0x180016870、EnumConnectionPoints@0x1800161D0；vftable@0x18002D160/0x18002D340（ghidra_dump3）")
add2("0x18002D1A0–0x18002D288",
     "IVmsManagementEvents 26 个事件方法桩（EventSourceShutdown/SwitchCreated/SwitchDeleted/ExtensionEnabled/ExtensionDisabled/PortCreated/PortDeleted/PortPropertyAdded/PortPropertyUpdated/PortPropertyRemoved/NicInitializedExternal/NicInitializedInternal/NicInitializedSynthetic/NicInitializedEmulated/NicConnected/NicDisconnected/NicRestored/NicDeletedMiniport/NicDeletedSynthetic/NicDeletedEmulated/NicPausedEmulatedDuringLM/NicPausedSyntheticDuringLM/NicResumeFailedEmulatedDuringLM/NicResumeFailedSyntheticDuringLM/PhysicalNicAddedToSwitchTeam/PhysicalNicRemovedFromSwitch）",
     "回调/COM vtable",
     "事件分发 vtable（vmsif 内 ComVmsManagementEvents 实现，例 NicConnected@0x18001A3E0）；数据源为宿主管理操作（VmsIfSwitchCreate→VmsIfNotifySwitchCreated）",
     TIER_PLAIN,
     ".rdata vtable @0x18002D1C0–0x18002D288（ghidra_dump1 TABLE）；符号 ComVmsManagementEvents::NicConnected@0x18001A3E0 等（ghidra_dump3）")
add2("0x18001CD8C–0x18001EFD8",
     "VmsIfNotify* 25 个内部事件触发函数（ExtensionDisabled/Enabled、NicConnected/Disconnected/Restored、NicDeleted{Miniport,Synthetic,Emulated}、NicInitialized{External,Internal,Synthetic,Emulated}、NicPaused{Emulated,Synthetic}DuringLM、NicResumeFailed{Emulated,Synthetic}DuringLM、PhysicalNicAddedToSwitchTeam/RemovedFromSwitch、PortCreated/Deleted、PortProperty{Added,Updated,Removed}、SwitchCreated/Deleted）",
     "回调/分发",
     "由宿主侧管理 API 成功后触发（例：VmsIfSwitchCreate@0x180024010→VmsIfNotifySwitchCreated）；guest 无法触发", TIER_PLAIN,
     "INTERNAL_FN 列表（ghidra_dump1）；XREF VmsIfNotifySwitchCreated@0x18001EE80 ← VmsIfSwitchCreate@0x180024010(at 180024189)、VmsIfSwitchCreateEx@0x180024250（ghidra_dump4）")
add2("0x180001400", "TraceLoggingRegisterEx_EventRegister_EventSetInformation（ETW 提供者注册）", "回调",
     "ETW 注册（DllMain→VmsIfLiteInitialize 调用）；事件仅宿主进程写出；无 guest 路径", TIER_PLAIN,
     "XREF EventRegister ← TraceLoggingRegisterEx…@0x180001400（at 1800145C，ghidra_dump1）")
add2("0x180005244 / 0x1800052C8", "wil::details FeatureStateManager EnsureCoalescedTimer / EnsureCoalescedTimerSRUM（线程池定时器）", "回调",
     "WIL 内部特性状态定时器；无 guest 路径", TIER_PLAIN,
     "XREF CreateThreadpoolTimer ← EnsureCoalescedTimer@0x180005244(at 1800527E)、EnsureCoalescedTimerSRUM@0x1800052C8(at 18005302)（ghidra_dump1）")
add2("0x180047430（全局指针）",
     "DllMain 安装的库内回调指针：DAT_180047430=VmsIfCapabilitiesChangeNotify@0x1800265F0；VmsIfCoreTrace=VmsIfIoctlLog@0x1800136E0；VmsIfCoreCapabilitiesChanged=VmsIfLiteCapabilitiesChangeNotify@0x18000E0B0",
     "回调",
     "库内部核心→Lite 层回调；无 guest 路径", TIER_PLAIN,
     "decomp VmsIfLiteInitialize@0x18000E7D8（ghidra_dump2）：DAT_180047430=VmsIfCapabilitiesChangeNotify; VmsIfCoreTrace=VmsIfIoctlLog; VmsIfCoreCapabilitiesChanged=VmsIfLiteCapabilitiesChangeNotify")

# ---------- layer 4: deserialization / record parsing ----------
add2("0x18000BAF0", "VmsIfIoctlGetOutputRecord（+内部 LibIoctlGetArrayRecordInfoEx / LibIoctlGetArrayRecordElementEx）", "反序列化",
     "解析 vmswitch 返回的记录型输出缓冲（RecordType/RecordVersion/固定段+变长段）；输入来自内核而非 guest，触发为宿主管理调用",
     TIER_SUSPECT,
     "decomp VmsIfIoctlGetOutputRecord@0x18000BAF0（ghidra_dump1）：LibIoctlGetArrayRecordInfoEx/ElementEx")
add2("0x18002A3BC", "VmsIfIoEnumeratorExecuteEx（枚举器框架；VmsIfIoEnumeratorPrepareEx@0x18002A6A8 / PrepareEx2@0x18002A254）", "反序列化",
     "逐条反序列化内核返回的枚举数组（NIC/Port/Switch/Proc/VMQ 组/学习 MAC/CallerAudit，按 profile 派发）；触发为宿主查询",
     TIER_SUSPECT,
     "decomp VmsIfIoEnumeratorPrepareEx@0x18002A6A8（ghidra_dump5）；CALLERS 11 项（ghidra_dump4 ENUMUSE）")
add2("0x180004DF0 等", "VmsIfCaps 系列：CapsFindCapability@0x180004DF0 / CapsGetCapability@0x180004E70 / CapsQueryCapabilities@0x180004FF0（能力 blob 解析）", "反序列化",
     "解析 \\\\.\\VmSwitch 能力查询（0x223050）返回 blob（VmsIfpCoreQueryVmswitchCapabilities@0x18000A4EC）；内容为宿主内核能力，非 guest 数据",
     TIER_PLAIN,
     "decomp VmsIfCapsQueryCapabilities@0x180004FF0（ghidra_dump2）：DeviceIoControl(0x223050) 两段式；VmsIfDriverOpenRaw@0x18000A31C→VmsIfpCoreQueryVmswitchCapabilities")

# ---------- layer 5: IOCTL command codes ----------
for idx, v1, v2, nm in descs:
    ea = "0x%X" % (DESC_BASE + idx * 0x18)
    codes = "v1=0x%08X" % v1 + ("" if v2 == v1 else " v2=0x%08X" % v2)
    ev = "描述符表 @ %s（.data）；VmsIfpCoreIsIoctlValid@0x18000BF28 校验循环 0..0x70；名称字符串指针在表项+8（ghidra_dump3/5 表转储）" % ea
    add2(ea, "%s（%s）" % (nm, codes), "命令码（IOCTL，出站）",
         "出站到 \\\\.\\VmSwitch 的命令码：接收方为 vmswitch.sys（内核）——对端入口属于 vmswitch.sys（VMSwitch 赔付线），不是本 DLL 的入口；触发方为宿主管理进程",
         "排除（非本 DLL 入口：出站命令码；对端 vmswitch.sys 属 VMSwitch 线）", ev)

for code, fn, fa, note in [
    ("0x22207C", "（目录内码，初始化直发）握手/版本查询", "0x18000A31C",
     "decomp VmsIfDriverOpenRaw@0x18000A31C（ghidra_dump2）：首次打开 \\\\.\\VmSwitch 后 DeviceIoControl(0x22207C,…)；0x22207C 在目录中=表项[26] IOCTL_ENUM_PROC_COUNT 的 v2 码"),
    ("0x223050", "（未列入目录）VMSWITCH 能力查询", "0x180004FF0",
     "decomp VmsIfCapsQueryCapabilities@0x180004FF0（ghidra_dump2）；0x223050 不在 113 项描述符表内"),
    ("0x223544", "（未列入目录）ICMP echo 发送", "0x180012BD0",
     "decomp VmsIfSwitchSendIcmpEcho@0x180012BD0（ghidra_dump5）：LibIoctlPrivInitializeOperation(…,0x223544,…)；不在目录内"),
    ("0x223548", "（未列入目录）ICMP echo 监听", "0x180011D60",
     "decomp VmsIfSwitchListenIcmpEcho@0x180011D60（ghidra_dump3）：LibIoctlPrivInitializeOperation(…,0x223548,…)；不在目录内"),
    ("0x222808", "（未列入目录）NIC EndSave", "0x18000C7D0",
     "decomp/XREF：VmsIfNicEndSave@0x18000C7D0 → VmsIfIoExecuteEx@0x18000BD1C，码 0x222808（ghidra_dump4 IOCTLUSE）；0x222808 不在 113 项描述符表内——会被 VmsIfpCoreIsIoctlValid 拒绝（0x75）或为对端保留码，疑似废弃路径，供阶段 2 核对"),
]:
    add2(fa, "%s %s" % (fn, code), "命令码（IOCTL，出站，绕过目录校验）",
         "出站到 \\\\.\\VmSwitch；接收方为 vmswitch.sys；触发方为宿主（驱动打开/能力查询/诊断）",
         "排除（非本 DLL 入口：出站命令码）", note)

# ---------- write ----------
L = []
A = L.append
A("# vmsif.dll 入口清单（Windows Server 2025 26100.34029 / MSRC-WS2025-HVHost 实机文件）")
A("")
A("> 生成方式：Ghidra 12.1.4 headless + 配对符号 `vmsif.pdb`（PDB Universal 加载成功，1131 个函数全部有真名，0 个 `FUN_` 占位）。")
A("> 全部证据可复核：中间产物在 `work\\`（ghidra_dump.txt ~ ghidra_dump5.txt、exports_full.txt、import.log）。")
A("")
A("## 组件判定")
A("")
A("| 判定项 | 结论 |")
A("|---|---|")
A("| 文件 | `vmsif.dll`，版本资源 **Hyper-V Virtual Switch Driver Interface Library**（10.0.26100.7309），325,008 字节 |")
A("| 二进制类型 | **宿主用户态普通导出 DLL（模型 5）＋进程内 COM 事件服务器（模型 4 变体）**；非内核驱动、非 StorPort 迷你端口、非 VMBus VSP |")
A("| 判定依据 | 导入表为用户态集合（DEVOBJ/NetSetupApi/fwpuclnt/api-ms-win-core-*），无 storport/vmbkmclr/ndis；`DeviceIoControl` 仅 3 个调用点；无 RPC/Socket/命名管道/ReadFile 导入；导出表 162 序号全部为 `VmsIf*`（无 DllGetClassObject 等 COM 标准导出）；另有 PE 入口 `entry`@0x180003850 |")
A("| 角色 | 宿主管理进程对 **vmswitch.sys** 的用户态控制面：打开 `\\\\.\\VmSwitch`，按 113 项目录发送管理 IOCTL，回读并反序列化结果；附带 COM 连接点事件服务器（IID_IVmsManagementEvents，26 事件方法） |")
A("| 加载者（推断） | 宿主虚拟化管理进程（vmcompute/vmms 等组件）——二进制内无调用者信息，此为推断、非 Ghidra 证据 |")
A("| 与 guest 的关系 | **本 DLL 的全部入口均不由 guest 触发**：guest 对本库没有任何调用路径（无暴露的 IPC/网络/文件通道；COM 类对象仅注册在宿主进程内）。guest 可影响的是部分**回读数据内容**（计数器/学习 MAC/状态），而触发与解析均由宿主侧发起 |")
A("")
A("## 入口清单")
A("")
A("| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |")
A("|---|---|---|---|---|---|---|")
for (n, addr, name, typ, path, tier, ev) in rows:
    A("| %d | %s | %s | %s | %s | %s | %s |" % (n, addr, esc(name), esc(typ), esc(path), esc(tier), esc(ev)))

A("")
A("## 排除清单")
A("")
A("| 入口 | 排除原因 | 官方条款 |")
A("|---|---|---|")
A("| 全部 %d 个入口（导出 / COM 事件服务器 / 回调 / 命令码 / 反序列化） | 攻击者位于 guest 内时**没有任何路径到达本 DLL 的任何入口**：本库无网络/RPC/管道/文件等 guest 可见输入通道；IOCTL 句柄指向宿主本地设备 `\\\\.\\VmSwitch`；COM 类对象仅存在于宿主进程 COM 表内。部分查询类入口的**回读数据内容**可受 guest 行为影响（入口清单中已逐行标注「疑似」），但发起调用并执行解析的始终是宿主管理进程，guest 无法发起 | 算入口的条件第 1 条（攻击者位于 guest 内部且能到达入口）不满足；参照排除表「需宿主侧代码执行才能触发｜出范围第 2 条」 |" % rn)
A("| 113 项 IOCTL 目录 + 5 个直发/未列入命令码（共 118 行） | 出站命令码：**接收方是 vmswitch.sys（内核 VSP）**。针对这些码的 guest→host 攻击面属于 **vmswitch.sys** 的入口清单（该驱动侧按 VMSwitch 例外在范围内），不是 vmsif.dll 的入口；本 DLL 只是宿主用户态调用方 | 赏金表 VMSwitch 例外条款（对端驱动）；非本组件入口 |")
A("| DllMain / ETW 提供者 / WIL 定时器 / 库内回调指针 | 进程生命周期与库内部机制，无攻击者可控输入 | 不构成安全边界入口 |")
A("")
A("## 完整性声明")
A("")
A("- **函数总数**：1131（Ghidra FunctionManager 计数）；**符号已加载**：`vmsif.pdb` 经 PDB Universal 成功解析（import.log 有 \"PDB analyzer parsing file: …vmsif.pdb\"），未命名函数 0 个")
A("- **已覆盖入口层及数量**：")
A("  - PE 入口 / DllMain：2 行（0x180003850 → DllMain@0x180004D50）")
A("  - **导出**：导出表 162 序号 → **155 个唯一地址**（3 组别名：0xC3E0×2、0xEF00×6、0x238D0×2），155 行全部列入；其中 88 个命令导出的 IOCTL 码已逐一标注（ghidra_dump4 IOCTLUSE），其余为薄包装（转发 Lite/Ex 内部实现，码在对应行）")
A("  - **回调 / 分发**：8 行聚合（COM 事件服务器链 Connect→IContextCallback→ConnectCallback→AtlComModuleRegisterClassObjects→CoRegisterClassObject；连接点 Advise/Unadvise 面；IVmsManagementEvents 26 事件方法 vtable@0x18002D1A0–288；25 个 VmsIfNotify\\* 内部触发函数@0x18001CD8C–0x18001EFD8；ETW 提供者；WIL 线程池定时器；DllMain 安装的 3 个库内回调指针）")
A("  - **命令码（IOCTL）**：118 行 = **113 项 `_VMSIF_IO_DESCRIPTOR` 目录全部列出**（.data@0x1800430D0，每项 0x18 字节：{v1 码, v2 码, 名称指针, 标志}，合计 192 个互异码值；VmsIfpCoreIsIoctlValid@0x18000BF28 校验 0..0x70）＋ 5 个直发/核查行（0x22207C 握手——该码亦在目录[26] v2、0x223050 能力查询、0x223544/0x223548 ICMP echo、0x222808 EndSave——后四者**不在目录内**）")
A("  - **反序列化**：3 行（VmsIfIoctlGetOutputRecord 记录式解析、VmsIfIoEnumeratorExecuteEx 枚举数组解析、VmsIfCaps\\* 能力 blob 解析）。本 DLL **无文件反序列化**：无 ReadFile 导入；CreateFileW 仅 2 个调用点、均在 VmsIfDriverOpenRaw@0x18000A31C 打开 \\\\.\\VmSwitch 设备")
A("- **未覆盖部分及原因**：入口级无遗漏。按任务约束**未做**字段级枚举、校验缺口与漏洞判断（阶段 2 内容）；未逐条反编译全部 155 个导出的完整函数体（仅对 IOCTL 发送链路、事件服务器、ICMP echo、枚举器等关键链路做了反编译取证）。目录中个别码（如 IOCTL_VMSWITCH_CONFIGURE_PROCESSORS=0x223564、IOCTL_VMS_DIAGNOSTICS_GET=0x2235D0 等）在本 DLL 内未发现调用点——目录含对端/保留码，已如实列出待阶段 2 对端核对")
A("- **结论**：本文件中**没有任何满足 Hyper-V 赏金四条赔付线的入口**。vmsif.dll 是宿主用户态控制面库，不在 guest→host 信任边界上；guest 可达的真实攻击面在其对端 **vmswitch.sys**（上述 118 个命令码行即两个组件之间的接口定义，可直接用于阶段 2 定位 vmswitch.sys 的 IOCTL 分发入口）")
A("")

with open(OUT, "w", encoding="utf-8") as f:
    f.write("\n".join(L))
print("WROTE %s rows=%d" % (OUT, rn))
