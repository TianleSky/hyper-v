# vhdparser.sys 入口清单（Hyper-V 赏金）

> 目标二进制：`vhdparser.sys`（Microsoft "Native VHD parser"，PE 版本 10.0.26100.4202，SHA256
> `6ad1dc3421d544ee11075b80fc8376837679f96379596383f4ce6d400ac4da3c`，ImageBase `0x1C0000000`）
> 来源：MSRC-WS2025-HVHost（26100.34029）宿主在用文件。符号：`vhdparser.pdb`（同目录，**已加载**，
> PDB Universal，全部 118 个函数均为真实符号名）。工具：Ghidra 12.1.4 headless，项目 `ghidra-proj\HVEntry`。
> 分析脚本与中间产物在 `work\`（decomp_all.txt = 全量反编译；xrefs_imports.txt = 导入 xref；
> callback_stores.txt = 回调注册指令地址）。

---

## 入口模型判定

`vhdparser.sys` **不属于** 总览文档里的五种模型中的任何一种，是第六种模型：**storvsp 解析器插件（parser plugin）**。

判定依据（PE 导入表 + 反编译，全部有 Ghidra 证据）：

- 导入 `storvsp.sys` 的 4 个符号：`VstorRegisterParser` / `VstorCompleteScsiRequest` / `VstorSendNotification` / `VstorSendMediaNotification`
  —— 它是 **storvsp.sys（Hyper-V 虚拟存储提供者，VMBus VSP）加载的磁盘后端解析器**，不是独立驱动设备栈。
- **没有** storport 导入（非迷你端口）、**没有** vmbkmclr 导入（自己不直连 VMBus）、**无导出表**、
  **没有 `IoCreateDevice`**（导入表可证）→ 无 WDM 设备对象、无 MajorFunction 表、**本组件不接收任何 IOCTL**。
- `DriverEntry @0x1C0001E30`（PE 入口 `0x1C000E010` 是 cookie 初始化 thunk）：
  1. `DriverObject->DriverUnload = NVhdParserDriverUnload`（存指令 `0x1C0001F4E`，x64 DRIVER_OBJECT+0x68）
  2. `IoGetDeviceInterfaces(&GUID_STORVSP,…)` 确认 storvsp 存在
  3. `NVhdParserRegisterWithVhdmp()`（初始化期打开 VHD 后端控制设备，见排除清单）
  4. **`VstorRegisterParser(&table)`（调用指令 `0x1C000213A`）** —— 一次调用注册整张回调表。

**回调表布局**（栈上构造，反编译行 777–815）：`+0x00` Size=0x140，`+0x04` Version=6，
`+0x08` GUID `{F916C826-F0F5-4CD9-BE68-4FD638CF9A53}`，`+0x18` DriverObject，`+0x20` 起为函数指针
（槽位 +0x20…+0x120 共 32 个，其中 **+0xC0 预留未指派**，实际指派 **31 个回调**）。

**guest 可达主干**：guest 对「VHD/VHDX 虚拟盘」的每次块 I/O → guest `storvsc` → VMBus → 宿主 `storvsp`
→ 本驱动 `NVhdParserExecuteScsiRequestDisk` → `NVhdIoInvokeVhdmpRequest`（调用 **vhdmp 经附加 IOCTL 返回的函数指针**，存于上下文 +0x28/+0x30/+0x38/+0x40）→ vhdmp → 宿主文件系统 → 完成回调 `NVhdIoParserEndIo` → `VstorCompleteScsiRequest` → storvsp → guest。
另： storvsp 会把 `VstorSendNotification`/`VstorSendMediaNotification`（storvsp 导出）经附加 IOCTL
`0x2D191C` 连同 `NVhdIoParserEndIo` 一起交给 vhdmp（`NVhdParserAttach @0x1C000DAC0`，存指令 `0x1C000DBCB/0x1C000DBD5/0x1C000DBE8/0x1C000DC04`）。
**注意（阶段 2 线索）**：真正的 VHD 元数据解析大头在 vhdmp.sys 侧；本驱动是 storvsp↔vhdmp 适配层 + 请求转发/状态机。

**档位口径**：表中 `$250K` = 该入口可支撑的**最高**赔付线（guest→宿主内核代码执行）；同一入口若只达
「guest→宿主内存泄露」或「guest→宿主非瞬时 DoS」后果，分别对应 `$25K` / `$15K`。疑似入口用
`$250K（疑似）` 标注，依据见 guest 可达路径列。

---

## 入口清单

### A. storvsp 解析器回调（`VstorRegisterParser` 表，31 个已指派）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| A1 | 1c000ae30 | NVhdParserOpenDisk | 回调 | 宿主为 VM 配置/上电 VHD 盘时 storvsp 调用：拼接后端路径（IoCreateFile/ZwCreateFile）、读注册表策略（FastPause/FastClose）、建每盘上下文。触发方为宿主电源/配置操作；guest 只能以**已写入盘文件的内容**间接影响 | 排除（条款2：触发需宿主侧操作，guest 无法主动到达） | DriverEntry 表项 +0x20（decomp 行778）；`ExAllocatePool2` xref @1c000b2e9/1c000aeeb；`IoCreateFile` xref @1c000b275 |
| A2 | 1c000a9d0 | NVhdParserCloseDisk | 回调 | VM 关机/断盘时 storvsp 调用：Detach + `NVhdContextCleanup` + 释放上下文（tag `VVpp`）。**guest 内发起关机可使 VM 断电**从而到达 | $250K（疑似：guest 关机路径） | 表项 +0x28（行780）；NVhdParserDetach 调用 @2954（decomp 行） |
| A3 | 1c000ab50 | NVhdParserFastCloseDisk | 回调 | 同 A2 的快速路径：`DvReleaseRundownBarrier` 排空在途 guest I/O，向 vhdmp 发 IOCTL `0x2D1A28`，未完请求经 `VstorCompleteScsiRequest` 回 storvsp（@1c000ac79）。guest 关机可达 | $250K（疑似：guest 关机路径） | 表项 +0x30（行781）；`VstorCompleteScsiRequest` @1c000ac79；IOCTL 0x2d1a28 @1c000ac98 前段 |
| A4 | 1c000ad70 | NVhdParserMountDisk | 回调 | VM 盘 power-up 时 storvsp 调用（8 位 flag 输入来自 storvsp）→ `NVhdParserAttach`。触发方为宿主电源操作 | 排除（条款2） | 表项 +0x38（行782）；NVhdParserAttach 调用 @1c000ad70 内（decomp 行3136） |
| A5 | 1c000aad0 | NVhdParserDismountDisk | 回调 | 盘下电/移除时 storvsp 调用 → `NVhdParserDetach`。guest 内「弹出设备」是否传导到虚拟盘卸载未证实 | $250K（疑似：guest 弹盘路径未证实） | 表项 +0x40（行783）；NVhdParserDetach 调用（decomp 行3007） |
| A6 | 1c000bdb0 | NVhdParserQueryMountStatusDisk | 回调 | storvsp 查询盘挂载状态（IOCTL 0x2D1A00 直通 vhdmp）。宿主上电/状态轮询触发 | 排除（条款2） | 表项 +0x48（行784）；IOCTL 0x2d1a00 @1c000bdb0 内 |
| A7 | 1c00010f0 | NVhdParserExecuteScsiRequestDisk | 回调 | **数据面总入口**：guest 对该盘的每条 SCSI 请求（任意 CDB）经 storvsp 到达；进入 rundown barrier 保护后转 `NVhdParserIssueScsiRequest`；失败时 `VstorCompleteScsiRequest`（@1c00011c9） | $250K | 表项 +0x50（行785）；`VstorCompleteScsiRequest` @1c00011c9；`ExAcquireRundownProtection` @1c0001199 |
| A8 | 1c000b540 | NVhdParserQueryInformationDisk | 回调 | storvsp 查询盘信息（info class 命令码 1 / 0x101 / 0x201 / 0x202+，内部转 vhdmp IOCTL 0x2D1940/0x2D1A40/0x2D5A0C）。宿主配置/上电路径触发 | 排除（条款2） | 表项 +0x58（行786）；IOCTL 调用群 @1c000b540–1c000b800 段 |
| A9 | 1c000be00 | NVhdParserQuerySaveVersionDisk | 回调 | 保存版本探测桩：`*param_2 = 1; return 0;`（无 guest 可控输入） | 排除（无 guest 可控输入的常量桩） | 表项 +0x60（行787）；函数体 1c000be00（decomp 行3908–3913） |
| A10 | 1c000c880 | NVhdParserSaveDisk | 回调 | VM 保存状态时调用（间接调用 vhdmp 返回的 fnptr ctx+0x38，EtwActivityIdControl 打点）。**guest 内发起休眠会使 VM 转入保存**（Hyper-V IC 路径），故疑似 guest 可达 | $250K（疑似：guest 休眠→保存路径） | 表项 +0x68（行788）；间接调用 `(**(code **)(param_1+0x38))` @1c000c9bb 段（decomp 行4442） |
| A11 | 1c000c280 | NVhdParserRestoreDisk | 回调 | VM 从保存状态恢复时调用（宿主启动已保存 VM）。guest 无触发路径 | 排除（条款2） | 表项 +0x70（行789） |
| A12 | 1c000ca50 | NVhdParserSetBehavior | 回调（含命令码分发） | 命令码分发：`2`（0=Resume/1=BeginPause/2=FinishPause EmulatedIo）、`0x100`（SetDeviceOptimizations）、`0x40000001/02/03/04`（转 vhdmp IOCTL 0x2D19E0/0x2D19E4/0x2D1A10/0x2D19EC）。pause/resume 用于保存/迁移（宿主）；**guest 休眠会触发 pause 子码** | $250K（疑似：仅 code=2/子码1 的 pause 路径；其余码排除·条款2） | 表项 +0x78（行791）；分发体 decomp 行4494–4569 |
| A13 | 1c000ce90 | NVhdParserSetQoSPolicyDisk | 回调 | 宿主存储 QoS 策略下发（IOCTL 0x2D1A14 直通）。guest 无触发路径 | 排除（条款2） | 表项 +0x80（行792）；IOCTL @1c000ce90 内（decomp 行4677） |
| A14 | 1c000d9d0 | NVhdParserGetQoSStatusDisk | 回调 | 宿主 QoS 基础设施状态查询（IRP+完成回调）。guest 无触发路径 | 排除（条款2） | 表项 +0x88（行793）；完成回调注册 @1c000da4a/1c000da75 |
| A15 | 1c000a6b0 | NVhdParserChangeTrackingGetParameters | 回调 | RCT（Resilient Change Tracking）参数查询（IOCTL 0x2D1988）。宿主备份基础设施触发 | 排除（条款2） | 表项 +0x90（行794）；IOCTL @1c000a6b0 内 |
| A16 | 1c000a730 | NVhdParserChangeTrackingSetParameters | 回调 | RCT 设参数桩：`return 0xC0000002`（NOT_IMPLEMENTED，无输入处理） | 排除（未实现桩，无 guest 可控输入） | 表项 +0x98（行795）；函数体（decomp 行2816–2820） |
| A17 | 1c000a740 | NVhdParserChangeTrackingStart | 回调 | 启动 RCT（IOCTL 0x2D197C，建 RCT 日志）。**guest 内发起 VSS 备份（Hyper-V IC）会在宿主侧触发 RCT 启动** | $250K（疑似：guest 发起备份路径） | 表项 +0xA0（行796）；IOCTL @1c000a740 内（decomp 行2856） |
| A18 | 1c000a840 | NVhdParserChangeTrackingStop | 回调 | 停止 RCT（IOCTL 0x2D1980）。备份结束触发；guest 发起的备份结束亦可达 | $250K（疑似：guest 发起备份路径） | 表项 +0xA8（行797）；IOCTL @1c000a840 内 |
| A19 | 1c000a8a0 | NVhdParserChangeTrackingSwitchLogs | 回调 | RCT 换日志（薄壳 → `NVhdParserChangeTrackingSwitchLogsInternal`）。备份/CDP 日志切换触发 | $250K（疑似：guest 发起备份路径） | 表项 +0xB0（行798） |
| A20 | 1c000aaf0 | NVhdParserEnableResiliency | 回调 | 附加时启用磁盘韧性（IOCTL 0x2D1A24）。宿主配置触发 | 排除（条款2） | 表项 +0xB8（行799）；IOCTL @1c000aaf0 内 |
| A21 | 1c000b430 | NVhdParserPrepareMetaOperation | 回调 | 元操作准备：分配 0x28 字节元操作上下文 + `IoAllocateIrp`。检查点/备份/快照元操作的前置调用 | $250K（疑似：guest 发起 VSS 备份触发元操作） | 表项 +0xC8（行800）；`ExAllocatePool2` @1c000b462、`IoAllocateIrp` @1c000b4a3 |
| A22 | 1c000ced0 | NVhdParserStartMetaOperation | 回调 | 元操作启动（14 字节薄壳 → `NVhdParserMetaOpDispatch`）。检查点/备份/快照触发 | $250K（疑似：guest 发起 VSS 备份触发） | 表项 +0xD0（行801）；尾调 `NVhdParserMetaOpDispatch` @1c000ced0 内 |
| A23 | 1c0002230 | NVhdParserCancelMetaOperation | 回调 | 取消元操作（`IoCancelIrp`）。宿主/超时触发 | 排除（条款2） | 表项 +0xD8（行802）；`IoCancelIrp` xref @1c000223d |
| A24 | 1c0002260 | NVhdParserCleanUpMetaOperation | 回调 | 元操作清理（`IoFreeIrp` ×2 + 释放池）。随元操作生命周期触发 | $250K（疑似：随 guest 备份元操作） | 表项 +0xE8（行803）；`IoFreeIrp` xref @1c0002290 |
| A25 | 1c000bd20 | NVhdParserQueryMetaOperationProgress | 回调 | 元操作进度查询（IOCTL 0x2D1930）。宿主 WMI 作业轮询触发 | 排除（条款2） | 表项 +0xE0（行804）；IOCTL @1c000bd20 内 |
| A26 | 1c000aa20 | NVhdParserDeleteSnapshot | 回调 | 删除检查点快照（IOCTL 0x2D1A4C，输入 0x18）。宿主管理操作（Remove-VMSnapshot/合并）触发 | 排除（条款2） | 表项 +0xF0（行805）；IOCTL @1c000aa20 内 |
| A27 | 1c000b500 | NVhdParserQueryChanges | 回调 | RCT 变更查询（IOCTL 0x2D19E8，入/出共用缓冲）。宿主备份应用侧读取触发；RCT 日志内容源于 guest 写入（间接） | 排除（条款2；RCT 内容受 guest 影响，触发方为宿主） | 表项 +0xF8（行806）；IOCTL @1c000b500 内 |
| A28 | 1c00017a0 | NVhdParserSupportsDataTransferDirectionValidation | 回调 | 能力探测桩：`return 1`（常量） | 排除（常量探测桩，无 guest 可控输入） | 表项 +0x108（行807）；函数体（decomp 行398–401） |
| A29 | 1c000be10 | NVhdParserRecoverDisk | 回调 | 磁盘恢复路径（复用保留 IRP ctx+0x88：`IoReuseIrp` @1c000be3f + 完成回调 + `IofCallDriver` @1c000bea6）。宿主存储故障恢复触发 | 排除（条款2） | 表项 +0x110（行808）；完成回调注册 @1c000be7a/1c000be93 |
| A30 | 1c000a680 | NVhdParserCancelDiskRecovery | 回调 | 取消恢复（`IoCancelIrp` @1c000a68b）。宿主触发 | 排除（条款2） | 表项 +0x118（行809） |
| A31 | 1c000c580 | NVhdParserRestoreDiskWithHint | 回调 | 带提示恢复：按 hint 分派 `NVhdParserRestoreDisk` 或 `NVhdParserRestoreDiskAzure`（decomp 行4311/4315）。宿主恢复操作触发 | 排除（条款2） | 表项 +0x120（行790） |

（表槽位 `+0xC0` 在 DriverEntry 中未指派——预留 NULL，无对应函数，不占行。）

### B. 命令码 / 消息类型面（宿主 storvsp 传入的请求分派码）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| B1 | 1c00011e0 | NVhdParserIssueScsiRequest —— SCSI CDB 数据命令码特判 | 命令码 | guest 对 VHD 盘发起的 SCSI READ/WRITE 族：`0x08`(READ6) `0x0A`(WRITE6) `0x28`(READ10) `0x2A`(WRITE10) `0x88`(READ16,switch 前特判) `0x8A`(READ32) `0xA8`(WRITE32) `0xAA`(WRITE12)；**其余所有 CDB（含 UNMAP 0x42 等）走 default 分支照常映射 MDL 转发**。CDB 内容、LBA、长度完全由 guest 控制 | $250K | switch 语句 @1c00011e0 内（decomp 行137–162）；MDL 映射 `MmMapLockedPagesSpecifyCache` @1c000131d |
| B2 | 1c000a3d4 | NVhdParserMetaOpDispatch —— 元操作码分发 | 命令码 | storvsp 传入的元操作 op：`0`→按 subtype（1=VmSnapshot / 3=CdpSnapshot / 4=VmSnapshot）、`1`→IOCTL 0x2D1950、`2`→IOCTL 0x2D1A5C、`3`(+subtype1)→NVhdParserExtractVhd（IOCTL 0x2D1A60）、`5`→IOCTL 0x2D1A68；其他码返回 0xC00000BB。触发面同元操作回调（检查点/备份；guest 发起 VSS 备份疑似可达 op0/VmSnapshot） | $250K（疑似） | 分发体 decomp 行2599–2676；调用点：A22 尾调 |
| B3 | 1c000ca50 | NVhdParserSetBehavior —— Behavior 命令码 | 命令码 | `2`(子码 0/1/2 = Resume/BeginPause/FinishPause EmulatedIo)、`0x100`(设备优化)、`0x40000001`、`0x40000002`、`0x40000003`(→IOCTL 0x2D1A10)、`0x40000004`(→IOCTL 0x2D19EC)；未知码 0xC000010。pause 子码疑似 guest 休眠可达，其余宿主触发 | $250K（疑似，仅 code=2/1） | 同 A12 行791 表项；分发体 decomp 行4494–4569 |
| B4 | 1c000b540 | NVhdParserQueryInformationDisk —— 信息类码 | 命令码 | info class：`1`、`0x101`、`0x201`、`0x202+`（分别转 vhdmp IOCTL 0x2D1940（多次按 4/10 等查询码）、0x2D1A40、0x2D5A0C）。宿主配置/上电路径触发 | 排除（条款2） | decomp 行3550–3850 的 class 分发 |

### C. vhdmp 附加回调 / IRP 完成回调 / 工作项

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| C1 | 1c0001620 | NVhdIoParserEndIo | 回调（注册给 vhdmp） | vhdmp 完成每条盘 I/O 后调用：把 vhdmp 结果写回请求块并向 storvsp `VstorCompleteScsiRequest`（@1c0001692）；排空/重放场景排队 `NVhdIoReplayWorkItemRoutine`（@1c0001743）。数据面完成路径，直接处理 guest I/O 结果 | $250K | 注册：附加 IOCTL 0x2D191C 上下文内（存指令 @1c000dbcb→1c000dbd5，NVhdParserAttach）；`VstorCompleteScsiRequest` @1c0001692 |
| C2 | 1c000a010 | NVhdIoReplayWorkItemRoutine | 回调（IoQueueWorkItem） | I/O 完成后的重放工作项：从有序队列取请求重发 `NVhdParserIssueScsiRequest`。处理的是 guest 请求队列 | $250K | `IoQueueWorkItem` xref @1c00014c3（NVhdIoFinalizeVhdmpRequest）、@1c000174a（NVhdIoParserEndIo）；LEA @1c00014bc |
| C3 | 1c0001e00 | NVhdParserMetaOpIoCompletion | IRP 完成回调 | 元操作 IRP 完成回调（写回 IO_STATUS 后调 fnptr 收尾）。随元操作（检查点/备份）触发 | $250K（疑似：随 guest 发起备份） | 注册存指令 @1c000a122/1c000a155（NVhdIoInvokeMetaOpIoctl） |
| C4 | 1c00022c0 | NVhdParserDiskRecoveryCompletionRoutine | IRP 完成回调 | 恢复 IRP 完成回调。宿主恢复路径 | 排除（条款2） | 注册存指令 @1c000be7a/1c000be93（NVhdParserRecoverDisk） |
| C5 | 1c0001b70 | NVhdParserSetOptimizationsCompletionRoutine | IRP 完成回调 | 设备优化 IOCTL 完成回调（`KeSetEvent` 唤醒等待者）。随宿主 SetBehavior 0x100 触发 | 排除（条款2） | 注册存指令 @1c000cd9c/1c000cda3（NVhdParserSetDeviceOptimizations） |
| C6 | 1c0002410 | NVhdParserQoSStatusRequestCompletion | IRP 完成回调 | QoS 状态请求完成回调。宿主 QoS 路径 | 排除（条款2） | 注册存指令 @1c000da4a/1c000da75（NVhdParserGetQoSStatusDisk） |

### D. 驱动生命周期 / 初始化（宿主侧）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| D1 | 1c0001e30 | DriverEntry | 驱动入口（PE 入口 1c000e010 为 thunk） | 宿主 SCM/加载器在驱动加载时调用（首次需要 VHD 解析时）。guest 无触发路径；注册整张解析器回调表 | 排除（条款2：宿主加载触发） | PE AddressOfEntryPoint RVA 0xE010；`VstorRegisterParser` 调用 @1c000213a；Unload 存 @1c0001f4e |
| D2 | 1c0002300 | NVhdParserDriverUnload | 回调（DriverObject->DriverUnload） | 宿主卸载驱动时调用（关 VhdmpHandle、释放全局池、ETW/WPP 反注册）。guest 无触发路径 | 排除（条款2） | 存指令 @1c0001f3f/1c0001f4e（DriverEntry） |
| D3 | 1c000bed0 | NVhdParserRegisterWithVhdmp | 初始化内部调用 | DriverEntry 内调用：枚举 `GUID_DEVINTERFACE_SURFACE_VIRTUAL_DRIVE`（{EC984AEC-9AF9-47E9-901F-71415A66345B}）→ `IoGetDeviceObjectPointer` → IOCTL `0x2D592C`（输入含该 GUID，输出 0x21C 字节路径）→ `ZwCreateFile` 打开后端文件句柄（全局 VhdmpHandle）。纯初始化，guest 无触发路径 | 排除（条款2） | DriverEntry 调用 @1c0001f5b 附近（decomp 行765）；IOCTL @1c000c150 段（decomp 行4027）；`IoGetDeviceObjectPointer` xref @1c000bfb4；`ZwCreateFile` xref @1c000c156 |

### E. ETW / WPP / WIL 宿主本地跟踪回调（无 guest 触发路径）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| E1 | 1c000d500 | _tlgEnableCallback | ETW 回调 | TraceLogging 提供者使能回调，宿主 ETW 控制器注册/启用时触发 | 排除（条款2：宿主本地跟踪基础设施） | `EtwRegister` 调用 @1c000cf30/1c000cf44（TraceLoggingRegisterEx_EtwRegister_EtwSetInformation） |
| E2 | 1c0002660 | WppClassicProviderCallback | ETW/WPP 回调 | WPP 经典提供者回调（经 `WppInitKm` 内 `EtwRegister` 注册）。宿主触发 | 排除（条款2） | LEA @1c000d096（WppInitKm）；`imp_WppRecorderReplay` 调用 @1c0002695 |
| E3 | 1c000d270 | WppTraceCallback | WPP 录制器回调 | 存入 `_WPP_MAIN_CB`（WppRecorder 分发表）。宿主触发 | 排除（条款2） | LEA @1c000d0c0（WppInitKm） |
| E4 | 1c000d800 | wil_details_OnFeatureUsageProviderFlushNotification | WIL 特性配置变更通知 | `RtlRegisterFeatureConfigurationChangeNotification` 注册的通知例程，宿主特性配置变化时触发 | 排除（条款2） | 存于 wil_InitializeFeatureStaging @1c000e12c（decomp 行5601）；通知注册 xref @1c000e0f7 |

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| DriverEntry（D1）/ NVhdParserRegisterWithVhdmp（D3） | 驱动加载期代码，需宿主侧加载操作才能执行，guest 无法主动触发 | 出范围条款 2（需宿主侧代码执行才能触发） |
| NVhdParserDriverUnload（D2） | 宿主卸载操作触发 | 出范围条款 2 |
| NVhdParserOpenDisk（A1）/ NVhdParserIsDifferencingVhd / NVhdContextInitialize / NVhdContextCleanup | VM 配置/上电（宿主电源操作）触发；guest 仅能以盘文件内容间接影响，无主动触发路径 | 出范围条款 2 |
| NVhdParserMountDisk（A4）/ NVhdParserQueryMountStatusDisk（A6）/ NVhdParserQueryInformationDisk（A8/B4） | VM power-up / 状态查询，宿主电源/配置操作触发 | 出范围条款 2 |
| NVhdParserQuerySaveVersionDisk（A9）/ NVhdParserSupportsDataTransferDirectionValidation（A28）/ NVhdParserChangeTrackingSetParameters（A16） | 常量/NOT_IMPLEMENTED 探测桩，无 guest 可控输入 | 无档位（不构成攻击面；非条款性排除） |
| NVhdParserRestoreDisk（A11）/ RestoreDiskWithHint（A31）/ RestoreDiskAzure | VM 恢复为宿主启动操作，guest 无触发路径 | 出范围条款 2 |
| NVhdParserSetDeviceOptimizations / NVhdParserSetOptimizationsCompletionRoutine（C5）/ SetBehavior 码 0x100、0x4000000x（B3 部分） | 宿主配置设备优化路径（SetBehavior 0x100）触发 | 出范围条款 2 |
| NVhdParserSetQoSPolicyDisk（A13）/ NVhdParserGetQoSStatusDisk（A14）/ NVhdParserQoSStatusRequestCompletion（C6） | 宿主存储 QoS 策略/状态面，guest 无触发路径 | 出范围条款 2 |
| NVhdParserResumeEmulatedIo / NVhdParserFinishPausingEmulatedIo / SetBehavior code=2 子码 0、2 | 恢复/迁移收尾为宿主操作（VM 恢复、迁移完成） | 出范围条款 2 |
| NVhdParserCdpSnapshot（B2 op0/subtype3）/ NVhdParserExtractVhd（B2 op3）/ NVhdParserDeleteSnapshot（A26） | CDP/副本快照、检查点导出与删除均为宿主管理面操作 | 出范围条款 2 |
| NVhdParserCancelMetaOperation（A23）/ NVhdParserQueryMetaOperationProgress（A25） | 元操作取消/进度轮询由宿主 WMI/作业层触发 | 出范围条款 2 |
| NVhdParserQueryChanges（A27） | RCT 变更查询由宿主备份应用侧读取触发（RCT 日志内容源自 guest 写入，属间接影响） | 出范围条款 2 |
| NVhdParserChangeTrackingGetParameters（A15） | 宿主备份基础设施参数查询 | 出范围条款 2 |
| NVhdParserRecoverDisk（A29）/ NVhdParserDiskRecoveryCompletionRoutine（C4）/ NVhdParserCancelDiskRecovery（A30）/ NVhdParserEnableResiliency（A20） | 磁盘恢复/韧性启用为宿主存储故障处理路径 | 出范围条款 2 |
| _tlgEnableCallback（E1）/ WppClassicProviderCallback（E2）/ WppTraceCallback（E3）/ wil_details_OnFeatureUsageProviderFlushNotification（E4） | 宿主本地 ETW/WPP/WIL 跟踪基础设施，无 guest 可达路径 | 出范围条款 2 |

不适用条款：本组件不涉及宿主监听端口（条款3）、Legacy NIC/Fibre Channel（条款4）、RDP/增强会话（条款5）、
RemoteFX（条款6）、传统 VM/隔离容器（条款7）、Windows Sandbox（条款7a）、宿主管理员配置开关（条款8）、
Docker/Kubernetes（条款9）；无 Security Feature Bypass/Spoofing/Tampering 类入口；无宿主本地提权面。

**非排除、需阶段 2 确认的疑似项汇总**：A2/A3/A5（guest 关机/弹盘触发关闭路径）、A10（guest 休眠→保存）、
A12/B3 code=2 子码1（guest 休眠→pause）、A21/A22/A24/B2/C1/C2/C3（数据面与 guest 发起 VSS 备份触发的元操作/RCT）、
A17/A18/A19（guest 发起备份→RCT 启停/换日志）。

**辅助信息（非入口，vhdparser 作为客户端向 vhdmp/控制设备发出的 IOCTL 码，阶段 2 对照用）**：
`0x2D191C` 附加磁盘（附带 NVhdIoParserEndIo 回调 + storvsp 通知函数，返回 vhdmp fnptr 存 ctx+0x28/30/38/40）、
`0x041018` 查询属性、`0x2D592C` 查询 VHD 路径（输入 GUID {EC984AEC-9AF9-47E9-901F-71415A66345B}）、
`0x2D1920` 分离（ForwardProgress 保留 IRP）、`0x2D1930` 元操作进度、`0x2D1940` 按类查盘信息、
`0x2D1950`/`0x2D1A5C`/`0x2D1A68` 元操作转发、`0x2D197C` RCT 启动、`0x2D1980` RCT 停止、
`0x2D1988` RCT 读参数、`0x2D1990` RCT 换日志、`0x2D19E0`/`0x2D19E4`/`0x2D19EC`/`0x2D1A10` SetBehavior 转发、
`0x2D19E8` RCT 查询变更、`0x2D1A00` 查询挂载状态、`0x2D1A14` QoS 策略、`0x2D1A24` 启用韧性、
`0x2D1A28` 快速关闭/暂停排空、`0x2D1A2C` 完成暂停、`0x2D1A40`/`0x2D5A0C` 查询信息分支、
`0x2D1A44` VM 快照、`0x2D1A4C` 删除快照、`0x2D1A60` 提取 VHD。
（这些是 vhdparser→vhdmp 的**出站**调用，不是本二进制的入口。）

---

## 完整性声明

- **函数总数**：118（Ghidra FunctionManager）。全量反编译 116 个（`work\decomp_all.txt`）；未反编译的 2 个为
  `_guard_dispatch_icall @1c0002d10` 与 `_guard_xfg_dispatch_icall_nop @1c0002d70`（CFG/XFG 间接调用分派基础设施，非入口）。
- **已覆盖入口层**：
  - 注册回调：**44** 个 —— storvsp `VstorRegisterParser` 表 31（DriverEntry @0x1C000213A 一次注册；槽位 +0xC0 预留 NULL）
    + DriverObject->DriverUnload 1 + vhdmp 附加回调（NVhdIoParserEndIo，经 IOCTL 0x2D191C 上下文注册）1
    + IRP 完成回调 4 + `IoQueueWorkItem` 工作项回调 1 + ETW/WPP/WIL 回调 4。
  - IOCTL 码：**0** 个接收入口（无 `IoCreateDevice`/无 MajorFunction 表，导入表与 DriverEntry 反编译可证——本组件不接收 IOCTL）。
  - 消息类型/命令码：**4** 组 —— SCSI CDB 数据命令码（B1，8 个特判 + default 全转发）、元操作码（B2，op 0/1/2/3/5 + subtype 1/3/4）、
    SetBehavior 命令码（B3，6 个码）、QueryInformation 信息类码（B4，1/0x101/0x201/0x202+）。另附出站 vhdmp IOCTL 码 24 个（对照用）。
  - 导出：**0** 个（无导出目录——"导出=入口"模型不适用本二进制）。
  - 反序列化：**0** 个独立反序列化入口（无 `RestoreFromBuffer` 类）；最近似为 NVhdParserOpenDisk 的路径拼接
    （`RtlAppendUnicodeStringToString` @1c000af23/1c000af36）与 NVhdParserRegisterWithVhdmp 的 IOCTL 输出解析（均为初始化期、宿主侧）。
- **未覆盖部分**：无已知未覆盖项。两点边界说明：① storvsp↔parser 的 ABI 结构体（请求块、回调表语义）定义在
  storvsp.sys 侧，属另一分析目标；② 数据面实际派发的 4 个函数指针（ctx+0x28/+0x30/+0x38/+0x40）由 vhdmp 经
  IOCTL 0x2D191C **返回**，指向 vhdmp.sys 内部——真正的 VHD 元数据解析在 vhdmp.sys，属另一分析目标。
- **符号**：已加载（`vhdparser.pdb`，PDB Universal 解析成功，Applicator resolveCount=0/conflictCount=0，
  类型存档 windows_vs12_64；118/118 函数为真实符号名，非 FUN_ 推断值）。
