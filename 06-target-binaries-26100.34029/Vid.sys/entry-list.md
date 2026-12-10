# Vid.sys 赏金入口清单（build 26100.34029，MSRC-WS2025-HVHost 实机文件）

- 目标文件：`Vid.sys`（SHA256 `F22A84B4C972D77E5BE689813FD4E617172AAC989DD012C494C8EACB51128847`，ImageBase `0x140000000`）
- 二进制类型判定：**KMDF 内核驱动（模型 1 变体）+ 第二设备对象 + 驱动级 Fast I/O + winhvr（WinHv）回调注册**。
  依据：Subsystem=Native；`DriverEntry@1400ca03c` 调用 `WdfDriverCreate`（经 `WdfFunctions_01015` 表，EvtDriverDeviceAdd=`VidDeviceAdd`）；**无导出目录**（pefile 实测 + Ghidra ExternalEntryPoint 仅 `entry@140011b30`）→ 不属于模型 2/3/4/5，全部入口在下方按「分发/IOCTL/回调/反序列化」四层枚举。
- 符号：`Vid.pdb` 已加载（Ghidra PDB Universal，真实符号名，下表地址可直接定位）。
- 分析方式：Ghidra 12.1.4 headless 全量分析（1863 函数）+ 自写脚本枚举（证据文件在 `work\`：sweep1.txt / driverentry.txt / stageA.txt / stageB.txt / findsyms.txt / stageC2.txt）。

## 入口清单

说明：
- 「guest 可达路径」均从攻击者=guest VM 内部视角描述。Vid.sys 的宿主侧调用方是 `vmwp.exe`（每个 VM 一个、以低权 VM 身份运行）与 `vmcompute.exe`，无需宿主管理员。
- IOCTL 全族为 `FILE_DEVICE_UNKNOWN (0x22)`，走两条并行分发：**Fast I/O**（仅 METHOD_NEITHER，`VidIoControlFast@14002cc30`，要求 `(code&3)==3`）与 **IRP 预处理**（`VidIoControlPreProcess@14002ea90`，按文件对象魔数 `"prtn"/"Exo "` 路由）。KMDF 默认队列回调 `VidIoControl@14001e440` 是恒返 `STATUS_NOT_SUPPORTED` 的存根（stageA.txt 实测），故 IRP 真实路径即预处理回调。
- 档位为「该入口潜在可触达的赔付线」，实际定档需阶段 2 漏洞判定；`$250K（潜在）` 表示该入口处理 guest 可控内容、位于宿主内核执行上下文（guest→宿主内核 EoP 类面；若实际仅内存泄露→$25K，仅非瞬时 DoS→$15K）。

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 1400ca03c | DriverEntry | 分发（驱动加载） | 宿主 PnP 加载驱动（VM 首次创建时） | 排除（宿主 PnP 触发，非 guest 可达） | driverentry.txt；INIT 段 |
| 2 | 140011b30 | entry（PE 入口→FxDriverEntryWorker→KMDF 绑定） | 分发 | 同上 | 排除（同上） | sweep1.txt EXTERNAL ENTRY |
| 3 | 140061ef0 | VidDeviceAdd（EvtDriverDeviceAdd：建 \Device\Vid、GUID_DEVICEINTERFACE_VID、IO 队列、FastIo、KmIf、Vsmm 层） | 回调（KMDF AddDevice） | 宿主 PnP | 排除（宿主 PnP 触发） | stageA.txt：`(WdfFunctions+0x268)(…,&GUID_DEVICEINTERFACE_VID)`、`VidKmIfCreate`、队列回调=`VidIoControl` |
| 4 | 14000edc0 | VidDriverUnload | 回调（unload） | 宿主卸载驱动 | 排除 | DriverEntry config |
| 5 | 14001df40 | VidFdoCleanup（EvtCleanupCallback） | 回调（KMDF） | 宿主设备移除 | 排除 | VidDeviceAdd @stageA |
| 6 | 140062df0 | VidDeviceQueryRemove（EvtDeviceQueryRemove） | 回调（KMDF PnP） | 宿主设备移除 | 排除 | VidDeviceAdd @stageA |
| 7 | 140031750 | VidDeviceSetPower（IRP_MJ_POWER(0x16) 预处理回调） | 回调（KMDF 电源） | 宿主电源转换 | 排除（宿主电源管理，非 guest 触发） | VidDeviceAdd @stageA：`(WdfFunctions+0x248)(…,VidDeviceSetPower,0x16)` |
| 8 | 14002cc30 | VidIoControlFast（FastIoDeviceControl 总路由：按文件对象魔数 `"prtn"`/`"Exo "` 分发） | IOCTL（Fast I/O 总入口） | vmwp.exe 对分区句柄 DeviceIoControl；guest 生命周期/内存/VP 操作驱动 vmwp 持续调用 | $250K（潜在；泄露→$25K，DoS→$15K） | DriverEntry：`DriverObject->FastIoDispatch=&VidFastIoDispatch(140052720)`，`FastIoDeviceControl(偏移0x50)=VidIoControlFast`；stageA 反编译 |
| 9 | 14001f160 | VsmmMemXferFastIoMdlWritePrepare（FastIoPrepareMdlWrite，\Device\VsmmMem 内存文件写入预处理） | 回调（Fast I/O MDL 写） | vmwp.exe 向 `\Device\VsmmMem` 句柄缓存写（写入内容=guest 内存页数据，服务 guest 内存访问/迁移） | $250K（潜在） | DriverEntry @1400ca138：`FastIo(0x90)=VsmmMemXferFastIoMdlWritePrepare` |
| 10 | 14001f0c0 | VsmmMemXferFastIoMdlWriteComplete（FastIoMdlWriteComplete） | 回调（Fast I/O MDL 写完成） | 同上（写完成回写 guest 内存 backing） | $250K（潜在） | DriverEntry @1400ca146：`FastIo(0x98)` |
| 11 | 14002ea90 | VidIoControlPreProcess（IRP_MJ_DEVICE_CONTROL(0x0e) 预处理（in-caller-context），自行完成 IRP；路由 Driver/Partition/Exo 分发） | IOCTL（IRP 路径总入口） | vmwp.exe 的 DeviceIoControl（FastIo 不接住的码全部回落此处） | $250K（潜在） | VidDeviceAdd：`(WdfFunctions+0x248)(…,VidIoControlPreProcess,0xe)`；stageA：路由至 VidIoControlDriver/VidIoControlPartition/VidExoIoControlDriver/VidExoIoControlPartition |
| 12 | 14001e440 | VidIoControl（KMDF 默认队列 EvtIoDeviceControl） | IOCTL（存根） | —（恒返 0xc00000bb，非真实面） | 排除（存根，恒 STATUS_NOT_SUPPORTED） | stageA.txt：仅 `WdfCompleteRequest(…,0xc00000bb)` |
| 13 | 140032b94 | VidIoControlDriver（驱动级 IOCTL switch，IRP 码族 0x2200xx 偶数） | IOCTL | vmwp.exe 打开 \Device\Vid 根句柄后调用（VM 级操作） | 见各码行（14–41） | stageA：case 常量逐条列出 |
| 14 | 0x220003 | VidPartitionIoctlPropertyGet | IOCTL（Fast 驱动级） | vmwp 查询分区属性（属性含 guest 拓扑等） | $25K（潜在信息面） | VidIoControlFastDriver@140023d20 case@2883 |
| 15 | 0x221197 | VidPartitionIoctlPropertySet | IOCTL（Fast 驱动级+分区级双入口） | vmwp 设置分区属性 | $15K（潜在 DoS） | VidIoControlFastDriver case@2961；VidIoControlFastPartition case@3731 |
| 16 | 0x22000b | WinHvQueryReferenceCounter | IOCTL | vmwp 查询 hypervisor 引用计数 | 排除（宿主编排查询，guest 不控内容） | VidIoControlFastDriver case@2897 |
| 17 | 0x22003b | HvlQueryActiveHypervisorProcessorCount | IOCTL | vmwp 查询 | 排除（同上） | VidIoControlFastDriver case@2912 |
| 18 | 0x22003f | WinHvGetLogicalProcessorRunTime | IOCTL | vmwp 查询 | $25K（潜在泄露） | VidIoControlFastDriver case@2925 |
| 19 | 0x22004b | VidStatisticsIoctlGetHvVpRuntime | IOCTL | vmwp 查询 VP 运行时 | $25K（潜在泄露） | VidIoControlFastDriver case@2944 |
| 20 | 0x221233 | VidPartitionIoctlFrequencyCapSet | IOCTL | vmwp 设频率上限 | $15K（潜在 DoS） | VidIoControlFastDriver case@2971 / FastPartition case@3921 |
| 21 | 0x221237 | VidPartitionIoctlResourcePrioritiesSet | IOCTL | vmwp 设资源优先级 | $15K（潜在 DoS） | VidIoControlFastDriver case@2982 / FastPartition case@3930 |
| 22 | 0x220004 | VidPartitionIoctlRestore（分区还原，双入口：驱动级+分区级） | IOCTL / 反序列化入口 | 宿主发起「还原 VM/检查点」时 vmwp 调用；解析的保存态含 guest 内存内容 | 疑似（触发需宿主还原操作；内容可被 guest 内存污染；篡改 .vmrs 文件本身需宿主权限出范围；$250K/$25K 潜在） | VidIoControlDriver case@4534 / VidIoControlPartition case@5354 |
| 23 | 0x22000c | VidHvStatsIoctlPageMapGlobal | IOCTL | vmwp 映射全局统计页（宿主计数器） | $25K（潜在泄露） | VidIoControlDriver case@4542 |
| 24 | 0x220010 | VidHvStatsIoctlPageMapRoot | IOCTL | 同上（root 分区统计） | $25K（潜在泄露） | VidIoControlDriver case@4614 |
| 25 | 0x220014 | VsmmNumaIoctlTopologyGet | IOCTL（含 Exo 驱动级复用） | vmwp 查询 NUMA 拓扑 | 排除（宿主拓扑只读） | VidIoControlDriver case@4557；VidExoIoControlDriver case@5898 |
| 26 | 0x220018 | VsmmNumaIoctlProcessorTopologyGet | IOCTL | 同上 | 排除（同上） | VidIoControlDriver case@4572 |
| 27 | 0x22001c | VidStatisticsIoctlDeviceDataMap | IOCTL | vmwp 映射设备数据页（VidClientBuffer 共享） | $25K（潜在泄露） | VidIoControlDriver case@4585 |
| 28 | 0x220020 | VsmmNumaIoctlNodeStatsMap | IOCTL | vmwp 映射节点统计 | $25K（潜在泄露） | VidIoControlDriver case@4600 |
| 29 | 0x220024 | VsmmMemReserveIoctlMemPartStatsMap | IOCTL | 同上（内存分区统计） | $25K（潜在泄露） | VidIoControlDriver case@4516 |
| 30 | 0x220028 | VidStatisticsIoctlDeviceDataUnMap | IOCTL | 取消映射 | 排除（配对操作） | VidIoControlDriver case@4683 |
| 31 | 0x22002c | VsmmNumaIoctlNodeStatsUnMap | IOCTL | 同上 | 排除（同上） | VidIoControlDriver case@4629 |
| 32 | 0x220030 | VsmmMemReserveIoctlMemPartStatsUnMap | IOCTL | 同上 | 排除（同上） | VidIoControlDriver case@4636 |
| 33 | 0x22004c | VidHvStatsIoctlPageUnmapGlobal | IOCTL | 同上 | 排除（配对操作） | VidIoControlDriver case@4643 |
| 34 | 0x220050 | VidHvStatsIoctlPageUnmapRoot | IOCTL | 同上 | 排除（同上） | VidIoControlDriver case@4650 |
| 35 | 0x220054 | VidInformationIoctlGetSystemInformation（含 Exo 变体 0x220054→VidInformationIoctlExoGetSystemInformation） | IOCTL | vmwp 读取 VID/hypervisor 系统信息 | $25K（潜在泄露） | VidIoControlDriver case@4659；VidExoIoControlDriver case@5926（handler @14006beec） |
| 36 | 0x220058 | VidInformationIoctlSetSystemInformation | IOCTL | vmwp 设置 hypervisor 系统信息（→WinHvSetSystemInformation） | 疑似（宿主编排输入；$15K 潜在） | VidIoControlDriver case@4675（handler @14006bf24） |
| 37 | 0x22005c | VsmmPhuIoctlFreePersistedData | IOCTL / 反序列化相关 | 释放持久化数据 | 疑似（KSR 持久化面，触发需宿主） | VidIoControlDriver case@4508 |
| 38 | 0x220060 | VsmmMemPartIoctlEnumerate | IOCTL | 枚举宿主内存分区 | 排除（宿主资源枚举） | VidIoControlDriver case@4357 |
| 39 | 0x220064 / 0x220068 | VsmmMemReserveIoctlPagesAdd / PagesRelease | IOCTL | vmwp 预留宿主页 | $15K（潜在 DoS；guest 内存增长压力可放大） | VidIoControlDriver case@4367/4376 |
| 40 | 0x22006c / 0x220074 | VsmmMemReserveIoctlIoSpacePagesAdd / Release | IOCTL | I/O 空间页预留 | $15K（潜在 DoS） | VidIoControlDriver case@4432/4420 |
| 41 | 0x220070 | VsmmMemReserveIoctlIoSpaceConvert | IOCTL | I/O 空间转换 | 排除（宿主资源转换） | VidIoControlDriver case@4386 |
| 42 | 0x220078 / 0x22007c | VsmmMemReserveIoctlTargetGet / TargetSet | IOCTL | 预留目标查询/设置 | 排除（宿主资源管理） | VidIoControlDriver case@4397/4348 |
| 43 | 0x220080–0x220098（0x220080/84/88/8c/98） | VidCpuGroupIoctlCreate/Delete/GetProperty/SetProperty/SetAffinity | IOCTL | 宿主 CPU 组管理（虚拟化宿主编排骨） | 排除（需宿主管理面操作，guest 不控输入） | VidIoControlDriver case@4444–4487 |
| 44 | 0x220090 / 0x220094 | VsmmCloneIoctlTemplateDetach / TemplateDestroyDetached | IOCTL / 反序列化相关 | 克隆模板管理 | 疑似（模板含 guest 内存内容） | VidIoControlDriver case@4471/4480 |
| 45 | 140033670 | VidIoControlPartition（分区级 IOCTL switch，IRP 码族 0x2210xx–0x2212xx） | IOCTL（分区级总入口） | vmwp.exe 持有 `"prtn"` 文件对象（打开 `\\.\Vid\<分区名>` 建立分区）后对分区句柄 DeviceIoControl；guest 运行期持续触发 | 见各码行（46–103） | stageA：case 逐条；入口路由 @VidIoControlPreProcess |
| 46 | 0x22100c | VidHvMemIoctlAdjustNestedTlbSize | IOCTL | vmwp 调整嵌套 TLB 尺寸（嵌套虚拟化配置） | $15K（潜在 DoS） | VidIoControlPartition case@5366（handler @140065e54） |
| 47 | 0x221014 / 0x221068 | VidPartitionIoctlAttach / Detach | IOCTL | 分区附加到调用进程地址空间（跨进程映射 guest 内存）/分离 | $250K（潜在；guest 内存跨进程映射面） | case@5369/5591 |
| 48 | 0x221018 | VidPartitionIoctlChangeLifeState | IOCTL | 分区生命周期切换（guest 启/停） | $15K（潜在 DoS） | case@5400 |
| 49 | 0x22101c | WinHvCheckForIoIntercept（分区级直调） | IOCTL | vmwp 轮询 IO 截获状态（guest I/O 触发） | $250K（潜在） | case@5380 |
| 50 | 0x221024 | VsmmCloneIoctlTemplateCreate | IOCTL / 反序列化 | 由现有 VM 内存建克隆模板（模板含 guest 内存） | 疑似（$250K/$25K 潜在） | case@5394 |
| 51 | 0x221028 | VsmmCloneIoctlTemplateDestroy | IOCTL | 销毁克隆模板 | 排除（宿主编排） | case@5352 |
| 52 | 0x22102c | VsmmMemoryBlockIoctlCreateDaxFileBacked | IOCTL / 反序列化 | 建 DAX 文件 backing 内存块（backing 文件内容进入 guest 地址空间） | 疑似（文件需宿主侧提供） | case@5422 |
| 53 | 0x221030 | VsmmCreateMemoryBlock | IOCTL | 建 guest 内存块（guest 物理内存核心创建面） | $250K（潜在） | case@5489 |
| 54 | 0x221034 | VsmmCreateMemoryBlockGpaRange | IOCTL | 建 GPA 范围映射 | $250K（潜在） | case@5437 |
| 55 | 0x221038 | VsmmCreateMmioGpaRange | IOCTL | 建 MMIO GPA 范围 | $250K（潜在） | case@5449 |
| 56 | 0x22103c | VidSynicPortCreateEntry | IOCTL | 建 SynIC 端口（guest SINT 事件通道；Exo 分发器亦回落此码） | $250K（潜在） | case@5461 |
| 57 | 0x221040 | VsmmVaGpaRangeIoctlCreate | IOCTL | 建 VA-backed GPA 范围 | $250K（潜在） | case@5477 |
| 58 | 0x221044 | VsmmCryptEncryptDecryptData | IOCTL | 分区内存加解密（密钥与 guest 内存内容） | $250K（潜在） | case@5335 |
| 59 | 0x221048 / 0x22104c / 0x221050 / 0x221054 | VsmmCryptGetSession / GetSecurityCookie / InitEncryptionKeys / PartitionKeysRelease | IOCTL | 分区加密会话/密钥管理 | $250K（潜在；密钥面） | case@5561/5577/5581/5585 |
| 60 | 0x221058 | VidHvMemIoctlDeposit | IOCTL | 向 hypervisor 存入 guest 内存 | $250K（潜在）/ $15K（潜在 DoS） | case@5601（handler @140065f38） |
| 61 | 0x22105f | VsmmDestroyGpaRange | IOCTL | 销毁 GPA 范围 | $15K（潜在 DoS） | VidIoControlFastPartition case@3524 |
| 62 | 0x221063 | VsmmDestroyMemoryBlock | IOCTL | 销毁内存块 | $15K（潜在 DoS） | VidIoControlFastPartition case@3537 |
| 63 | 0x221107 | VidVpLookup+VidMessageSlotTrySetBusy+VidVpRun 循环（VP 运行/消息等待 IOCTL）⭐ | IOCTL | **vmwp 的 VP 线程阻塞于此 IOCTL；guest VM-exit 即在本 IOCTL 的内核执行流中分发（VidVpRun→VidXSchedulerpVpRun→WinHvRunVpDispatchLoop→各拦截回调）**；guest 任何执行都驱动 | $250K（潜在）⭐核心面 | VidIoControlFastPartition case@3310：`VidVpRun(plVar21)` 循环 @14002433a；VidXSchedulerpVpRun@14002d0f0 调 WinHvRunVpDispatchLoop@14002d179 |
| 64 | 0x2211c7 | VidOpCtrl 等待/执行（分区操作控制：vmwp worker 等待并执行 VM 级操作） | IOCTL | 宿主编排操作（保存/还原/挂起）派发到 vmwp 线程 | 排除（宿主编排触发；操作来源非 guest） | VidIoControlFastPartition case@3398（VidOpCtrlStart@1400260a0 / VidOpCtrlInitialize@1400a8940） |
| 65 | 0x221067 | VidSynicPortRemoveEntry | IOCTL | 删 SynIC 端口 | $15K（潜在 DoS） | VidIoControlFastPartition case@3548 |
| 66 | 0x2210db | VidDispatchInterfaceHandleAndGetNext（分派接口消息等待/处理） | IOCTL / 消息类型 | vmwp 线程等待 guest I/O 端口等生成的消息（VidHandleIoPortIntercept 入队），可携带 guest 数据回内核处理（VidpDispatchInterfaceHandleMessage） | $250K（潜在） | VidIoControlFast case@2812；VidDispatchInterfaceHandleAndGetNext@1400067d8（消息缓冲区用户映射校验 @3106–3120） |
| 67 | 0x221077 | VsmmDmIoctlBalloon | IOCTL | **guest 动态内存**请求气球收缩（guest 驱动→VMBus→vmwp→此 IOCTL） | $250K（潜在；DoS 线同样现实） | VidIoControlFastPartition case@3557 |
| 68 | 0x221087 | VsmmDmIoctlHotAddUndo | IOCTL | 动态内存热插撤销 | $15K（潜在 DoS） | case@3579 |
| 69 | 0x22109c | VsmmDmIoctlUnBalloon | IOCTL | 动态内存气球回充 | $250K（潜在） | VidIoControlPartition case@5680 |
| 70 | 0x221080 | VsmmDmIoctlHotAdd | IOCTL | 动态内存热插 | $250K（潜在） | case@5544 |
| 71 | 0x221088 | VsmmDmIoctlMemoryBlockQueryTopology | IOCTL | 查询动态内存拓扑 | $25K（潜在泄露） | case@5524 |
| 72 | 0x221078 / 0x22107c | VsmmDmIoctlConsolidationEnable / Disable | IOCTL | 内存合并开关 | $15K（潜在 DoS） | case@5507/5512 |
| 73 | 0x22108c / 0x221090 / 0x221094 / 0x221098 / 0x2210a0 | VsmmDmSlpIoctlDisable/Query/Enable/WaitForDisable/WorkingSetModify | IOCTL | Slp（内存超分/稀疏层）管理，guest 内存压力驱动 | $250K（潜在）/ $15K（潜在 DoS） | case@5534/5322/5627/5631/5669 |
| 74 | 0x2210b7 | VsmmMemoryBlockIoctlFlushPageRange | IOCTL | 刷写 guest 内存页范围（内容=guest 数据落盘） | $250K（潜在） | VidIoControlFastPartition case@3588 |
| 75 | 0x2210bb / 0x2210ef / 0x221224 | VsmmPpmIoctlFlush / Create / PeerProcessSet（0x2211e3=Delete） | IOCTL | PPM（页池/性能管理）操作；0x2210ef/0x2211e3 为仅有的允许跨进程调用的码 | $25K（潜在泄露）/ 疑似（跨进程面） | FastPartition case@3601/3673；PreProcess 白名单 @4277 |
| 76 | 0x2210bf | VidHvMemIoctlMemoryBalanceGet | IOCTL | 内存余额查询 | $25K（潜在泄露） | case@3612 |
| 77 | 0x2210c3 | （返回分区 hypervisor 句柄） | IOCTL | 返回 `partition->0x51` 句柄给创建者 | 排除（仅返回句柄，无 guest 内容处理） | FastPartition case@3633 |
| 78 | 0x2210c4 | VidPartitionIoctlGetIsolationLuid | IOCTL | 查询分区隔离 LUID | $25K（潜在泄露） | VidIoControlPartition case@5726 |
| 79 | 0x2210cb / 0x2211a7 | VidVpIoctlStateGet / StateSet | IOCTL | **读/写 VP 寄存器状态**（内容=guest CPU 状态，经映射缓冲区；StateSet 含 VsmmSvcImportVpState 路径） | $250K（潜在）⭐ | FastPartition case@3643/3750；VidVpIoctlStateSet@1400b996c→VsmmSvcImportVpState@140095188 |
| 80 | 0x2210d0 / 0x2210d4 / 0x22122f | VsmmGpaAccessTrackingIoctlEnable/Disable / VsmmControlGpaAccessTracking | IOCTL | GPA 访问跟踪开关/控制（EPT 权限面） | $250K（潜在） | case@5694/5700/3895 |
| 81 | 0x2210dc | VidVpSyntheticMachineCheckEventInject | IOCTL | 向 guest 注入合成机器检查 | $15K（潜在 DoS）/ $250K（潜在） | case@5708 |
| 82 | 0x2210e0 | VsmmHwIsoIoctlInsertPages | IOCTL | 硬件隔离分区插页 | 疑似（HW 隔离特性面） | case@5613 |
| 83 | 0x2210e4 / 0x2211dc | VidHvStatsIoctlPageMapLocal / PageUnmapLocal | IOCTL | 映射/取消分区统计页（宿主计数器给 vmwp） | $25K（潜在泄露） | case@5745/5118 |
| 84 | 0x2210e8 | VidHypercallDoorbellIoctlMap | IOCTL | 映射 guest hypercall 门铃页（Exo 分发器亦回落） | $250K（潜在） | case@5799（handler @140066ff8） |
| 85 | 0x2210f0 | VidVpIoctlMapStatePage | IOCTL | 映射 VP 状态页（guest 寄存器状态页） | $250K（潜在） | case@5789 |
| 86 | 0x2210f4 / 0x221170 | VsmmWheaIoctlMarkPagePoisoned / ResetPoisonedPage | IOCTL | WHEA 坏页标记（宿主硬件错误面） | 排除（宿主硬件错误路径触发） | case@5757/4814 |
| 87 | 0x2210f8 | VsmmMemoryBlockIoctlQueryFaultClusterInfo | IOCTL | 查询故障簇信息 | $25K（潜在泄露） | case@5767 |
| 88 | 0x2210fc / 0x221100 | VsmmAllocateMemoryBlockReadWriteBuffers / Teardown | IOCTL | 建/拆 guest 内存读写缓冲 | $250K（潜在） | case@5776/5733 |
| 89 | 0x221104→(0x221108) | VidMessageSlotMap | IOCTL | 把内核消息槽缓冲映射进 vmwp（guest I/O 消息通道建立） | $250K（潜在） | case@5858（handler @1400c0760） |
| 90 | 0x22110c / 0x221110 | VsmmVsmOperationSetProtectionsPrepare / Teardown | IOCTL | VTL 保护批量操作准备 | $250K（潜在） | case@5818/5829 |
| 91 | 0x221114 | VidPartitionIoctlFriendlyNameSet | IOCTL | 设分区友好名（宿主字符串） | 排除（宿主侧输入） | case@5836 |
| 92 | 0x221118 / 0x22111c / 0x221120 | VsmmPhuIoctlBegin / Commit / End | IOCTL / 反序列化 | 持久化事务（KSR 保存） | 疑似（触发需宿主持久化操作） | case@5842/5847/5314 |
| 93 | 0x221124 / 0x221128 / 0x22112c | VsmmPhuIoctlOpenMemoryBlockFile / PersistGpaRange / PersistMemoryBlock | IOCTL / 反序列化 | 持久化 guest GPA/内存块到宿主文件 | 疑似（同上） | case@4888/4900/4955 |
| 94 | 0x221130 | VsmmVaGpaRangeIoctlPrefetchDirectMapRanges | IOCTL | 预取直接映射范围 | $15K（潜在 DoS） | case@4908 |
| 95 | 0x221134 | VidPartitionIoctlQueryInformation | IOCTL | 分区信息查询 | $25K（潜在泄露） | case@4920 |
| 96 | 0x221138 | VsmmVaGpaRangeIoctlQueryWorkingSetInfo | IOCTL | 工作集信息查询 | $25K（潜在泄露） | case@4944 |
| 97 | 0x221140 | VidHandlerIoctlApicEoiRegister | IOCTL / 回调注册 | vmwp 注册 guest APIC EOI 截获处理器（决定 guest 中断完成行为的宿主侧处理） | $250K（潜在） | case@4967（handler @1400be78c） |
| 98 | 0x221144 | VidHandlerIoctlCpuidRegister | IOCTL / 回调注册 | 注册 guest CPUID 截获处理器（CPUID 覆盖值送回 guest） | $250K（潜在） | case@4978（handler @1400653e0） |
| 99 | 0x221148 | VidHandlerIoctlExceptionRegister | IOCTL / 回调注册 | 注册 guest 异常截获处理器 | $250K（潜在） | case@4990（handler @1400654d0） |
| 100 | 0x22114c | VidHandlerIoctlHypervisorRestartRegister | IOCTL / 回调注册 | 注册 hypervisor 重启通知处理器 | $15K（潜在 DoS） | case@5003（handler @1400655c0） |
| 101 | 0x221150 | VidHandlerIoctlIoPortRegister | IOCTL / 回调注册 | 注册 guest I/O 端口截获处理器（端口范围+回调） | $250K（潜在）⭐ | case@5014（handler @1400c1030） |
| 102 | 0x221154 | VidHandlerIoctlMsrRegister | IOCTL / 回调注册 | 注册 guest MSR 截获处理器（MSR 地址表） | $250K（潜在）⭐ | case@5027（handler @1400656c4） |
| 103 | 0x221158 | VidHandlerIoctlTripleFaultRegister | IOCTL / 回调注册 | 注册 guest 三重故障处理器 | $250K（潜在） | case@5040（handler @1400657d0） |
| 104 | 0x22115c / 0x2211e4 | VidCpuidIoctlResultRegister / Unregister（另调 WinHvRegisterInterceptResult@140030814） | IOCTL / 回调注册 | 注册 CPUID 结果覆盖（结果送入 guest） | $250K（潜在） | case@4873/5128（handler @1400616a0/@140061770） |
| 105 | 0x2211e8 | VidHandlerIoctlUnregister | IOCTL | 注销截获处理器 | $15K（潜在 DoS） | case@5137 |
| 106 | 0x221168 | VsmmReservePages | IOCTL | 预留 guest 页 | $15K（潜在 DoS） | case@4860 |
| 107 | 0x221163 | VsmmReleasePages | IOCTL | 释放页 | $15K（潜在 DoS） | FastPartition case@3688 |
| 108 | 0x221174 | VidPartitionIoctlSave | IOCTL / 序列化 | 宿主发起保存时 vmwp 调用（内容=guest 内存） | 疑似（保存需宿主触发） | case@4825（handler @1400c0e2c） |
| 109 | 0x221178 / 0x22117c / 0x221180 | VidXSchedulerIoctlRestore / Save / Suspend | IOCTL / 反序列化+序列化 | X 调度器状态保存/还原/挂起 | 疑似（还原内容含 VP 状态）/ $15K（Suspend 潜在 DoS） | case@4836/4840/4849 |
| 110 | 0x221184 | （内联：设置分区标识 GUID/宿主句柄，`partition->0x6a8/6a9`） | IOCTL | vmwp 设置分区运行标识 | 排除（宿主编排；无 guest 内容解析） | case@4795–4806 |
| 111 | 0x22118b | VsmmSetMemoryBlockClientNotifications | IOCTL | 设置内存块客户通知 | $15K（潜在 DoS） | FastPartition case@3707 |
| 112 | 0x22118c / 0x221190 | VsmmMemoryBlockIoctlSetFlushAfterWrite / VsmmSetMemoryBlockNotificationQueue | IOCTL | 内存块写后刷/通知队列 | $15K（潜在 DoS） | case@4738/4745 |
| 113 | 0x22119b | VidSynicPortSetProperty | IOCTL | SynIC 端口属性 | $250K（潜在） | FastPartition case@3740 |
| 114 | 0x22119c | VidSetupMessageQueue | IOCTL | 建分派接口消息队列 | $15K（潜在 DoS） | case@4751（handler @14001082c） |
| 115 | 0x2211a0 | VidPartitionIoctlSetup | IOCTL | 分区 setup（VP 数/调度器配置；Exo 分发器唯一豁免码） | $250K（潜在） | case@4777（handler @1400c4eac；内部注册 VidExoVpInterceptIsrCallback@1400c6433、VsmmSvcPartitionSetup@1400c70d6） |
| 116 | 0x2211a8 | VsmmSgxIoctlResetMemoryBlocks | IOCTL | SGX 内存块重置 | 疑似（SGX 特性面） | case@4781 |
| 117 | 0x2211ac / 0x2211b8 | VidVpIoctlStart / Stop | IOCTL | 启动/停止 VP（启动即建立 guest→宿主执行通道） | $15K（潜在 DoS）/$250K（Start 潜在） | case@4789/5063 |
| 118 | 0x2211b0 / 0x2211b4 | VidStatisticsIoctlPartitionDataMap / UnMap | IOCTL | 分区数据页映射 | $25K（潜在泄露） | case@4723/5057 |
| 119 | 0x2211bc / 0x2211c0 | VidSuspendApply / VidSuspendClear | IOCTL | 分区挂起应用/清除 | $15K（潜在 DoS） | case@5070/5110 |
| 120 | 0x2211cc / 0x2211d4 | VidTriggerIoctlCreate / UpdateParameters（Destroy=0x2211d3） | IOCTL | 创建触发器（ExCreateDpcEvent 事件交给 vmwp；guest 事件触达） | $15K（潜在 DoS）/$250K（潜在） | case@5079/5094/3814 |
| 121 | 0x2211d8 | VidHvMemIoctlTrim | IOCTL | hypervisor 内存修剪 | $15K（潜在 DoS） | case@5054 |
| 122 | 0x221204 / 0x221208 | VsmmVsmIoctlGetPartitionConfig / SetPartitionConfig | IOCTL | VSM 分区配置读写 | $250K（潜在） | case@5260/5270 |
| 123 | 0x22120c / 0x221210 | VsmmVsmIoctlGetMemoryBlockProtections / SetMemoryBlockProtections | IOCTL | 内存块 VTL 保护读写 | $250K（潜在）⭐ | case@5299/5278 |
| 124 | 0x221214 | WinHvEnableVpVtl（分区级直调） | IOCTL | 启用 VP VTL（VSM 安全边界操作） | $250K（潜在）⭐ | case@5287 |
| 125 | 0x22106c / 0x221070 | VsmmVsmIoctlDisableVpVtl / DisablePartitionVtl | IOCTL | 禁用 VP/分区 VTL | $250K（潜在） | case@5551/5498 |
| 126 | 0x22121c / 0x22121b | VsmmVsmIoctlQueryProtectionsDirty / CheckGpaPageVtlAccess | IOCTL | VTL 保护脏查询/GPA VTL 访问检查 | $25K（潜在泄露） | case@5242/3859 |
| 127 | 0x221220 | VsmmVsmIoctlPrecommitMgmtVtlPageRange | IOCTL | 管理 VTL 页预提交 | $250K（潜在） | case@5234 |
| 128 | 0x221238 | VidPartitionIoctlPopulateCpuidInformation | IOCTL | 填充 CPUID 信息（结果进 guest） | $250K（潜在） | case@5215 |
| 129 | 0x22123c / 0x221240 | VidSnpPartitionIoctlRestore / Save | IOCTL / 反序列化+序列化 | AMD SEV-SNP 分区状态保存/还原（含 guest 加密状态） | 疑似（保存/还原需宿主触发；$250K/$25K 潜在） | case@5176/5206 |
| 130 | 0x221248 | VsmmMemoryBlockIoctlQueryInformation | IOCTL | 内存块信息查询 | $25K（潜在泄露） | case@5188 |
| 131 | 0x22113f / 0x2211ef | VsmmIoctlReadWriteMemoryBlockPageRange（读/写 guest 内存页范围）⭐ | IOCTL | vmwp 读写 guest 物理内存（内容=guest 数据；页面持有/映射在内核完成） | $250K（潜在）/ $25K（读方向泄露面）⭐ | FastPartition case@3442/3838（handler @1400284f8） |
| 132 | 0x22122b | VsmmIoctlReadWriteMappedMemoryBlockPageRange | IOCTL | 读写已映射内存块范围 | $250K（潜在） | FastPartition case@3882（handler @14009b494） |
| 133 | 0x2211cb | VsmmTranslateVirtualAddress | IOCTL | 翻译 guest VA（在挂接进程上下文内查页表） | $25K（潜在泄露） | FastPartition case@3762 |
| 134 | 0x2211d3 | VidTriggerIoctlDestroy | IOCTL | 销毁触发器 | $15K（潜在 DoS） | FastPartition case@3814；ExoFastIo 亦路由 |
| 135 | 0x2211e3 | VsmmPpmIoctlDelete | IOCTL | PPM 删除（跨进程白名单码） | $15K（潜在 DoS） | FastPartition case@3829 |
| 136 | 1400304b8 | VidExoIoControlPartition（Exo 分区级 IOCTL switch，码 0x2212xx + 回落 VidIoControlPartition） | IOCTL | Exo 轻量分区（hypervisor 调度型，WSL/Sandbox 类）由宿主 compute 进程驱动 | 见 137–144 | stageA case 逐条 |
| 137 | 0x221258 / 0x22125c | VsmmExoGpaRangeIoctlMap / Unmap | IOCTL | Exo GPA 映射/取消 | $250K（潜在） | case@5984/5992（handler @1400a43b4/@1400a3fe8） |
| 138 | 0x221260 | VsmmExoGpaRangeIoctlAccessTrackingControl | IOCTL | Exo GPA 访问跟踪 | $250K（潜在） | case@6008（handler @1400a5530） |
| 139 | 0x221268 / 0x22126c | WinHvGetVpState / WinHvSetVpState（分区级直调） | IOCTL | Exo VP 状态读/写（guest CPU 状态） | $250K（潜在）⭐ | case@5964/6024 |
| 140 | 0x221270 | VidExoVpIoctlCreate | IOCTL | 创建 Exo VP | $250K（潜在） | case@6034 |
| 141 | 0x221277 | VidExoVpIoctlDestroy（Fast 路径） | IOCTL | 销毁 Exo VP | $15K（潜在 DoS） | VidExoFastIoControlPartition case@4116 |
| 142 | 0x221278 | VidExoVpIoctlMap | IOCTL | Exo VP overlay/state 页映射 | $250K（潜在） | case@6043 |
| 143 | 0x22127c / 0x221280 | WinHvInstallIntercept / WinHvRegisterInterceptResult（分区级直调） | IOCTL / 回调注册 | 安装 guest 截获 / 注册截获结果（guest exit 处理方式） | $250K（潜在）⭐ | case@6054/6094 |
| 144 | 0x221284 / 0x221288 | VsmmExoGpaRangeIoctlPin / Unpin | IOCTL | Exo GPA 钉住/解钉 | $250K（潜在） | case@6064/6071（handler @14009a750/@14009a964） |
| 145 | 0x22128c / 0x221290 | VidExoBrokerIoctlSend / Receive | IOCTL / 消息 | Exo 代理消息通道（IRP 队列，宿主进程间中继） | 疑似（对端为宿主进程；guest 内容可能经此中继） | case@6078/6086（handler @140063f80/@140063d28；VidExoBrokerpIrpCancelRoutine@14000f1e0） |
| 146 | 0x221267 | VsmmExoPartitionIoctlAccessVaFault（Fast 路径） | IOCTL | Exo 分区 VA 缺页服务（宿主进程上下文解析 guest 派生 VA） | $250K（潜在） | VidExoFastIoControlPartition case@4085（handler @1400a6930） |
| 147 | 0x22116f | VidExoPartitionIoctlReset（Fast 路径；非 Exo 走 VidPartitionIoctlReset@140068518） | IOCTL | Exo 分区重置 | $15K（潜在 DoS） | VidExoFastIoControlPartition case@4104 |
| 148 | 14001d58c | VidExoIoControlDriver（Exo 驱动级 switch） | IOCTL | 同 136 | 排除（仅 0x220014 拓扑/0x220054 Exo 系统信息=只读查询） | stageA case@5898/5926 |
| 149 | 140025740 | VidExoFastIoControlPartition（Exo FastIo switch；0x221197/0x220003/0x221067/0x22119b/0x2211d3 回落普通分区 FastIo） | IOCTL | 同 136 | 见 141/146/147 | stageA case@4085–4123 |
| 150 | 14000a2f0 | VidExopIoControlPreProcess（Exo 预处理，直接转发 VidIoControlPreProcess） | IOCTL（预处理） | 同 11 | 同 11 | stageA：函数体仅 tail-call |
| 151 | 14001fa18 | VsmmMemXferpIoQueryInformationDispatch（\Device\VsmmMem IRP_MJ_QUERY_INFORMATION(0x05) 分发，FileStandard/…/0x22） | IOCTL | vmwp 对 VsmmMem 文件 QueryInformation（返回大小/属性） | 排除（仅返回固定大小属性，无 guest 内容） | stageA：minor 4/5/6/0x22 常量 |
| 152 | 14001fae0 | VsmmMemXferpIoQueryInformationPreProcess（IRP_MJ_QUERY_INFORMATION 预处理回调） | IOCTL（预处理） | 同上 | 排除（同上） | VsmmMemXferDeviceCreate @stageA：`(WdfFunctions+0x248)(…,cb,5)` |
| 153 | 140031a90 | VsmmMemXferpIoWritePreProcess（IRP_MJ_WRITE(0x04) 预处理回调） | IOCTL / 反序列化 | vmwp 向 VsmmMem 文件写入（写入内容进入 guest 内存 backing） | $250K（潜在） | VsmmMemXferDeviceCreate：`(WdfFunctions+0x248)(…,cb,4)` |
| 154 | 14001f690 / 14001f5d0 / 14001f540 | VsmmMemXferpFileCreate / FileClose / FileCleanup（\Device\VsmmMem 文件回调） | 回调（KMDF 文件） | vmwp 打开 `\\.\Vsm\<分区>` 内存通道（VidPartitionNameParse 解析分区名@14001f861） | 排除（打开/关闭由宿主进程发起） | findsyms.txt xref：VsmmMemXferDeviceCreate@140076c42+ |
| 155 | 14000dfd0 / 14000ae70 / 14000a8e0 | VidFileCreate（EvtFileCreate）→ VidFileObjectCreate@140008d50（解析 `\\.\Vid\<分区名>`、VidPartitionCreate@140009070/VidPartitionAttach@140010a28）/ VidFileClose / VidFileCleanup（Exo doorbell 拆除 VidHypercallDoorbellTeardown@1400672d4） | 回调（KMDF 文件） | 宿主进程打开/关闭设备句柄；VM 创建/销毁生命周期 | 排除（触发需宿主进程 open/close；后续 IOCTL 面已单列） | VidDeviceAdd：EvtFileCreate/Close/Cleanup=config；stageA VidFileObjectCreate 全文 |
| 156 | 14002f9f0 | VidXSchedulerpSchedulerNotificationRoutine（WinHvSetSchedulerNotificationRoutine 注册）⭐ | 回调（hypervisor 调度通知） | guest VP 调度事件（让出/唤醒，guest 执行直接驱动）；内部分派 VidXSchedulerpHandleGuestRequestedNotification / 扩展表回调 | $250K（潜在）⭐ | VidXSchedulerSetup@14006b380：`WinHvSetSchedulerNotificationRoutine(VidXSchedulerpSchedulerNotificationRoutine)` @14006b412；findsyms：xref@14006b404 |
| 157 | 140004190 | VidInterceptIsrCallback（WinHvSetInterceptRoutine 注册的分区截获 ISR）⭐ | 回调（hypervisor 截获 ISR） | **guest VM-exit 直接进入**（持久化/镜像分区）；分派 VidHandlePartitionInsufficientMemoryIntercept / 重启通知 / 每-VP VidInterceptPreprocess+DPC | $250K（潜在）⭐核心 | VsmmPhuStoreHvPartitionRestore@1400c391c：`WinHvSetInterceptRoutine(…,VidInterceptIsrCallback,…)` @1400c3d06 |
| 158 | 140004290 | VidInterceptPreprocess（每-VP 截获预处理）⭐ | 回调（截获分发） | guest VM-exit → VP 内核线程/ISR | $250K（潜在）⭐ | VidInterceptIsrCallback @14002354 |
| 159 | 140004550 | VidInterceptProcess（每-VP 截获主处理，含 WinHvSetVpRegisters 回写）⭐ | 回调（截获分发） | guest VM-exit 在 Vid VP 内核线程（#163/#164）上处理 | $250K（潜在）⭐ | VidVppInterceptThreadRoutine@14001e4d0 / VidXSchedulerpVpRun@14002d0f0 调用；间接分派 `(*(code*)vp[0x2b])` |
| 160 | 140010280 | VidInterceptDpcRoutine（每-VP 截获 DPC） | 回调（DPC） | 截获延迟处理（VidVppInitialize 注册 KeInitializeDpc@1400bdf9b） | $250K（潜在） | findsyms xref |
| 161 | 14000c498 | VidHandlePartitionInsufficientMemoryIntercept | 回调（截获处理） | guest 触发分区内存不足截获 | $250K（潜在）/ $15K（DoS） | VidInterceptIsrCallback case@14002327 |
| 162 | （见 findsyms：VidHandleHypervisorRestartCompletionNotification，xref VidInterceptIsrCallback case@14002350） | VidHandleHypervisorRestartCompletionNotification | 回调（截获处理） | hypervisor 重启完成通知 | $15K（潜在 DoS） | VidInterceptIsrCallback @14002350 |
| 163 | 14001e4d0 | VidVppInterceptThreadRoutine（经典模式每-VP 截获内核线程主体，VidThreadCreate 创建）⭐ | 回调（系统线程） | guest 持续执行 → 本线程循环 VidInterceptProcess | $250K（潜在）⭐ | VidVppInterceptThreadSetup@1400ba348：`VidThreadCreate(VidVppInterceptThreadRoutine…)` @1400ba392 |
| 164 | 14002de70 | VidXSchedulerVpThreadStartRoutine（X 调度器模式 VP 线程主体，调 WinHvRunVpDispatchLoop）⭐ | 回调（系统线程） | 同上（X 调度器模式） | $250K（潜在）⭐ | VidVppInterceptThreadSetup 分派 @1400ba392；WinHvRunVpDispatchLoop 调用 @14002e018 |
| 165 | 140003480 | VidHandleIoPortIntercept（guest I/O 端口截获处理）⭐ | 回调（截获处理） | guest 执行 IN/OUT 指令命中注册端口 → 本函数组包入分派接口 | $250K（潜在）⭐ | VidInterceptPreprocess 分派；stageB 全文（消息打包 @14002843–2867） |
| 166 | 14000df60 | VidPendedIoPortCallback | 回调（截获延迟） | 挂起 I/O 端口完成回调 | $250K（潜在） | 函数表/函数名+xref（sweep1） |
| 167 | 14000de80 | VidHandleMsrIntercept（guest MSR 截获）⭐ | 回调（截获处理） | guest RDMSR/WRMSR 命中注册 MSR → VidMsrReturnCallbackProc@14000de00 / VidMsrAccessDeferCompletion@14000dd30 | $250K（潜在）⭐ | VidInterceptPreprocess 分派；VidHandlerTableLookup@14001e3a0 |
| 168 | 1400617f0 | VidHandleCpuidIntercept（guest CPUID 截获）⭐ | 回调（截获处理） | guest CPUID → 覆盖值（VidCpuidInterceptReturnCallback@14000c3a0 回写） | $250K（潜在） | 同上 |
| 169 | 140003380 | VidHandleApicEoiIntercept（+VidApicEoiDeferCompletion@1400033a8） | 回调（截获处理） | guest APIC EOI | $250K（潜在） | 同上 |
| 170 | 1400115b0 | VidHandleExceptionIntercept（+VidExceptionInterceptReturnCallback@140011570） | 回调（截获处理） | guest 异常 | $250K（潜在） | 同上 |
| 171 | 1400116e0 | VidHandleSynicEventIntercept | 回调（截获处理） | guest SynIC 事件截获 | $250K（潜在） | 同上 |
| 172 | 140011750 | VidHandleTripleFaultIntercept | 回调（截获处理） | guest 三重故障 | $250K（潜在） | 同上 |
| 173 | 14006aba0 | VidHandleRegisterIntercept | 回调（截获处理） | guest 寄存器访问截获 | $250K（潜在） | 同上 |
| 174 | 14006ac30 | VidHandleSevCtrlRegIntercept（→VidSnpHandleSevControlRegisterIntercept@14000dbfc） | 回调（截获处理） | SEV-ES/SNP 控制寄存器截获（AMD SEV guest） | $250K（潜在） | xref@14006ac66 |
| 175 | 14006aca0 | VidHandleSnpGuestRequestIntercept（→VsmmSnpHandleGuestRequest@14001669c）⭐ | 回调（截获处理） | **guest 主动发起 SNP_GUEST_REQUEST**（平台/扩展请求，guest 可控命令码） | $250K（潜在）⭐ | xref@14006acbe |
| 176 | 140061960 | VidHandleHaltIntercept | 回调（截获处理） | guest HLT | $15K（潜在 DoS） | VidInterceptPreprocess 分派 |
| 177 | 1400619b0 | VidHandleInterruptionDeliverableIntercept | 回调（截获处理） | guest 中断可投递通知 | $250K（潜在） | 同上 |
| 178 | 140026220 | VsmmHandleMemoryIntercept⭐ | 回调（截获处理） | guest 访问被跟踪/锁定页触发内存截获（EPT violation，guest 可控地址） | $250K（潜在）⭐ | VidInterceptPreprocess 分派；stageB 全文（VsmmMbp 锁定/提交链） |
| 179 | 140021290 | VsmmHandleMmioIntercept（+VidMmioCallback@140011870 / VidMmioDeferCompletion@140011900）⭐ | 回调（截获处理） | guest MMIO 访问截获 | $250K（潜在）⭐ | 同上 |
| 180 | 140021130 | VsmmHandleGpaAttributeIntercept | 回调（截获处理） | GPA 属性截获 | $250K（潜在） | 同上 |
| 181 | 140078da0 | VsmmVsmHandleEnablePartitionVtlIntercept | 回调（截获处理） | guest/宿主启用 VTL 截获（VSM 边界） | $250K（潜在） | 同上 |
| 182 | 1400a9d50 | VsmmVsmModifyVtlProtectionMaskHypercallIntercept（handler VidExtHypercallHandlerModifyVtlProtectionMask@1400aa060，表引用@140037090） | 回调（hypercall 截获） | guest hypercall 修改 VTL 保护掩码 | $250K（潜在）⭐ | stageB 全文；findsyms 表引用 |
| 183 | 140013fa0 | VsmmDmSlpCompleteIntercept | 回调（截获完成） | 动态内存/超分相关截获完成 | $250K（潜在） | VidCompleteIntercept 链 |
| 184 | 14006066c | VsmmSvcCompleteIntercept（→VsmmSvcpExecuteFastSimpleCall@14001dc54） | 回调（截获完成） | SVC（安全虚拟容器/service 分区）截获完成 | $250K（潜在）/ 疑似 | VidCompleteInterceptViaSvc@14000ccb4 |
| 185 | 140006ff0 | VidExtHypercallHandleIntercept⭐ | 回调（guest hypercall 截获）⭐ | **guest 执行 vmcall，命中 VID 接管的 hypercall 码** → 查表分派 | $250K（潜在）⭐核心 | stageB 全文：HplDispatchSlow/FastHypercall |
| 186 | 140007240 / 140007618 | HplDispatchSlowHypercall / HplDispatchFastHypercall（hypercall 参数校验+缓冲映射 HplextMapHypercallBuffers@1400ab21c） | 回调（hypercall 分派） | 同上 | $250K（潜在）⭐ | VidExtHypercallHandleIntercept @1400070a0/140007160 |
| 187 | 140060ba4 / 1400b6b2c | HplextDispatchSimpleHypercall / HplextDispatchRepHypercall（经表间接调用 `(*(code*)*entry)(…)`） | 回调（hypercall 执行） | 同上 | $250K（潜在）⭐ | xref：HplDispatch* @140007561/140007740/1400073de/140007775 |
| 188 | 0x000C → 140065300 | 表项@140037098+0x00/0x10：VidExtHypercallHandlerSetVpRegisters | 命令码（guest hypercall 0x000C） | guest hypercall 设置 VP 寄存器（ enlighten 路径） | $250K（潜在） | stageC2 表转储：code u16@140037098=0x000c，handler@1400370a8 |
| 189 | 0x0051 → 140065170 | 表项@1400370b0：VidExtHypercallHandlerQueryNumaDistance | 命令码（guest hypercall 0x0051） | guest 查询 NUMA 距离 | $25K（潜在泄露） | 表@1400370c0 |
| 190 | 0x0078 / 0x0112 → 14000fdf0 | 表项@1400370c8/1400370e0：VidExtHypercallHandlerPinGpaPageRanges | 命令码（guest hypercall 0x0078/0x0112） | guest 钉住 GPA 页范围（当前实现仅回 0x1010 占位） | $15K（潜在 DoS；实现为占位） | 表@1400370d8/1400370f0 |
| 191 | 0x0113 → 1400653b0 | 表项@1400370f8：VidExtHypercallHandlerUnimplemented | 命令码 | 未实现占位 | 排除（恒返回未实现） | 表@140037108 |
| 192 | 0x8000–0x8006（扩展表@140037110，7 项） | Unimplemented@1400653b0 / QueryCapabilities@140065090 / GetBootZeroedMemory@140065040 / MemoryHeatHintSync@1400aa6f0 / EpfSetup@1400c3e50 / SchedulerAssistSetup@1400652b0 / MemoryHeatHintAsync@1400aa260 | 命令码（guest HvExtCall 扩展 hypercall） | guest 扩展 hypercall：能力查询、启动清零内存获取、内存热度提示（guest 主动报告页热度）、EPF 建立、调度辅助建立（→VidXSchedulerVpEnlightenmentSetup@1400bb25c→WinHvSetSchedulerAssistData/ConfigureSchedulerAssistNotifications） | $250K（潜在）/ $25K（查询类）⭐ | stageC2 表转储：ID u16 0x8000–0x8006 @140037118–1400371a8，handler 依次 @140037110–1400371a0 |
| 193 | 14000f2e0 | VidExoVpInterceptIsrCallback（Exo VP 截获 ISR，VidPartitionIoctlSetup 注册@1400c6433）⭐ | 回调（hypervisor 截获 ISR） | Exo 分区 guest VM-exit 直接进入；入队 VidExoVppInterceptDpcRoutine@14000f400 | $250K（潜在）⭐ | findsyms xref；stageC2 全文（KeInsertQueueDpc） |
| 194 | 14000f400 | VidExoVppInterceptDpcRoutine（Exo VP 截获 DPC，VidExoVppCreate 注册@1400c4cbb） | 回调（DPC） | Exo guest exit 延迟处理 | $250K（潜在） | findsyms xref |
| 195 | 140008840 | VidSynicPortpIsr（WinHvSetSyntheticInterruptHandler 注册的 SynIC SINT ISR）⭐ | 回调（hypervisor 合成中断） | **guest 向 SynIC 端口发事件（SINT）→ 宿主内核 ISR** | $250K（潜在）⭐ | VidSynicPortInitialize@14006a22c：`WinHvSetSyntheticInterruptHandler(sint,VidSynicPortpIsr,…)` @14006a2e0 |
| 196 | 140008020 | VidSynicPortpSignalEvents（SynIC 事件信号 DPC，@14006a295 注册） | 回调（DPC） | 同上的 DPC 后半段（事件投递给 KmIf 客户回调 partition+0x3970，VidKmIfRegisterSynicEventCallback@140067990） | $250K（潜在） | findsyms xref |
| 197 | 140010240 | VidInsufficientMemoryDpcRoutine（VidPartitionInitialize 注册@14000949c；worker=VidInsufficientMemoryWorkerRoutine@140067520） | 回调（DPC） | 分区内存不足截获的 DPC/工作项 | $250K（潜在）/ $15K（DoS） | findsyms xref |
| 198 | 1400bef70 / 140010100 | VidHvMemLowMemPolicyCallback / …Remote（WinHvSetLowMemoryPolicyRoutine 注册@1400c3d23） | 回调（低内存策略） | 宿主低内存回收策略；guest 可通过动态内存/气球放大内存压力间接触发 | 疑似（触发条件在宿主内存子系统；$250K/$15K 潜在） | VsmmPhuStoreHvPartitionRestore @1400c3d23 |
| 199 | 140011480 | VidTriggerpDpcRoutine（VidTriggerIoctlCreate 注册@14006a745，配 ExCreateDpcEvent） | 回调（DPC） | 触发器到期/事件（vmwp 触发器机制） | $15K（潜在 DoS） | findsyms xref |
| 200 | 14000ed00 | VidpDispatchInterfaceSignalDpc（VidDispatchInterfaceInitialize 注册@14000ab12） | 回调（DPC） | 分派接口消息信号 | $250K（潜在） | findsyms xref |
| 201 | 140031450 / 140031a5c | VidpMessageSlotEventSignalDpc / …Internal（VidMessageSlotInitialize 注册@14005f871） | 回调（DPC） | 消息槽事件信号 | $250K（潜在） | findsyms xref |
| 202 | 140023cf0 | VidRefCounterpDpc（VidRefCounterInitialize 注册@1400a87cc） | 回调（DPC） | 引用计数排空信号 | 排除（内部同步） | findsyms xref |
| 203 | 140032590 | VidpOpCtrlDrainedDpc（VidOpCtrlInitialize 注册@1400a8962） | 回调（DPC） | 操作控制排空 | 排除（内部同步） | findsyms xref |
| 204 | 140013610 | VsmmPhuStorepMirroringNotificationDpcRoutine（VsmmPhuStorepHvPartitionMirrorPrep 注册@140081e71） | 回调（DPC） | 持久化镜像通知 | 疑似（KSR 持久化面） | findsyms xref |
| 205 | 14000f340 | VidExoVppDeleteDpcRoutine | 回调（DPC） | Exo VP 删除延迟 | 排除（内部清理） | sweep1 函数名 |
| 206 | 140005030 / 1400056b0 | VidGenericInterceptReturnCallback / VidCompleteInterceptReturnCallback（+VidCompleteInterceptHead/Tail/WithData/ViaSvc） | 回调（截获返回） | 截获处理完成回写 guest 状态 | $250K（潜在） | VidInterceptProcess/Preprocess 调用链 |
| 207 | 14000c3a0 / 14000de00 / 140011570 | VidCpuidInterceptReturnCallback / VidMsrReturnCallbackProc / VidExceptionInterceptReturnCallback | 回调（截获返回） | CPUID/MSR/异常结果回写 guest | $250K（潜在） | 各 Handle*Intercept 引用 |
| 208 | 140034cb0 / 1400c0a70 / 1400ba6dc | VidThreadPoolpThreadRoutine / VidParallelpWorkerThreadRoutine / VidThreadCreate（线程工厂） | 回调（系统线程） | 内部并行 worker（guest 内存操作并行化） | 排除（内部 worker，入口为上列 IOCTL/截获） | VidThreadCreate xref（stageB） |
| 209 | 140020200 / 140020210 | VsmmPhuStorepHvPartitionInactiveInterceptRoutine / InactiveLowMemoryPolicyRoutine（还原/拆卸窗口期注册，VsmmPhuStoreHvPartitionRestore/Teardown@14007e8d1/14007e8ea） | 回调（占位 stub，命中即 bugcheck） | 持久化分区在还原前/拆卸后的截获窗口 | $15K（潜在 DoS；触发即 KeBugCheck） | stageB：两函数体为 `int 2c`（bugcheck）占位 |
| 210 | 14005f2ac / 1400c19d8 / 1400c1d10 | VidSaveRestorepReadFromStream / VidSaveRestoreGetPartitionState / SetPartitionState（+VidSaveRestorepGet/Set* 族 @140069820–140069e00） | 反序列化入口 | 保存/还原分区状态流（.vmrs 状态段组装/解析） | 疑似（触发需宿主保存/还原；流内容含 guest 状态） | sweep1 函数名+调用链（VidPartitionIoctlSave/Restore） |
| 211 | 1400849dc | VsmmPhuStorepSerializationContextInitializeFromBuffer | 反序列化入口 | 从缓冲区初始化持久化反序列化上下文（KSR 还原） | 疑似（同上） | sweep1 |
| 212 | 140080350 | VsmmPhuStorePartitionDeserialize（及 VsmmPhuStorep{Object@140082e28,Item@1400821f0,MemoryBlock@140082534,Partition@140083260,VidPartition@140084ab4,GpaRange@14008139c,HvPartition@140081890}Deserialize 全族） | 反序列化入口 | KSR/持久化还原：解析持久化分区对象图 | 疑似（同上） | sweep1 函数族 |
| 213 | 140071578 / 1400c391c | VsmmPhuPartitionRestore / VsmmPhuStoreHvPartitionRestore | 反序列化入口 | 持久化分区还原总入口（还原后注册截获/低内存回调 #157/#198） | 疑似（同上） | stageB 全文 |
| 214 | 140098270 / 140096a8c / 140097480 / 1400989e0 / 1400990dc / 14008f338 | VsmmKsrVidGlobalStateRestore / KsrBackingMemoryRestore / KsrMemoryBlockRestore / KsrpMemoryBlockPagesRestore / KsrpMemoryRestore / WheaBadPageStateKsrRestore | 反序列化入口 | KSR（宿主重启后 VM 内存恢复）从持久化介质恢复 guest 内存 | 疑似（宿主启动期触发；内容含 guest 内存） | sweep1 |
| 215 | 1400731a4 / 14007421c / 14008a198 / 14008c5c0 | VsmmMemPartRestore / VsmmMemPartSetupViaRestore / VsmmMemReservepIoSpaceRestore / …SetupViaRestoreWorkItemRoutine | 反序列化入口 | 内存分区/IO 空间还原 | 疑似（同上） | sweep1 |
| 216 | 1400a3554 | VsmmPhysicalBufferSetupRestore（+PhysicalBufferPersist@1400a3274/Unpersist@1400a39c8） | 反序列化入口 | 物理缓冲（guest 页框列表）还原/持久化 | 疑似（同上） | sweep1 |
| 217 | 1400688b8 / 140064fac / 140076628 / 1400bb104 / 140067a80 / 140067b30 | VidPartitionIoctlRestore / VidSnpPartitionIoctlRestore / VsmmEpfIoctlRestore / VidXSchedulerIoctlRestore / VidKmIfRestoreMb / VidKmIfRestoreMbGpaRange | 反序列化入口（IOCTL 触发） | 各子层还原入口（分区/SNP/EPF/调度器/内存块） | 疑似（同上） | IOCTL case（#22/#129/#109）+ sweep1 |
| 218 | 140008470 | VmCompressUnpack（+VmCompressParseZeroAndNonZeroRanges@140008270） | 反序列化入口 | 解压 guest 内存压缩流（保存/克隆/还原链路；流格式 guest 内存内容派生） | 疑似（$250K/$25K 潜在） | sweep1；调用链=保存/还原/克隆 |
| 219 | 14000b18c 段（原写 140012af8，那是 VidMessagePoolFree；2026-12-10 用 Ghidra 核对后改正） | VmCompressPack（压缩方向） | 序列化 | 保存方向 | 排除（保存由宿主触发） | sweep1 |
| 220 | 1400ba348 | VidVppInterceptThreadSetup（为每个 VP 创建内核截获线程） | 回调（线程工厂） | VpStart（0x2211ac）后执行 | 排除（内部；实际入口=线程主体 #163/#164） | stageB 全文 |
| 221 | 14002d0f0 / 14002e700 | VidXSchedulerpVpRun / VidXSchedulerVpRun | 回调（VP 运行环） | guest 执行 → WinHvRunVpDispatchLoop @14002d179 | 排除（内部；入口=IOCTL #63/线程 #164） | stageB |
| 222 | 140008d50 | VidFileObjectCreate（分区文件对象建立，见 #155） | 回调 | 同 #155 | 排除（同 #155） | 同 #155 |
| 223 | 14005e944 等 | VidVpDelete / VidVpTeardown@1400c7648 / VidPartitionTeardown@14000e0cc / VidPartitionCleanup@14000e004 / VidPartitionClose@14000c0a8 | 生命周期内部 | 分区/VP 拆卸（IOCTL/文件关闭触发） | 排除（内部生命周期，入口已列） | sweep1 |

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| VidCpuGroupIoctl*（0x220080–0x220098） | 宿主 CPU 组管理面，输入完全由宿主编排（vmcompute/HCS）提供，guest 不能控制 | 算入口条件 2（不构成 guest 可控的跨边界输入面） |
| VsmmMemReserveIoctl* 目标/页预留（0x220064–0x22007c） | 宿主内存预留资源管理 | 同上；未达 Critical/Important 路径未证实 |
| VsmmNumaIoctlTopologyGet/ProcessorTopologyGet（0x220014/0x220018、Exo 0x220014） | 宿主拓扑只读查询 | 第 2 条精神（无 guest 影响面） |
| VidInformationIoctlExoGetSystemInformation（0x220054 Exo） | 只读系统信息 | 同上 |
| VidPartitionIoctlFriendlyNameSet（0x221114）、分区标识设置（0x221184） | 输入为宿主侧字符串/句柄，无 guest 内容解析 | 算入口条件 2 |
| VidStatisticsIoctlDeviceDataUnMap、各 Stats/PageUnmap 配对取消码（0x220028/0x22002c/0x220030/0x22004c/0x220050、0x2211b4、0x2211dc 卸载向） | 配对操作的取消半边，无独立攻击面 | —（不构成独立入口） |
| 0x2210c3（返回 hypervisor 分区句柄）、VsmmMemXferpIoQueryInformation*（#151/#152） | 仅向创建者进程返回内核已持有的句柄/固定属性 | 算入口条件 2 |
| VidExoBrokerIoctlSend/Receive（0x22128c/0x221290） | 对端为宿主进程的 IRP 队列中继（宿主进程间通道）——标注为「疑似」保留在主表，若阶段 2 证实对端不含 guest 派生内容则按本行排除 | 出范围第 2 条（需宿主侧进程参与触发） |
| 保存/还原/反序列化族（#22、#52、#108–#109、#129、#210–#219、VidSaveRestorepSetHypervisorState 表@140037080） | 触发需宿主发起保存/还原/宿主重启（KSR）；篡改保存态文件（.vmrs/.vmcx）需宿主文件访问权限 | 出范围第 2 条 + MSRC FAQ「Saved State 篡改需宿主权限」；保留为「疑似」以待阶段 2 用 guest 内存内容路径反驳 |
| VidKmIf 内核接口表（GUID_VID_VSMM_INTERFACE，VidKmIfCreate@140067568：VidKmIfCreateMbGpaRange@1400bf900、VidKmIfDestroyMb@1400af640、VidKmIfSetMbClientNotifications@140067c00、VidKmIfSetMbClientContext@1400b90b0、VidKmIfGpaLockAcquire@14002e9d0/Release@14002d5c0/Cancel@1400678a0/GetRequestSize@1400678e0、VidKmIfGetNumaNodeMap@140067770、VidKmIfGetVaBackingProcess@140067850、VidKmIfGetPartitionInformation@1400c3d70、VidKmIfCreateMbSpecifyParentGpas@1400b49c0、VidKmIfInterfaceReference@1400678f0/Dereference@1400c0bf0、VidKmIfpEvtProcessQueryInterfaceRequest@1400c14a0、VsmmVaGpaRangeKmifCreate、VsmmPhuKmifItem{Register@?,Unregister,Lookup,MarkReady,MarkUnready,GetData,SetData}、VsmmPhuKmifPersistGpaRange/PersistMemoryBlock、VidKmIfRegisterSynicEventCallback@140067990、VidKmifDdaReference/Dereference） | 仅宿主内核驱动（WdfQueryInterface，GUID_VID_VSMM_INTERFACE）可调用；攻击者需宿主内核代码执行才能触达 | 出范围第 2 条（需宿主侧代码执行） |
| ExRegisterExtension 扩展（gVsmmNtSlatIf@140052680，函数表 VsmmNtSlatDriverFunctionTable@140037200：VsmmNtSlatpSpeculativeFault@1400bb620、VsmmNtSlatpAddressSpaceCleanNotify@140095170；注册于 VidDeviceAddVsmmLayerSetup@1400628be） | 内核扩展仅供宿主内核组件（SLAT/VA-back 内存消费者）调用 | 出范围第 2 条 |
| VsmmClonepTableProcessNotifyRoutine@1400b8050（PsSetCreateProcessNotifyRoutine，注册于 VsmmCloneIoctlTemplateDetach@14007cc5f） | 宿主进程创建通知 | 出范围第 2 条（宿主本地事件） |
| VsmmNumapPhysicalMemoryChangeWnfCallback@14006d4f0（ExSubscribeWnfStateChange，WNF_MM_PHYSICAL_MEMORY_CHANGE，VsmmNumaTopologySetup@14006c901） | 宿主 WNF 内存变化通知 | 出范围第 2 条 |
| VsmmKsrDevicePartitionRestoreCallbackRoutine@140095cb0 / VsmmKsrDevicepNotifyCallbackRoutine@140095f20（VsmmKsrDevicepNotifyRegister@140096018：ExCreateCallback@140096085 + ExRegisterCallback@1400960ac） | KSR 设备 Ex 回调（宿主内核 KSR 组件触发）；Vid 侧 ExCreateCallback 对象（VsmmPhuStorepCallbackCreate@140081120）为 Vid 向外通知（生产者），不构成入口 | 出范围第 2 条 |
| 注册表通知：VidExopRegKeyNotificationHandler@140063c70（VidDeviceAddDriverLayerSetup@140062640）、VsmmpRegKeyNotificationHandler@14006e950、VsmmHvpMemPreDepositRegKeyNotificationHandler@14009a670（VidDeviceAddVsmmLayerSetup@14006660–667）、VsmmMemReservepRegKeyNotificationHandler@14008c2c0（VsmmMemReserveSetup@140089368+）＋注册表监视线程 VidRegistrypNotificationRoutine@1400695e0（VidRegistryNotificationsSetup@14006931e） | 宿主注册表（HKLM Parameters）变化通知，需宿主侧改注册表 | 出范围第 2 条 + 第 8 条（宿主管理员配置） |
| PDC 电源通知：VidPdcNotificationCallback@1400be040（VidPdcRegisterNotification@140068da8，PdcNotificationClientRegister）；PdcpNotificationClientCallback@1400b9e00；VidPdcNotifyPartitionCreation/Teardown@14005ec5c/140011268 | 宿主电源依赖协调器（PDC）通知 | 出范围第 2 条 |
| WHEA/WHEAP 硬件错误：VsmmWheaErrorNotificationCallback@14008f760（HvlRegisterWheaErrorNotification@140062a7c）；VsmmWheapMemoryErrorNotificationHandler@140091628 / VsmmWheapPMemErrorNotificationHandler@1400920a8（注册点未确认——xref 未定位，注册机制未证实） | 宿主硬件错误（MCE/PMEM ARS）路径，guest 无法触发；关联的 VsmmWheaIoctl*（0x2210f4/0x221170）为 vmwp 转发宿主 WHEA 状态 | 出范围第 2 条 |
| WMI/ETW/Trace：WppInitKm@140062e98（IoWMIRegistrationControl@140062f0f）、WppCleanupKm@140062e18、McGenControlCallbackV2@14000a370、VidTracepEtwCallback@1400bf7a0、WppClassicProviderCallback@14000ef90、WppTraceCallback@140063070、McGen/McTemplate EtwWriteTransfer 族 | 宿主 ETW/WMI 控制通道 | 出范围第 2 条 |
| wil 特性配置：wil_InitializeFeatureStaging@1400ca24c（RtlRegisterFeatureConfigurationChangeNotification@1400ca2cb） | 宿主 OS 特性配置变化通知 | 出范围第 2 条 |
| DriverEntry@1400ca03c / entry@140011b30 / VidDeviceAdd@140061ef0 / VidDriverUnload@14000edc0 / VidFdoCleanup@14001df40 / VidDeviceQueryRemove@140062df0 / VidDeviceSetPower@140031750 | 宿主 PnP/电源生命周期 | 出范围第 2 条 |
| VidFileCreate/Close/Cleanup@14000dfd0/14000ae70/14000a8e0、VidFileObjectCreate@140008d50、VsmmMemXferpFileCreate/Close/Cleanup@14001f690/14001f5d0/14001f540、VidExopFileObjectDestroy@140063c60、VsmmMemXferpFileObjectDestroy@14001f990 | 文件打开/关闭由宿主进程（vmwp/vmcompute）发起；guest 无法直接打开宿主设备对象（设备 SDDL + VidSidPartitionCheck@1400c07e0 校验创建者） | 出范围第 2 条（触发需宿主进程操作） |
| VidIoControl@14001e440（KMDF 队列存根） | 恒返 STATUS_NOT_SUPPORTED，非真实面 | —（存根） |
| 内部 worker/DPC/线程工厂（#208、#220、#221、VidThreadPoolInitialize@1400606b4、VidEpfpWorker@140029b00、VsmmDmSlppRequestQueueProcess@1400165e4、VsmmWheapPMemWorker@1400924b0、VsmmDaxFilepExecuteWorker@140086120、VsmmVaGpaRangep*Worker 族） | 仅由上列 IOCTL/截获入口间接驱动，无独立外部触发 | —（内部函数，非入口） |
| $150K（L2 guest→L1 宿主）赔付线 | Vid.sys 全部入口的调用方是 L1 宿主的 vmwp/vmcompute 与 L1 hypervisor 截获路径；本清单没有「仅 L2 guest 可达」的入口（未发现 L2→L1 专用通道） | —（$150K 线在本二进制无对应入口） |

## 完整性声明

- **函数总数**：1863（Ghidra 全量分析；**符号已加载**——`Vid.pdb` 经 Ghidra 12 PDB Universal 成功应用，真实函数名/类型可用，无 `FUN_xxxxxxxx` 推断名依赖）。
- **入口模型判定**：KMDF 标准驱动 + 第二设备对象（\Device\Vid 与 \Device\VsmmMem）+ 驱动级 Fast I/O + WinHv 回调注册；**无导出目录**（pefile + Ghidra 实测：ExternalEntryPoint 仅 `entry@140011b30`），故「导出层」入口数 = 0，不存在导出型入口。
- **已覆盖的入口层**：
  - **分发函数**：DriverEntry、FastIoDispatch 3 项（VidIoControlFast、VsmmMemXferFastIoMdlWritePrepare/Complete）、KMDF 事件回调（AddDevice/Unload/Cleanup/QueryRemove/SetPower/FileCreate/Close/Cleanup ×2 设备、IRP 预处理 ×4：0x0e/0x16/0x05/0x04）——共 17 项注册的分发/事件函数，全部列出。
  - **IOCTL 码**：Fast 路径（VidIoControlFastDriver 8 码 + VidIoControlFastPartition 24 码 + VidExoFastIoControlPartition 3 码 + 分派接口 0x2210db + VP 运行 0x221107 + OpCtrl 0x2211c7）、IRP 路径（VidIoControlDriver 30 码 + VidIoControlPartition ~65 码 + VidExoIoControlDriver 2 码 + VidExoIoControlPartition 13 码 + VsmmMem QueryInformation 4 minor）——**全部码值逐条列出**（约 110 条表行）；switch 中未出现的码隙（如 0x221104/0x2211a4 邻域个别空洞、0x221228–0x221234 部分）在两个 switch 中均无 case，判定为未分配码，非遗漏。
  - **回调（注册的回调）**：WinHv 注册 5 类（SetInterceptRoutine→VidInterceptIsrCallback、SetSchedulerNotificationRoutine→VidXSchedulerpSchedulerNotificationRoutine、SetSyntheticInterruptHandler→VidSynicPortpIsr、SetLowMemoryPolicyRoutine→VidHvMemLowMemPolicyCallback、占位 Inactive×2）、guest 截获处理函数 20+、guest hypercall 命令码 12（常规 5 + 扩展 7，表内容已转储）、DPC 12、内核线程主体 6、Ex 回调/WNF/注册表通知/PDC/WHEA/WMI/ETW/进程通知/内核扩展/KmIf 接口表——全部列出（含排除理由）。
  - **反序列化入口**：PhuStore 序列化上下文/对象族、KSR 还原族、MemPart/PhysicalBuffer/Epf/Snp/XScheduler 还原、VidSaveRestore 流、VmCompressUnpack 压缩流——全部列出（标「疑似」，理由见排除清单）。
- **未覆盖部分及原因**：
  1. `VsmmWheapMemoryErrorNotificationHandler`/`VsmmWheapPMemErrorNotificationHandler` 的**注册点**未在 xref 中定位（仅确认其调用 VsmmTerminateGuestPartition）——注册机制未证实，已按「宿主硬件错误路径」排除并标注；
  2. 扩展 hypercall 表的「guest 码 ↔ handler」配对基于表内 ID 域（0x8000–0x8006）与索引推断，建议阶段 2 以 `VidExtHypercallpFindHypercallEntry@1400b6bdc` 复核一次实际匹配；
  3. VidKmIf 接口表中 `VsmmPhuKmifItem*` 子集的独立地址未逐一列出（同属排除面，入口判定不受影响）。
  4. 每入口的「最终定档」依赖阶段 2 漏洞判定；本清单给出的是潜在赔付线。
- **证据文件**（当前目录 `work\`）：`pe_recon.txt`（PE 结构/导入表/无导出）、`sweep1.txt`（全函数表+注册 API xref）、`driverentry.txt`、`stageA.txt`（设备/IOCTL 分发全反编译）、`stageB.txt`（截获/调度层）、`findsyms.txt`（符号/回调/表解析）、`stageC2.txt`（hypercall 分发表转储）。
