# vhdmp.sys 入口清单（Hyper-V 赏金）

> 目标二进制：`vhdmp.sys`（Windows Server 2025 Datacenter 26100.34029 实机文件，1,076,648 字节）
> ImageBase：`0x140000000`；PE 入口（DriverEntry thunk）：`0x1400ee010`；DriverEntry：`0x1400ee440`
> 分析工具：Ghidra 12.1.4 headless + `vhdmp.pdb`（**符号已加载**：2446/2446 函数全部为 PDB 真实名，无 `FUN_xxx`）
> 证据文件（本目录 `work\`）：`driverentry.c`、`dispatchers.c`、`handlers2.c`、`handlers3.c`、`handlers4.c`、`parser_structs.txt`、`xrefs_reg.txt`、`functions.txt`

---

## 入口模型判定

**vhdmp.sys = 模型 2（StorPort 虚拟迷你端口）叠加一层模型 1（WDM 分发）。** 实测依据：

1. 导入 `storport.sys` 4 个 API（`StorPortInitialize`/`StorPortExtendedFunction`/`StorPortNotification`/`StorPortGetLogicalUnit`）；**PE 导出表为空（0 个导出）**（pefile 实测 + Ghidra ExternalEntryPoint 仅 1 个）。
2. `DriverEntry @ 1400ee440` 在栈上构造 0xD0 字节 `HW_INITIALIZATION_DATA` 并调 `StorPortInitialize`（调用点 `1400ee74c`），注册 8 个 `HwStor*` 回调（work/driverentry.c L135–153）。
3. **关键发现**：`StorPortInitialize` 成功后，DriverEntry 把 `DriverObject->MajorFunction[0x00..0x1b]` 全部 28 个槽覆盖为 `VhdmpFirstLevelIrpHandler`，并把 storport 原处理函数保存到影子表 `StorportIrpHandler @ 14008e240`（work/driverentry.c L160–174）——即 vhdmp 拦截了宿主存储栈发给 storport 的**所有 IRP**（含 guest I/O 的承载 IRP），同时自己暴露 `\Device\VHDMP` 控制对象（`VhdmpCreateControlObject @ 1400b3ac4`，`IoCreateDeviceSecure`，DeviceType 0x53，SDDL 授予 SY/BA/AU）与每虚拟盘的**非 PnP 磁盘设备**（`VhdmpiNonPnpCreateDevice @ 1400ce5a4`，DeviceType 0x07，扩展 +0x150 魔数 `0x6e646876706e706f`）。
4. guest 数据主干（SRB 路径）：guest VM 磁盘/虚拟光驱 I/O → `storvsc.sys`(guest VSC) → VMBus → `storvsp.sys`(宿主 VSP) → SCSI SRB → `storport.sys` → **`VhdmpStartIo`**（无 `HwBuildIo`/`HwInterrupt`/`HwTimer`，均为 NULL）→ `VhdmpiExecuteScsiRequest` → `VhdmpiVhdExecuteScsi`/`VhdmpiIsoExecuteScsi` → **CDB 分发表**（`VhdScsiDispatchTable @ 14008d000` / `IsoScsiDispatchTable @ 14008a000`，由 `VhdmpiInitializeVhdScsiParser @ 140045a58` / `VhdmpiInitializeIsoScsiParser @ 1400314ec` 填充，消耗点 `140014460`/`140017154`）→ 逐 CDB 处理函数。**下文【SRB路径】即指此链。**

**赏金线适用性**：vhdmp 是宿主内核驱动，所有 guest 可达入口均在「guest → 宿主」边界上。本二进制不存在 `$150K`（L2→L1 嵌套）入口。档位按入口数据流分类：解析 guest 提供的缓冲区/描述符/长度 → `$250K`（内核内存破坏 → EoP）；构建宿主→guest 回读数据 → `$25K`（宿主内存泄露）；纯状态/生命周期路径 → `$15K`（非瞬时 DoS）。

---

## 入口清单

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 1400ee010 | `entry` → DriverEntry | 导出（PE 入口） | 宿主加载驱动时调用 | 排除（宿主初始化，攻击者不在 guest 即无法触发；不满足入算条件 1） | ExternalEntryPoint；decomp work/driverentry.c L2-10 |
| 2 | 1400ee440 | `DriverEntry` | 回调（驱动入口） | 宿主加载驱动 | 排除（同上；它是所有注册的源头：StorPortInitialize 调用点 1400ee74c + 28 项 MajorFunction 覆盖循环） | work/driverentry.c L13-186；xref StorPortInitialize@1400ee74c |
| 3 | 140048e50 | `VhdmpInitialize`（HwInitialize） | 回调（HW_INITIALIZATION_DATA +0x08） | 适配器上电（宿主 PnP/VM 启动） | 排除（宿主侧初始化，无 guest 输入） | DriverEntry 赋值 local_e0；work/dispatchers.c L1843-1866 |
| 4 | 1400111c0 | `VhdmpStartIo`（HwStartIo）⭐ 主入口 | 回调（HW_INITIALIZATION_DATA +0x10） | 【SRB路径】：guest 每个 I/O 请求必经；SRB 的 CDB/长度/LUN/缓冲全部 guest 可控 | $250K | DriverEntry 赋值 local_d8；SRB Function switch（SRB_FUNCTION 0x00/02/07/08/12/13/20/24/25/26）work/dispatchers.c L2-175 |
| 5 | 1400b4d10 | `VhdmpFindAdapter`（HwFindAdapter） | 回调（HW_INITIALIZATION_DATA +0x20） | VM 启动时适配器枚举（宿主） | 排除（宿主侧初始化；内部创建控制对象/注册根枚举，无 guest 输入） | DriverEntry 赋值 local_c8；work/dispatchers.c L1869-1984 |
| 6 | 140045d40 | `VhdmpResetBus`（HwResetBus） | 回调（HW_INITIALIZATION_DATA +0x28） | 疑似：SCSI 复位可经 storvsp/storport 下传 | 排除（函数仅日志+恒返回 1，无 guest 可控数据处理，无攻击面） | work/dispatchers.c L1824-1840 |
| 7 | 140045d10 | `VhdmpAdapterControl`（HwAdapterControl） | 回调（HW_INITIALIZATION_DATA +0x78） | 宿主 PnP/电源（ScsiQuerySupportedControlTypes=0/StopAdapter=1/RestartAdapter=2） | 排除（宿主电源管理路径，无 guest 输入） | work/dispatchers.c L1798-1821 |
| 8 | 1400337c0 | `VhdmpFreeAdapterResources`（HwFreeAdapterResources） | 回调（HW_INITIALIZATION_DATA +0x88） | 适配器移除（宿主） | 排除（宿主侧清理） | DriverEntry 赋值 local_60 |
| 9 | 1400c7310 | `VhdmpInitializeTracing`（HwInitializeTracing） | 回调（HW_INITIALIZATION_DATA +0xa0） | 宿主 trace 初始化 | 排除（遥测） | DriverEntry 赋值 local_48 |
| 10 | 1400c7270 | `VhdmpCleanupTracing`（HwCleanupTracing） | 回调（HW_INITIALIZATION_DATA +0xa8） | 宿主 trace 清理 | 排除（遥测） | DriverEntry 赋值 local_40 |
| 11 | 1400c7980 | `VhdmpiDriverUnload`（覆盖 DriverObject->Unload） | 回调（Unload） | 宿主卸载驱动 | 排除（宿主生命周期） | work/driverentry.c L171-173；work/handlers2.c L1233-1263 |
| 12 | 14001a180 | `VhdmpFirstLevelIrpHandler`（全部 28 个 MajorFunction） | 回调（WDM 分发，拦截 storport） | 【SRB路径】的承载 IRP（如 IRP_MJ_INTERNAL_DEVICE_CONTROL=0x0f）透传必经；自身仅处理 0x0e/0x1b（宿主侧） | 排除（纯路由/透传：guest 数据不在此解析，直接转 StorportIrpHandler@14008e240 → storport → StartIo） | work/driverentry.c L160-170；work/dispatchers.c L561-617 |
| 13 | 14001a364 | `VhdmpiControlObjectIrpHandler`（控制对象 MJ 0x00/02/03/04/09/0e/12） | 回调（IRP_MJ_* 分流） | 宿主进程打开 \\.\VHDMP 后的 IRP | 排除（guest 无法打开宿主设备对象——不满足条件 1；需宿主本地代码执行=第 2 条） | work/dispatchers.c L620-709 |
| 14 | 14001a56c | `VhdmpiDiskDeviceControlHandler`（磁盘 DO 的 MJ_DEVICE_CONTROL） | 回调（IRP_MJ_DEVICE_CONTROL 分流） | 宿主存储栈（卷/挂载管理器/VDS） | 排除（宿主本地设备 IOCTL，guest 不可达；IOCTL 码全列见排除清单 #E-1） | work/dispatchers.c L712-860 |
| 15 | 14001a990 | `VhdmpiVhdControlObjectDeviceControlHandler`（控制对象 IOCTL 分流） | 回调（IRP_MJ_DEVICE_CONTROL） | 宿主 virtdisk.dll/vmms/VSS 等经 \\.\VHDMP 句柄 | 排除（同 #13；56 个 IOCTL 码全列见排除清单 #E-2） | work/dispatchers.c L863-1270 |
| 16 | 14004706c | `VhdmpiIsoControlObjectDeviceControlHandler`（ISO 句柄 IOCTL 分流） | 回调（IRP_MJ_DEVICE_CONTROL） | 同 #15（ISO 句柄） | 排除（10 个 IOCTL 码见排除清单 #E-3） | work/handlers2.c L1761-1872 |
| 17 | 1400486a0 | `VhdmpiRootControlObjectDeviceControlHandlerUserMode`（无句柄上下文时） | 回调（IRP_MJ_DEVICE_CONTROL） | 宿主（控制对象级 IOCTL） | 排除（仅 0x2d19dc → VhdmpiQueryAttachedVirtualDisks；宿主本地） | work/handlers2.c L1717-1758 |
| 18 | 14004863c | `VhdmpiRootControlObjectDeviceControlHandlerKernelMode` | 回调（同上，内核发起） | 宿主内核调用方 | 排除（转发到 #17） | work/handlers2.c L1692-1714 |
| 19 | 14001b3f4 | `VhdmpiNonPnpDeviceIrpHandler`（非 PnP 磁盘设备 MJ 0/2/3/4/9/0e/12） | 回调（IRP_MJ_* 分流） | 宿主（surfaced VHD 的 \\Device\\{GUID} 设备） | 排除（宿主本地设备，guest 不可达；IOCTL 码见排除清单 #E-4） | work/dispatchers.c L1273-1329 |
| 20 | 140019710 | `VhdmpiNonPnpDeviceControl`（非 PnP 设备 IOCTL 分流） | 回调（IRP_MJ_DEVICE_CONTROL） | 宿主 | 排除（9 个 IOCTL 码见排除清单 #E-4；0x2d9404=IOCTL_STORAGE_MANAGE_DATA_SET_ATTRIBUTES 会构造 CDB 走 VhdmpiNonPnpIo） | work/dispatchers.c L1332-1795 |
| 21 | 14004b134 / 14004b5e4 / 14004ab84 | `VhdmpiNonPnpRead` / `VhdmpiNonPnpWrite` / `VhdmpiNonPnpFlushBuffers` | 回调（IRP_MJ_READ/WRITE/FLUSH） | 宿主对 surfaced VHD 的裸盘 I/O | 排除（宿主本地 I/O；内部经 VhdmpiNonPnpTranslateRange→VhdmpiNonPnpIo→CDB 引擎） | work/handlers2.c L2117-2300 |
| 22 | 1400b4fc4 | `VhdmpiPnpHandler`（磁盘 DO 的 MJ_PNP → AdapterPnp/UnitPnp） | 回调（IRP_MJ_PNP） | 宿主 PnP 管理器 | 排除（宿主 PnP；AdapterPnp 转发 storport 影子表槽 0x1b=DAT_14008e318） | work/handlers2.c L1875-1887；work/handlers3.c L330-368 |
| 23 | 1400df834 | `VhdmpiCreateHandler`（控制对象 MJ_CREATE，经 EA 打开 VHD/ISO/VHDSet） | 回调（IRP_MJ_CREATE） | 宿主打开虚拟磁盘句柄（virtdisk.dll），SeAccessCheck + 解析 EA `_VIRTUAL_DISK_EA_BUFFER` | 排除（宿主本地打开操作；guest 无法发起） | work/handlers2.c L1266-1617 |
| 24 | 140046204 | `VhdmpiCloseHandler`（控制对象 MJ_CLOSE） | 回调（IRP_MJ_CLOSE） | 宿主关闭句柄 | 排除（宿主本地） | work/dispatchers.c L639-641 |
| 25 | 1400ea34c | `VhdmpiRawIoHandler`（已打开句柄的 MJ 0x03/04/09） | 回调（读/写/flush） | 宿主对句柄的原始 I/O | 排除（宿主本地） | work/handlers2.c L1620-1689 |
| 26 | 1400e3158 | `VhdmpiCleanupHandler`（MJ_CLEANUP） | 回调 | 宿主关闭句柄 | 排除（宿主本地） | work/handlers2.c L1890-1997 |
| 27 | 140047418 | `VhdmpiProcessRawScsiCommand`（控制对象 IOCTL 0x2d1a08 → 原始 CDB 引擎） | 反序列化（宿主原始 SCSI 命令注入点） | 宿主（IOCTL_STORAGE_* RAW SCSI）；内部汇入 `VhdmpiExecuteScsiRequest @ 140012e40` | 排除（宿主本地 IOCTL 触发，guest 不可达） | work/handlers2.c L660-762 |
| 28 | 140012e40 | `VhdmpiExecuteScsiRequest`（SRB→SCSI 引擎主处理器） | 命令码（SRB 汇聚点） | 【SRB路径】所有 SRB_FUNCTION_EXECUTE_SCSI 汇入 | $250K（ guest CDB 全量解析） | work/handlers2.c L2-307 |
| 29 | 140014460 | `VhdmpiVhdExecuteScsi`（VHD/VHDX CDB 分发） | 命令码（CDB 分发表索引） | 【SRB路径】；`(&VhdScsiDispatchTable)[opcode]` 间接调用 | $250K | work/handlers2.c L310-441（表调用点 ~L438） |
| 30 | 140017154 | `VhdmpiIsoExecuteScsi`（ISO CDB 分发） | 命令码（CDB 分发表索引） | 【SRB路径】（虚拟光驱）；`(&IsoScsiDispatchTable)[opcode]` | $250K | work/handlers2.c L548-637 |
| 31 | 1400023b0 | `VhdmpiVhd1StartSrbPart`（Vhd1Parser ops+0x118） | 回调（解析器操作表） | 【SRB路径】下游（VHD 格式文件级 SRB 处理） | $250K（疑似：由 I/O 引擎经解析器操作表调用） | Parsers@140063828→Vhd1Parser@1400634e0 +0x118；work/parser_structs.txt L48 |
| 32 | 140005b80 | `VhdmpiVhd2StartSrbPart`（Vhd2Parser ops+0x118） | 回调（解析器操作表） | 【SRB路径】下游（VHDX 格式） | $250K（疑似，同上） | Vhd2Parser@140063270 +0x118；work/parser_structs.txt L148 |
| 33 | 14000c8a0 | `VhdmpiIsoStartSrbPart`（IsoParser ops+0x118） | 回调（解析器操作表） | 【SRB路径】下游（ISO/光驱） | $250K（疑似，同上） | IsoParser@140063000 +0x118；work/parser_structs.txt L98 |

### SRB 命令码层（VhdmpStartIo 的 Function switch，`1400111c0`）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 34 | 1400111c0 (case 0x00) | SRB_FUNCTION_EXECUTE_SCSI → ReportLuns(0xA0)/Inquiry(0x12) 特判 + `VhdmpiExecuteScsiRequest` | 命令码 | 【SRB路径】⭐ guest 磁盘/光驱全部命令 | $250K | work/dispatchers.c L71-94 |
| 35 | 1400111c0 (case 0x02) | SRB_FUNCTION_IO_CONTROL → 直接 SRB_STATUS_INVALID_REQUEST | 命令码 | guest 无路径提交 SRB_IO_CONTROL 至本迷你端口 | 排除（未实现：仅返回状态 6；storvsc/storvsp 不转发 IOCTL_SCSI_MINIPORT） | work/dispatchers.c L96-102 |
| 36 | 1400111c0 (case 0x07) | SRB_FUNCTION_SHUTDOWN → `VhdmpiProcessShutdown @ 14004765c` | 命令码 | 宿主 VM 关机/拆除时 storport 发起 | 排除（宿主生命周期触发，guest 关机经宿主管线；函数无输入解析） | work/dispatchers.c L104-125；work/handlers2.c L765-792 |
| 37 | 1400111c0 (case 0x08) | SRB_FUNCTION_FLUSH → 仅清标志返回成功 | 命令码 | 宿主存储栈发起（guest flush 以 CDB 0x35 到达） | 排除（无 guest 数据处理） | work/dispatchers.c L105-110 |
| 38 | 1400111c0 (case 0x12) | SRB_FUNCTION_RESET_BUS → 返回成功 | 命令码 | 疑似宿主路径 | 排除（恒成功，无数据处理） | work/dispatchers.c L112-119 |
| 39 | 1400111c0 (case 0x13) | SRB_FUNCTION_RESET_DEVICE → 返回成功 | 命令码 | 疑似宿主路径 | 排除（恒成功，无数据处理） | work/dispatchers.c L61-70 |
| 40 | 1400111c0 (case 0x20) | SRB_FUNCTION_RESET_LUN → `VhdmpiProcessLunReset @ 140047344` | 命令码 | 疑似：guest 设备复位可经 storvsp 下传 | $15K（仅按 surface 状态返回，无缓冲解析；最坏 DoS） | work/dispatchers.c L129-134；work/handlers2.c L795-824 |
| 41 | 1400111c0 (case 0x24) | SRB_FUNCTION_POWER → 返回成功 | 命令码 | 宿主电源管理 | 排除（无 guest 输入） | work/dispatchers.c L136-143 |
| 42 | 1400111c0 (case 0x25) | SRB_FUNCTION_PNP → `VhdmpiHandlePnpSrbRequest @ 140046e2c`（StartDevice/RemoveDevice/StopDevice/QueryCapabilities/FilterResourceRequirements） | 命令码 | 宿主 PnP（storport SRB 形式） | 排除（宿主 PnP 路径） | work/dispatchers.c L144-149；work/handlers2.c L827-933 |
| 43 | 1400111c0 (case 0x26) | SRB_FUNCTION_DUMP_POINTERS → 完成 | 命令码 | 宿主崩溃转储配置 | 排除（宿主路径） | work/dispatchers.c L151-160 |

### CDB 命令码层 —— VHD/VHDX 磁盘（`VhdScsiDispatchTable @ 14008d000`，填充者 `VhdmpiInitializeVhdScsiParser @ 140045a58`；guest 可达 =【SRB路径】+ `VhdmpiVhdExecuteScsi @ 140014460` 表间接调用）

| # | 地址 | 名称/角色（opcode → 处理函数） | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 44 | 14008d000+0x00 | 0x00 TEST_UNIT_READY → `VhdmpiIsoIsFullyAllocated`（占位/状态） | 命令码 | 【SRB路径】 | $15K（仅状态） | work/dispatchers.c L2021 |
| 45 | 14008d018 | 0x03 REQUEST_SENSE → `VhdmpiScsiCommandRequestSense` | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L2016 |
| 46 | 14008d020 | 0x04 FORMAT_UNIT → `VhdmpiIsoIsFullyAllocated`（占位） | 命令码 | 【SRB路径】 | $15K（仅状态） | work/dispatchers.c L2022 |
| 47 | 14008d040 | 0x08 READ(6) → `VhdmpiScsiCommandRead` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L1998 |
| 48 | 14008d050 | 0x0a WRITE(6) → `VhdmpiScsiCommandWrite` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2002 |
| 49 | 14008d090 | 0x12 INQUIRY → `VhdmpiScsiCommandInquiry`（EVPD=0 另在 StartIo 特判标记 surface） | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L1995；StartIo L81-88 |
| 50 | 14008d0a8 | 0x15 MODE_SELECT(6) → `VhdmpiScsiCommandModeSelect` | 命令码 | 【SRB路径】 | $250K（guest 页数据解析） | work/dispatchers.c L2014 |
| 51 | 14008d0b0 | 0x16 RESERVE(6) → `VhdmpiIsoIsFullyAllocated`（占位） | 命令码 | 【SRB路径】 | $15K（仅状态） | work/dispatchers.c L2023 |
| 52 | 14008d0b8 | 0x17 RELEASE(6) → `VhdmpiIsoIsFullyAllocated`（占位） | 命令码 | 【SRB路径】 | $15K（仅状态） | work/dispatchers.c L2024 |
| 53 | 14008d0d0 | 0x1a MODE_SENSE(6) → `VhdmpiScsiCommandModeSense` | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L2012 |
| 54 | 14008d0d8 | 0x1b START_STOP_UNIT → `VhdmpiScsiCommandStartStopUnit` | 命令码 | 【SRB路径】 | $15K（状态/卸载介质） | work/dispatchers.c L2009 |
| 55 | 14008d0e8 | 0x1d SEND_DIAGNOSTIC → `VhdmpiValidateSendDiagnosticCommand` | 命令码 | 【SRB路径】 | $15K（校验即回） | work/dispatchers.c L2017 |
| 56 | 14008d0f0 | 0x1e PREVENT/ALLOW_MEDIUM_REMOVAL → `VhdmpiIsoIsFullyAllocated`（占位） | 命令码 | 【SRB路径】 | $15K（仅状态） | work/dispatchers.c L2025 |
| 57 | 14008d128 | 0x25 READ_CAPACITY(10) → `VhdmpiScsiCommandReadCapacity` | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L1996 |
| 58 | 14008d140 | 0x28 READ(10) → `VhdmpiScsiCommandRead` | 命令码 | 【SRB路径】⭐ | $250K（旁有 $25K 回读过读面） | work/dispatchers.c L2001 |
| 59 | 14008d150 | 0x2a WRITE(10) → `VhdmpiScsiCommandWrite` | 命令码 | 【SRB路径】⭐ | $250K | work/dispatchers.c L2005 |
| 60 | 14008d170 | 0x2e WRITE_AND_VERIFY(10) → `VhdmpiValidateVerifyCommands` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2020 |
| 61 | 14008d178 | 0x2f VERIFY(10) → `VhdmpiValidateVerifyCommands` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2018 |
| 62 | 14008d1a8 | 0x35 SYNCHRONIZE_CACHE(10) → `VhdmpiScsiCommandSynchronizeCache` | 命令码 | 【SRB路径】 | $15K（范围校验+刷盘，最坏 DoS） | work/dispatchers.c L2010 |
| 63 | 14008d208 | 0x41 WRITE_SAME(10) → `VhdmpiScsiCommandWriteSame` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2006 |
| 64 | 14008d210 | 0x42 UNMAP → `VhdmpiScsiCommandUnmap`（+校验 `VhdmpiScsiValidateUnmap @ 1400119fc`、逐块 `VhdmpiUnmapNextBlock`） | 命令码 ⭐ | 【SRB路径】（guest 精简盘回收）；描述符列表 guest 全控 | $250K | work/dispatchers.c L2026；functions.txt |
| 65 | 14008d2a8 | 0x55 MODE_SELECT(10) → `VhdmpiScsiCommandModeSelect` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2015 |
| 66 | 14008d2d0 | 0x5a MODE_SENSE(10) → `VhdmpiScsiCommandModeSense` | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L2013 |
| 67 | 14008d2f0 | 0x5e PERSISTENT_RESERVE_IN → `VhdmpiScsiCommandPassthrough @ 140043ec0` | 命令码 | 【SRB路径】（guest 集群/SCSI 持久保留） | $250K | work/dispatchers.c L2029；work/handlers2.c L638-657 |
| 68 | 14008d2f8 | 0x5f PERSISTENT_RESERVE_OUT → `VhdmpiScsiCommandPassthrough` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2030 |
| 69 | 14008d418 | 0x83 EXTENDED_COPY(LID1) → `VhdmpiScsiCommandCopyOperations` | 命令码 ⭐ | 【SRB路径】（guest XCOPY）；服务动作 0x10/0x11 分读/写分支 | $250K | work/dispatchers.c L2027；VhdmpiVhdExecuteScsi case 0x83（L397-401） |
| 70 | 14008d420 | 0x84 RECEIVE_ROD_TOKEN_INFORMATION → `VhdmpiScsiCommandReceiveRodTokenInformation`（ODX 卸载） | 命令码 ⭐ | 【SRB路径】 | $250K | work/dispatchers.c L2028 |
| 71 | 14008d440 | 0x88 READ(16) → `VhdmpiScsiCommandRead16` | 命令码 | 【SRB路径】⭐ | $250K | work/dispatchers.c L2000 |
| 72 | 14008d448 | 0x89 COMPARE_AND_WRITE → `VhdmpiScsiCommandCompareAndWrite` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2008 |
| 73 | 14008d450 | 0x8a WRITE(16) → `VhdmpiScsiCommandWrite16` | 命令码 | 【SRB路径】⭐ | $250K | work/dispatchers.c L2004 |
| 74 | 14008d478 | 0x8f VERIFY(16) → `VhdmpiValidateVerifyCommands` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2019 |
| 75 | 14008d488 | 0x91 SYNCHRONIZE_CACHE(16) → `VhdmpiScsiCommandSynchronizeCache` | 命令码 | 【SRB路径】 | $15K（同 0x35） | work/dispatchers.c L2011 |
| 76 | 14008d498 | 0x93 WRITE_SAME(16) → `VhdmpiScsiCommandWriteSame16` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2007 |
| 77 | 14008d4f0 | 0x9e SERVICE_ACTION_IN(16) → `VhdmpiScsiCommandReadCapacity16` | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L1997 |
| 78 | 14008d540 | 0xa8 READ(12) → `VhdmpiScsiCommandRead12` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L1999 |
| 79 | 14008d550 | 0xaa WRITE(12) → `VhdmpiScsiCommandWrite12` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2003 |
| 80 | 1400111c0（StartIo 特判） | 0xa0 REPORT_LUNS → `VhdmpiScsiCommandReportLuns @ 140010ea4`（不经 CDB 表，StartIo 直派） | 命令码 | 【SRB路径】 | $25K（回读构造） | work/dispatchers.c L73-75 |

### CDB 命令码层 —— ISO 虚拟光驱（`IsoScsiDispatchTable @ 14008a000`，填充者 `VhdmpiInitializeIsoScsiParser @ 1400314ec`；guest 可达 =【SRB路径】+ `VhdmpiIsoExecuteScsi @ 140017154`）

| # | 地址 | 名称/角色（opcode → 处理函数） | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 81 | 14008a000+0x00 | 0x00 TEST_UNIT_READY → `VhdmpiIsoScsiCommandTestUnitReady` | 命令码 | 【SRB路径】（光驱） | $15K（仅状态） | work/dispatchers.c L2061 |
| 82 | 14008a018 | 0x03 REQUEST_SENSE → `VhdmpiIsoScsiCommandRequestSense` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2058 |
| 83 | 14008a090 | 0x12 INQUIRY → `VhdmpiIsoScsiCommandInquiry` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2046 |
| 84 | 14008a0d8 | 0x1b START_STOP_UNIT → `VhdmpiIsoScsiCommandStartStopUnit`（弹出/装人） | 命令码 | 【SRB路径】 | $15K | work/dispatchers.c L2060 |
| 85 | 14008a0f0 | 0x1e PREVENT/ALLOW_MEDIUM_REMOVAL → `VhdmpiIsoScsiCommandMediumRemoval` | 命令码 | 【SRB路径】 | $15K | work/dispatchers.c L2050 |
| 86 | 14008a128 | 0x25 READ_CAPACITY → `VhdmpiIsoScsiCommandReadCapacity` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2055 |
| 87 | 14008a140 | 0x28 READ(10) → `VhdmpiIsoScsiCommandRead` | 命令码 | 【SRB路径】⭐ | $250K | work/dispatchers.c L2051 |
| 88 | 14008a218 | 0x43 READ_TOC → `VhdmpiIsoScsiCommandReadToc` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2057 |
| 89 | 14008a230 | 0x46 GET_CONFIGURATION → `VhdmpiIsoScsiCommandGetConfiguration` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2043 |
| 90 | 14008a250 | 0x4a GET_EVENT_STATUS_NOTIFICATION → `VhdmpiIsoScsiCommandGetEventStatus` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2044 |
| 91 | 14008a288 | 0x51 READ_DISC_INFORMATION → `VhdmpiIsoScsiCommandReadDiscInformation` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2062 |
| 92 | 14008a290 | 0x52 READ_TRACK_INFORMATION → `VhdmpiIsoScsiCommandReadTrackInformation` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2063 |
| 93 | 14008a2a8 | 0x55 MODE_SELECT(10) → `VhdmpiIsoScsiCommandModeSelect` | 命令码 | 【SRB路径】 | $250K（guest 页数据解析） | work/dispatchers.c L2048 |
| 94 | 14008a2d0 | 0x5a MODE_SENSE(10) → `VhdmpiIsoScsiCommandModeSense` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2049 |
| 95 | 14008a2e0 | 0x5c READ_BUFFER_CAPACITY → `VhdmpiIsoScsiCommandReadBufferCapacity` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2054 |
| 96 | 14008a440 | 0x88 READ(16) → `VhdmpiIsoScsiCommandRead16` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2053 |
| 97 | 14008a540 | 0xa8 READ(12) → `VhdmpiIsoScsiCommandRead12` | 命令码 | 【SRB路径】 | $250K | work/dispatchers.c L2052 |
| 98 | 14008a560 | 0xac GET_PERFORMANCE → `VhdmpiIsoScsiCommandGetPerformance` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2045 |
| 99 | 14008a568 | 0xad READ_DVD_STRUCTURE → `VhdmpiIsoScsiCommandReadDvdStructure` | 命令码 | 【SRB路径】 | $25K（guest 偏移/格式字段→回读） | work/dispatchers.c L2056 |
| 100 | 14008a5b0 | 0xb6 SET_STREAMING → `VhdmpiIsoScsiCommandSetStreaming` | 命令码 | 【SRB路径】 | $250K（guest 性能描述符解析） | work/dispatchers.c L2059 |
| 101 | 14008a5e8 | 0xbd MECHANISM_STATUS → `VhdmpiIsoScsiCommandMechanismStatus` | 命令码 | 【SRB路径】 | $25K | work/dispatchers.c L2047 |

### 其他注册回调（定时器 / 根枚举 / CSQ / 线程 / 性能计数）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 102 | 140002850 | `VhdmpiIoPerfTimerHandler`（控制对象 10s 周期 DPC） | 回调（DPC） | 无 guest 输入（IoPerf 计数冲刷） | 排除（宿主遥测定时器；FindAdapter 初始化） | work/dispatchers.c L1937（FindAdapter 内 KeInitializeDpc）；functions.txt |
| 103 | 140034ce0 | `VhdmpiCompletionTimerExpired`（每 surface 完成超时 DPC） | 回调（DPC） | guest 可使 I/O 滞留间接触发超时 | 排除（无 guest 可控缓冲；超时取消逻辑） | VhdmpiAllocateSurface：KeInitializeDpc(+0x1a0, VhdmpiCompletionTimerExpired)（work/handlers4.c L28-29） |
| 104 | 140034770 | `VhdmpiScsiTimerDpc`（SCSI 卸载 token 超时 DPC） | 回调（DPC） | guest ODX/XCOPY 请求可启动计时 | 排除（超时回收逻辑，无 guest 缓冲解析） | VhdmpiInitializeScsiStateForSurface：KeInitializeDpc(+0x570, VhdmpiScsiTimerDpc)（work/handlers4.c L219-220） |
| 105 | 140040ae0 | `VhdmpiAeTimerDpcRoutine`（AutoExpand「Ae」引擎定时 DPC） | 回调（DPC） | guest 写满动态盘可间接触发 | 排除（内部扩容引擎定时器） | AeAllocateTimer：KeInitializeDpc(…, VhdmpiAeTimerDpcRoutine)（work/handlers4.c L240-241） |
| 106 | 1400292a0 | `VhdmpiCTServerTimeoutHandler`（CTLog 跟踪超时 DPC） | 回调（DPC） | 无 guest 输入 | 排除（CTLog 内部超时） | VhdmpiCTLogInitTracking：KeInitializeDpc(+0x8d8, VhdmpiCTServerTimeoutHandler)（work/handlers4.c L319-320） |
| 107 | 1400b8050 | `VhdmpQuerySymbolicLink`（根枚举 VDRV 注册接口回调） | 回调（根枚举注册） | 宿主 PnP 枚举 | 排除（宿主 PnP；VhdmpiRegisterWithRootEnumerator @ 1400b4468 注册，GUID EC984AEC-47E9-A0F9-4171-1F905B34665A） | work/handlers3.c L1193-1230, L117-226 |
| 108 | 1400a56a0 | `VhdmpNotifySystemEventDismount`（根枚举系统事件回调 → DependentFSDismountForSystemEvent） | 回调（根枚举注册） | 宿主卷卸载事件 | 排除（宿主文件系统事件） | 同上注册点；work/handlers2.c L2069-2114 |
| 109 | 14002e6c0 / 14002e6f0 / 14002e710 / 14002e7d0 / 14002e8c0 / 14002e8e0 | IoCsq 取消安全队列回调 ×6（`VhdmpiCsqAcquireLock/CompleteCanceledIrp/InsertIrpEx/PeekNextIrp/ReleaseLock/RemoveIrp`） | 回调（IoCsqInitializeEx @ 1400ac698） | 宿主控制对象 IOCTL 队列 | 排除（宿主控制路径的取消例程） | xrefs_reg.txt（IoCsqInitializeEx←VhdmpiInitializeIoctlQueue@1400ac5ec） |
| 110 | 14009d634 / 1400de39c / 1400ae140 / 1400b270c | 系统线程例程 ×4：`VhdmpiStartAsyncOp` / `VhdmpiInitializeNestingLevel` / `VhdmpiTryInitializeMergeAsyncCopyContext` / `VhdmpiTryInitializeMirrorAsyncCopyContext`（PsCreateSystemThread） | 回调（系统线程） | 宿主异步操作（合并/压缩/扩容/镜像，经控制对象 IOCTL 启动） | 排除（宿主侧启动，guest 不可达） | xrefs_reg.txt（PsCreateSystemThread×4 调用点） |
| 111 | 140041d28 | `VhdmpiInitializeIoPerf`（PcwRegister 性能计数提供者注册） | 回调（PCW） | 无 guest 输入 | 排除（宿主遥测） | xrefs_reg.txt（PcwRegister←140041e04） |
| 112 | 1400ca068 / 1400c9fb8 | `WppInitKm` / `WppCleanupKm`（WPP 注册/注销，内含 IoWMIRegistrationControl） | 回调（WMI/WPP 注册） | 无 guest 输入 | 排除（遥测） | xrefs_reg.txt（IoWMIRegistrationControl←1400ca0fa/1400c9ff5） |
| 117 | 140034910 | `VhdmpHwStateChangeCallback`（StorPortNotification(0x1005) 目标扫描完成回调，逐 surface 重注册） | 回调（storport 异步通知） | guest 触发介质状态变化（如 eject/resense）可发起目标扫描，回调在其完成时执行 | 排除（状态回调：仅置标志/释放引用/续发扫描，无 guest 可控缓冲） | work/handlers3.c L2-100；注册点 work/handlers2.c L990-992（VhdmpiCompletionTimerExpired 内） |

### 文件格式解析/反序列化入口（VHD/VHDX/ISO 元数据加载）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 113 | 1400e20e0 | `VhdmpiVhd1InitAndLoadAndVerifyBackingStore`（VHD footer/动态盘头/BAT 解析校验） | 反序列化 | 宿主打开/挂载 VHD 时（VhdmpiCreateOrShareVirtualDisk 经 Vhd1Parser ops+0x38 调用） | 排除（触发需宿主侧挂载操作；文件内容宿主侧。⚠ 疑似：loopback 场景下宿主挂载位于 guest 内的 VHD 文件时内容 guest 可控——但触发主体仍是宿主操作） | Vhd1Parser@1400634e0 +0x38；work/parser_structs.txt L20 |
| 114 | 1400e96c0 | `VhdmpiVhd2InitAndLoadAndVerifyBackingStore`（VHDX 头/region 表/日志重放解析校验） | 反序列化 | 同 #113（VHDX） | 排除（同上 + 疑似 loopback） | Vhd2Parser@140063270 +0x38；work/parser_structs.txt L120 |
| 115 | 1400ac710 | `VhdmpiIsoInitAndLoadAndVerifyBackingStore`（ISO 卷结构校验） | 反序列化 | 同 #113（ISO） | 排除（同上） | IsoParser@140063000 +0x38；work/parser_structs.txt L70 |
| 116 | 140009670 / 140017a50 / 140024204 | `Vhd2iDispatchRange` / `Vhd2iParsePayloadBlockMapping` / `Vhd2iParseSectorBitmapBlockMapping`（VHD Set / VHDX 块映射与扇区位图解析） | 反序列化 | 同 #113（宿主解析文件结构） | 排除（同上 + 疑似 loopback） | functions.txt（PDB 名） |

---

## 排除清单

> 主表中「赏金档位=排除」的入口按官方条款归组如下。排除的共同核心依据：**入口的触发主体在宿主侧（宿主本地进程/管理员/内核组件），guest VM 内攻击者无法触达 → 不满足入算条件第 1 条「攻击者位于 guest VM 内部」；等价于出范围第 2 条「需宿主侧代码执行才能触发」。**

| 入口（组） | 排除原因 | 官方条款 |
|---|---|---|
| #E-1 磁盘 DO IOCTL（#14 `VhdmpiDiskDeviceControlHandler`，12 码）：0x2d518c/0x2d118c/0x2d1190/0x2d5190（查询依赖盘及 QoS）、0x7c220（磁盘卷就绪）、0x2d1400（IOCTL_STORAGE_QUERY_PROPERTY）、0x2d19f0/0x2d19f4（pmem/虚拟盘属性）、0x2d5928（查 VHD 文件名）、0x2d593c（查 VHD 实例 ID）、0x2d9194/0x2d9198（依赖移除/更新） | 宿主存储栈（卷管理器/VDS）对虚拟磁盘设备对象的 IOCTL；guest 无路径发出 | 条件 1 / 出范围第 2 条 |
| #E-2 VHD 控制对象 IOCTL（#15，56 码，`14001a990`）：0x2d191c Surface、0x2d1920 Unsurface、0x2d1924/0x2d1944/0x2d1948/0x2d194c/0x2d1950/0x2d1954/0x2d1958（异步操作：扩容/压缩/合并/转换等→VhdmpiStartVirtualDiskAsyncOp）、0x2d1930 进度、0x2d1934 盘名、0x2d1940 元信息、0x2d195c 完成操作、0x2d1960-0x2d196c（单步异步调试：Enable/Disable/SingleStep/GetParams）、0x2d1970/0x2d1974（拓扑锁定/解锁）、0x2d197c/0x2d1980（CTLog 启/停跟踪）、0x2d1988 CTLog 信息、0x2d198c CTLog 参数、0x2d1990 多阶段换日志、0x2d1994/0x2d1a44/0x2d1a48/0x2d1a4c/0x2d1a54/0x2d1a58/0x2d1a5c/0x2d1a60/0x2d1a68（VhdSet 异步操作）、0x2d1998 中止换日志、0x2d19c2-0x2d19cc（用户元数据枚举/读/写/删）、0x2d19d2 读盘数据、0x2d19d4 加父盘、0x2d19e8 RCT 查询变更、0x2d19ec 优化设置、0x2d1a00 表面校验、0x2d1a04 元数据访问校验、0x2d1a08 原始 SCSI（→#27）、0x2d1a10 缓存策略、0x2d1a14 QoS 策略、0x2d1a18 QoS 状态、0x2d1a24 弹性启用、0x2d1a28 取消 IO、0x2d1a2c 恢复 IO、0x2d1a40 查 VhdSet、0x2d1a64 VhdSet TestCdp、0x2d1a80 VHDX 恢复、0x2d5a0c 载入 BAT、0x41018（IOCTL_SCSI_GET_ADDRESS→内部 SCSI 地址） | 需宿主侧打开 \\.\VHDMP 控制对象句柄（virtdisk.dll/vmms/VSS/备份栈）；guest 无法打开宿主设备 | 条件 1 / 出范围第 2 条 |
| #E-3 ISO 句柄 IOCTL（#16，10 码，`14004706c`）：0x2d191c、0x2d1920、0x2d1934、0x2d1940、0x2d19e0/0x2d19e4（介质插拔异步操作）、0x2d1a08（原始 SCSI）、0x2d1a14、0x2d1a18、0x41018 | 同 #E-2 | 条件 1 / 出范围第 2 条 |
| #E-4 非 PnP 磁盘设备（#19/#20/#21，`14001b3f4`/`140019710`）：MJ_READ/WRITE/FLUSH/CLEANUP + IOCTL 9 码：0x70000（IOCTL_DISK_GET_DRIVE_GEOMETRY）、0x70024（IOCTL_DISK_IS_WRITABLE）、0x7405c（IOCTL_DISK_GET_LENGTH_INFO）、0x2d1400（STORAGE_QUERY_PROPERTY）、0x2d9404（IOCTL_STORAGE_MANAGE_DATA_SET_ATTRIBUTES）、0x4d0000（自定义 SCSI 基查询）、0x4d0008（IOCTL_SCSI_MINIPORT）、0x4d000c（疑似 IOCTL_SCSI_PASS_THROUGH_DIRECT 类）、0x4d0018（自定义查询） | surfaced VHD 的宿主裸盘设备（\\Device\\{InstanceID}）；挂载由宿主控制对象操作触发 | 条件 1 / 出范围第 2 条 |
| #E-5 控制对象打开/关闭/原始 I/O/清理（#13/#23/#24/#25/#26） | 宿主本地句柄生命周期 | 条件 1 / 出范围第 2 条 |
| #E-6 根枚举/PnP/驱动生命周期（#1/#2/#3/#5/#8/#9/#10/#11/#22/#107） | 宿主 PnP 管理器/加载器触发 | 条件 1 |
| #E-7 定时器/DPC/线程/遥测（#102-#106/#109/#110/#111/#112） | 无 guest 可控输入（遥测/超时/后台引擎） | 条件 1 |
| SRB_FUNCTION 0x02 IO_CONTROL（#35） | 迷你端口未实现（恒 INVALID_REQUEST），且 guest 无路径提交 SRB_IO_CONTROL | 条件 1 |
| SRB_FUNCTION 0x07/0x08/0x12/0x13/0x24/0x25/0x26（#36-#39/#41-#43） | 宿主生命周期/电源/PnP/崩溃转储路径触发；无 guest 可控数据处理 | 条件 1（0x20 RESET_LUN 因疑似 guest 复位路径保留 $15K） |
| HwStorResetBus（#6） | 恒返回成功，无输入解析 | 条件 1（无攻击面） |
| 文件格式解析/反序列化（#113-#116） | 触发需宿主侧打开/挂载虚拟磁盘文件（文件内容非 guest 运行时可控）；⚠ 疑似保留：loopback 挂载 guest 内 VHD 文件时内容 guest 可控，但触发主体仍为宿主操作 | 条件 1 / 出范围第 2 条（第 8 条：需宿主操作） |
| 本二进制全部内容 | 无 $150K 线：vhdmp 运行于宿主内核，非 L2 guest 嵌套路径 | 赏金表（L2→L1 线不适用） |

---

## 完整性声明

- **函数总数**：2446（Ghidra FunctionManager 全量枚举，`work/functions.txt`）。
- **符号状态**：✅ 已加载 —— `vhdmp.pdb`（与二进制同目录、已配对校验）经 Ghidra 12 PDB Universal 成功应用，**2446/2446 函数均为 PDB 真实名（`FUN_xxx` 计数 = 0）**；解析日志：`work/import.log`（"PDB analyzer parsing file: …vhdmp.pdb"）。
- **已覆盖入口层**：
  - 注册回调：StorPort 微端口回调 **8 个**（HW_INITIALIZATION_DATA 全部函数指针：Initialize/StartIo/FindAdapter/ResetBus/AdapterControl/FreeAdapterResources/InitializeTracing/CleanupTracing；HwInterrupt/HwDmaStarted/HwAdapterState/HwBuildIo/HwTimer 均为 NULL——已确认不存在）+ WDM 覆盖分发 **1**（28 个 MajorFunction 全拦截）+ DriverUnload **1** + WDM 分流处理 **6**（ControlObject/DiskDC/VhdDC/IsoDC/RootDC/NonPnp）+ 根枚举回调 **2** + DPC/定时器 **5** + IoCsq **6** + 系统线程 **4** + PCW/WPP 注册 **3**。
  - 命令码：SRB Function **10 个**（0x00/02/07/08/12/13/20/24/25/26，StartIo switch 全覆盖）；**CDB 命令码：VHD/VHDX 表 36 槽 + ISO 表 21 槽 + StartIo 特判 REPORT_LUNS(0xa0)/INQUIRY(0x12) = 59 个**（两个 256 槽 CDB 分发表（0x800 字节）的全部非空槽已逐一核对填充点）。
  - IOCTL 码：控制对象 VHD **56** + ISO **10** + 根 **1** + 非 PnP 设备 **9** + 磁盘 DO **12**（全部逐一枚举于主表/排除清单；非标准码已按 CTL_CODE 解码标注，个别标「疑似」）。
  - 导出函数：**0 个**（PE 导出表为空，pefile + Ghidra 双重确认 → 本组件无导出入口层）。
  - 反序列化入口：**4 组**（VHD1/VHDX/ISO 元数据加载 + VHD2i 块映射解析）——均判定排除/疑似（宿主挂载触发），已列明依据。
  - guest 可达路径：每个入口已标注；主干 =【SRB路径】storvsc→VMBus→storvsp→storport→`VhdmpStartIo`。
- **未覆盖部分及原因**：
  1. **DvScsi 解析引擎字节码表**（CDB 参数解析由数据驱动的描述符表完成，如 `VhdmpiProcessParseThreadContext @ 1400056e0`、`DvScsiValidateDataTransferDirection @ 140017750`）——属数据表而非注册入口，字段级解析缺口归阶段 2。
  2. **内部工作项例程（约 20 个）**：`VhdmpiExecuteScsiRequestWorkItem @ 1400b34a0`、`VhdmpiPrefetchWorkItemRoutine @ 1400b59a0`、BAT 写/扇区位图/HaltSurface/Loopback 翻译等工作项——由 I/O 路径内部排队（ExQueueWorkItem/自建线程池），不是 OS 独立注册入口，均为 SRB 路径的延续，未单列。
  3. **字段级校验缺口/漏洞判断**：按任务要求不做（阶段 2）。
- **方法与自检**：DriverEntry 全量反编译核对注册点；`StorPortInitialize`/`StorPortExtendedFunction`/`StorPortNotification`/`StorPortGetLogicalUnit` 全 xref 核对（`work/find_entry.log`）；`IoCreateDevice`/`IoCreateSymbolicLink`/`KeInitializeDpc`/`PsCreateSystemThread`/`IoCsqInitializeEx`/`PcwRegister`/`IoWMIRegistrationControl` 全 xref 核对（`work/xrefs_reg.txt`）确保无漏注册点；pefile 独立复核导出/导入/入口 RVA。**未发现本清单之外的注册回调或命令分发面。**
