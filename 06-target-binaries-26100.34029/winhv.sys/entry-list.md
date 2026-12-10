# winhv.sys 入口清单（MSRC Hyper-V 赏金 · 靶机 MSRC-WS2025-HVHost · 构建 26100）

- 工作区：`D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\winhv.sys`
- 工具：Ghidra 12.1.4 headless，项目 `ghidra-proj\HVEntry`；证据文件：`work\dump-entries.txt`（函数/导出/xref 全表）、`work\decomp-all.txt`（136 函数全反编译）、`work\disasm-bits.txt`、`work\disasm-small.txt`
- 符号：**已加载**（PDB Universal + 同目录 `winhv.pdb`，136 个函数全部为真实符号名）

---

## 0. 入口模型判定（先判型，再找入口）

**winhv.sys = 内核库 DLL（宿主侧 hypercall 包装库），不是五种模型里的标准 WDM / 迷你端口 / VSP / COM。** 它是「模型 5（内核 DLL，导出即入口）」+ 一个由 `IoCreateDriver` 建出的**空壳 DRIVER_OBJECT**（无设备、无 IRP 分发）。

判定依据（全部有 Ghidra/PE 证据）：

| 检查项 | 结果 | 结论 |
|---|---|---|
| 导入表 | 仅 ntoskrnl.exe 59 函数；含 `HvlInvokeHypercall`、`IoCreateDriver`、`IoDeleteDriver`、`ZwSetSystemInformation` | 宿主内核 hypercall 包装库 |
| 是否 StorPort 迷你端口 | 不导入 storport.sys | 排除模型 2 |
| 是否 VMBus VSP | 不导入 vmbkmclr/vmbus，无 `VmbChannel*` | 排除模型 3 |
| 是否 COM DLL | 内核驱动（Subsystem 0x1 Native），非用户态 | 排除模型 4 |
| 是否标准 WDM | `IoCreateDriver(L"\Driver\WinHv", WinHvpHypervisorDriverInitialization)` 只建空 DRIVER_OBJECT；回调体仅 `WinHvpHypervisorDriver = param_1`，**不赋值任何 MajorFunction**；导入表无 `IoCreateDevice`/`IofCallDriver`/`IoCompleteRequest` | **无 IOCTL/IRP 面** |
| 反序列化 | 136 个函数名逐一核对，无任何 Save/Restore/Deserialize 类入口 | 无反序列化入口 |

**运行位置：仅宿主（root 分区）内核。** 版本资源自述 "Windows Hypervisor Interface Driver"（`1c001416c`）；`WinHvpCheckPartitionPrivileges`（`1c00012f4`）在初始化时检查本分区是否持有 hypervisor 分区特权；`WinHvpConnectToSynic`（`1c0002fb4`）在加载时即为本分区（宿主）每个 VP 连接 SynIC。guest VM 攻击者所在的子分区不加载这个实例。

**总结论：winhv.sys 没有任何 guest 可达入口。全部入口（导出 32 + PE 入口 + 内部回调 9）的调用者只能是宿主内核组件，按赏金规则全部排除（出范围条款 2：需宿主侧代码执行才能触发）。**

---

## 入口清单

> 地址为 Ghidra 显示地址（ImageBase 0x1C0000000）。赏金档位一栏按规则只填档位或排除原因。
> 「命令码」= 该入口最终提交的 hypercall 代码（HvCall 控制字低 16 位），已逐一从反编译/反汇编常量中提取。

### A. 加载 / 初始化入口（4）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 1c0012010 | entry（PE 入口点，AddressOfEntryPoint） | PE 入口 | 无 — 宿主内核 PE 加载器加载 winhv.sys 时调用（`__security_init_cookie` → `DriverEntry`）；guest 无法触发宿主模块加载 | 排除（需宿主内核加载器；攻击者需先有宿主代码执行 → 出范围条款 2） | decomp-all.txt:4347；disasm-small.txt（entry 反汇编） |
| 2 | 1c0012120 | DriverEntry（导出） | 导出 | 无 — 函数体只有 1 字节 `INT3`，从不执行实际逻辑（真实初始化在 DllInitialize） | 排除（空导出；宿主加载机制的一部分） | 反汇编 `1c0012120 INT3`（[1 bytes]，disasm-bits.txt） |
| 3 | 1c0012080 | DllInitialize（导出）— 真实初始化 | 导出 | 无 — 宿主内核 DLL 加载时由 ntos 调用；分配池、保存 RegistryPath、`wil_InitializeFeatureStaging` → `WinHvpInitialize`（NUMA 表/hypercall lookaside/overlay 表/SynIC 连接/isolation/VP 索引缓存） | 排除（宿主 boot 初始化，全部输入来自宿主内核加载器） | decomp-all.txt:4379-4406 |
| 4 | 1c0010010 | DllUnload（导出）— 卸载清理 | 导出 | 无 — 宿主卸载 winhv 时调用；`WinHvpCleanupIsolation/TeardownVpIndexCache/CleanupSynicSupport/CleanupHypercallSupport/FreeAllVpDataPages/TeardownNumaMaps/EnvUninit` | 排除（需宿主侧卸载操作） | decomp-all.txt:3682-3710 |

### B. 注册回调（9，来自导入表注册 API + 全量 data-xref 扫描）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 5 | 1c0012130 | WinHvpHypervisorDriverInitialization — `IoCreateDriver(L"\Driver\WinHv")` 的初始化回调 | 回调 | 无 — 仅宿主 boot 由 `WinHvpEnvInit`（1c0010094）经 IoCreateDriver 调用；回调体只保存 DRIVER_OBJECT 指针，**不设 MajorFunction/不建设备** | 排除（宿主 boot 初始化；空驱动对象无任何 IRP 面） | decomp-all.txt:3713-3725（`IoCreateDriver(&local_18, WinHvpHypervisorDriverInitialization)`，注册点 1c00100a8）、4423-4430 |
| 6 | 1c00103e0 | wil_details_ReevaluateOnFeatureConfigurationChange | 回调 | 无 — 宿主 WIL 特性配置变化时由 ntos 调用（`RtlRegisterFeatureConfigurationChangeNotification`，注册点 1c00121bc）；配置变化是宿主全局状态，guest 不可控 | 排除（宿主全局特性状态；非攻击面） | decomp-all.txt:3940-3950、4456-4458 |
| 7 | 1c0010380 | wil_details_OnFeatureUsageProviderFlushNotification | 回调 | 无 — `RtlRegisterFeatureUsageProvider` 注册（注册点 1c00121f8），宿主 WIL flush 通知 | 排除（同上） | decomp-all.txt:3912、4470-4472 |
| 8 | 1c001270 | wil_details_RecordFeatureUsageReporting | 回调（数据指针钩子） | 无 — 赋给 `g_wil_details_recordFeatureUsage`（数据引用 1c00121e1），WIL 特性使用记录钩子，宿主内部 | 排除（宿主 WIL 基础设施） | decomp-all.txt:186-214、4469 |
| 9 | 1c0001380 | WinHvpAllocateHypercallBuffer | 回调（lookaside 分配回调） | 无 — `ExInitializeNPagedLookasideList(..., WinHvpAllocateHypercallBuffer, WinHvpFreeHypercallBuffer, ...)`（注册点 WinHvpInitializeHypercallLookasideBuffer@1c0010668）；仅在 winhv 自身执行 hypercall 时由内核池代码调用 | 排除（内部回调，仅宿主 hypercall 路径触发） | decomp-all.txt:261-297、4098-4100 |
| 10 | 1c00014a0 | WinHvpFreeHypercallBuffer | 回调（lookaside 释放回调） | 无 — 同上 | 排除（同上） | decomp-all.txt:300-309 |
| 11 | 1c0002640 | WinHvpCompareOverlayTableEntry | 回调（RtlGenericTable CompareRoutine） | 无 — `RtlInitializeGenericTable(&WinHvpOverlayTable, WinHvpCompareOverlayTableEntry, ...)`（注册点 WinHvpInitialize@1c0012665-4667）；overlay 页物理地址表内部回调 | 排除（内部表回调） | decomp-all.txt:1106-1115、4665-4667 |
| 12 | 1c0002610 | WinHvpAllocateOverlayTableEntry | 回调（RtlGenericTable AllocateRoutine） | 无 — 同上 | 排除（同上） | decomp-all.txt:1096-1103 |
| 13 | 1c00026f0 | WinHvpFreeOverlayTableEntry | 回调（RtlGenericTable FreeRoutine） | 无 — 同上 | 排除（同上） | decomp-all.txt:1140-1147 |

### C. 导出的 hypercall 包装（29，全部 WinHv*）

这 29 个导出是本二进制的**唯一对外接口**：宿主内核组件（HAL/ntos/VSM 等，不在本工作区）链接调用 → winhv.sys 组装输入页 → `HvlInvokeHypercall`（`WinHvpHypercallRoutine@1c0001548` → `CALL [1c000f0d0]`）提交 hypervisor。**没有设备对象、没有 IOCTL、没有 VMBus 通道、没有 SynIC 消息解析逻辑——guest 对这些函数没有任何调用门。**

| # | 地址 | 名称/角色 | 入口类型 | 命令码 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|---|
| 14 | 1c0003f70 | WinHvControlHypervisorIptTrace — 控制宿主侧 IPT 跟踪 | 导出/命令码 | 0xE9（未见于公开 TLFS，内部/调试命令） | 无 — 调用者须为宿主内核（IPT 跟踪基础设施）；复制调用方 0x820 字节输入 | 排除（需宿主内核代码执行 → 条款 2） | 调用点 1c0003fd3 `CallViaMacro(ctx, 0xE9)`；decomp-all.txt:2401-2426 |
| 15 | 1c0003d70 | WinHvEnablePartitionVtl | 导出/命令码 | 0x0D（HvCallEnablePartitionVtl） | 无 — 宿主 VSM 管理（securekernel/VbsIsolation 场景），输入为宿主指定的分区 ID | 排除（条款 2） | 调用点 1c0003e00；decomp-all.txt:2297-2326 |
| 16 | 1c0003c40 | WinHvDisablePartitionVtl | 导出/命令码 | 0x0E（HvCallDisablePartitionVtl） | 无 — 同上 | 排除（条款 2） | 调用点 1c0003c9d；decomp-all.txt:2241-2265 |
| 17 | 1c0003e40 | WinHvEnableVpVtl | 导出/命令码 | 0x0F（HvCallEnableVpVtl） | 无 — 同上；复制调用方 0xF0 字节 VpVtl 描述 | 排除（条款 2） | 调用点 1c0003f39；decomp-all.txt:2329-2398 |
| 18 | 1c0003cd0 | WinHvDisableVpVtl | 导出/命令码 | 0x10（HvCallDisableVpVtl） | 无 — 同上 | 排除（条款 2） | 调用点 1c0003d36；decomp-all.txt:2268-2294 |
| 19 | 1c0003580 | WinHvGetVpRegisters | 导出/命令码 | 0x50（HvCallGetVpRegisters） | 无 — 读指定分区/VP 的寄存器，分区 ID 与寄存器名均由宿主调用方提供 | 排除（条款 2） | 调用点 1c00035ef `SpecialListRepHypercall(0x50,...)`；decomp-all.txt:1878-1899 |
| 20 | 1c00036a0 | WinHvSetVpRegisters | 导出/命令码 | 0x51（HvCallSetVpRegisters） | 无 — 同上（写）；IRQ≥3 走 `WinHvpSetVpRegistersElevated` | 排除（条款 2） | 调用点 1c00037ae `(0x51,...)`；decomp-all.txt:1940-1976 |
| 21 | 1c00028c0 | WinHvPostMessage — 薄包装 | 导出 | — | 无 — 直接转发 `WinHvPostMessage2(connId, connId2, 0, msg, len)` | 排除（条款 2） | decomp-all.txt:1229-1237 |
| 22 | 1c00028e0 | WinHvPostMessage2 — 向指定连接投递 SynIC 消息（方向：宿主→guest/宿主自用） | 导出/命令码 | 0x5C（HvCallPostMessage） | 无 — 连接 ID、消息内容由宿主调用方提供（连接 ID 是宿主注册的；guest 无跨分区 POST_MESSAGE 门）；方向是**宿主发出去**，不构成 guest→宿主输入面 | 排除（条款 2） | 调用点 1c00029b3（EDX=0x5C）；长度校验 `param_5 < 0xF1`（decomp-all.txt:1240-1280） |
| 23 | 1c0002a00 | WinHvSignalEvent — 向指定连接发事件（方向：宿主→guest/宿主自用） | 导出/命令码 | 0x5D（HvCallSignalEvent；非隔离路径用 fast-call 控制字 0x1005D） | 无 — 同上，宿主调用方提供连接 ID/标志位 | 排除（条款 2） | `ADD ECX,0x1005d`@1c0002a42、`MOV EDX,0x5d`@1c0002aa2；调用点 1c0002ac3；decomp-all.txt:1283-1316 |
| 24 | 1c00107c0 | WinHvRetargetDeviceInterrupt（PAGE 段）— 中断重定向 enlightened call | 导出/命令码 | 0x7E（HvCallRetargetDeviceInterrupt） | 无 — 调用者为 HAL/中断管理（宿主），设备中断与目标亲和均宿主数据 | 排除（条款 2） | `OR EDX,0x7e`@1c0001aa0（WinHvpVariableHeaderHypercall）；调用点 1c0010853；decomp-all.txt:4124-4159 |
| 25 | 1c0001080 | WinHvModifySparseGpaPageHostVisibility — 宿主内存对 guest 的可见性（硬件隔离 CCA 管理） | 导出/命令码 | 0xDB（HvCallModifySparseGpaPageHostVisibility） | 无 — 操作的是**宿主**自有页的 host-visibility（SEV-SNP/TDX 场景，Mm/内存管理调用）；输入页列表由宿主提供 | 排除（条款 2） | 调用点 1c00010db `(0xDB,...)`；decomp-all.txt:54-75 |
| 26 | 1c0002380 | WinHvAllocateOverlayPages — 为 SynIC 分配 overlay 页 | 导出 | —（无 hypercall，`MmAllocatePagesForMdlEx` + overlay 表登记） | 无 — 为宿主 root 分区自己的 SINT 页面分配；调用方为宿主内核（本模块 `WinHvpEnableSynicComponent` 也在用） | 排除（条款 2） | decomp-all.txt:983-991、1063-1093 |
| 27 | 1c00023a0 | WinHvFreeOverlayPages | 导出 | — | 无 — 同上（释放） | 排除（条款 2） | decomp-all.txt:994-1002 |
| 28 | 1c0001010 | WinHvGetSintEventFlags — 返回本 VP 事件标志页内偏移 | 导出 | —（纯指针运算，无 hypercall） | 无 — 返回 `WinHvpVpDataPages[当前VP] + 0x10 + sint*0x100`，即**宿主自己**的事件页指针；页面内容由 hypervisor 写入，winhv.sys 不解析任何 guest 数据 | 排除（条款 2；仅返回宿主自身页面指针） | decomp-all.txt:2-17 |
| 29 | 1c0002b90 | WinHvGetSintEventFlags2（VTL/隔离变体） | 导出 | — | 无 — 同上（页偏移 +0x48，隔离 SIEF） | 排除（条款 2） | decomp-all.txt:1359-1388 |
| 30 | 1c0002c20 | WinHvGetSintMessage — 薄包装 | 导出 | — | 无 — 转发 `WinHvGetSintMessage2(sint, 0, &out)` | 排除（条款 2） | 反汇编 1c0002c20-1c0002c3f（disasm-small.txt） |
| 31 | 1c0002c50 | WinHvGetSintMessage2 — 返回本 VP 消息页内偏移 | 导出 | — | 无 — 返回 `WinHvpVpDataPages[当前VP] + sint*0x100`；宿主 root 分区自身的消息页。Hyper-V 无 guest→宿主 SINT 跨分区投递门（guest→宿主数据通道走 VMBus/VSP，如 storvsp.sys），winhv.sys 只算地址不解析内容 | 排除（条款 2；无 guest 输入解析） | decomp-all.txt:1405-1433 |
| 32 | 1c0002d00 | WinHvSetEndOfMessage — 薄包装 | 导出 | — | 无 — 转发 `WinHvSetEndOfMessage2(0)` | 排除（条款 2） | decomp-all.txt:1447-1455 |
| 33 | 1c0002d20 | WinHvSetEndOfMessage2 — 写本 VP SINT EOM 寄存器 | 导出 | SINT 寄存器名 0xA0014（EOM；经 rdmsr/wrmsr 或隔离 MSR 通道） | 无 — 清宿主自己消息页的 EOM 位 | 排除（条款 2） | decomp-all.txt:1458-1479（`(0x1000 nested)+0xa0014`） |
| 34 | 1c0002d80 | WinHvSetSint — 薄包装 | 导出 | — | 无 — 按组亲和循环转发 `WinHvSetSintOnCurrentProcessor2` | 排除（条款 2） | decomp-all.txt:1482-1496 |
| 35 | 1c0002dc0 | WinHvSetSint2 | 导出 | — | 无 — 同上 | 排除（条款 2） | decomp-all.txt:1499-1561 |
| 36 | 1c0002ec0 | WinHvSetSintOnCurrentProcessor — 薄包装 | 导出 | — | 无 — 转发 2 版本 | 排除（条款 2） | decomp-all.txt:1564-1578 |
| 37 | 1c0002ef0 | WinHvSetSintOnCurrentProcessor2 — 配置本 VP 的 SINT 路由 | 导出 | SINT 寄存器名 0xA0000+sint（sint<0x10；经 rdmsr/wrmsr 或隔离 MSR 通道） | 无 — 写宿主 root 分区自己的 SINT 控制寄存器 | 排除（条款 2） | decomp-all.txt:1581-1616（`0xa0000+param_1`，隔离分支 `WinHvpSetIsolatedVpRegister64Self`） |
| 38 | 1c0002ce0 | WinHvReconnectSynic — 全 VP 重连宿主 SynIC | 导出 | —（内部走 SCONTROL/SIEFP/SIMP 寄存器 0xA0010/0xA0012/0xA0013） | 无 — 宿主休眠恢复/重连场景由宿主内核调用 | 排除（条款 2） | decomp-all.txt:1436-1444 → WinHvpConnectToSynic(1)（1619-1697） |
| 39 | 1c0003520 | WinHvGetCurrentVpIndex | 导出 | VP 寄存器名 0x90003（VpIndex，self） | 无 — 读宿主当前 VP 索引 | 排除（条款 2） | decomp-all.txt:1856-1875 |
| 40 | 1c0004020 | WinHvQueryReferenceCounter | 导出 | VP 寄存器名 0x90004（ReferenceCount，self） | 无 — 同上 | 排除（条款 2） | decomp-all.txt:2429-2444 |
| 41 | 1c0003610 | WinHvNtProcessorToVpIndex — 查本地缓存 | 导出 | —（查 `WinHvpProcessorToVpIndex` 缓存） | 无 — 纯查表 | 排除（条款 2） | decomp-all.txt:1902-1916 |
| 42 | 1c0003650 | WinHvProcessorNumberToVpIndex — 薄包装 | 导出 | — | 无 — `KeGetProcessorIndexFromNumber` → 上者 | 排除（条款 2） | decomp-all.txt:1919-1937 |

**guest 可达路径一栏全部为「无」的理由**（对 29 个导出统一适用，逐条不重复）：
1. 这些函数是内核导出，唯一调用门是宿主内核模式代码的函数调用。本二进制没有任何用户态/IOCTL/VMBus/SynIC-input 门（见第 0 节判定）。
2. 触发其中任何一个都需要**先拿到宿主内核代码执行**——这正是出范围条款 2。
3. 唯一理论上「guest 数据流入」的位置是 SynIC 消息页（#28-#31 读、#22-#23 写），但：(a) 读方向 winhv.sys 只做 `vpIndex*0x100+page` 地址运算，不解析内容；(b) Hyper-V 不提供 guest 向宿主 SINT 队列跨分区投递消息的门，guest→宿主的数据通道由 VSP 驱动（storvsp.sys 等）经 VMBus 环处理，不经 winhv.sys；(c) 写方向（PostMessage/SignalEvent）是宿主→guest。即便未来发现某宿主组件把 guest 数据传进来，漏洞触发点也在那个宿主组件，不在本二进制的入口上。

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| 全部 29 个 WinHv* 导出（#14-#42） | 调用者只能是宿主内核组件（内核导出，无 IOCTL/设备/VMBus 门）；触发即需宿主内核代码执行 | 出范围条款 2（需宿主侧代码执行才能触发） |
| entry / DriverEntry / DllInitialize / DllUnload（#1-#4） | 宿主内核加载器在宿主 boot/卸载时调用；攻击者在 guest 无法触发 | 出范围条款 2（同上）；不跨 guest→host 边界 |
| WinHvpHypervisorDriverInitialization（#5） | 宿主 boot 时 IoCreateDriver 的初始化回调；空驱动对象，无设备/IRP 面 | 出范围条款 2 |
| WIL 特性回调 ×3 + record 钩子（#6-#8） | 由 ntos Rtl*Feature* 基础设施在宿主全局特性配置变化时调用；guest 不可控 | 出范围条款 2 |
| lookaside alloc/free 回调 ×2（#9-#10）、RtlGenericTable 回调 ×3（#11-#13） | 纯内部回调，仅在 winhv 自身 hypercall/overlay 表操作时触发，无外部入口 | 非入口（内部实现细节） |
| WinHvAllocateHostVisiblePages @ 1c0010888、WinHvFreeHostVisiblePages @ 1c00108b4（**非导出**内部辅助） | 无外部调用路径：仅被 `WinHvpEnableIsolation`（调用点 1c0001754/1c0001cbe 附近）与 `WinHvpCleanupIsolation`（1c0001a95 附近）调用。列出以防「静默丢弃」误判 | 非入口（内部辅助函数） |
| WinHvPostMessage / WinHvPostMessage2 / WinHvSignalEvent（#21-#23） | 数据方向为宿主→guest，且连接 ID 由宿主注册；guest 无跨分区投递门 | 出范围条款 2 |
| SynIC 读取/设置族：GetSintMessage(2)/GetSintEventFlags(2)/SetEndOfMessage(2)/SetSint(2)/SetSintOnCurrentProcessor(2)/ReconnectSynic（#28-#31、#33-#38） | 操作对象是宿主 root 分区自身的 SynIC 页/寄存器；winhv.sys 不解析任何 guest 控制的内容；guest→宿主数据通道在 VSP 驱动（VMBus），不在本模块 | 出范围条款 2 |
| WinHvEnable/DisablePartitionVtl、Enable/DisableVpVtl（#15-#18） | 宿主 VSM 管理；分区/VP/VTL 参数由宿主内核提供；属宿主管理员级操作 | 出范围条款 2 + 条款 8（宿主特权配置） |
| WinHvControlHypervisorIptTrace（#14） | 宿主调试/跟踪基础设施 | 出范围条款 2 |
| WinHvModifySparseGpaPageHostVisibility（#25） | 宿主自有内存的硬件隔离可见性管理（内存管理器调用） | 出范围条款 2 |

**本二进制没有一条入口落入 `$250K / $150K / $25K / $15K` 任何档位。**「⚠️ EoP 陷阱」不适用：没有任何入口的 impact 是 guest→host 代码执行（不存在 guest 输入面）。

---

## 完整性声明

- **函数总数：136**（Ghidra FunctionManager，全部完成定位与反编译，`decomp-all.txt`，0 个反编译失败）。
- **已覆盖的入口层**：
  - **导出：32/32 全列**（29 个 WinHv* + DriverEntry + DllInitialize + DllUnload），另有 PE 入口点 entry（1c0012010）——共 42 行入口清单。
  - **回调：9 个全列**（枚举方法：导入表注册 API `IoCreateDriver`/`RtlRegisterFeatureConfigurationChangeNotification`/`RtlRegisterFeatureUsageProvider`/`ExInitializeNPagedLookasideList`/`RtlInitializeGenericTable` + 对全部 136 函数做 data-xref 全量扫描，未发现其他「函数指针被存入数据段供外部调用」的模式——.pdata（1c000e0xx）/GFIDS（1c0013xxx）/导出表（1c0011xxx）引用已甄别排除）。
  - **IOCTL/IRP：0 个**——本组件不存在该层。证据：导入表无 `IoCreateDevice`/`IofCallDriver`/`IoCompleteRequest`；`WinHvpHypervisorDriverInitialization` 反编译仅保存 DRIVER_OBJECT 指针，MajorFunction 未赋值。
  - **消息类型/命令码：已全部提取**——hypercall 代码 11 个（0x0D、0x0E、0x0F、0x10、0x50、0x51、0x5C、0x5D、0x7E、0xDB、0xE9），VP/SynIC 寄存器名（0x90003 VpIndex、0x90004 ReferenceCount、0x90019、SINT0-15=0xA0000-0xA000F、SCONTROL=0xA0010、SIEFP=0xA0012、SIMP=0xA0013、EOM=0xA0014），另有 `ZwSetSystemInformation(class=0x5B)`（WinHvpSetHypervisorInformation@1c0001358，初始化连接 hypervisor）。已对照全部 13 个 hypercall 宏调用点（见「入口清单」证据列）。
  - **反序列化入口：0 个**——136 个函数名逐一核对，无 Save/Restore/Deserialize/FromBuffer 类函数。
- **未覆盖的部分：无。** `fothk` 节（可执行，RVA 0x5000）已检查：仅 2 个 JMP thunk（1c0005010→`_guard_dispatch_icall`@1c0004510、1c0005020→`memset`@1c00048c0），不含入口。SEV 隐藏原语 `_sev_vmgexit`/`_sev_pvalidate`/`_sev_rmpadjust`（1c00043d0-1c0004410）与 `WinHvpIsolated*` 系列为隔离（SEV-SNP/TDX）宿主上同一批导出的另一条执行路径，已并入对应导出行（#17/#19/#20/#22/#23/#25/#33/#37）而非单列——它们没有独立的外部调用门。
- **符号：已加载**（Ghidra 12 PDB Universal，`winhv.pdb` 与二进制同目录、已配对校验；136 个函数全部为真实符号名，无 FUN_xxxxxxxx 推断名）。
- **备注**：① 版本资源 FileVersion 为 `10.0.26100.4768`（.rsrc@1c00141d4），与任务目录名 `26100.34029` 不一致，按文件实际值记录。② 29 个导出的宿主侧调用点（hal/ntos 等）不在本工作区，未逐一确认——但这不影响分类结论：无论哪个宿主组件调用，guest 都不构成触发路径。③ hypercall 代码与公开 TLFS 的对照（0x5C=PostMessage、0x5D=SignalEvent、0x50/0x51=Get/SetVpRegisters、0x0D-0x10=Enable/Disable Partition/Vp Vtl、0x7E=RetargetDeviceInterrupt、0xDB=ModifySparseGpaPageHostVisibility）中，除 0xE9（未见于公开 TLFS）外全部吻合。
