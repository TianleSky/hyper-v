# vmbusr.sys 入口清单（26100.34029）

> 生成时间：2026-12-10
> 目标文件：`vmbusr.sys`（331,144 字节，x64，PE 入口点 `0x140015da0`，ImageBase `0x140000000`）
> 来源：MSRC-WS2025-HVHost（Windows Server 2025 Datacenter，26100.34029）在用文件
> 方法：Ghidra 12.1.4 headless（项目 `ghidra-proj\HVEntry`）+ PDB Universal 加载 `vmbusr.pdb`（**符号已加载**，799 个函数全部具名）+ 全量调用图/数据引用扫描 + 分层反编译
> PE 属性：`Microsoft Hyper-V Virtual Machine Bus Root Driver`，10.0.26100.34029
> **导出表：无**（0 个导出函数，pefile + Ghidra 双重确认）

---

## 〇、入口模型判定

vmbusr.sys **不是**标准 WDM 驱动、不是 StorPort 迷你端口、不是 VSP 客户端驱动、不是 COM DLL。
它是**根分区的 VMBus 根总线驱动（KMDF 总线驱动 + vmbkmclr 通道引擎 + WinHv/hvsocket/VID 接口）**，
判定依据：

- 导入 `WDFLDR.SYS`（WdfVersionBind）→ KMDF 框架驱动；
- 导入 `vmbkmclr.sys` 106 个 `Vmb*` → 使用 VMBus 客户端库引擎管理通道；
- 导入 `winhvr.sys` 22 个 `WinHv*`（WinHvCreatePort/ConnectPort/SetSint/GetSintMessage…）→ 直连 hypervisor 端口/SINT；
- 导入 `HvlRegisterInterruptCallback` → 注册 SYNIC 中断回调；
- 导入 `hvsocket.sys`（HvSocketProviderStart）→ 注册 AF_HVSOCK 提供程序；
- PDB 符号呈现 `BusCh*/BusFdo*/BusPdo*`（总线接口）、`Instance*`（vdev PDO）、`Pipe*`（宿主用户态管道）、`Chm*`（VMBus 协议消息处理器）、`XPart*/Parent*/Pnc*`（分区/中断库）。

入口因此分布在 **7 个层**：KMDF 事件回调、Fast I/O、hypervisor 中断/DPC、VMBus 协议消息分发、
通道事件回调（vmbkmclr）、内核接口表（Bus*/Pipe*/Vmb*）、保存/恢复反序列化。
**guest 可达的只有走 hypervisor 信号/共享环的那几层**；IOCTL、接口表、诊断回调均为宿主侧触发（已列入排除清单）。

---

## 一、入口清单（guest 可达）

> **档位说明**：本驱动全部 guest 可达入口都落在「guest → 宿主内核解析」这一条线上，
> 表内按最高对应档 **$250K** 暂记；阶段 2 按实际后果定档——任意代码执行 $250K / 内存泄露 $25K / 非瞬时 DoS $15K。
> 标「疑似」的行 = 触发动作含宿主侧参与、但数据内容受 guest 影响，需阶段 2 确认可达深度。

### A. 中断 / 信号层（guest 信号 → 根分区）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | `0x140006700` | XPartEnlightenedIsr | 回调（HvlRegisterInterruptCallback，SINT 1&2） | guest `vmbus.sys` 对 VMBus SINT 发信号（signal event）→ hypervisor → 本 ISR → 排队每 CPU DPC | $250K | 注册点 `RootDevicePrepareHardwareParent @ 0x1400395f7`（`HvlRegisterInterruptCallback`）；体内 `KeInsertQueueDpc(DAT_14002ca10+cpu*0x40)` |
| 2 | `0x1400014a0` | ParentInterruptDpc | DPC | SINT0 路径：扫描 guest 共享事件标志页并投递消息（PncScanEventFlags + XPartReceiveMessage） | $250K | `KeInitializeDpc @ 0x1400453a8`（XPartPncPostInterruptsEnabledParent）；体内 `PncScanEventFlags @ 0x1400014b2`、`XPartReceiveMessage @ 0x140001522` |
| 3 | `0x140001920` | ParentRingInterruptDpc | DPC | SINT1 路径：`WinHvGetNextQueuedPort` 轮询 guest 排队的端口事件 → 逐端口间接调用通道注册 ISR | $250K | `KeInitializeDpc @ 0x14004539c`；体内 `WinHvGetNextQueuedPort/WinHvLookupPortId` + icall `(*(code*)*puVar2)(puVar2[1])` |
| 4 | `0x1400016a0` | ParentProcessEventRing | DPC | 事件环（Event Ring）模型的 guest 端口事件处理，逻辑同 #3（端口队列→通道 ISR） | $250K | 注册点 `0x14004539c`（XPartPncPostInterruptsEnabledParent）；体内同一 `WinHvGetNextQueuedPort` 循环 |
| 5 | `0x140001868` | PncScanEventFlags | 函数（DPC 内调用） | 遍历 guest 共享事件标志页位图（`XPartPncFlags`）→ 每个置位标志走 PncScanEventFlagsCore | $250K | `ParentInterruptDpc @ 0x1400014b2` 调用；`XPartParentClearEventsAllCpus @ 0x140001648` |
| 6 | `0x14001f4b4` | PncReceiveSharedInterrupt | 函数 | 逐位解析 guest 事件位图 → `XPartRelIdLookup(relId)` → 每通道 `XPartReceiveInterrupt` | $250K | `PncScanEventFlagsCore @ 0x14001f6e9` 调用 |
| 7 | `0x1400055a0` | XPartReceiveInterrupt | 函数（通道 ISR 分发） | 通道收到 guest 中断事件 → 间接调用该通道注册的 ISR（VSP/pipe/offer 通道的 ISR 均由此进入） | $250K | `PncReceiveSharedInterrupt` 调用；反编译确认体内 icall `(*(code*)*puVar2)(puVar2[1])`（精确指令地址未标注） |
| 8 | `0x1400065d0` | ChReceiveChannelInterrupt | 函数（通道 ISR 二次分发，带可选 spinlock） | 同 #7，VID/回环路径也汇入此处 | $250K | `XPartVidSynicEventCallback` 内调用 |
| 9 | `0x140018d00` | ChIsrDpc | DPC | offer 通道的延迟中断：guest 信号到达时尚未注册 ISR 时排队，注册后由本 DPC 补发 | $250K | `KeInitializeDpc @ 0x14000dba2`（ChpAllocateChannelOffer）→ `ChReceiveChannelInterrupt` |
| 10 | `0x140008470` | RootOfferIsr | 回调（通道 ISR，ChRegisterIsr 注册） | guest 对 root offer 通道发信号 → `KeSetEvent` 唤醒宿主等待者（WaitForOpenChannel/CompleteWaitForAction 路径） | $250K | 注册点 `RootOfferOpenedLocked @ 0x14003a78b`（`ChRegisterIsr`） |
| 11 | `0x1400204b0` | XPartVidSynicEventCallback | 回调（VID SYNIC 事件接口） | VID.sys 转发的 guest synic 事件 → 按 sint/vp 索引定位通道 → `ChReceiveChannelInterrupt` | $250K | `XPartCreateVidPartition @ 0x140044cb4` 内经 VID 接口 icall 注册（`work\decomp_out_round1.txt` 行 1912） |

### B. VMBus 协议消息层（guest 消息环解析 —— 主战场）

> 完整链路：guest `vmbus.sys` 写入共享消息环 → hypervisor SINT/端口 → A 层 ISR/DPC →
> `XPartReceiveMessage`（排队工作项）→ `XPartPullAndDeliverMessages`（间接调用分区 pull 函数读环）
> → `ChpValidateMessage` 校验 → `ChReceiveChannelMessage` 按消息 ID 分发到 `Chm*`。
> `ChpValidateMessage @ 0x1400094bc` 证明：`arg4=1`（host→guest 方向）的消息**只接受 loopback 分区**
> （`param_1 == DAT_14002c938`，即 XPartInit 创建的 "Loopback partition"），guest 环只能触发下表 14 个 guest→host 方向处理器。

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 12 | `0x140001880` | XPartReceiveMessage | 函数（排队工作项） | DPC 收到 guest 消息到达信号 → `IoQueueWorkItem(XPartReceiveMessageWorkItem)` | $250K | `ParentInterruptDpc @ 0x140001522`、`XPartSendMessageLoopbackDpc @ 0x14001fea9` |
| 13 | `0x140048370` | XPartReceiveMessageWorkItem | 工作项（IoQueueWorkItem） | 拉取并分发 guest 环消息 | $250K | `XPartReceiveMessage @ 0x14000190c` 注册 |
| 14 | `0x140006ca4` | XPartPullAndDeliverMessages | 函数（环读取循环） | 循环间接调用分区 pull 函数（icall 分区+0x1398）读 guest 消息环 → `ChReceiveChannelMessage` | $250K | 体内 icall `(*(code*)param_1[0x273])(…)`；调用 `ChReceiveChannelMessage @ 0x140006d90` |
| 15 | `0x140007e90` | PncPullMessage | 函数（分区消息 pull 实现） | 从 guest 写入的消息环读一条 VMBus 协议消息（含消息 ID、长度、负载全为 guest 控制） | $250K | `PncCreatePartition @ 0x14001f1d0` 存入分区+0x1398（`work\decomp_out_round1.txt` 行 1102） |
| 16 | `0x1400094bc` | ChpValidateMessage | 函数（消息校验） | 对每条 guest 消息做长度/方向/标志校验（含 loopback 判定 `DAT_14002c938`） | $250K | `ChReceiveChannelMessage` 每个分支调用 |
| 17 | `0x140006e8c` | ChReceiveChannelMessage | 分发函数（消息 ID → 处理器） | VMBus 协议消息分发总入口；另含 `ChMessageProcessingHook` 测试钩子调用 | $250K | `XPartPullAndDeliverMessages @ 0x140006d90` |
| 18 | `0x14003ff8c` | ChmInitiateContact（消息 ID 0x0e） | 消息类型处理器 | guest vmbus.sys 初连（协议握手/版本协商/建分区；内含 `XPartCreateSubPartition`） | $250K | `ChReceiveChannelMessage @ 0x140007021`；最小长度 0x28 |
| 19 | `0x1400409f0` | ChmRequestOffers（ID 0x03） | 消息类型处理器 | guest 请求通道 offer 列表 | $250K | `0x140007093`；最小长度 8 |
| 20 | `0x140046178` | ChmOpenChannel（ID 0x05） | 消息类型处理器 | guest 打开通道（环 GPA、open 消息负载全 guest 控制）→ `ChServerChannelOpened`/`ChpServerOpenChannel` | $250K | `0x140006f2f`；`ChmOpenChannelValidateSize @ 0x140048cb0` |
| 21 | `0x140045fc8` | ChmCloseChannel（ID 0x07） | 消息类型处理器 | guest 关闭通道 | $250K | `0x1400071a2`；长度下界 >0xb（内联校验） |
| 22 | `0x140046458` | ChmGpadlHeader（ID 0x08） | 消息类型处理器 | guest 发起 GPADL（共享内存描述表；页数/Range 数组全 guest 控制）→ `ChpCreateGpadlFromHeader` | $250K | `0x140006fad`；长度下界 >0x23 |
| 23 | `0x140046994` | ChmGpadlBody（ID 0x09） | 消息类型处理器 | guest 续传 GPADL 页列表（多包重组） | $250K | `0x140006f57`；长度下界 >0x17 |
| 24 | `0x14003fe3c` | ChmGpadlTeardown（ID 0x0b） | 消息类型处理器 | guest 拆除 GPADL | $250K | `0x1400071dd`；最小长度 0x10 |
| 25 | `0x1400408ac` | ChmRelIdReleased（ID 0x0d） | 消息类型处理器 | guest 释放通道 relId | $250K | `0x1400072f1`；最小长度 0xc |
| 26 | `0x140040a8c` | ChmUnload（ID 0x10） | 消息类型处理器 | guest 通知 VMBus 卸载 | $250K | `0x140007275`；最小长度 8 |
| 27 | `0x1400405d0` | ChmOpenReservedChannel（ID 0x12） | 消息类型处理器 | guest 打开保留通道 | $250K | `0x140007366`；最小长度 0x1c |
| 28 | `0x14003fb68` | ChmCloseReservedChannel（ID 0x13） | 消息类型处理器 | guest 关闭保留通道 | $250K | `0x140007425`；最小长度 0x14 |
| 29 | `0x140048eb8` | ChmTlConnectRequest（ID 0x15） | 消息类型处理器 | guest 发起 TL 连接请求（vdev/TLF 路径） | $250K | `0x140006fe6`；校验器 `ChmTlConnectRequestValidateSize @ 0x140040a7c` |
| 30 | `0x14004043c` | ChmModifyChannel（ID 0x16） | 消息类型处理器 | guest 修改通道属性（目标 VP 等） | $250K | `0x1400073ed`；最小长度 0x10 |
| 31 | `0x1400405a0` | ChmModifyConnection（ID 0x19） | 消息类型处理器 | guest 修改连接参数 | $250K | `0x1400073b2`；最小长度 0x18 |

### C. 通道事件回调层（vmbkmclr 引擎回调 —— pipe 通道）

> 宿主用户态服务（vmms/vmwp/托管管道服务）经 vmbusr 管道机制向 guest 提供 pipe 通道；
> guest 连接/写入/关闭这些通道时由 vmbkmclr 引擎回调 vmbusr 以下函数。
> 需要「宿主已创建 pipe 通道」这一前提（默认部署中宿主服务会创建），故路径成立但附带条件。

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 32 | `0x140004890` | PipeEvtChannelSignalArrived | 回调（VmbChannelInitSuppressQueueManagement） | guest 写 pipe 通道环并触发信号 → 解析环数据（`PipeIndicatePackets`/`PipeProcessDeferredReadWrite` → `PipeTryReadSingle/Multiple` → **`PipeGpadProcessSetupPacket`**） | $250K | `PipeStartChannel @ 0x140009148` 注册（`VmbChannelInitSuppressQueueManagement(channel, PipeEvtChannelSignalArrived)`） |
| 33 | `0x140008c20` | PipeEvtChannelOpened | 回调（VmbChannelInitSetStateChangeCallbacks.Opened） | guest 接受 pipe 通道打开 | $250K | `PipeStartChannel @ 0x1400091a6`（结构体槽 local_30） |
| 34 | `0x140010a00` | PipeEvtChannelClosed | 回调（同上 .Closed） | guest 关闭 pipe 通道 | $250K | 同上（local_28） |
| 35 | `0x140001af0` | PipeEvtChannelSuspend | 回调（同上 .Suspend） | VM 暂停/通道挂起（guest 可通过重置触发） | $250K | 同上（local_20） |
| 36 | `0x140010be0` | PipeEvtChannelStarted | 回调（同上 .Started） | 通道启动完成 | $250K | 同上（local_18） |
| 37 | `0x140011310` | PipeGpadProcessSetupPacket | 函数（pipe GPADL 包解析） | guest 在 pipe 通道上发送 GPADL_SETUP 包 → `PipeTryReadSingle @ 0x140002486` → `PipeGpadInsertServerRange`（guest 控制的范围/标志插入服务端 AVL） | $250K | `PipeTryReadSingle @ 0x140002486` |
| 38 | `0x1400113fc` | PipeGpadProcessTeardownPacket | 函数（pipe GPADL 拆包解析） | guest 发送 GPADL_TEARDOWN 包 → `PipeTryReadSingle @ 0x1400024a2` | $250K | 同上 |

### D. guest 触发的通知/解析回调（疑似 —— 调用方含宿主组件，数据源自 guest）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 39 | `0x140048944` | ChServerChannelOpened | 回调（服务通道打开完成通知） | guest OPEN_CHANNEL 处理链的终点：经 `BusFdoOpenChannel` 通知 VSP 驱动；唤醒宿主等待者 | $250K（疑似） | `BusFdoOpenChannel @ 0x14003ad5f`、`RootIoctlCompleteWaitForAction @ 0x14000d163`、`RootIoctlWaitForOpenChannel @ 0x14003d13a` |
| 40 | `0x140014420` | BusChGpadlCreated | 回调（总线接口槽，SharedIoctlFillOutDeviceInterface 填充） | guest GPADL 建立流程完成时由引擎经接口表调用（转发 guest 派生的 GPADL 句柄/参数） | $250K（疑似） | 注册点 `SharedIoctlFillOutDeviceInterface @ 0x140013fd4~0x140014148` |
| 41 | `0x140014450` | BusChGpadlTorndown | 回调（同上） | guest GPADL 拆除完成通知 | $250K（疑似） | 同上 |
| 42 | `0x1400484a0` | ChTlConnectResult | 回调（连接通知回调） | guest TL_CONNECT_REQUEST 的结果回调，`RootIoctlVdevSetup` 注册（vdev 等待 guest 连接） | $250K（疑似） | `RootIoctlVdevSetup @ 0x14003cb70` + `ChServerRegisterConnectNotificationCallback @ 0x14003cc97` |
| 43 | `0x1400398f0` | RootGetVmIdFromVmbusHandle | 回调（hvsocket 提供程序） | guest 对宿主 AF_HVSOCK 服务发起连接时，hvsocket.sys 调用本回调解析 VM ID（输入为句柄+文件对象上下文） | $250K（疑似） | `RootDeviceAdd @ 0x1400393b9`（`HvSocketProviderStart(device, 0, RootGetVmIdFromVmbusHandle, …)`） |

### E. 反序列化入口（保存/恢复 —— 疑似：宿主发起，内容受 guest 影响）

> 触发 = 宿主对 VM 执行保存/恢复（正常 VM 生命周期操作，非管理员配置）。
> 恢复缓冲为检查点中的 VMBus 状态块，其中通道列表、连接、GPADL 头/视图、挂起消息等内容
> 是 VM 保存前 guest 行为的镜像 —— 恶意 guest 可预先塑形，恢复时在根分区内核中反序列化。
> **需阶段 2 验证 guest 对恢复字节的实际影响程度。**

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 44 | `0x14003db34` | ChRestoreChannelList | 反序列化 | IOCTL 0x3ec048 → `RootIoctlPutSaveInfo @ 0x14003c1c6` → 逐条恢复通道（版本相关记录长度 0xb8/0xc5/0xd0） | $250K（疑似） | 调用点 `0x14003c1c6`；→ `ChpRestoreChannelLocked @ 0x14003dbe2` |
| 45 | `0x14003dc40` | ChRestoreConnections | 反序列化 | 同上 → 恢复连接（内含 `XPartCreateSubPartition`） | $250K（疑似） | `RootIoctlPutSaveInfo @ 0x14003c1b4` |
| 46 | `0x14003eba8` | ChpRestoreChannelLocked | 反序列化 | 单通道状态重建（含 `VmbChannelRestoreFromBuffer` 路径） | $250K（疑似） | `ChRestoreChannelList @ 0x14003dbe2` |
| 47 | `0x14003f634` | ChRestoreGpadlHeaders | 反序列化 | 恢复 guest GPADL 头/页列表 | $250K（疑似） | `RootIoctlPutSaveInfo @ 0x14003c188` |
| 48 | `0x14001860c` | ChRestoreGpadlInfo | 反序列化 | 恢复 GPADL 信息 | $250K（疑似） | `RootIoctlPutSaveInfo @ 0x14003c1d7` |
| 49 | `0x140042320` | XPartRestoreChannelMessages | 反序列化 | 恢复分区挂起消息队列 | $250K（疑似） | `RootIoctlPutSaveInfo @ 0x14003c199` |
| 50 | `0x140011ee4` | PipeRestore | 反序列化 | pipe 通道状态恢复（IOCTL 0x3ec094） | $250K（疑似） | `RootIoctlDispatch @ 0x14003b8fb` |

---

## 二、排除清单

> 以下入口**真实存在且均已定位**，但触发者不在 guest 内，拿不到 Hyper-V 赏金。
> 条款编号沿用任务给定的排除规则编号。

| 入口（地址） | 排除原因 | 官方条款 |
|---|---|---|
| **Loopback-only 协议消息处理器（8 个）**：ChmOfferChannel `0x14001a110`（ID 0x01）、ChmRescindOffer `0x14001a448`（0x02）、ChmAllOffersDelivered `0x140019d7c`（0x04）、ChmOpenResult `0x14001a344`（0x06）、ChmGpadlCreated `0x140019e4c`（0x0a）、ChmGpadlTorndown `0x140019f9c`（0x0c）、ChmVersionResponse `0x14001a634`（0x0f）、ChmUnloadComplete `0x14001a540`（0x11） | `ChpValidateMessage` 对 arg4=1 的消息强制 `param_1 == DAT_14002c938`（loopback 分区，root 内部自环环，`XPartInit @ 0x140041af8` 创建）。guest 无法写入该环，需宿主内部组件投递 | 第 2 条（需宿主侧触发，不跨 guest→host 边界） |
| **宿主 IOCTL 层**：RootDeviceControl `0x140039f00`（KMDF EvtIoDeviceControl，`RootIoctlInit @ 0x1400135d0` 注册）、RootIoctlDeviceControlPreprocess `0x140008190`（IRP_MJ_DEVICE_CONTROL 预处理，`RootDeviceAdd` 注册）、RootIoctlDispatch `0x14003b730`、及全部 34 个 IOCTL 码分发槽位（31 个不同码值，见下方码表） | 调用者 = 宿主用户态组件（vmwp/vmms/vmcompute/宿主服务）打开 `\Device\RootVMBus`（`\DosDevices\VMBus`）或 vdev/pipe 设备接口后发起；攻击者需先有宿主代码执行 | 第 2 条（需宿主侧代码执行才能触发） |
| **Fast I/O**：VmbusFastIoDeviceControl `0x140008140`（表 `VmbusFastIoDispatch @ 0x140028000` 槽 10，`DriverEntry @ 0x14004b228` 挂到 DriverObject+0x50），仅 IOCTL 0x3ec013（tag 'root'，file type 2）→ RootIoctlSendInterrupt `0x140046910` | 同上，宿主 I/O 快路径 | 第 2 条 |
| **内核接口表（调用者=宿主内核驱动/VSP 引擎）**：BusQueryFdoInterfaceIrpPreprocess `0x1400095a0`（向 VSP FDO 发放 vmbkmclr `Vmb*_exref` 接口，2 个 GUID 版本）+ KmclInterfaceReference/Dereference `0x140014980/0x1400148f0`；VmBusQueryInterfaceIrpPreprocess `0x140010630`（PDO 接口）+ BusPdoReferenceInterface `0x1400147a0`、BusPdoDereferenceInterface `0x1400146a0`、BusPdoCloseChannel `0x140014680`、BusPdoSetBusData `0x140014790`、BusPdoTranslateBusAddress `0x140014890`、BusPdoGetDmaAdapter `0x14003adf0`（BusPdoGetBusData：PDB 符号存在但二进制中未识别出独立函数体，应已内联）；SharedIoctlFillOutDeviceInterface `0x140013fd4` 填充的 **BusCh\* 34 个总线通道操作**（BusChCreateGpadl `0x14003a950`、BusChCreateGpadlFromBuffer `0x14003aa00`、BusChCreateGpadlFromNtmdl `0x14003aac0`、BusChCreateGpadlFromPfnList `0x14003ab80`、BusChTeardownGpadl `0x14003ac70`、BusChMapGpadlView `0x140014550`、BusChUnmapGpadlView `0x140005d10`、BusChRegisterIsr `0x1400145f0`、BusChUnregisterIsr `0x14000cfc0`、BusChCancelInterrupt `0x140007b50`、BusChSendInterrupt `0x140001110`、BusChMapChildMmioSpace `0x140014480`、BusChUnmapChildMmioSpace `0x140014630`、BusChMapChildVaSpace `0x1400144c0`、BusChLockChildPages `0x140006670`、BusChGetLockChildPagesParams `0x140014270`、BusChGetSystemAddressForGpadl `0x140014320`、BusChGetVaBackingProcess `0x140014340`、BusChGetVmName `0x140014360`、BusChGetNumaNodeMap `0x140014290`、BusChGpaDirectToMdl `0x1400143f0`、BusChGpaDirectTeardownMdl `0x1400063f0`、BusChSetInterruptLatency `0x140014610`、BusChSetInterruptPreferredProcessor `0x14000e200`、BusChUpdateInterruptProcessor `0x140014660`、BusChQueueThreadWorkItem `0x140008510`、BusChCreateThreadWorkItem `0x1400483e0`、BusChDestroyThreadWorkItem `0x14003ac50`、BusChCreateAwWorkItem `0x1400141b0`、BusChDestroyAwWorkItem `0x140014230`、BusChQueueAwWorkItem `0x140014570`、BusChComparePartition `0x14003a880`）；BusFdoOpenChannel `0x14003ad50`、BusFdoCloseChannel `0x14003acf0`、BusFdoOpenResult `0x14003ad70`；**PipeInterface 表 `0x1400280e0` 16 槽**（PipeCreate `0x140048c20`、PipeDestroy `0x1400109d0`、PipeSetContext `0x140038ad0`、PipeSetIndicateMode `0x140038ae0`、PipeSetStateChangeCallbacks `0x140048ea0`、PipePollForIndications `0x140006ba0`、PipeRead `0x140001db0`、PipeWrite `0x140003520`、PipeCompleteIndication `0x140004a90`、PipeAccept `0x140038740`、PipeClose `0x140007440`、PipeOffer `0x140046d50`、PipeConnect `0x140007630`、PipePause `0x140038a70`、PipeResume `0x140038aa0`）及 PipeGpad 宿主侧 `PipeGpadServerInitialize/MappingCompleted/IrpCancelRoutine` 等配套 | 这些函数槽位由 vmbusr 填入接口结构交给**宿主内核驱动（storvsp 等 VSP）或宿主用户态管道客户端**调用；guest 不持有这些接口。其中 guest 派生数据的实际边界已在主表 #22-24、#32-38 单列 | 第 2 条 |
| **宿主 KMDF/PnP/文件层**：DriverEntry `0x14004b03c`、FxDriverEntryWorker `0x140015dd4`、VmBusDriverUnload `0x140035d90`、RootDeviceAdd `0x140038b00`、RootDeviceD0Entry `0x1400126b0`、RootDevicePrepareHardwareParent `0x140039590`、RootDeviceReleaseHardwareParent `0x140039870`、RootDeviceQueryRemove `0x140039760`、RootDeviceListCreatePdo `0x140039560`、RootDeviceContextCleanup `0x140039410`、RootDeviceContextDestroy `0x1400394b0`、RootNotifyDeviceInterfaceArrival `0x140039a00`、RootAddDeviceInterface `0x140012338`、RootFileInit `0x14003a0a4`（注册点）、RootFileCreate `0x1400476a0`、RootFileClose `0x14000d4a0`、RootFileCleanup `0x140039f80`、RootFileReadWritePreprocess `0x140002610`（IRP_MJ_READ/WRITE 预处理）、RootFileParseFilename `0x140047c94`、RootCreateFilePipe `0x140039d08`、RootCreateFileVdev `0x140039e30`、InstanceCreate `0x140036920`、InstanceClose `0x140036850`、InstanceContextDestroy `0x14000ee08`、InstanceFileInit `0x140036aa0`、InstanceIoctlInit `0x140036b40`、InstancePdoCleanup `0x140038230`、InstancePdoPrepareHardware `0x1400383f0`、InstancePdoReleaseHardware `0x140038510`、InstancePdoSelfManagedIOSuspend `0x14000ff40`、InstancePdoSelfManagedIORestart `0x14000fea0`、InstancePdoSelfManagedIoCleanup `0x1400385b0`、InstancePdoReadWritePreprocess `0x14000fe10`、InstancePdoGetLocationStrings `0x1400382b0`、InstanceDeviceResourceRequirementsQuery `0x140037cc0`、InstanceInitializeNuma `0x140037f64`、InstanceCleanupNuma `0x140036d50`、XPartVidEvtCleanupPartition `0x140020430`、XPartVidEvtQueryRemovePartition `0x14004aa40`、RootIoctlInit `0x140013570` | KMDF 框架事件（PnP/电源/文件对象/队列），触发者全部为宿主 PnP 管理器/宿主进程打开文件；guest 不直达 | 第 2 条 |
| **宿主 IOCTL 码处理器（34 个分发槽位 / 31 个不同码值，均由上表 IOCTL 层分发）**：file type 1：0x3ec01c→RootIoctlChannelOffered `0x14003ae88`；type 2：0x3ec008→RootIoctlWaitForAction `0x140047e50`、0x3ec013→RootIoctlSendInterrupt `0x140046910`、0x3ec040→RootIoctlCloseChannel `0x14003b1c4`、0x3ec0c0→RootIoctlWaitForOpenChannel `0x14003d09c`、0x3ec0c4→RootIoctlCompleteOpen `0x14003b25c`、0x3ec0c8→RootIoctlMapGpadlView `0x14003bfd8`、0x3ec0cc→RootIoctlUnmapGpadlView `0x14003c430`、0x3ec0d4→RootIoctlSetInterruptPreferredProcessor `0x14003c3fc`、0x3ec0d8→RootIoctlGetNumaNodeMap `0x14003bbc0`、0x3ec0dc→RootIoctlGetVmName `0x14003bf38`；type 3：0x3ec04c→RootIoctlVdevSetup `0x14003c8cc`；type 4：0x3ec046→RootIoctlGetSaveInfo `0x14003bc44`、0x3ec048→RootIoctlPutSaveInfo `0x14003c0a4`、0x3ec064→RootIoctlVmbusPause `0x14003cd64`、0x3ec068→RootIoctlVmbusResume `0x14003ceec`、0x3ec06c→RootIoctlVdevReset `0x14003c68c`、0x3ec074→RootIoctlVdevWaitForConnect `0x14001503c`、0x3ec078→RootIoctlVdevPowerOff `0x14003c500`、0x3ec0e4→XPartAttachPartition `0x14001b4d4`、0x3ec0f0→RootIoctlResetPartition `0x14003c300`；type 5：0x3ec03c→RootIoctlCreatePipe `0x14003b31c`；type 6：0x3ec058→PipeConnect、0x3ec08c→PipeRdmaFileIo `0x140011778`、0x3ec090→PipeSave `0x140012054`、0x3ec094→PipeRestore（主表 #50 同函数，触发者不同）；type 9：0x3ec0d3→RootIoctlRdmaFileIo `0x1400470dc`、0x3ec0e3→RootIoctlRdmaCopyChildPages `0x14003c21c`（→VmbusRdmaCopyChildPagesParseInput `0x140040efc`→VmbusRdmaCopyChildPages `0x14001ae68`）；Instance PDO IOCTL（InstanceIoctlDispatch `0x14000f47c`）：0x3ec008→InstanceIoctlPullActionLockedAndUnlock `0x14000f75c`、0x3ec024→InstanceIoctlQueryChannel `0x14000f884`、0x3ec02e→InstanceIoctlCreateRingBuffer `0x14000f208`、0x3ec034→InstanceIoctlOpenChannel `0x14000f678`、0x3ec040→InstanceIoctlClose `0x140036c44`；其余配套：RootIoctlCancelWaitForConnect `0x140014b90`、RootIoctlFreeWaitForConnect `0x140014da4`、RootIoctlConnectNotification `0x140014c80`、RootIoctlCompleteWaitForAction `0x14000d070`、RootIoctlWaitForActionCancelRoutine `0x140009240`、RootIoctlRdmaFileIoCancel `0x140014e90`、RootIoctlRdmaFileIoComplete `0x140006030`、RootIoctlReleaseRdmaFileIoContext `0x140006104`、RootIoctlRdmaFileIoMappingComplete `0x140015010`、RootIoctlRdmaFileIoHandleMappingComplete `0x140014ee8`、RootIoctlRdmaCopyChildPagesMappingComplete `0x140014e50`、RootIoctlRdmaCopyChildPagesHandleMappingComplete `0x140014de4`、RootIoctlDeviceControlPreprocess 内其它完成/取消例程、BufferCreated `0x14000ec80`、InstanceOpenComplete `0x14000f970` | 触发者=宿主用户态进程；guest 不能对宿主设备对象发起 IRP | 第 2 条 |
| **诊断/遥测/计数器/转储回调**：VmBusPublicStatsCallback `0x140035ec0`、VmBusInternalStatsCallback `0x140035e00`（PcwRegister，`DriverEntry @ 0x14004b1af/0x14004b228`）、ParentBugCheckAddPagesCallback `0x14001c480`（KeRegisterBugCheckReasonCallback，`ParentRegisterBugCheckCallback @ 0x140044a3f`）、WppTraceCallback `0x140036190`、WppClassicProviderCallback `0x14000e9c0`、McGenControlCallbackV2 `0x14000e740`、_tlgEnableCallback `0x140036420`、ChGpadlViewAddTriageDataCallback `0x1400183f0`（KeAddTriageDumpDataBlock）、ParentThrottleTimerWorker `0x140006830` | 宿主诊断/ETW/PCW/BugCheck 路径，触发者为宿主系统组件 | 第 2 条 |
| **通用线程/工作项框架（非边界，边界函数已单列）**：VmbusThreadStartRoutine `0x140006b00`（PsCreateSystemThreadEx 线程体，`VmbusCreateThreadWorkItem @ 0x14000938f` 注册）、AwWorkerThread `0x14000e620`（`AwInitializeSingleQueue @ 0x140035992`）、InstanceWaitForActionWorker `0x14000f9e0`（`InstanceContextInitAllocations @ 0x14000f01d`）、XPartReceiveMessageWorkItem（主表 #13 已列）、ChDestroyChannelWorkItem `0x14000d910`、ChpServerCloseAllChannelsWorkerRoutine `0x14003f3a0`、XPartPartitionsRemoveWorkerRoutine `0x140041f90`、ParentInterruptFlushWorkerRoutine `0x1400354c0`、XPartThrottleWorkItem `0x1400067e0`、PipeIndicationWorkItemRoutine `0x1400089c0`、XPartSendMessageDpc `0x14001c100`、XPartThrottleDpc `0x1400092f0`、XPartSendMessageLoopbackDpc `0x14001fe20`、LowResourcesMessageSent `0x14001b2b0`、ChpReuseSentMessage `0x14000d450`、XPartDestroyIrpCancelled `0x14001b590`、XPartLockChildPagesSynchronousCompletionRoutine `0x14001b7d0`、PipeCancelRoutine `0x140010910`、PipeGpadIrpCancelRoutine `0x140010fe0`、PipeGpadIrpForwardCancelRoutine `0x140011070`、PipeGpadChildIrpCompletion `0x140010ce0`、PipeGpadMappingCompleted `0x1400110c0` | 调度框架/完成/取消例程；guest 数据实际边界是它们调用的主表函数 | 第 2 条（框架函数本身不构成 guest 触发面） |
| **宿主触发的 guest 内存映射/RDMA 路径**：XPartLockChildPages `0x140006260`、XPartLockChildPagesVid `0x140006490`、XPartLockChildPagesSynchronous `0x140005c0c`、XPartUnlockChildPages `0x1400061c0`、XPartUnlockChildPagesVid `0x1400062f0`、XPartMapChildVaSpaceVid `0x1400201e0`、XPartMapChildMmioSpaceVid `0x14001ffd0`、XPartUnmapChildMmioSpaceVid `0x140020360`、XPartLockChildPagesLoopback `0x14001faa0`、XPartMapChildMmioSpaceLoopback `0x14001fb50`、RootAllocateRingBufferPartialMdl `0x140039ba0` 等 | 映射/锁定 guest 内存的请求由宿主组件（VID.sys、vmbkmclr 引擎、宿主 IOCTL）发起 | 第 2 条 |
| **loopback/子分区宿主侧管理**：XPartInitLoopbackPartition `0x14001f944`、XPartDestroyPartitionLoopback `0x140045920`、XPartPullMessageLoopback `0x14001fb70`、XPartSendMessageLoopback `0x14001fc90`、XPartCreateSubPartition `0x14001e49c`（guest 可达入口为 #18，此为宿主管理面）、XPartChildConnect `0x140044afc`、XPartCreateVidPartition `0x140044cb4`、XPartVidAttachPartition `0x14004a008`、XPartVidSetupPartition `0x14004ab3c`、XPartVidOpenInterface `0x14004aa80`、XPartVidConnectToVid `0x14004a538`、XPartVidCloseInterface `0x14004a4a4`、XPartVidTeardownPartition `0x14004ad14`、XPartVidGetPartitionPath `0x14004ad74`、ParentCreatePortsAndConnections `0x1400438cc`（WinHv 端口建立）、ParentOfferService `0x1400444a8`（SINT 布防）、ParentPartitionReset `0x140044770`、ParentPausePartition `0x140044850`、ParentResumePartition `0x140044a70`、ParentSuspendMessages `0x14001d8f0`、XPartPendPartitionMessage `0x14001b8d8`、ParentGetChildMessagePortId/EventPortId/MonitorConnectionId `0x14001d698/0x14001d654/0x14001d708`、VmChannelArrival `0x140012cc4`、VmChannelDeparture `0x140012f7c`、ChClientOfferChannel `0x140017a24`、ChClientOpenChannel `0x140017d9c`、ChClientCloseChannel `0x140017960`、ChClientRescindChannel `0x140018158`、ChClientModifyChannel `0x14003d594`、Chm 相关宿主发送侧（ChmOfferChannelValidateSize `0x14001a310`、ChmVersionResponseValidateSize `0x14001a6c0`、ChmIsOfferAllowed `0x14001a054`、ChSendOfferMessageLocked `0x14003e224` 等） | root 对自身（loopback）/对 hypervisor 的管理与发送侧；触发者为宿主组件或出站方向 | 第 2 条 |
| **Guest Services / 其它**：ReadFromUser `0x14001ac80` / WriteToUser `0x14001add0`（宿主 IOCTL 缓冲读写辅助）、InstanceSelectDefaultProcessorIndex `0x140010050`、InstanceSetProcessorAffinity `0x1400101a0`、InstancePdoUpdateTargetProcessor `0x14000ffb0`、Hvi*（`0x140016714-0x140016848`，hypervisor 特性查询，只读）、Dv* 句柄表（`0x1400163f0-0x140016714`，宿主句柄管理）、wil/WPP/CRT 内部（Feature_*、RtlStringCch*、mem* 等） | 辅助实现，非攻击面入口 | 不适用（非入口） |

**IOCTL 码总表**（宿主 IOCTL 层共 34 个分发槽位 / 31 个不同码值，全部排除；0x3ec008、0x3ec040、0x3ec013 在 root 文件与 Instance PDO 两类文件对象上复用）：
file type 1：`0x3ec01c`；type 2：`0x3ec008` `0x3ec013`(FastIo 同码) `0x3ec040` `0x3ec0c0` `0x3ec0c4` `0x3ec0c8` `0x3ec0cc` `0x3ec0d4` `0x3ec0d8` `0x3ec0dc`；type 3：`0x3ec04c`；type 4：`0x3ec046` `0x3ec048` `0x3ec064` `0x3ec068` `0x3ec06c` `0x3ec074` `0x3ec078` `0x3ec0e4` `0x3ec0f0`；type 5：`0x3ec03c`；type 6：`0x3ec058` `0x3ec08c` `0x3ec090` `0x3ec094`；type 9：`0x3ec0d3` `0x3ec0e3`；Instance PDO：`0x3ec008` `0x3ec024` `0x3ec02e` `0x3ec034` `0x3ec040`。
证据：`RootIoctlDeviceControlPreprocess @ 0x140008190`（按文件类型分发）、`RootIoctlDispatch @ 0x14003b730`（KMDF 默认队列）、`InstanceIoctlDispatch @ 0x14000f47c`、`VmbusFastIoDeviceControl @ 0x140008140`。

---

## 三、完整性声明

- **函数总数**：Ghidra 函数管理器共 **799 个函数**（含 0 个 external/thunk 计入），**PDB 已加载**（PDB Loaded=true，`vmbusr.pdb` GUID `118004ec-a31a-b25f-25d6-449f4f97604b`，Ghidra PDB Universal 分析器正常终止），**799/799 全部具名，0 个 `FUN_xxx`**。
- **入口层覆盖统计**：
  - **注册回调**：中断/信号层 **11 个**（#1 Hvl 中断回调；#2/#3/#4/#9 DPC；#5/#6 事件标志扫描；#7/#8/#10 通道 ISR 及分发；#11 VID 事件回调）+ hvsocket 提供程序回调 1 个（#43）+ 通道事件回调 5 个（#32-36）+ 引擎通知回调 4 个（#39-42）；
  - **消息类型/命令码**：VMBus 协议消息处理器 **22 个**（`ChReceiveChannelMessage @ 0x140006e8c` 全量枚举：14 个 guest→host 方向 + 8 个 loopback-only）+ 2 个消息 size 校验器（`ChmOpenChannelValidateSize`、`ChmTlConnectRequestValidateSize`）；**IOCTL/命令码 31 个不同码值（34 个分发槽位，码表见排除清单）**，其中 FastIo 复用 0x3ec013；通道事件回调 5 个（`PipeEvt*`）+ pipe GPADL 解析 2 个；
  - **导出函数**：**0 个**（无导出表，pefile/Ghidra 双重确认）——该模型无导出入口层；
  - **反序列化**：7 个恢复路径函数（`ChRestore*`/`XPartRestore*`/`ChpRestoreChannelLocked`/`PipeRestore`）；
  - **KMDF/接口/诊断回调（排除侧）**：约 70 个（PnP/电源/文件/队列/预处理/接口表/ETW/PCW/BugCheck/线程框架），全部已列地址。
- **guest 可达性判定方法**：以 hypervisor 信号（SINT/端口/事件环）和共享消息环为边界，对 799 个函数做了全量**调用图回边扫描**（callers.txt）+ **函数地址数据引用扫描**（alldatarefs.txt，覆盖 .data/.rdata/PAGE/PAGEP/INIT 等全部数据块），每个回调的注册点均已定位（表中"证据"列）；方向过滤由 `ChpValidateMessage @ 0x1400094bc` 的 loopback 判定（`DAT_14002c938`）证实。
- **未覆盖部分**：无已知遗漏。WPP/WIL/CRT/特性配置辅助函数（约 100 个）与纯内部实现未单列，不属于攻击面入口。两处数据引用未解析来源：`PncReceiveSharedInterrupt` 无静态注册点（由 `PncScanEventFlagsCore` 直接调用，已按函数入口列出）；`ParentProcessEventRing`/`ParentRingInterruptDpc` 共享同一 DPC 注册区域（`0x14004539c/0x1400453a8`），槽位与 SINT 索引的精确对应关系需阶段 2 动态确认。
- **疑似项**（主表 D/E 组，共 12 行）：引擎通知回调（#39-43）调用链含宿主组件；保存/恢复反序列化（#44-50）触发为宿主操作但内容受 guest 塑形——均已标「疑似」，留阶段 2 定夺。
- **符号状态**：已加载（真实函数名 + 类型），本清单所有地址为 Ghidra ImageBase `0x140000000` 下的 VA，阶段 2 可直接用 `getFunctionAt(addr)` 定位。
- **赏金档位备注**：主表 guest 可达行按 $250K 暂记（guest→宿主内核解析面，Hyper-V 赔付线 1）；同一入口若阶段 2 判定为内存泄露或非瞬时 DoS，分别对应 $25K / $15K 档；无任何入口落在 $150K（L2 嵌套）线——vmbusr 对 L1/L2 不区分处理路径，L2 guest 的 VMBus 流量与 L1 同路，若阶段 2 发现 L2 特定缺陷可改标 $150K。
