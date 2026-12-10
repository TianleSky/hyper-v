# VmsProxy.sys 入口清单（26100.34029，Hyper-V 赏金分类）

> 生成日期：2026-12-10 ｜ 工具：Ghidra 12.1.4 headless + PDB（VmsProxy.pdb **已加载**，全部函数为真实符号名）
> 目标：`D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\VmsProxy.sys`（81,304 字节，ImageBase 0x140000000，x64）
> 版本资源：FileDescription = **"VMSWITCH Proxy Driver"**，InternalName = vmsproxy.sys

## 判定：入口模型

**模型 1 —— 标准 WDM 驱动**（`00-入口清单总览.md` 分类法）：

- 导入表：仅 `ntoskrnl.exe`（57 个）+ `WppRecorder.sys`（8 个，WPP 跟踪）；
- **无** `storport.sys`（非模型 2 迷你端口）、**无** `vmbkmclr/vmbus`（非模型 3 VMBus VSP）、**无导出表**（非模型 4/5）；
- `IoCreateDevice` + `IoCreateSymbolicLink` + `IofCompleteRequest` + MajorFunction 注册齐全。

驱动在宿主创建 `\Device\VmSwitch`（符号链接 `\\.\VmSwitch`），设备类型 FILE_DEVICE_UNKNOWN (0x22)，
默认 SDDL `D:P(A;;GA;;;SY)(A;;GA;;;BA)`（串在 .rdata @0x1400052A0），随后
`VmsProxyGrantVmGroupAccessToDevice` 再向设备 DACL 追加两条 GENERIC_ALL ACE：

- `S-1-5-83-0`（NT VIRTUAL MACHINE\Virtual Machines，@0x14000269c 构造）
- `S-1-15-3-1024-2268835264-3721307629-241982045-173645152-1490879176-104643441-2915960892-1612460704`
  （VM worker 进程 capability SID，@0x14000280c 构造）

即：**句柄可达者 = 宿主 SYSTEM / Administrators / VM 工作进程（vmwp.exe 等持 VM SID 的宿主进程）**。
guest 内进程不持有上述任一 SID，无法打开宿主设备。

**架构角色**：`IOCTL 0x220040` 是内核↔内核握手——vmswitch.sys 把自己的 6 个处理函数指针表经该 IOCTL
（强制 KernelMode）交给本驱动（存入全局 ctx `DAT_1400063a0`），本驱动把 7 个回调指针写回同一缓冲区。
此后所有用户态 IRP（Create/Close/Read/Write/DeviceControl）由本驱动**原样转发**给 vmswitch.sys
注册的处理函数——**本二进制自身不解析任何业务数据**，解析面在 vmswitch.sys。

---

## 入口清单

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 0x14000b010 | `entry`（PE AddressOfEntryPoint）→ 调 DriverEntry | 导出（PE 入口点） | 宿主内核加载时由 ntoskrnl 调用；无 guest 输入 | 排除（宿主加载期执行，不跨 guest→host 边界） | pefile AddressOfEntryPoint RVA 0xB010；`CALL DriverEntry` @0x14000b02b |
| 2 | 0x14000b078 | `DriverEntry`（初始化：建 \Device\VmSwitch、\DosDevices\VmSwitch 符号链接、注册 5 个 MajorFunction、Unload、Reinit、WPP/IFR、VM-SID 授权） | 回调（驱动加载） | 同上，宿主加载期一次性执行 | 排除（宿主加载期，无 guest 输入） | MajorFunction 赋值 @0x14000b344/353/361/36f/37d；Unload @0x14000b4a3；`IoRegisterDriverReinitialization` 调用 @0x14000b4a7；`WdmlibIoCreateDeviceSecure` 调用 @0x14000b3a0；符号链接调用 @0x14000b40e |
| 3 | 0x140001170 | `VmsProxyCreate` — IRP_MJ_CREATE：转发给 vmswitch 注册表 ctx[1]（ctx+0x8）；未注册时 kernel-mode 直接成功、user-mode 返回 0xC000003A | 回调（IRP 分发） | 无直达：guest 不能打开宿主 \\.\VmSwitch（DACL=SY/BA + VM SID）；仅宿主 SYSTEM/BA/vmwp 可触达。**疑似条件性**：若 vmwp 以 guest 可影响数据发起 I/O，落点解析在 vmswitch.sys | 排除（guest 无直达路径；触发者已在宿主上下文，不跨 guest→host 边界） | `[RDI+0x70]=VmsProxyCreate` @0x14000b344；转发 `(**(ctx+8))` @0x140001170（反编译） |
| 4 | 0x140001020 | `VmsProxyClose` — IRP_MJ_CLOSE：转发 ctx[2]（ctx+0x10） | 回调（IRP 分发） | 同 #3 | 排除（同 #3） | `[RDI+0x80]` @0x14000b353；转发 `(**(ctx+0x10))` @0x140001020 |
| 5 | 0x1400014b0 | `VmsProxyRead` — IRP_MJ_READ（设备为 DO_DIRECT_IO）：转发 ctx[3]（ctx+0x18）；未注册返回 0xC00000A3 | 回调（IRP 分发） | 同 #3 | 排除（同 #3） | `[RDI+0x88]` @0x14000b361；转发 `(**(ctx+0x18))` @0x1400014b0；`DeviceObject->Flags \|= 0x10(DO_DIRECT_IO)` @0x14000b3d8 |
| 6 | 0x140001a00 | `VmsProxyWrite` — IRP_MJ_WRITE：转发 ctx[4]（ctx+0x20） | 回调（IRP 分发） | 同 #3 | 排除（同 #3） | `[RDI+0x90]` @0x14000b36f；转发 `(**(ctx+0x20))` @0x140001a00 |
| 7 | 0x1400012c0 | `VmsProxyDeviceControl` — IRP_MJ_DEVICE_CONTROL 总分发：0x220040→#8；0x2233FC→#9（无锁）；其余→#10（持共享锁）；全部原样转发 | IOCTL（分发） | 同 #3 | 排除（同 #3） | `[RDI+0xE0]` @0x14000b37d；`CMP ECX,0x220040` @0x1400012e7；`CMP ECX,0x2233FC` @0x1400012f3；转发 `CALL [ctx+0x28]` @0x140001367 |
| 8 | —（处理函数 0x1400016bc） | `VmsProxyVmswitchRegister` — **IOCTL 0x220040** = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x10, METHOD_BUFFERED, FILE_ANY_ACCESS)：内核↔内核握手。从 SystemBuffer+0x18..0x47 拷贝 6 个 vmswitch 函数指针入 ctx（全局 0x1400063a0，池标 'VmSp'），并向 SystemBuffer+0x50..0xB0 写回本驱动 7 个回调 | 命令码 + 函数指针表摄取（本二进制唯一的"外部数据结构化摄取"点） | **仅 KernelMode**：`Irp->RequestorMode != 0` → 0xC0000022 (ACCESS_DENIED)。唯一合法调用方 = 宿主内核 vmswitch.sys。guest 无法让 vmswitch.sys 发送恶意表 | 排除（需宿主内核侧代码执行才能触发——官方出范围第 2 条） | KernelMode 检查 `CMP byte [RDX+0x40],0` @0x1400013ca；`MOV EBX,0xC0000022` @0x1400013da；分发 `CALL VmsProxyVmswitchRegister` @0x1400013d3；指针拷贝/写回 @0x1400016bc-0x140001874；长度校验 In>=0x48/Out>=0x60 @0x1400016bc（反编译） |
| 9 | —（经 0x1400012c0 分发） | **IOCTL 0x2233FC** = CTL_CODE(FILE_DEVICE_UNKNOWN, 0xCFF, METHOD_BUFFERED, FILE_ANY_ACCESS)：ctx 已注册时**不取锁**直接转发 [ctx+0x28]（参数=DeviceObject,Irp，IRP 由被调方完成）；未注册返回 0xC00000A3 | 命令码（直通） | 同 #3（需句柄 + vmswitch 已注册） | 排除（guest 无直达路径） | `CMP ECX,0x2233FC` @0x1400012f3；`CALL [ctx+0x28]`（无锁路径）@0x1400013b6；名称未确认（PDB 无符号，角色据反汇编推断） |
| 10 | —（经 0x1400012c0 分发） | **其余任意 IOCTL**（无上限）：等待 servicing 事件→`ExAcquirePushLockSharedEx`→转发 [ctx+0x28]；未注册返回 0xC00000A3 | 命令码（透传类） | 同 #3；**全部解析逻辑位于 vmswitch.sys 注册的处理函数（另一二进制）** | 排除（guest 无直达路径；可利用解析面属 vmswitch.sys，应在其清单中评估） | 默认路径 @0x1400012ff-0x140001399；`ExAcquirePushLockSharedEx` 调用 @0x14000133e（IAT 0x1400081d0） |
| 11 | 0x140001670 | `VmsProxyUnload` — DriverUnload：解引用设备对象、释放注册表路径缓冲、WppCleanupKm | 回调（DriverUnload） | 宿主管理操作（卸载驱动）；无 guest 路径 | 排除（宿主本地管理操作） | `[RDI+0x68]=VmsProxyUnload` @0x14000b4a3 |
| 12 | 0x140009010 | `VmsProxyDriverReinit` — IoRegisterDriverReinitialization 回调：**空操作**（仅 WPP trace） | 回调（Reinitialize routine） | 宿主加载流程；无 guest 路径 | 排除（空操作；宿主加载期） | 注册调用 `IoRegisterDriverReinitialization(DriverObject, 0x140009010, 0)` @0x14000b49c-0x14000b4a7 |
| 13 | 0x140002640 | `WppClassicProviderCallback` — ETW classic provider EnableCallback（控制 WPP 跟踪级别/Replay） | 回调（ETW EnableCallback） | 需宿主管理员启动/停止 trace session（logman 等）；无 guest 路径 | 排除（宿主本地管理操作，不跨 guest→host 边界） | `EtwRegisterClassicProvider(..., WppClassicProviderCallback, ...)` @WppInitKm 0x140009152 |
| 14 | 0x140009320 | `WppTraceCallback` — WMI trace 回调（**未注册死代码**：仅 WPPTraceSuite==2 的 legacy 路径会注册；本构建 PsGetVersion 存在 → suite==4 走 ETW，此函数永不注册） | 回调（WMI trace，死代码） | 无（未注册） | 排除（未注册死代码，无可触达路径） | 存储点 @WppInitKm 0x14000917c（suite==2 分支）；suite 判定 @WppLoadTracingSupport 0x14000934e-0x140009300（`if major>5 → suite=4`） |
| 15 | 0x140001970 | `VmsProxyVmswitchUnregister` — 清 ctx 全局、清事件、释放 ctx；**由 vmswitch.sys 经 #8 写回的表调用** | 回调（内核互调表槽位） | 仅宿主内核 vmswitch.sys 可调（表指针随 0x220040 应答交付） | 排除（需宿主内核侧代码执行——第 2 条） | 写入 vmswitch 表 `*(code**)(puVar3+10)=VmsProxyVmswitchUnregister` @0x14000182b |
| 16 | 0x140001460 | `VmsProxyIsSwitchInPhuZeroServicing` — 读全局 servicing/PHU-zero 状态；vmswitch 表槽位 3 | 回调（内核互调表槽位） | 同 #15 | 排除（第 2 条） | 表写入 @0x14000183d |
| 17 | 0x1400014a0 | `VmsProxyIsSwitchOptimizationEnabled` — 读全局优化开关（0x1400063d0）；vmswitch 表槽位 5 | 回调（内核互调表槽位） | 同 #15 | 排除（第 2 条） | 表写入 @0x140001853 |
| 18 | 0x140001480 | `VmsProxyIsSwitchInServicing` — 读全局 servicing 状态（0x1400063cc）；vmswitch 表槽位 7 | 回调（内核互调表槽位） | 同 #15 | 排除（第 2 条） | 表写入 @0x140001869 |
| 19 | 0x1400015e0 | `VmsProxySetSwitchOptimizationState` — 写全局优化开关；vmswitch 表槽位 4 | 回调（内核互调表槽位） | 同 #15 | 排除（第 2 条） | 表写入 @0x140001848 |
| 20 | 0x1400015f0 | `VmsProxySetSwitchServicingState` — CAS 写 servicing 状态，冲突返回 0xC0000184；vmswitch 表槽位 6 | 回调（内核互调表槽位） | 同 #15 | 排除（第 2 条） | 表写入 @0x14000185e |
| 21 | 0x1400015c0 | `VmsProxySetChannelInServicing` — 增/减 servicing 计数（0x1400063c8）；vmswitch 表槽位 8 | 回调（内核互调表槽位） | 同 #15 | 排除（第 2 条） | 表写入 @0x140001874 |

> **疑似条件性在范围（重要备注）**：#3–#7、#9、#10 的唯一理论 guest→host 路径是"宿主 VM 工作进程
> （vmwp.exe，设备 DACL 特意授予 S-1-5-83-0 + vmwp capability SID）以 guest 可影响的数据对
> \\.\VmSwitch 发起 IRP，经本驱动透传"。此时**可利用的解析/校验逻辑全部位于 vmswitch.sys 的
> 注册处理函数**（本驱动零解析），应归属 vmswitch.sys 的入口清单评估（VMSwitch 例外按后果定档：
> CE=$250K / 泄露=$25K / 非瞬时 DoS=$15K）。本驱动自身无可达的解析面，故上表按"排除"归档，
> 不臆造档位。

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| entry / DriverEntry（#1 #2） | 宿主内核加载期一次性执行，攻击者无法在 guest 内触发；无 guest 输入 | 算入口条件第 1 条（攻击者须位于 guest VM 内部）不满足 |
| IRP_MJ_CREATE/CLOSE/READ/WRITE 转发器（#3–#6） | 设备 \\.\VmSwitch 位于宿主内核，DACL=SYSTEM/Admin + S-1-5-83-0 + vmwp capability SID；guest 无句柄路径；触发者必为宿主进程 | 条件第 1/2 条不满足（不跨 guest→host 边界）；疑似条件性中转见上注 |
| VmsProxyDeviceControl 总分发（#7） | 同 #3–#6；本函数只做命令码比对与透传，无 guest 可达解析面 | 条件第 1/2 条；同上注 |
| IOCTL 0x220040（#8，函数指针表摄取） | 强制 `RequestorMode==KernelMode`（用户态 → STATUS_ACCESS_DENIED 0xC0000022）；唯一合法调用方 vmswitch.sys（内核） | 出范围第 2 条（需宿主侧代码执行才能触发） |
| IOCTL 0x2233FC 与其余全部透传 IOCTL（#9 #10） | 同句柄 ACL 限制；且实际解析代码在 vmswitch.sys | 条件第 1/2 条；若存在 vmwp 中转，按 VMSwitch 例外归 vmswitch.sys 评估 |
| VmsProxyUnload（#11） | 需宿主显式卸载/管理操作；已在宿主上下文 | 条件第 1/2 条（攻击者已在宿主，非 guest→host） |
| VmsProxyDriverReinit（#12） | 空操作回调（仅 trace） | 无后果，无可利用面 |
| WppClassicProviderCallback（#13） | 需宿主管理员启动 trace session；跟踪基础设施 | 条件第 1/2 条；宿主本地管理面 |
| WppTraceCallback（#14） | 未注册死代码（本构建 WPPTraceSuite==4，legacy WMI 路径不激活） | 非活代码 |
| vmswitch 互调表 7 回调（#15–#21） | 指针仅随 0x220040 内核握手交付，只能被宿主内核 vmswitch.sys 调用 | 出范围第 2 条（需宿主内核侧代码执行才能触发） |
| `VmsProxyGrantVmGroupAccessToDevice` @0x140002a0c（仅 DriverEntry 调用：查/改设备 DACL，为上述两个 VM SID 加 GENERIC_ALL ACE；`ZwSetSecurityObject` @0x140002f56） | 初始化专用内部函数，无外部触发路径（非入口；仅影响 #3–#10 的句柄可达性） | 非入口 |
| 静态库/CRT/胶水函数（62 个）：`WdmlibIoCreateDeviceSecure`、`IoDevObjCreateDeviceSecure`、`IopDevObjApplyPostCreationSettings`、`SeSddl*`/`SepSddl*`（SDDL→SD）、`PiRegState*`/`PpRegState*`/`CmRegUtil*`（注册表，读 Class 键 Security/DeviceType/DeviceCharacteristics/Exclusive，路径串 @0x140005510）、`SeUtilSecurityInfoFromSecurityDescriptor`、`VmsProxyAllocateVmGroupSid`/`VmsProxyAllocateVmWorkerProcessCapabilitySid`、`WppInitKm`/`WppCleanupKm`/`WppLoadTracingSupport`、`WPP_RECORDER_SF_*`（13 个 trace 胶水）、`WdmlibRtlInitUnicodeStringEx`、memset/memmove 族、GS/guard 例程 | 无外部 xref（仅内部调用），无任何注册点/分发点/导出点 | 非入口 |

---

## 完整性声明

- **函数总数**：78（Ghidra 函数管理器 78 个，含 2 个 thunk；与 PE `.pdata` 的 78 个 RUNTIME_FUNCTION 一一对应，代码段全覆盖，无未分析函数）。
- **符号**：`VmsProxy.pdb` **已加载**（Ghidra PDB Universal，"PDB analyzer parsing file: …VmsProxy.pdb … Terminated Normally"）；所有函数名为 PDB 真实符号，非 FUN_xxx 推断。
- **已覆盖入口层**：
  - 回调/分发函数：**16 个活入口**（DriverEntry、5×MajorFunction、DriverUnload、DriverReinit、ETW EnableCallback、7×vmswitch 互调表回调）+ **1 个死代码回调**（WppTraceCallback，未注册）；
  - IOCTL/命令码：本地特判 **2 个**（0x220040、0x2233FC）+ **透传类**（其余任意 IOCTL → vmswitch.sys；其全集属于 vmswitch.sys 二进制，不在本清单范围）；
  - 导出函数：**0**（无导出表）；
  - 反序列化入口：**0**（无 RestoreFromBuffer 类函数；最接近的"结构化摄取"是 0x220040 的内核函数指针表拷贝，仅 KernelMode）。
- **未覆盖部分**：无。`fothk` 段（0x140004000）为 CRT jmp thunk 填充（全 0xCC/`E9` 跳转，无 .pdata 条目、无可达函数）；GFIDS 为 CFG 目标表；`.rsrc` 为版本信息——均非代码入口。仅列出的 62 个内部函数无入口属性（已全部核对 xref）。
- **判定依据链**：模型判定（导入/导出表）→ DriverEntry MajorFunction 赋值（原始反汇编 5 处 + Unload）→ DeviceControl 命令码比对（0x220040/0x2233FC）→ 注册握手函数指针表（ctx 0x1400063a0 的 6 槽读 + 7 槽写）→ 设备 ACL（SDDL @0x1400052A0 + 两 VM SID 构造/授权函数）→ 全量函数 xref 复核（`work/func_xrefs.txt`）。
- **对阶段 2 的建议**：本二进制无 guest 直达解析面；如需评估"vmwp 中转"条件性面（透传 IOCTL 的解析、0x220040 表内容校验），实际攻击面在 **vmswitch.sys** 的注册处理函数，建议为 vmswitch.sys 单独出清单。
