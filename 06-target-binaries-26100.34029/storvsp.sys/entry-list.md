# storvsp.sys 入口清单（MSRC-WS2025-HVHost，build 26100.34029）

> 生成时间：2026-12-10
> 工具：Ghidra 12.1.4 headless，项目 `ghidra-proj/HVEntry`（本工作区自建）
> 符号：**storvsp.pdb 已加载**（PDB Universal，"PDB Types and Main Symbols Processing Terminated Normally"），函数名/类型均为真实符号
> 镜像基址：`0x140000000`（PE 入口点 `entry` = `14000fe80`）
> 驱动模型：**VMBus VSP（模型 3）**——导入 `vmbkmclr.sys`（49 个 VMBus API）+ KMDF（WDFLDR）+ WDM Fast I/O；
> 无 WDM MajorFunction 表、无 StorPort；guest 侧对端为 storvsc.sys（存储 vstor 协议）。
> 另确认：`.pdata`/GFIDS 区产生的 "DATA 引用" 是 unwind RVA 假象，**不存在隐藏的分发指针表**，所有分发均为直接调用 + switch。

---

## 入口清单

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | `140006140` | **VspPvtKmclProcessPacket** — 单包处理（总数据入口） | 回调（VmbChannelInitSetProcessPacketCallbacks 第1参） | guest storvsc.sys 经 VMBus ring 发 vstor 包 → vmbkmclr 校验后回调；包内联 ≤0x40 字节，大载荷经 `VmbChannelPacketGetExternalData`（@1400062f4，映射 guest 内存 MDL）；主通道与子通道共用此回调 | **$250K**（若实际缺陷为泄露/DoS 则对应 $25K/$15K） | 注册点：VspOpenChannel@140026786、VspOfferSubChannel@140026283；按包内 Operation 字段 switch（switchD_140006573）；包长 <0x30 直接 fail（@1400063e7） |
| 2 | `1400030f0` | **VspPvtKmclProcessingComplete** — 批处理完成回调（队列调度） | 回调（VmbChannelInitSetProcessPacketCallbacks 第2参） | 同上；每批 guest 包处理完后回调，排空 job 队列：VspSchedulerProcessJobs/VspStartNewThread/VspStartJob，驱动 guest SRB 的后续处理 | **$250K** | 注册点同 #1；内部调 VspStartJob@1400031e4、VspSchedulerProcessJobs@14000334a、VspStartNewThread@140039168 引用 |
| 3 | `140009aa0` | VspPvtKmclChannelOpened | 回调（状态变化：Opened） | guest VMBus 客户端对宿主 offer 的存储通道发起 OPEN_CHANNEL → 通道打开时回调（NodeNumber 亲和迁移 + 清理陈旧关闭状态） | **$15K**（触发在 guest，解析数据为宿主侧 → DoS 线） | VspOpenChannel@1400267d8 `VmbChannelInitSetStateChangeCallbacks`（Opened=VspPvtKmclChannelOpened） |
| 4 | `140009ba0` | VspPvtKmclChannelStarted | 回调（状态变化：Started） | 通道启动/恢复时回调；重发 reserved 包（RESET 完成包、模拟设备信息包 @140009cb5-140009d20）给 guest | **$15K** | 同上注册点（第3槽）；调 VspSendReservedPacket@140009ec4 |
| 5 | `140009dd0` | VspPvtKmclChannelSuspend | 回调（状态变化：Suspend） | 宿主暂停通道（VM 暂停/DeferredPause）时回调，置通道状态=1；guest 可经通道状态间接影响 | **$15K**（疑似：直接触发在宿主侧暂停操作） | 同上注册点（第4槽） |
| 6 | `140009810` | VspPvtKmclChannelClosed（→ Internal `140009828`） | 回调（状态变化：Closed） | guest 发 CLOSE_CHANNEL 或通道异常关闭时回调；释放全部子通道上下文、协议状态机复位（VStorProtocolStateMachineRun(p_Var4,0)@140009933） | **$15K** | VspOpenChannel@1400267d8（Closed=VspPvtKmclChannelClosed）；Closed 调 Internal@140009816、Opened 也调 Internal@140009b4f |
| 7 | `140026a80` | VspPvtKmclSubChannelOpened | 回调（状态变化：子通道 Opened） | guest 对多通道（sub-channel，≤0x3F 个）发起 OPEN_CHANNEL 时回调（亲和 + VspPvtSetInterruptPreferredProcessor@140026b04） | **$15K** | VspOfferSubChannel@1400262c5（Opened=VspPvtKmclSubChannelOpened） |
| 8 | `1400357a0` | VspPvtKmclSubChannelClosed | 回调（状态变化：子通道 Closed） | guest 关闭子通道时回调 | **$15K** | VspOfferSubChannel@1400262c5（Closed=VspPvtKmclSubChannelClosed） |
| 9 | `140009e30` | VspReservedPacketCompletionRoutine | 回调（VmbPacketSetCompletionRoutine 完成回调） | 宿主向 guest 发 reserved 包（RESET 完成/介质通知）后，guest 消费描述符触发完成回调 | **$15K**（疑似：guest 控制触发时机，内容为宿主构造） | VspInitializeReservedPacket@1400097c5（DATA 引用注册） |
| 10 | — | **消息码 Op 0x03 = ExecuteSrb**（guest SCSI 请求总入口） | 消息类型（VSTOR Operation） | guest 发 VSTOR 包 Operation=3 → VspPvtKmclProcessPacket 顶部路径（@140006190 起）：按 (PathId,TargetId,Lun) 红黑树查设备（VspAdapterCompareDevice@140006974 辅助）→ 构造 `_VSP_REQUEST_PRIVATE` 入队 → VspHandleSCSIRequest@140002490 / 工作线程链（VspWorker@1400033b0、VspStartProcessingJobs@140002bd0、VspKickJobsList@140002e80、VspSchedulerProcessJobs@140004d20、VspStartJob@140003a30）→ CDB 分发（#11） | **$250K**（SRB 长度/LUN/MDL 全部 guest 控制） | ProcessPacket switch case 3 / `== 3` 顶部路径；`VmbChannelPacketGetExternalData`@1400062f4 映射 guest 数据缓冲 |
| 11 | `140003a30` | **CDB 命令码层**（VspStartJob 内 switch + VspGetRequestType@140006c00 分类） | 命令码（SCSI CDB[0]） | 同 #10 的后续；`VspValidateRequest`@140002ab0（SRB 长度≥0x24、CDB 长度≤0x7F 等）后按 CDB 操作码白名单分发：**0x03 REQUEST_SENSE, 0x08/0x28/0xA8 READ(6/10/12), 0x88 READ(16), 0x0A/0x2A/0xAA WRITE(6/10/12), 0x8A WRITE(16), 0x42, 0x43, 0x46, 0x5A, 0xAD, 0xBD, 0x35/0x91 SYNC CACHE**（VspGetRequestType 分类 1=读/2=写/3=刷）；**内部特判：0x12 INQUIRY（VspAdapterHandleInquiry@140009278、缺设备时 VspHandleAbsentLun0Inquiry@140006974→VspFindDeviceForLun0Inquiry@14000cf8c）、0xA0 REPORT_LUNS（VspAdapterHandleReportLuns@140004f00）**；其余经 parser 回调间接调用转发 vhdmp（`device+0x70→+0x50`，封装于 VspExecuteScsiRequest@140006b70） | **$250K** | VspStartJob 内 switch（case 0x3/0x8/0xA/0x12/0x1A/0x25/0x28/0x2A/0x42/0x43/0x46/0x5A/0x88/0x8A/0xA0/0xA8/0xAA/0xAD/0xBD）；0xA0/0x12 特判 @140003e09 附近；parser 调用 @140003e2x 与 VspExecuteScsiRequest@140006b4e |
| 12 | — | 消息码 Op 0x04 = ResetLun | 消息类型 | guest 发 Operation=4 → switch case 4 → 直接完成（回 ack，疑似未执行实际复位——阶段2确认语义） | **$15K** | switchD_140006573 case 4/5/6 → LAB_1400064a6 |
| 13 | — | 消息码 Op 0x05 = ResetAdapter | 消息类型 | 同上（case 5） | **$15K** | 同上 |
| 14 | — | 消息码 Op 0x06 = ResetBus | 消息类型 | 同上（case 6） | **$15K** | 同上 |
| 15 | — | 消息码 Op 0x07 = BeginInitialization | 消息类型 | guest 发起协议初始化 → `VStorProtocolStateMachineRun(adapter, 事件1)`@140006625 → 进入 Uninitialized 态 handler（#22） | **$15K**（无载荷解析） | ProcessPacket case 7 @140006616-14000662a |
| 16 | — | 消息码 Op 0x08 = EndInitialization | 消息类型 | guest 确认初始化完成 → Run(事件4)+Run(事件5)@1400067c6/14000680f，置协议版本标志、ETW 报告协商结果 | **$15K** | ProcessPacket case 8 @1400067c0-140006810 |
| 17 | — | 消息码 Op 0x09 = QueryProtocolVersion | 消息类型 | guest 发版本协商包（版本 u16 @包+0xC，先存入 adapter+0xd2 @140006683）→ Run(事件2, 包) → 进入 VersionRequested 态 handler（#23）；接受 0x200/0x402/0x501/0x600/0x602/0xA00 | **$250K**（guest 控制版本字段，驱动状态机与包尺寸选择） | ProcessPacket case 9 @140006683；VStorProtocolVersionRequested@14000c1f0（版本 switch）；VStorProtocolSetVersionPacketSize@14000bfb8 |
| 18 | — | 消息码 Op 0x0A = QueryProperties | 消息类型 | guest 查询适配器属性（读 guest 包 +0xC dword 存 adapter+0xd6 @140006725）→ Run(事件3, 包) → PropertiesQueried 态 handler（#24）填回复（MaxTransferSize/子通道数） | **$250K** | ProcessPacket case 0xA @140006725；VStorProtocolPropertiesQueried@14000bf70 |
| 19 | — | 消息码 Op 0x0C（名称未确认；返回模拟设备 adapter 信息） | 消息类型 | guest 发 Operation=0xC → 仅 deviceType==3（模拟设备）时把 adapter+0x128..0x141 共 5 个 qword 复制进回复包，否则回 STATUS_NOT_IMPLEMENTED；**不从包读任何字段** | **$15K** | ProcessPacket case 0xC（switchD_140006573，`iVar19 = -0x3ffffffe` 起始分支） |
| 20 | — | 消息码 Op 0x0D = CreateSubChannels（推断名） | 消息类型 | guest 请求增开子通道：读 guest 包 +0x88 的通道数（@140006660 附近校验：现有数、上限 0x3F、每 CPU 上限 @1400065df→STATUS_INVALID_PARAMETER），循环 `VspOfferSubChannel`@14000678b，最后 `VspPvtSetInterruptPreferredProcessor`@1400067a0 | **$250K** | ProcessPacket case 0xD @1400065xx-1400067a0；VspOfferSubChannel 调用点 14000678b |
| 21 | `140026098` | VspOfferSubChannel（子通道创建，guest 经 Op 0x0D 到达） | 消息码处理子例程 | Op 0x0D 与恢复路径（VspBeginRestore@14002a2bb）调用；为每子通道注册与主通道相同的包回调（#1/#2）+ Sub Opened/Closed（#7/#8） | 随调用方（$250K/$15K） | VspPvtKmclProcessPacket@14000678b；VspBeginRestore@14002a2bb；内部注册 @140026283/1400262c5 |
| 22 | `14000c1d0` | VStorProtocolUninitialized（协议状态机 handler，状态 0） | 消息码处理子例程 | Op 0x07（事件1）到达；仅复位状态字段，无 guest 载荷解析 | **$15K** | ProtocolStateTable@14001d000 槽 [0][0]；VStorProtocolStateMachineRun@14000c0c8 间接调用 |
| 23 | `14000c1f0` | VStorProtocolVersionRequested（协议状态机 handler，状态 2） | 消息码处理子例程 | Op 0x09（事件2）到达；**解析 guest 版本 u16 @+0xC**，按版本（0x200/0x402/0x501/0x600/0x602/0xA00）设置包尺寸（VStorProtocolSetVersionPacketSize@14000bfb8）；拒绝→0xFFFF+STATUS_REVISION_MISMATCH | **$250K** | ProtocolStateTable 槽 [2][0]=14001d040；间接调用 @14000c0c8+0x4x |
| 24 | `14000bf70` | VStorProtocolPropertiesQueried（协议状态机 handler，状态 4） | 消息码处理子例程 | Op 0x0A（事件3）到达；向回复包填 MaxTransferSize（adapter+0x28）、子通道标志/数量（adapter+0x38a）；guest 版本>5.0 时字段 @包+0xC 已被 ProcessPacket 存入 adapter+0xd6 | **$250K** | ProtocolStateTable 槽 [4][0]=14001d080 |
| 25 | `14002a0f8` | **VspBeginRestore**（经 VspAdapterBeginRestore@140024560） | 反序列化 | **疑似**：VM 恢复（checkpoint/live-migration 回放）时由宿主 IOCTL 0x248024 驱动；解析 SAVED_STATE_INFO 缓冲：`VspValidateAdapterSavedStateInfo`@14002a704（长度≥0x18、版本 0x501/0x600/0x602、协议态≤0xB、ops 状态<5）→ `VStorProtocolStateMachineRestore`@14000c01c 回放协议状态 → 按保存的子通道数重开子通道（VspOfferSubChannel@14002a2bb）。guest 影响方式 = 保存前经 #17/#18/#20 协商出的状态值随状态文件回流 | **$250K（疑似）** | VspAdapterBeginRestore@1400245c8；IOCTL 分发 VspAdapterIoControl@14002432d（码 0x248024） |
| 26 | `1400256bc` | **VspAdapterRestoreSaveStateData** → `VmbChannelRestoreFromBuffer` | 反序列化 | **疑似**：同上路径，IOCTL 0x248028；把 IRP 缓冲（保存的通道 blob，内含 guest 影响的字段）交给 vmbkmclr 反序列化重建通道状态（@14002572a）；前置校验 adapter 状态==4（BeginRestore 完成） | **$250K（疑似）** | VmbChannelRestoreFromBuffer 调用 @14002572a；分发 VspAdapterIoControl@140024358（码 0x248028） |
| 27 | `1400289ac` | **VspDeviceRestoreSaveStateData**（设备级恢复，转发 parser） | 反序列化 | **疑似**：宿主 IOCTL 0x2481BC/0x2481FC；把恢复缓冲经 parser 注册回调（`device+0x70` 槽 +0x138 / +0x70，vhdmp 注册，非 guest 数据）转发解析（@140028b1x 间接调用）。guest 影响 = 保存前的设备/请求状态 | **$250K（疑似）** | VspDeviceIoControl@1400332cf（码 0x2481FC→+0x138 槽；0x2481BC→+0x70 槽） |
| 28 | `14002a42c` | VspBeginSave（经 VspAdapterBeginSave@1400245ec） | 反序列化（保存侧） | **疑似**：IOCTL 0x248018；`VmbChannelSaveBegin`@14002a571 冻结通道开始序列化，写出协议状态（VStorProtocolStateMachineSave@14000c170）与子通道数——序列化内容含 guest 协商值，为 #25-27 的回流源头 | **$250K（疑似）** | VspBeginSave@14002a571（SaveBegin）、@14002a62e（StateMachineSave）；分发 VspAdapterIoControl@140024345（码 0x248018） |
| 29 | `140025054` | VspAdapterGetSaveStateData → `VmbChannelSaveContinue` | 反序列化（保存侧） | **疑似**：IOCTL 0x24801C；分块泵出通道保存数据（@1400250db） | **$250K（疑似）** | VmbChannelSaveContinue 调用 @1400250db |
| 30 | `140024e8c` | VspAdapterEndSave → VspEndSave@14002a6dc → `VmbChannelSaveEnd` | 反序列化（保存侧） | **疑似**：IOCTL 0x248020；结束保存（@14002a6ec）；VspAdapterResume@140025875 也调 VspEndSave | **$250K（疑似）** | VmbChannelSaveEnd @14002a6ec |
| 31 | `140005160` | **VstorCompleteScsiRequest**（导出）→ VspRequestComplete@140005180 | 导出（vhdmp 调用） | **疑似（间接）**：vhdmp（parser）完成 guest 发起的虚拟盘 I/O 后回调本导出 → VspRequestComplete 处理完成（状态/残余长度/回发 guest 完成包）。触发方是宿主内核组件，但完成对象与部分参数源自 guest 请求模式 | **$250K（疑似）** | 导出表 `0x5160 VstorCompleteScsiRequest`；体 @140005160（thunk→VspRequestComplete@140005180）；无内部直接调用者（仅导出） |

> 档位口径：**$250K = 该入口解析 guest 可控数据、宿主内核态执行，最坏后果可达 guest→宿主代码执行**（若阶段 2 判定实际缺陷为内存泄露/DoS，则按 $25K/$15K 赔付线结算）；**$15K = guest 可触发但仅解析/影响宿主侧状态，现实最坏后果为宿主非瞬时 DoS**。嵌套虚拟化下同一 L2→L1 路径对应 $150K 线；泄露类对应 $25K 线。
> 「疑似」标注依据见完整性声明第 4 条。

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| `DriverEntry`@14003803c（INIT 段；注册 FAST_IO_DISPATCH@140038193、WdfDriverCreate、PcwRegister、WPP、ParserSystemInitialize@14003814c、VspAuthCreate*SecurityDescriptor） | 宿主加载期初始化注册，无 guest 触发路径 | 第 2 条（需宿主侧执行才能触发） |
| `VspDeviceAdd`@14002aa40（KMDF EvtDriverDeviceAdd；创建 `\Device\STORVSP` + `\GLOBAL??\STORVSP`，SDDL_DEVOBJ_SYS_ALL_ADM_ALL + VspAuthUpdateDeviceSecurity@14000ec64） | 宿主 PnP 加载事件；设备 ACL 限 SYSTEM/ADMIN | 第 2 条 |
| `VspDriverUnload`@14000cda0 / `FxStubDriverUnload`@140010040 | 宿主卸载流程 | 第 2 条 |
| `VspFileCreate`@14002b010（IRP_MJ_CREATE：`\ADAPTER`→VspAdapterCreate@140024694；`\VSMB`→VspVsmbDelayCreate@14002cadc；`\GUID\{GUID}`+EA `"StorVsp-v2"` 版本 0x19→VspDeviceCreate@1400275cc；SeAccessCheck VspAdapterCreationSecurity/VspRestrictedDeviceSecurity）+ `VspFileClose`@140035290 / `VspFileCleanup`@140035840 | 需宿主侧进程打开 storvsp 设备句柄；guest 无直接路径。**疑似注**：若宿主组件将 guest 发起的挂载/VSMB 请求转发至此创建路径，可形成间接 guest 影响（阶段 2 确认转发链归属） | 第 2 条（疑似间接场景另需对照第 7/9 条场景限制） |
| `VspDeviceControl`@140007e90（IRP_MJ_DEVICE_CONTROL 总分发：按文件上下文类型 2→VspAdapterIoControl、3→VspVsmbDispatchIoControl、否则 VspDeviceIoControl） | 宿主句柄 IOCTL 入口，guest 无直接触发路径 | 第 2 条 |
| `VspQueryInformation`@14000d170（IRP_MJ_QUERY_INFORMATION） | 同上 | 第 2 条 |
| `VspFastIoDeviceControl`@140035c10（FAST_IO_DISPATCH.FastIoDeviceControl；复制输入缓冲后走 VSMB 分发或延迟队列） | 同上 | 第 2 条 |
| **Adapter IOCTL 组**（`VspAdapterIoControl`@140024240）：0x248004 状态标志；0x248008 Start（VspAdapterStart@140025b14→VspOpenChannel）；0x24800C Pause（VspAdapterPause@140025190→VspPauseChannelProcessing@140032ca8）；0x248010 Resume（VspAdapterResume@140025750→VspResumeChannelProcessing@140032a9c）；0x248018 BeginSave、0x24801C GetSaveStateData、0x248020 EndSave、0x248024 BeginRestore、0x248028 RestoreSaveState（已列入主清单 #25-30 反序列化层）；0x24802C GetProtocolVersion；0x248030 SetMaxQueueDepth（@140025a64）；0x248034 GetInternalStats（@140024ef0）；0x248038 Reset（VspAdapterReset@1400254b0→VspResetChannel@14002b530）；0x2480CA ScsiTest（@140025988，码为反推，疑似）；0x2480CC TestProcessBatchedIo（@140026008）；0x2480D0/0x2480D4 Set/GetStorageSettings（@1400094b4/@140025114） | 虚拟磁盘栈（vhdmp/vmbusvp）宿主侧管理接口；guest 无法直接发起（其含 guest 数据回流的 Save/Restore 部分已以「疑似」列主清单） | 第 2 条 |
| **Device IOCTL 组**（`VspDeviceIoControl`@140032f6c）：0x2401A0/0x2441F4 GetInformation（@14002823c）/QueryChanges（@140028768）；0x248190/0x248198 MountAndAssociateAdapter（@140031ef4→VspDeviceParserMount@14003231c）；0x248194 DissociateAdapter（@140027e68）；0x24819E SendPacket（VspDeviceSendPacket@140033bcc→VspHandleSCSIRequest）；0x2481A4/0x2481A8 Set/GetQoSConfiguration（@140033420/@1400282e0）；0x2481AC/0x2481B0/0x2481B4 设备级 Save/GetState/EndSave（@140026d14/@1400283d8）；0x2481B8/0x2481BC/0x2481FC 设备级 Restore（已列主清单 #27）；0x2481C4/0x2481C8 Set/QueryBehavior（@140028cc8/@1400286b8）；0x2481CC CheckValidity（@14000a464）；0x2481D0/0x248280 通知 IRP 队列（IoCsqInsertIrpEx）；0x2481D4 NotifyMediaEvent（@140028668）；0x2481D8/0x2481E4-0x2481F8 StartMetaOperation（@140028f54）；0x2481DC/0x248230 parser 间接调用（回调指针来自 VstorRegisterParser，宿主注册）；0x2481E0 QueryMetaOperationProgress（@14000ab5c）；0x248234-0x248240 ChangeTracking（@140026e60/@140026ec0/@140026f34/@140026f9c）；0x248258/0x24825C Recovery 通知/状态（@1400288c8/@14000a8a0）；0x248260 EnableResiliency（@140028154） | vhdmp 宿主侧设备管理接口；guest 无法直接发起 | 第 2 条 |
| **VSMB IOCTL 组**（`VspVsmbDispatchIoControl`@14002cc3c / `VspVsmbDispatchIoControlForProcess`@14002f7a4）：0x240320 RelativeCreateFile（VspVsmbHandleRelativeCreateFileRequest@14002f8d0→VspVsmbCommonRelativeCreate@1400302f0→VspVsmbCreateFileWorker@14002ca50→VspVsmbFileCreate@14000f484，含 VspVsmbFileIoctlVstorVsmbOpenFileValidate@140008440 校验、VspVsmbImpersonateSecurityContext@1400022f8/VspVsmbImpersonateRootSecurityContext@140008c5c/VspVsmbIsUserTrusted@14000fc34）；0x240324 OplockBreak（@14002d098）；0x240328 SetInfo（@14002d2cc→VspVsmbHandleSetInformationFileRequest@14002d554 等）；0x24032C QuerySecurityInfo（@140031104）；0x240330 SetInformationFile（@14002d554）；延迟路径 VspVsmbShouldDelayFileIoControl@140032f3c / VspVsmbDelayIoControl@140035a48 / VspVsmbIoControlWorker@14002db30；辅助 VspVsmbFileDelete@1400023ec、VspVsmbFileSaveReparseData@14000fb00、VspVsmbFileQueryReparseData@14002cda8 | 宿主进程经 `\Device\STORVSP\VSMB` 句柄发起的文件操作；guest VM 无直接路径。**疑似注**：若宿主组件（宿主侧 VSMB/共享服务）把 guest 发起的文件请求转发进这些 IOCTL，则存在间接 guest 影响——需阶段 2 确认转发链，且该场景可能落入隔离容器/WSL 类排除条款 | 第 2 条（疑似间接场景另需对照第 7/9 条） |
| `VstorRegisterParser`@14000be20（thunk→ParserSystemRegister@140029b88；Parser 系统其余函数@140024520/1400298d0/14002990c/140029948/140029f0c/1400345f4/140034ae4/140034ee4/140035040） | vhdmp 在虚拟盘挂载时注册 parser 回调表；宿主初始化/管理动作 | 第 2 条 |
| `VstorSendKsdNotification`@14000be40（→VspDeviceKsdNotification@14000a990）、`VstorSendMediaNotification`@14000be60（→StorVspSendClientMediaNotification@14000a11c）、`VstorSendNotification`@14000be80（0=media，1=补发通知 IRP） | 宿主组件触发的宿主→guest 通知发送；guest 无直接触发。**疑似注**：guest 侧介质弹出（如 SCSI eject）若能传导至 vhdmp 并回调 VstorSendMediaNotification，则间接受 guest 影响（阶段 2 确认） | 第 2 条 |
| 内部工作线程/DPC/定时器/性能计数器：`VspWorker`@1400033b0（系统线程，消费 guest 派生 job——已并入主清单 #10 路径，不单列）、VspSchedulerWorkItemRoutine@14000c7f0、VspAttemptRecoveryWorkItemRoutine@14000cc80、VspDeviceReplayFailedRequestsWorkItemRoutine@14000b030、VspIoPerfTimerWorkerRoutine@1400318e0、VspAdapterQoSIdleDeviceDetectionDpc@140009480、IoPerfPcwBucketizedPerfCounterSetCallback@1400357c0（PCW 收集回调）、WPP/ETW Write<> 模板群（140001008-140001c8c 等） | 宿主内部调度/诊断设施，非攻击者入口 | 第 2 条 |
| 宿主→guest 发送路径辅助：VspDeviceSendPacket@140033bcc、StorVspSendClientMediaNotification@14000a11c、VspSendReservedPacket@140009ec4、VspInitializeReservedPacket@14000970c | 由宿主 IOCTL/宿主事件驱动（其完成回调 #9 已列主清单） | 第 2 条 |
| 未使用/无攻击面辅助：VspGetRequestType@140006c00（无直接调用者，仅分类辅助）、VspValidateRequest@140002ab0、VspIsValidSgRequest@14000d044、VspDeviceGetAdapterFromHandle@140024170、VspDeviceWriteErrorLog@140008ce4、InsertEventEntryInLookUpTable@140010930/FlushLookUpTableBucket@14001081c（内部事件表）、VStorProtocolLogMismatchedVersion@14000cbb4 | 非入口（内部辅助） | 第 2 条 |

---

## 完整性声明

1. **函数总数**：453（Ghidra FunctionManager 计数，含 thunk/存根/模板展开；上一版报告的 378 来自不同构建的另一文件，与本二进制无关）。
2. **已覆盖入口层**：
   - **注册回调**：9 个 —— 数据包处理回调 2 个（`VspPvtKmclProcessPacket`、`VspPvtKmclProcessingComplete`，主通道+子通道共用同一对）＋ 状态变化回调 6 个（主通道 Opened/Closed/Started/Suspend，子通道 Opened/Closed；Resume 槽为 0 未注册）＋ 保留包完成回调 1 个（`VspReservedPacketCompletionRoutine`）。全部经反编译确认注册点与实参。
   - **消息类型**：VSTOR Operation 码 **10 个全部覆盖**（0x03、04、05、06、07、08、09、0A、0C、0D；0x01/0x02/0x0B 及其他走 default→fail 路径）；**SCSI CDB 命令码层**白名单 19 个操作码 + 2 个内部特判（INQUIRY/REPORT_LUNS）+ parser 转发路径；**协议状态机** handler 3 个（`ProtocolStateTable`@14001d000，经 `VStorProtocolStateMachineRun`@14000c0c8 间接调用）。
   - **IOCTL 码**：宿主侧 3 组全枚举 —— Adapter 组（`VspAdapterIoControl`，0x248004-0x2480D4 约 17 码）、Device 组（`VspDeviceIoControl`，0x2401A0/0x2441F4/0x248190-0x248280 约 30 码，含 2 个 parser 间接调用码）、VSMB 组（0x240320-0x240330 共 5 码，FastIo 同组）—— 全部列入排除清单（宿主句柄接口）。
   - **导出**：5 个全部枚举（1 个 `VstorCompleteScsiRequest` 以「疑似间接」列主清单，4 个排除）。
   - **反序列化**：restore 3 条链（Adapter BeginRestore→Validate→StateMachineRestore、AdapterRestoreSaveStateData→`VmbChannelRestoreFromBuffer`、DeviceRestoreSaveStateData→parser 恢复回调）+ save 3 条链（BeginSave→`VmbChannelSaveBegin`、GetSaveStateData→`VmbChannelSaveContinue`、EndSave→`VmbChannelSaveEnd`）全部枚举，guest 影响标注「疑似」。
3. **未覆盖部分及原因**：
   - 各入口**内部字段级解析/校验缺口**不在本阶段（prompt 明确阶段 2 做）。
   - parser（vhdmp）注册回调表的槽位偏移（+0x50 ExecuteScsi、+0x98/+0x108 元操作、+0x138 恢复等）属于 vhdmp.sys 的接口，应在其自身清单中覆盖。
   - WPP/ETW `Write<>` 模板展开的数十个函数与 PCW 实例回调未逐一枚举（诊断设施，非攻击面，已按组排除）。
   - 驱动为 KMDF，IRP 经 WDF 框架分发（DEVICE_CONTROL→VspDeviceControl、QUERY_INFORMATION→VspQueryInformation、CREATE/CLOSE/CLEANUP→VspFileCreate/VspFileClose/VspFileCleanup）；无传统 WDM MajorFunction 数组可枚举。
   - Adapter IOCTL 中 0x2480CA/0x2480CC/0x2480D0/0x2480D4 四个码由反编译算术反推（标注疑似），其余码均直接读自 switch。
4. **「疑似」标注依据**：① 反序列化/save 链（#25-30）：触发方为宿主 VM 管理动作（IOCTL），guest 影响仅经「保存前协商/注入的状态值随保存文件回流」成立，需阶段 2 确认可控性；② `VstorCompleteScsiRequest`（#31）：调用方为宿主 vhdmp，但完成对象源自 guest 请求；③ 生命周期回调（#5 Suspend、#9 ReservedPacket 完成回调）：触发时机受宿主管理动作/包消费时序影响；④ VSMB/文件创建类（排除清单）：宿主进程发起，若存在「guest 请求→宿主组件转发」链则间接可达。
5. **符号**：**已加载**（`storvsp.pdb`，与二进制同目录、Ghidra PDB Universal 解析成功；函数名、参数类型、协议状态机符号 `ProtocolStateTable` 均为真实符号，非 `FUN_xxx` 推断）。
6. **方法备注**：全部分发为直接调用/switch（已排除 `.pdata`/GFIDS 的伪数据引用干扰）；入口模型判定依据导入表 `vmbkmclr.sys`（49 API）+ `WDFLDR.SYS`，与《00-入口清单总览》模型 3 吻合。每个地址均在本二进制上重新确认，未沿用 05 目录旧报告的任何地址。

## 复现

```bash
# 导入+分析（PDB 同目录自动加载）
work\run_ah.bat
# 全量清单/导出/导入/外部 xref
work\run_find.bat          # -> work\listall.txt
# 指定函数调用者
work\run_callers.bat       # -> work\callers.txt
# 反编译（改 run_decomp*.bat 里的地址列表）
work\run_decomp3.bat       # -> work\decomp_out.txt
```
