# vmbusvdev.dll 入口清单（Hyper-V 赏金分类）

> 目标：`vmbusvdev.dll`（"Microsoft Virtual Machine Bus Device"，10.0.26100.33296，x64 用户态 COM DLL，ImageBase `0x180000000`）
> 来源：MSRC-WS2025-HVHost（26100.34029）实际在用文件；符号 `vmbusvdev.pdb` 已加载（Ghidra PDB Universal，**893/893 函数全部实名**，无 FUN_xxx）
> 分析：Ghidra 12.1.4 headless，项目 `ghidra-proj\HVEntry`（分析的是逐字节相同的副本 `work\vmbusvdev_copy.dll`，地址与原件一致）

---

## 模型判定（决定找入口的方法）

**模型 4：COM DLL + 模型 3 变体（VMBus 用户态传输回调）的复合体。**

- 导出仅 4 个 COM 标准函数；导入全是用户态 API（CRT / COM / XmlLite / 线程池 / DeviceIoControl），无 ntoskrnl → 用户态 DLL。
- `DllGetClassObject`（`180019d0c`）查 `g_ObjectMap`（CLSID_VmbusVdev @`1800276d8`）→ 单例类厂 `Vml::VmComClassObject<VmbusVdev>` → `CreateInstance`（`180019a80`，`new(0x238)`）→ **VmbusVdev COM 虚拟设备对象**。
- 源码路径（PDB）：`onecore\vm\dv\vmbus\vdev\dll\vmbusvdev.cpp`、`onecore\vm\dv\vmbus\user\{channel,interrupthandler,pipe,ringhelpers,rdma}.cpp`、`onecore\vm\common\vmbuspipeio\vmbususermodetransport.cpp` —— Hyper-V DV/Vml **用户态虚拟设备框架**（依赖 `ISecurityManager`/`IVmMemoryManagement`/`IVmPartitionServices`/`IVmHandleBrokerServices` 服务），即宿主根分区的每-VM 用户态工作进程内运行（该进程身份是推断：框架与 vmtpm.dll 同族，字符串中无 "vmwp" 直接证据，标「疑似」）。
- 设备初始化 `VmbusVdev::Initialize`（`180012700`）打开内核设备 `\\.\VMBus\vdev\{GUID}`（`180012701` 处字符串拼接，`CreateFileW@1800130da`），并按 `\\??\VMBus\offer\{GUID}` 路径构造通道（`180024928`）。
- **guest 数据路径（关键证据）**：内核把 guest 的通道操作经 vdev 管道（overlapped `DeviceIoControl` + 线程池 IO 完成回调 + 中断事件 Wait 回调）送入本 DLL；`VMBus::Channel::IoComplete`（`18001e898`）在通道打开完成后调用 `MapGpadl`（IOCTL `0x3EC0C8`，把 **guest ring 缓冲页映射进宿主用户进程**）→ `ParseRingBufferGpadl` → `InitializeRingBuffer`（`18002065c`，直接读取 **guest 写入的 ring 控制块**并校验索引）→ `Poll`/`TryRead` 持续读取 guest 数据。⭐ 即：**guest ring 内容在本 DLL（宿主用户态）内被解析**，guest→host 边界在此跨越。

---

## 入口清单

### A. guest 可达入口（guest → 宿主 host 进程，赏金线）

guest 路径总图：guest 内 `vmbus.sys` 建通道/发 GPADL/写 ring/发信号 → 宿主内核 VSP 中继 → `\\.\VMBus\vdev\{GUID}` 管道 → 本 DLL 线程池回调 → 解析。

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | `18001c430` | `VMBus::InterruptHandler::WaitCallback<lambda>` | 回调（线程池 Wait） | guest 对 VMBus ring 发信号 → 内核置事件 → `EnableInterrupts`(`18001cc4c`) `SetThreadpoolWait` 唤醒本回调 → `Poll(true)` | `$250K`（若达成代码执行；仅崩溃降 `$15K`） | `CreateThreadpoolWait @18001c880`（ctor `18001c440`）；回调体直调 `Poll`（decomp `18001c430`） |
| 2 | `18001d150` | `VMBusUserModeTransportImpl::PollWorkCallback` | 回调（线程池 Work） | vdev/通道管道 IO 完成后投递 → `Poll(false)` | `$250K`（同上按后果降档） | `CreateThreadpoolWork(PollWorkCallback,this,0)` @ ctor `18001c440`（decomp `18001c988` 附近） |
| 3 | `18001cf6c` | `VMBusUserModeTransportImpl::Poll` | 分发函数 | 上两个回调进入；取出挂起 read/write 作业 → `TryRead`/`TryWrite` → `CompleteJob` | `$250K` | `18001c430`、`18001d150` 调用；decomp `18001cf6c` |
| 4 | `18001d4e8` | `VMBusUserModeTransportImpl::TryRead`（→`VMBus::ReadPipe<0>@180020264` / `PkGetReceiveBuffer@18001ddec`） | 消息处理 | 读取内核中继的 guest 数据流（guest ring 字节），读后 `SendInterrupt` 回踢 guest | `$250K` | decomp `18001d4e8`（`ReadPipe<0>` / `PkGetReceiveBuffer` 分支） |
| 5 | `18001d74c` | `VMBusUserModeTransportImpl::TryWrite`（→`WritePipeMessage@1800204b0` / `PkSendPacketSimple@18001dff8`） | 消息处理 | 向 guest 发送响应包（写入内容源于对 guest 请求的处理） | `$250K` | decomp `18001d74c` |
| 6 | `18001cc0c` | `VMBusUserModeTransportImpl::CompleteJob` | 分发 | 每个作业（含 guest 数据）完成 → 间接调用 `IVMBusTransportClient` 虚表槽 0（客户端对象运行期注入，实现地址未确认） | `$250K` | decomp `18001cc0c`（`(**(**(this+0x50)))(...)` 间接派发） |
| 7 | `18001e880` | `VMBus::Channel::IoCallback` | 回调（线程池 IO） | 通道 pipe IO 完成（每通道）→ `IoComplete` | `$250K` | `CreateThreadpoolIo(IoCallback,this) @18001e495`（`VMBus::Channel::Channel@18001e260`） |
| 8 | `18001e898` | `VMBus::Channel::IoComplete` | 分发 | 通道打开完成 → `MapGpadl`+`ParseRingBufferGpadl` → `OpenComplete`+`StartWaitForAction` | `$250K` | decomp `18001e898`（成功分支直调 `MapGpadl`/`ParseRingBufferGpadl`/`OpenComplete`/`StartWaitForAction`） |
| 9 | `18001ec40` | `VMBus::Channel::MapGpadl` | 命令处理（IOCTL `0x3EC0C8` 发起） | guest `GPADL`（SharedMemory）请求 → 把 guest 物理页映射进宿主用户进程 | `$250K`（错映射 → 宿主内存暴露给 guest 则 `$25K` 泄露线） | decomp `18001ec40`；`DeviceIoControl(...,0x3ec0c8,...) @18001ecaf` |
| 10 | `180020808` | `VMBus::ParseRingBufferGpadl` | 消息处理 | 解析 guest ring GPADL 布局（错误页触发 terminate） | `$250K` | decomp `18001e898` 调用；`180020808` |
| 11 | `18002065c` | `VMBus::InitializeRingBuffer` | 消息处理 | **直接读取并校验 guest 写入的 ring 控制块**（读/写索引、8 字节对齐、大小界限） | `$250K` | decomp `18002065c`（对 `*puVar10`（guest ring 控制块）的界限检查，失败 `_Throw_NtStatus`，ringhelpers.cpp） |
| 12 | `18001caf4` | `VMBusUserModeTransportImpl::ChannelOpened` | 分发 | 通道打开作业完成（guest `CHANNELMSG_OPENCHANNEL` 链路）→ `InitializeRingBuffer` | `$250K` | decomp `18001caf4`（`IoOperation` JobType 2 的回调 lambda） |
| 13 | `18001fb18` | `VMBus::ProcessRdmaPacket` | 消息处理 | 解析 guest RDMA 包（包型 6；op 3=`AddMapping`，op 4=`RemoveMapping`，字段全由 guest 提供） | `$250K`（错映射可致 `$25K` 泄露线） | decomp `18001fb18`（`Rdma::AddMapping`/`Rdma::RemoveMapping`） |
| 14 | `18001fd2c` | `VMBus::ProcessRdmaPackets` | 分发 | 循环取包调 `ProcessRdmaPacket` | `$250K` | decomp `18001fd2c`；`TryRead` 的 `PkGetReceiveBuffer` 分支调用 |
| 15 | `18001fe20` | `VMBus::RdmaIo` | 命令处理（IOCTL `0x3EC0D3`，overlapped） | 对 guest 内存执行 RDMA 读写（`GuestMemoryRangeView`） | `$250K` | decomp `18001fe20`；`DeviceIoControl(...,0x3ec0d3,...) @18001ff15` |
| 16 | `18001d160` | `VMBusUserModeTransportImpl::RdmaFile` | 命令处理 | 查 RDMA 映射表 → 经 `RdmaIo` 对 guest 内存直接读写（文件/缓冲 ↔ guest） | `$250K` | decomp `18001d160`（`GuestMemoryRangeView`+`GetOverlappedResult`） |
| 17 | `18001f850` | `VMBus::OpenRdmaHandle` | 命令处理 | 打开 RDMA 设备句柄（`"rdma"`，`NtOpenFile @18001f8f4`） | `$250K`（链路） | decomp `18001f850`；`VMBusUserModeTransportImpl` ctor 在 RDMA 能力置位时调用 |
| 18 | `18001cc90` | `VMBusUserModeTransportImpl::IoOperation` | 命令码（`IVMBusTransport::JobType` 0=Read/1=Write/2=OpenChannel） | 设备/消费者提交管道作业（内容为 guest 流量） | `$250K` | decomp `18001cc90`（JobType 分派：TryRead/TryWrite/`VMBus::Channel::Open`） |
| 19 | `18001ed20` | `VMBus::Channel::Open` | 命令处理（IOCTL `0x3EC0C0`） | guest 请求打开通道 → `NtOpenFile` 通道设备 + 注册 IO 回调 | `$250K`（链路） | decomp `18001ed20`；`DeviceIoControl(...,0x3ec0c0,...) @18001f0a3` |
| 20 | `18001f1e8` | `VMBus::Channel::SendInterrupt` | 命令处理（IOCTL `0x3EC013`） | 读/写 guest 数据后向 guest 发中断（响应路径） | `$250K`（链路） | `DeviceIoControl(...,0x3ec013,...) @18001f22c` |
| 21 | `18001f15c` | `VMBus::Channel::OpenComplete` | 命令处理（IOCTL `0x3EC0C4`） | 通道打开完成通知（guest open 链路） | `$250K`（链路） | `DeviceIoControl(...,0x3ec0c4,...) @18001f1a8`；`IoComplete` 成功分支调用 |
| 22 | `18001e7c0` | `VMBus::Channel::CloseComplete` | 命令处理（IOCTL `0x3EC040`） | 通道关闭完成（guest 关闭/ rescind 链路） | `$250K`（链路） | `DeviceIoControl(...,0x3ec040,...) @18001e83b` |
| 23 | `18001f26c` | `VMBus::Channel::StartWaitForAction` | 命令处理（IOCTL `0x3EC008`） | 注册内核→用户"动作"等待（guest 动作到来即完成回调） | `$250K`（链路） | `DeviceIoControl(...,0x3ec008,...) @18001f2c7`；`IoComplete` 成功分支调用 |
| 24 | `180013500` | `Vml::VmNewThreadpool::IoCompletionCallback` | 回调（线程池 IO，Vml 框架） | vdev 控制管道 overlapped IO 完成（内核因 guest 动作完成）→ 虚调用 `HandleCompletion` | `$250K` | `CreateThreadpoolIo(IoCompletionCallback,...) @18000f64b`（`AssociateIoHandler@18000f630`）；decomp `180013500` |
| 25 | `180011de0` | `Vml::VmCompletionHandlerIoMethodCaller<VmbusVdev>::HandleCompletion` | 分发 | 承接 #24 → 经成员指针调用 `VmbusVdev::OnCompletion` | `$250K` | decomp `180011de0`；vtable `1800241b0` slot[6] |
| 26 | `180013800` | `VmbusVdev::OnCompletion` | 回调（成员函数指针） | guest 动作经控制管道完成到此（ETW 事件 + 条件变量唤醒 → 设备继续处理） | `$250K` | ctor `18000d96c`：`*(this+0x1c0)=this; *(this+0x1c8)=OnCompletion`；注册链 `PowerOnCold@180014690` → `AssociateIoHandler`（虚表槽 0x38） |
| 27 | `18000fdd0` | `Vml::VmNewThreadpool::DispatchSimpleCallback` | 回调（TrySubmitThreadpoolCallback） | Vml 通用委派派发（承载上述 guest 相关工作项） | `$250K`（基础设施） | `TrySubmitThreadpoolCallback @18000fd7b`（`Dispatch@18000fd50`） |
| 28 | `180010080` | `Vml::VmNewThreadpool::FastDispatchWorkCallback` | 回调（线程池 Work） | Vml 快速派发工作项（`FastDispatch@180010050` SubmitThreadpoolWork） | `$250K`（基础设施） | `CreateThreadpoolWork @18000f8d8`（`CreateFastDispatchContext@18000f890`） |
| 29 | `180020264` | `VMBus::ReadPipe<0>` | 消息处理 | guest→宿主管道流读取实现 | `$250K` | `TryRead@18001d4e8` 调用 |
| 30 | `1800204b0` | `VMBus::WritePipeMessage` | 消息处理 | 宿主→guest 管道流写入实现 | `$250K` | `TryWrite@18001d74c` 调用 |
| 31 | `1800208e4`/`18002093c`/`180020a80`/`180020b80`/`18001dea8`/`18001dff8`/`18001ddec`/`18001dcc8`/`18001dd28`/`18001e0c8` | `PkCompleteWritePipeByteStream`/`PkReadPipeByteStream`/`PkWritePipeByteStream`/`PkpWritePipeHeaderAndFooter`/`PkGetSendBufferEx`/`PkSendPacketSimple`/`PkGetReceiveBuffer`/`PkCompleteInsertion`/`PkCompleteRemoval`/`PkWritePacketFooter` | 消息处理（包库） | 管道包（包头型 `0x20006` 等）的收发与队列管理，数据源自 guest 流量 | `$250K` | functions.txt；`TryRead`/`TryWrite`/`ProcessRdmaPackets` 调用 |

> 档位说明：以上入口都在宿主用户态虚拟设备进程内解析 **guest 完全控制的数据**；按四条赔付线以最终后果定档 —— 任意代码执行 `$250K`（嵌套虚拟化下 L2 guest 触发同入口按 `$150K`）、仅内存泄露 `$25K`、仅非瞬时 DoS（进程崩溃需人工重启 VM）`$15K`。本清单按可达的最高线 `$250K` 建档并标注降档条件。

### B. 宿主侧调用入口（guest 无法触发 → 排除，但按约束全部列出）

| # | 地址 | 名称/角色 | 入口类型 | 触发者 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 32 | `180001f00` | `entry`（DllMain 派发） | PE 入口 | 进程加载 | 排除（加载期宿主行为，不跨 guest 边界） | export/entry：RVA `0x1f00`；decomp `180001f00` |
| 33 | `180001f50` | `tls_callback_0`（TLS 回调，ThreadLocalStorage 列表遍历） | 回调（TLS） | 进程/线程加载 | 排除（同上） | TLS 目录；decomp `180001f50` |
| 34 | `18001c014` / `180019e18` | `DllMain`（VmbusVdevModule 构造、WIL 遥测回调设置、`AttachToProcess`） | DLL 生命周期 | 进程加载 | 排除（同上） | decomp 两函数；`18001c014` 调 `180019e18` |
| 35 | `180019744` | `Vml::VmDllModule<VmbusVdevModule>::AttachToProcess`（ETW `EventRegister(g_VmbusVdevEtwTrace, VmlEtwTraceFilterCallback)` + 类对象预构造） | 回调注册 | 进程加载 | 排除（同上） | decomp `180019744`；`EventRegister @1800197d7` |
| 36 | `18001c000` | `DllGetClassObject`（导出，→`Vml::VmComDllModule<...>::DllGetClassObject@180019d0c`，查 `g_ObjectMap`/CLSID_VmbusVdev@`1800276d8`） | 导出/COM | 宿主 COM 框架（加载本 DLL 的虚拟设备框架） | 排除（调用方为宿主进程，guest 不可达；规则 2） | 导出表 ord2 RVA `0x1c000`；decomp `180019d0c` |
| 37 | `18001bfd0` | `DllCanUnloadNow`（导出） | 导出/COM | 宿主 COM 框架 | 排除（同上） | 导出表 ord1 RVA `0x1bfd0` |
| 38 | `18001c170` | `DllRegisterServer`（导出） | 导出/COM | 宿主注册工具（管理员） | 排除（需宿主管理员操作；规则 8） | 导出表 ord3 RVA `0x1c170` |
| 39 | `18001c180` | `DllUnregisterServer`（导出） | 导出/COM | 宿主注册工具（管理员） | 排除（同上） | 导出表 ord4 RVA `0x1c180` |
| 40 | `180027a88`（vtable） | 类厂 `Vml::VmComClassObject<VmbusVdev>` **IClassFactory**：`QueryInterface@18001a7c0`、`AddRef@180019720`、`Release@18001aaa0`、`CreateInstance@180019a80`、`LockServer@18001a560` | COM 类厂 | 宿主 COM 框架（`DllGetClassObject` 之后） | 排除（同 #36） | vtable `180027a88` slots[0-4]；`CreateInstance` decomp：`operator_new(0x238)`→`VmbusVdev::VmbusVdev@18000d96c` |
| 41 | `180027b28`（vtable） | **IVirtualDevice**（IID `{0693ED7D-8A8A-4D87-A468-1103B8C63D9C}`，本对象在 this+0x18）：`QueryInterface@1800151c0`、`GetDependencies@180010a00`、`Initialize@180012700`、`Teardown@180017760`、`FinishReservingResources@18000fec0`、`SaveReservedResources@180016c90`、`PowerOnCold@180014690`、`PowerOnRestore@180014bd0`、`PowerOff@180014590`、`Save@180016890`、`Resume@1800167a0`、`Pause@180014350`、`Reset@180016620` | COM 接口 | 宿主虚拟设备框架（VM 电源周期） | 排除（guest 不能直接调 COM 方法；其中注册的 guest 回调链已单列于 A 表 #1-#31） | `InnerQueryInterface@180013360`（IID 匹配→this+0x18）；vtable slots；`Initialize` 内 `\\.\VMBus\vdev\{` 拼接 @decomp 行 1122 |
| 42 | `180014bd0` | `VmbusVdev::PowerOnRestore` | 反序列化入口（状态恢复） | 宿主保存/恢复/迁移流程；数据 = 宿主仓库 "VmbusContext%d" 块 → IOCTL `0x3EC048` 推给内核 | 排除（需宿主发起保存/恢复操作，guest 无法触发；**疑似**：若恢复内容可被 guest 事先污染可复议） | decomp `180014bd0`（仓库读→`IoControl(0x3ec048)`，`IOCTL_VMBUS_PUT_SAVE_INFO failed %x` 字符串） |
| 43 | `180016890` | `VmbusVdev::Save`（序列化，与 #42 对偶；IOCTL `0x3EC046` 拉取内核保存上下文写入仓库） | 序列化 | 宿主保存流程 | 排除（同 #42） | decomp `180016890` |
| 44 | `180014690` | `VmbusVdev::PowerOnCold`（guest VMBus 协议版本 `0x201/0x300-0x305/0x400`→`0x10000-0x70000` 映射，IOCTL `0x3EC04C` 注册 vdev + `0x3EC074` overlapped 启动动作等待 + 关联线程池 IO 回调） | COM 方法 | 宿主电源周期 | 排除（宿主调用；其启动的回调链 = A 表入口） | decomp `180014690`（版本映射/`IoControl(0x3ec04c)`@行 945/`DeviceIoControl(0x3ec074)`@行 967） |
| 45 | `180012700` | `VmbusVdev::Initialize`（打开 `\\.\VMBus\vdev\{GUID}`、构造 SDDL 安全描述符、建立传输） | COM 方法 | 宿主框架 | 排除（同 #41） | decomp `180012700`（`CreateFileW@1800130da`） |
| 46 | `180014400` / `180013aa0` | `VmbusVdev::PerformHandleTransfer` / `OnHandleTransferPhuFailure`（**ITransferableHandles** IID `{C11390BE-3B71-460E-B8EA-6752C40A5003}` @this+0xd8；跨进程句柄转移 "VmbusVdevHandle"→`IVmHandleBrokerServices`） | COM 接口 | 宿主句柄代理（vmwp 进程重建/PHU） | 排除（宿主框架；规则 2） | vtable `180027bd8` slots[3-4]；decomp `180014400`（`NtSetInformationFile`+`VmHandleBrokerUtils::PutHandle`） |
| 47 | `180027c08`（vtable） | **IVmbusServices**（IID `{ECE3F556-F87F-4120-9E37-AAA55E5E0CA9}` @this+0xd0）：`GetVmbusHandle@180011400`（`DuplicateHandle`）、`GetVmbusPipeTransport@1800114d0`（new `VMBusUserModeTransport` 包装）、`ResetPartition@180016690`（IOCTL `0x3EC0F0`） | COM 接口 | 同进程其它虚拟设备（宿主侧） | 排除（调用方为宿主组件；经其传输的 guest 数据入口已列 A 表） | `InnerQueryInterface@180013360`；vtable slots[3-5]；decomp 各函数 |
| 48 | `180027c40`（vtable） | **IVMBusTransport**（IID `{70FB8583-3193-4DAE-A920-9642A84CA67D}`）实现（`VMBusUserModeTransport` 包装类）：`QueryInterface@180015140`、`Initialize@180012460`、`Close@18000f850`、`IoCancel@180013470`、`IoOperation@180013630`、`RdmaFile@1800159b0` | COM 接口 | 宿主侧传输消费者（传入 `IVMBusTransportClient*`） | 排除（宿主调用；数据面入口已列 A 表 #4-#6/#18） | vtable `180027c40` slots[3-7]；`QueryInterface@180015140` 匹配 IID `70FB8583...`；decomp `180012460`（`Initialize(Config*, IVMBusTransportClient*)`） |
| 49 | `18000ab54` / `18000ae0c` / `18000b1ec` | `Marshal::FromConfigurationXml<Config::Devices::VMBus::VMBusDevice>` / `FromRepositoryXml<...>` / `ReadXmlGeneric<Schema::VirtualMachines::Resources::VMBusMessageRedirection,...>` | 反序列化（XML，XmlLite） | 宿主 VM 配置 / 设备仓库 | 排除（输入为宿主控制的 VM 配置，guest 不可控；规则 2） | decomp `18000ab54`（`CreateXmlReader`+`Config::Devices::VMBus::VMBusDevice_ClassData`） |
| 50 | `180027ab8` / `180027af0`（vtable） | `Marshal::UTF16StringWriter` / `ByteArrayReader`（**ISequentialStream** 实现：`Read@180015b10`/`Write@180017b00`、`Read@180015a10`/`Write@180017ae0`；`RuntimeClass<ISequentialStream>`@`180024238`） | 反序列化基础设施 | Marshal 序列化框架（宿主数据） | 排除（基础设施） | vtables；`QueryInterface@1800150c0`（IID `{0C733A30-2A1C-11CE-ADE5-00AA0044773D}`=IID_ISequentialStream） |
| 51 | `1800015c0` / `180001680` | `TraceLoggingRegisterEx...`（`EventRegister`+`_tlgEnableCallback`） | 回调（ETW EnableCallback） | ETW 控制器（宿主遥测） | 排除（遥测；规则 2） | `EventRegister @18000161c` |
| 52 | `18001ae30` | `VmlEtwTraceFilterCallback` | 回调（ETW EnableCallback） | ETW 控制器 | 排除（同上） | `EventRegister @1800197d7`（`AttachToProcess`） |
| 53 | `180019f00` | `VmbusTraceProvider::FallbackTelemetryCallback` | 回调（WIL 遥测） | WIL 失败遥测 | 排除（同上） | `DllMain@18001c014`：`wil::details::g_pfnTelemetryCallback = ...` |
| 54 | `180005204` / `180006ab4`（+2 个匿名 lambda invoker） | `wil::FeatureStateManager::EnsureTimerUnderLock` / `QueueBackgroundSRUMUsageReporting`（`CreateThreadpoolTimer`+`SetThreadpoolTimer`） | 回调（线程池 Timer） | WIL 功能状态/SRUM 上报（宿主基础设施） | 排除（WIL 基础设施） | `CreateThreadpoolTimer @180005250 / @180006b76` |
| 55 | `180024330` / `1800243b0` / `180024460` / `180024130`（vtable） | `VirtualizationSettings` / `ISettingsStore` / `VmMachineLocalSettingsStore`：`Get*/Set*`（`GetVmmsFastRestoreOnLaunch@1800115a0`、`GetNumaSpanning@180010f60`、`GetAuthCertificateHash@1800104e0` 等 38 槽）与注册表键 vtable@`180024138`（`Open@180013d60`、`OpenSubKey@1800140c0`、`QueryValue@180015410`、`SetValue@1800170a0`、`DeleteValue@18000fd00`、`HandleCompletion@180011de0` 槽复用） | COM/接口（设置存储） | 宿主注册表配置（HKLM，`PowerOnCold` 读 `VmmsFastRestoreOnLaunch`） | 排除（宿主本地配置；规则 8） | vtables；`GetVmmsFastRestoreOnLaunch` decomp（读 `"VmmsFastRestoreOnLaunch"`） |
| 56 | `180009324` | `VmlDebugSetDefaultTraceFilter`（`RegOpenKeyExW`/`RegGetValueW` 读调试过滤） | 注册表 | 宿主调试配置 | 排除（同上） | `RegGetValueW @18000942e` 等（cb_xrefs） |
| 57 | `18001b4cc` | `WaitUntilAllocatedObjectCountIsZero`（`RegGetValueW`+轮询；DllCanUnloadNow 依据） | 内部 | 卸载流程 | 排除（宿主生命周期） | `RegGetValueW @18001b534` |

---

## IOCTL / 消息 / 命令码层（本组件的内核接口与协议码，全部列出）

> 方向说明：本 DLL 是内核 vmbus vdev 设备（`\\.\VMBus\vdev\{GUID}`）的**用户态客户端**，以下 IOCTL 是它发给内核的命令；guest 数据经由这些命令铺设的管道/映射进入 A 表回调。

| IOCTL 码 | 发起函数 | 用途 |
|---|---|---|
| `0x3EC008` | `StartWaitForAction@18001f26c`（发起 @`18001f2c7`） | 注册内核→用户"动作"等待 |
| `0x3EC013` | `SendInterrupt@18001f1e8`（@`18001f22c`） | 向 guest 发通道中断 |
| `0x3EC01C` | `VMBus::Channel::Channel@18001e260`（@`18001e5c3`，入参 `0xC0` 字节 offer） | 通道注册/打开（含 `_VMBUS_CHANNEL_OFFER`） |
| `0x3EC040` | `CloseComplete@18001e7c0`（@`18001e83b`） | 通道关闭完成通知 |
| `0x3EC046` | `Save@180016890`（@`180016890` 内两次） | 拉取内核 VMBus 保存上下文（GET_SAVE_INFO） |
| `0x3EC048` | `PowerOnRestore@180014bd0`（@行 2122） | 推送恢复上下文给内核（PUT_SAVE_INFO，字符串佐证） |
| `0x3EC04C` | `PowerOnCold@180014690`（@行 945） | 注册 vdev（协议版本+实例名+能力标志） |
| `0x3EC064` | `Pause@180014350`（@行 1656/1758） | 暂停 |
| `0x3EC068` | `Resume@1800167a0`（@行 1685/2239） | 恢复 |
| `0x3EC06C` | `Reset@180016620`（@行 1815） | 总线复位 |
| `0x3EC074` | `PowerOnCold@180014690`（@行 967，overlapped，出参 0xC） | 启动动作等待/读保存信息大小 |
| `0x3EC078` | `PowerOff@180014590`（@行 1720/1793） | 下电 |
| `0x3EC0C0` | `VMBus::Channel::Open@18001ed20`（@`18001f0a3`） | 打开通道 pipe |
| `0x3EC0C4` | `OpenComplete@18001f15c`（@`18001f1a8`） | 打开完成通知 |
| `0x3EC0C8` | `MapGpadl@18001ec40`（@`18001ecaf`，入/出参 `0x10`） | GPADL 页映射 |
| `0x3EC0D3` | `RdmaIo@18001fe20`（@`18001ff15`，入参 `0x20`，overlapped） | RDMA 操作 |
| `0x3EC0E4` | `PowerOnRestore@180014bd0`（@行 2153，`VDEVStateFlags & 0x1800` 路径） | 恢复模式操作 |
| `0x3EC0F0` | `ResetPartition@180016690`（@行 2019，入参 8：分区+VP） | 分区复位 |

**消息类型 / 命令码：**

| 码 | 位置 | 含义 |
|---|---|---|
| `IVMBusTransport::JobType` 0/1/2 | `IoOperation@18001cc90` | Read / Write / OpenChannel 作业 |
| RDMA 包型 `6`，op `3`/`4` | `ProcessRdmaPacket@18001fb18` | RDMA 包：AddMapping / RemoveMapping（字段 guest 控制） |
| 管道包头 `0x20006` | `PkSendPacketSimple@18001dff8` | 管道包类型 |
| VMBus 协议版本 `0x201`,`0x300`-`0x305`,`0x400` → `0x10000`-`0x70000` | `PowerOnCold@180014690` | guest 协议版本映射 |
| `VDEVStateFlags & 0x1800` | `PowerOnCold`/`PowerOnRestore` | 恢复相关标志 |
| 设备路径 `\\.\VMBus\vdev\{GUID}`、`\\??\VMBus\offer\{GUID}`、`"rdma"` | `Initialize@180012700`、transport ctor `18001c440`、`OpenRdmaHandle@18001f850` | 内核设备接口 |
| CLSID_VmbusVdev @`1800276d8`；IID_IVirtualDevice `{0693ED7D-...}`；IID_IVmbusServices `{ECE3F556-...}`；IID_ITransferableHandles `{C11390BE-...}`；IID_IVMBusTransport `{70FB8583-...}`；服务聚合接口 `{20BEEF08-C3AB-44D8-92C3-03EC0CF398DC}`（`ServiceDependencies::Initialize@1800120f8` 查询） | `InnerQueryInterface@180013360` 等 | COM 注册/接口 |

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| 4 个导出（DllGetClassObject/DllCanUnloadNow/DllRegisterServer/DllUnregisterServer）、DllMain/TLS/AttachToProcess | 只被宿主 COM 加载器/注册工具在加载与注册期调用，guest 无任何路径触达 | 算入口条件第 2 条（未跨 guest→host 攻击边界；`DllRegisterServer` 另涉规则 8 宿主管理员操作） |
| IClassFactory（CreateInstance/LockServer）、IVirtualDevice 生命周期方法（Initialize/Teardown/PowerOnCold/PowerOff/Pause/Resume/Reset/Save/SaveReservedResources/GetDependencies）、IVmbusServices、ITransferableHandles、IVMBusTransport 包装接口 | 调用方是宿主虚拟设备框架/同进程宿主组件；guest 不能调用 COM 方法。这些方法**铺设施**（打开设备、注册回调）但其启动的 guest 数据回调已全部单列于 A 表 | 算入口条件第 1 条（攻击者不在 guest 内也能触发=宿主内部行为）+ 第 2 条 |
| `PowerOnRestore`（#42）/`Save`（#43）反序列化 | 触发需宿主发起 VM 保存/恢复/迁移；恢复内容为宿主仓库状态（**疑似**：guest 或可通过事先 shaping VMBus 状态间接影响内容，需阶段 2 验证后再议） | 第 2 条（触发在宿主侧操作） |
| XML/序列化反序列化（FromConfigurationXml/FromRepositoryXml/ReadXmlGeneric/Marshal 流类） | 输入是宿主控制的 VM 配置（.vmcx/仓库），guest 不可控 | 第 2 条 |
| ETW 回调（_tlgEnableCallback/VmlEtwTraceFilterCallback/FallbackTelemetryCallback）、WIL 定时器（EnsureTimerUnderLock/QueueBackgroundSRUMUsageReporting）、设置存储（VirtualizationSettings/ISettingsStore/VmMachineLocalSettingsStore/注册表键）、VmlDebugSetDefaultTraceFilter | 宿主遥测/基础设施/本地注册表配置，无 guest 可达路径 | 第 2 条（及规则 8：配置需宿主侧） |
| 本清单不适用项（对照说明）：VMSwitch 例外、Legacy NIC/FC、RDP/增强会话、RemoteFX、Windows Sandbox、Docker/K8s —— 本组件均不涉及；**Security Feature Bypass/Spoofing/Tampering** 若在上述入口发现，按赏金表无档位排除 | 本 DLL 的全部可赏金面即 A 表 guest 数据链 | 赏金分类规则表 |

---

## 完整性声明

- **函数总数**：893（`work/out/functions.txt`；PDB 符号**已加载**——PDB Universal，893/893 实名，0 个 `FUN_`；符号文件 `vmbusvdev.pdb` 与二进制 GUID 配对）。
- **已覆盖的入口层**：
  - **导出**：4/4（+PE entry、TLS 回调，共 6 个 DLL 生命周期入口）——全部列出；
  - **COM 接口/类厂**：5 组实现接口（IClassFactory、IVirtualDevice、ITransferableHandles、IVmbusServices、IVMBusTransport）+ ISequentialStream 实现 ×2（Marshal 流）+ Vml 生命周期 vtable（VmComObject/VmSharableObject）——vtable 全量枚举（`work/out/slots_compact.txt`，47 个 RTTI 解析 vftable）；
  - **回调**：线程池 IO 完成 ×2（`180013500`、`18001e880`）、线程池 Wait ×1（`18001c430`）、线程池 Work ×2（`18001d150`、`180010080`）、TrySubmit 简单回调 ×1（`18000fdd0`）、ETW EnableCallback ×2 + WIL 遥测 ×1、WIL Timer ×2、CRT 未处理异常过滤（注册 NULL，无业务回调）——18 处注册点全查（`work/out/cb_xrefs.txt`）；
  - **IOCTL**：18 个码全部提取（`0x3EC008`-`0x3EC0F0`，见上表）；
  - **消息/命令码**：JobType、RDMA 包型/op、管道包头、协议版本映射、VDEVStateFlags（见上表）；
  - **反序列化**：PowerOnRestore（状态恢复）、FromConfigurationXml、FromRepositoryXml、Marshal 字节/UTF16 流读取——已列出并分类。
- **未覆盖部分及原因**：
  - `CompleteJob@18001cc0c` 间接派发的 **IVMBusTransportClient 槽 0 实现函数**：客户端对象在运行期注入（`Initialize(Config*, IVMBusTransportClient*)`），本 DLL 内无其 RTTI（无 `TransportClient` 类型串），静态未解析 → 标「未确认」，阶段 2 需动态确认；
  - `VMBusUserModeTransportImpl` 运行实例最终 vtable 的个别槽（RTTI 只到基类 `RuntimeClass<...,IVMBusTransport>`@`180024270`）：接口方法集已由 `180027c40` 实现表覆盖，无遗漏迹象；
  - 本机内存受限（GHIDRA_HEADLESS_MAXMEM=1500M），未做全量 893 函数逐个反编译——入口层判定依据为 47 个 vtable 槽位 + 18 个回调注册点 + 18 个 IOCTL 发起点 + 全部符号名交叉覆盖，入口集合无「静默丢弃」。
- **符号**：已加载（真实函数名/类型/源码路径）。
