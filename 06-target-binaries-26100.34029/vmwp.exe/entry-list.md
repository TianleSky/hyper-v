# vmwp.exe 入口清单（Hyper-V 赏金）

> 生成时间：2026-12-10
> 目标：`D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmwp.exe`（Windows Server 2025 Datacenter，构建 26100.34029，BuildLabEx 26100.1.amd64fre.ge_release.240331-1435 实机文件）
> 工具：Ghidra 12.1.4 headless + PDB Universal（`vmwp.pdb` 已加载，函数名为真实符号）
> 所有地址均为 VA（ImageBase = 0x140000000）。反编译证据存于 `work\decomp\`（38 个文件）。

---

## 一、二进制判型与入口模型

| 项 | 结果 |
|---|---|
| 类型 | 宿主用户态 EXE（Virtual Machine Worker Process，每 VM 一个实例） |
| 导出 | **0 个**（非 DLL，无导出入口层） |
| IOCTL | **无入口层**（`DeviceIoControl` 仅为客户端方向：vmwp → vid.sys / vhdmp 等，解析器在内核，不属于本二进制入口） |
| 主要导入 | vid.dll ×149（VID 分区/拦截 API）、vmprox.dll×3、RPCRT4、WS2_32（全部用于 VmMigrationTcpTransport 迁移）、OLEAUT32/combase（vmms COM）、XmlLite、bcrypt、VirtDisk（延迟导入）、MPR/WEventLog/HGS（延迟导入） |
| 入口模型 | **VID 拦截回调 + VID 消息泵**：vmwp 通过 `VidRegister*` 系列向 vid.sys 注册 PIO/MSR/CPUID/异常/EOI/三重故障/MMIO 拦截处理器与 SynIC 端口；guest 触发拦截 → vid.sys 经消息槽送 `_VID_MSG_DATA` → `VndCompletionThread::RunSelf` 泵 → `VndCompletionHandler::HandleVndCallback` 按消息类型分派 → 指令仿真器（VndIce/EmulatorVp）/泛型处理器上下文（VND_HANDLER_CONTEXT / VmbCallback）→ 具体处理者 |
| 设备模型位置 | **不在本二进制内**。vmwp 只有泛型适配器（VmbComIoPortHandlerAdapter / VmbComMmioHandlerAdapter / VmbComMsrHandlerAdapter 等）+ 指令仿真器 + doorbell；无任何具体设备类（ATA/串口/VGA/PS2 等零符号）。设备 I/O 的实际解析经 `HDV::IPC` 代理至设备宿主对端（进程外），不在本清单范围 |

---

## 二、入口清单（guest 可达，赏金线 = guest→宿主）

vmwp.exe 为宿主用户态进程；guest 触发的数据全部由 vid.sys 转投到本进程解析。本节所有条目均位于 guest→host 数据流上，按赔付线归属 **$250K（guest→宿主任意代码执行）**；若阶段 2 判定实际后果仅为信息泄露→$25K 线、或仅单 VM 级 DoS（宿主无 ≥15 分钟不可用）则相应降档——由阶段 2 定，本清单不预设。

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 14002c800 | `VndCompletionThread::RunSelf` — VID 消息泵线程 | 消息类型（泵） | guest 触发任意拦截（PIO/MMIO/MSR/异常等）→ hypervisor → vid.sys 写消息槽 → 本函数循环取出 `_VID_MSG_DATA`（`VidMessageSlotHandleAndGetNext` / `VidHandleMessageAndGetNextMessage`） | $250K | decomp `VndCompletionThread_RunSelf.c`；导入调用点 14002c87c（`VidMessageSlotHandleAndGetNext`，FindRegistrations 实测；`VidHandleMessageAndGetNextMessage` 同函数内，见反编译）；全二进制仅此一处泵 |
| 2 | 14002c9b0 | `VndCompletionHandler::HandleVndCallback` — 消息类型总分派 | 消息类型（switch 总分派） | 同上，所有 VID 消息经此按类型分发：8→对象+0x20 vtable+0x20；0xa→归因记录；0xb→对象+0x10 vtable+0x78/0x80（数据 +0x28/+0x30）；0xd→对象+0x30 vtable+0x150；0x1000004/0x1000005/0x1000010→VndIce::HandleExecutionRequest；0x1000006 且子类型 0x210–0x215→对象+0x10 vtable+0x88（崩溃寄存器）；1/7/9/0xc/0x1000002/3/0xe/0xf/0x11→默认完成 | $250K | decomp `VndCompletionHandler_HandleVndCallback.c`（switch 14002cc99–14002ceb6） |
| 3 | 14000c470 | `VndIce::HandleExecutionRequest` — 拦截执行总处理 | 消息类型（0x1000004/0x1000005/0x1000010） | guest 执行 IN/OUT 指令或触碰 MMIO → 拦截消息 → 本函数：0x1000010 pended→HandlePendedIoPortExecution；0x1000005→`FindMmioHandler` → `NotifyMmioRead/Write`、指令仿真 | $250K | decomp `VndIce_HandleExecutionRequest.c`；`FindMmioHandler` 调用、`VND_HANDLER_CONTEXT::NotifyMmioRead/Write` 直调 14000cdb0/14000cd81 |
| 4 | 14000bbb0 | `VndIce::HandlePendedIoPortExecution` — pended PIO 执行 | 消息类型（0x1000010 pended） | guest IN/OUT（pended I/O）→ `_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION`（端口/宽度/写值全 guest 控制）→ `TranslateIoPort` → `IIoPortHandlerContext` 读（vtable+0x38）/写（vtable+0x40） | $250K | decomp `VndIce_HandlePendedIoPortExecution.c` |
| 5 | 14000bd00 | `TryIoEmulation` — guest 指令解码仿真入口 | 命令码（仿真） | guest 指令字节被解码/仿真（PARSED_INSTRUCTION； instruction bytes 完全 guest 控制） | $250K | decomp `TryIoEmulation.c`；`SetupForEmulation`@14000d304 |
| 6 | 14000da3c | `ActuallyAttemptEmulation` — 指令仿真执行 | 命令码（仿真） | 同上（仿真执行引擎主体） | $250K | decomp `ActuallyAttemptEmulation.c` |
| 7 | 1400145d4 | `EmulatorVp::DispatchIoPortOperation` — 仿真器 PIO 分派 | 命令码（仿真→设备） | 仿真中每条 port I/O → 本函数按端口查 `IIoPortHandlerContext` 缓存链（+0xe70 桶）→ vtable+0x38/+0x40 派发 | $250K | decomp `DispatchIoPortOperation.c` |
| 8 | 140014be0 | `VidNotificationDispatcher::TranslateIoPort` — PIO→处理器翻译 | 回调（翻译/查表） | PIO 拦截路径核心：`VidCheckForIoIntercept` + 端口范围→注册的处理器上下文 | $250K | decomp `VndIce_HandlePendedIoPortExecution.c` 中调用；import xref `VidCheckForIoIntercept`@140014dd9 |
| 9 | 140040410 | `VND_HANDLER_CONTEXT::NotifyMmioRead` — MMIO 读入口 | 回调（IMmioHandlerContext） | guest MMIO 读 → 拦截消息 0x1000005 → HandleExecutionRequest → 本函数 → 转发处理器对象（this+0x28） | $250K | vftable{for_IMmioHandlerContext}@14025c0b0；直调点 14000cdb0；decomp `VND_HANDLER_CONTEXT_NotifyMmioRead.c` |
| 10 | 14002d530 | `VND_HANDLER_CONTEXT::NotifyMmioWrite` — MMIO 写入口 | 回调（IMmioHandlerContext） | guest MMIO 写 → 同上 → 先 doorbell 匹配（MmioWriteCheckDoorbell），未命中转发处理器对象（this+0x20 vtable+0x28，guest 写值指针传入） | $250K | vftable@14025c0b0；直调点 14000cd81；decomp `VND_HANDLER_CONTEXT_NotifyMmioWrite.c` |
| 11 | 14003cbb0 | `VND_HANDLER_CONTEXT::NotifyIoPortRead` — PIO 读入口 | 回调（IIoPortHandlerContext） | guest IN → pended PIO → TranslateIoPort → 本函数 → 处理器对象（this+0x28） | $250K | vftable{for_IIoPortHandlerContext}@14025c1e0；decomp `VND_HANDLER_CONTEXT_NotifyIoPortRead.c` |
| 12 | 140033b20 | `VND_HANDLER_CONTEXT::NotifyIoPortWrite` — PIO 写入口 | 回调（IIoPortHandlerContext） | guest OUT → 同上转发 | $250K | vftable@14025c1e0；decomp `VND_HANDLER_CONTEXT_NotifyIoPortWrite.c` |
| 13 | 140039fd0 | `VmbCallback::NotifyIoPortRead` — IVndCallback PIO 读适配 | 回调（IVndCallback） | 注册 `IVndCallback&` 的 PIO 读拦截（`VidRegisterIoPortHandler` 参数）→ 本函数 → 注册者函数指针（param+0x28） | $250K | vftable{for_IVndCallback}@14026a330；decomp `VmbCallback_NotifyIoPortRead.c` |
| 14 | 14002ffa0 | `VmbCallback::NotifyIoPortWrite` — IVndCallback PIO 写适配 | 回调（IVndCallback） | 同上（写方向） | $250K | vftable@14026a330；decomp `VmbCallback_NotifyIoPortWrite.c` |
| 15 | 14003d2e0 | `VmbCallback::NotifyMmioRead` — IVndCallback MMIO 读适配 | 回调（IVndCallback） | 同上（MMIO 读） | $250K | vftable@14026a330；decomp `VmbCallback_NotifyMmioRead.c` |
| 16 | 140030000 | `VmbCallback::NotifyMmioWrite` — IVndCallback MMIO 写适配 | 回调（IVndCallback） | 同上（MMIO 写） | $250K | vftable@14026a330；decomp `VmbCallback_NotifyMmioWrite.c` |
| 17 | 140210c3c | `VND_HANDLER_CONTEXT::MmioWriteCheckDoorbell` — MMIO doorbell 匹配 | 命令码（doorbell） | guest MMIO 写值/模式匹配（memcmp，guest 完全控制写数据与地址）→ `SetEvent` 唤醒宿主等待者 | $250K（数据流薄，现实后果或为逻辑/DoS 类） | decomp `MmioWriteCheckDoorbell.c`；调用点 NotifyMmioWrite |
| 18 | 140210d3c | `VND_MMIO_DOORBELL::RegisterDoorbell` — SynIC doorbell 端口注册 | 回调注册（`VidCreateSynicPort`） | 为 doorbell MMIO 范围创建 SynIC 端口（guest 侧可触发的信号机制锚点） | $250K | decomp `RegisterDoorbell.c`；import `VidCreateSynicPort`@140210dda |
| 19 | 14022b980 | `VmbComMsrHandlerAdapter::ReadCallback` — MSR 读拦截回调 | 回调（`VidRegisterMsrAddressHandler`） | guest 读被拦截 MSR → vid.sys → 本静态回调 → 转发 COM 处理器（param+0x38 vtable+0x20） | $250K | 注册点：`VmbComEmulationServices::RegisterMsrHandler`@14022be60（写指针 14022bf11/bf18）、`VirtualMotherboard::RegisterMsrHandler`@14021b7d8；decomp `VmbComMsrHandlerAdapter_ReadCallback.c` |
| 20 | 14022bff0 | `VmbComMsrHandlerAdapter::WriteCallback` — MSR 写拦截回调 | 回调（`VidRegisterMsrAddressHandler`） | guest 写被拦截 MSR（写值 guest 控制）→ 本回调 → COM 处理器（vtable+0x28） | $250K | 同上注册点；decomp `VmbComMsrHandlerAdapter_WriteCallback.c` |
| 21 | 1400b2c50 | `GuestCrashManager::ReadMsrCallback` — guest 崩溃 MSR 读回调 | 回调（MSR 0x40000100–0x40000105） | guest 读崩溃控制 MSR（`HV_X64_MSR_GUEST_CRASH*`）→ 映射寄存器名（+0xc0000110 → 0x210–0x215）→ ReadCrashRegister | $250K | 注册点 `GuestCrashManager::Initialize`@1400b28a8（数据引用 1400b297a/1400b29d5）；decomp `GuestCrashManager_ReadMsrCallback.c` |
| 22 | 1400b3d90 | `GuestCrashManager::WriteMsrCallback` — guest 崩溃 MSR 写回调 | 回调（MSR 0x40000100–0x40000105） | guest 写崩溃 MSR（P0–P4 等，值完全 guest 控制）→ WriteCrashRegister | $250K | 注册点同上（1400b2973/1400b29ce）；decomp `GuestCrashManager_WriteMsrCallback.c` |
| 23 | 1400b2d20 | `GuestCrashManager::WriteCrashRegister` — 崩溃寄存器解析/dump 触发 | 反序列化/解析 | guest 崩溃数据（寄存器值、GUID、字符串 P0–P4）解析→`GuestCrashDumpWriter`；另有 VID 消息 0x1000006 子类型 0x210–0x215 路径（HandleVndCallback→vtable+0x88，疑似同一管理器） | $250K | decomp `GuestCrashManager_WriteCrashRegister.c`（62KB，含 GUID/字符串处理）；消息路径见 #2 |
| 24 | 1400b46b8 | `GuestCrashDumpWriter::InitiateDump` — guest 崩溃 dump 写出 | 反序列化/解析 | guest 触发 bugcheck 后本函数消费 guest 崩溃状态生成 dump 文件 | $250K | decomp `GuestCrashDumpWriter_InitiateDump.c`；`GuestCrashDumpWriter::Initialize`@1400b4224 |
| 25 | 14022b8c0 | `VmbComExceptionHandlerAdapter::NotifyCallback` — guest 异常拦截回调 | 回调（`VidRegisterExceptionHandler`） | guest 异常被拦截（含 guest 调试会话启用的异常拦截）→ `_VID_MSG_DATA_EXCEPTION*`（guest 异常帧/上下文）→ 本回调 → COM 处理器 | $250K | 注册点 `VirtualMotherboard::CreateExceptionHandler`@1402169dc（写指针 140216aaf/ab6）；decomp `VmbComExceptionHandlerAdapter_NotifyCallback.c` |
| 26 | 14022b6d0 | `VmbComApicEoiHandlerAdapter::ApicEoiCallback` — guest APIC EOI 回调 | 回调（`VidRegisterApicEoiHandler`） | guest 写 APIC EOI（directed EOI 拦截）→ 本回调 → COM 处理器 | $250K | 注册点 `VirtualMotherboard::RegisterApicEoiHandler`@14021b6a4、`VmbComEmulationServices::RegisterApicEoiHandler`@14022b9e0（写指针 14021b708/713）；decomp `VmbComApicEoiHandlerAdapter_ApicEoiCallback.c` |
| 27 | 14020e6a0（包装）/ 14020c0b0（接口） | CPUID 通知处理注册（`VidRegisterCpuidHandler`） | 回调注册 | guest 执行被监视 CPUID 叶 → 通知回调进 vmwp；**回调函数身份疑似**（经 IEmulationCallbacks vtable@140269f30 传递，未追到具名函数） | $250K（疑似） | FindRegistrations：`RegisterCpuidNotificationHandler`→`VidRegisterCpuidHandler` 调用点 14020e7ba |
| 28 | 14020f5a4（包装）/ 14020c190（接口） | 三重故障处理注册（`VidRegisterTripleFaultHandler`） | 回调注册 | guest 自造三重故障 → 回调进 vmwp；**回调身份疑似**（同上传递方式） | $250K（疑似） | FindRegistrations：调用点 14020f6be |
| 29 | 140017580 | `VidNotificationDispatcher::RegisterMemoryBlockNotificationHandler` — 内存块通知队列注册 | 回调注册（`VidSetMemoryBlockNotificationQueue`） | guest 触发受管内存事件（balloon/deferred 页访问、hot-add 等）→ 通知队列 → VND_HANDLER_CONTEXT 处理 | $250K | decomp `VidNotificationDispatcher_RegisterMemoryBlockNotificationHandler.c`；import 调用点 14001760f；接口包装 `VidPartitionManager::`@140048b30 |
| 30 | 140185710 | `MemoryManager::RegisterForEmulationOnMemoryWrite` — guest RAM 写拦截注册 | 回调注册（EmulationOnMemoryWriteHandler） | guest 写启用了写仿真的 RAM 范围 → EmulationOnMemoryWriteHandlerContext 处理（`IVmMbNotificationHandler`，具名处理函数未定位）；注册于每个 RAM 范围创建时（`MemoryManager::CreateRam`@14017e740，调用点 14017ef66） | $250K（疑似） | FindCallbackRefs：`make_unique<EmulationOnMemoryWriteHandler>`@1401792ac 被 CreateRam 调用；decomp `VidNotificationDispatcher_RegisterMbHandler.c`（关联 API @14020eec4） |
| 31 | 14007e9d0 | `ComVirtualMachine::SynthFcPnpEvent` — SynthFc（文件复制）PnP 事件 RPC 方法 | 消息类型（RPC/COM 方法，IVmVirtualMachine） | guest 在 vmbus 上呈现/移除文件复制设备 → 内核 vmbus → vmms 经 RPC 调用本方法（GUID + 设备名宽字符串 + 事件枚举；字符串源头 guest）→ `FindVirtualDevice` + `ISynthFcPnpCallback`。**经宿主进程中继，信任边界疑似** | $250K（疑似） | vftable{for_IVmVirtualMachine}@14025ec70（数据引用 14025ee80）；decomp `ComVirtualMachine_SynthFcPnpEvent.c` |
| 32 | 1400ae4e8 | `VirtualMachine::SynthFcPnpEvent` — 同上实现 | 同上 | 同上（实现体，转发至设备对象） | $250K（疑似） | 调用点 14007ea2b；decomp `VirtualMachine_SynthFcPnpEvent.c` |
| 33 | 14020e158 | `VidNotificationDispatcher::FindMmioHandler` — MMIO 处理器查找 | 命令码（查表） | 0x1000005 MMIO 拦截路径：GPA 页→注册处理器；未命中时向 guest 返回全 FF（decomp 确认 memset 0xff 返回路径） | $250K | decomp `VidIce_HandleExecutionRequest.c` 调用；decomp `VidNotificationDispatcher_FindMmioHandler.c` |
| 34 | 14020ec1c | `VidNotificationDispatcher::RegisterIoPortHandler` — PIO 处理器注册总入口 | 回调注册（`VidRegisterIoPortHandler`） | 全部 PIO 处理器的安装锚点（含 `RegisterIoPortHandlerForEmulator`@140046db8 仿真器注册分支）；guest 触发 PIO 时进入 #4→#8→#11–16 链 | $250K | FindRegistrations/FindCallbackRefs；import 调用点 14020edf9 |
| 35 | 140015a78 | `VidNotificationDispatcher::RegisterMmioHandler` — MMIO 范围处理器注册 | 回调注册（`VidCreateMmioGpaRange`） | 全部 MMIO 处理器的安装锚点；guest 触发 MMIO 时进入 #3→#9/10 链 | $250K | FindRegistrations：import 调用点 140015c8c |

> 赏金线备注（适用于本表全部条目）：vmwp.exe 是宿主侧用户态 C++ 进程，上述入口全部直接解析 guest 控制数据（指令字节、端口值、MMIO 写、MSR 值、崩溃寄存器、通知消息）。guest→vmwp 代码执行即宿主侧代码执行，归 **$250K 线**；$150K（L2→L1）线与本进程无特殊区别（vmwp 运行在宿主 root partition）。未在表内预设后果降档，由阶段 2 按实际漏洞类别确定。

---

## 三、排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| 14005efa0 PE 入口点（EXE main） | 进程生命周期入口，非 guest 可达面 | 不适用（非 guest 入口） |
| 1400612b0 / 1400612c0 `NdrServerCallAll` / `NdrServerCall2` + RPC 接口（`IVidPartitionTimers`：`GetRootReferenceTime`@140209e50、`GetVmReferenceTime`@14003cd40；接口 vtable 数据 @140269d98/140269e50） | RPC 服务端，调用方为 vmms/hvhost（宿主进程） | 第 2 条（需宿主侧发起） |
| `vftable{for_IVmVirtualMachine}`@14025ec70（`ComVirtualMachine` COM/RPC 管理接口全族） | vmms 管理面（除 #31/32 SynthFcPnpEvent 已单列疑似行） | 第 2 条 |
| `VmMigrationTcpTransport` 全族（14014a96c–14014e5aa：`EnableTcpKeepAlive`/`ReceiveData`/`PostReceiveBuffer`/`SendAsynchronously` 等；WS2_32 全部导入仅服务于此）+ `GmoMigration*`/`VidMemXfer*` 内存迁移 | 实时迁移 TCP/SMB 通道，host↔host；guest 不接触 | 第 2 条 + 第 3 条（宿主网络面） |
| `Marshal::FromConfigurationXml` / `FromXml<Config::Devices::VMBus::VMBusDevice>`@140087da4 / `ReadXmlGeneric`@140089214 等 XML 反序列化族 | 输入为 vmms 下发配置（宿主本地） | 第 2 条 |
| `Marshal::FromJsonValue<Schema::Responses::Attribution::GuestCrash>`@140071720 等 JSON 反序列化 | 输入为宿主服务响应（attribution 归因服务） | 第 2 条 |
| `VmbComRdpServices`（`GetSecurityInfo`@140226d30、`IndicateEnhancedModeStateChange`@140227040、`IsRemoteFXEnabled`@140227af0 等） | RDP / 增强会话模式面；其中 RemoteFX 相关属弃用功能 | 第 5 条（RemoteFX 部分第 6 条） |
| `VpciWheaEventManager::EvtSubscribeCallback`@140237900（+`VpciWheaEventDispatchThread::HandleEventSelf`@140237af0） | 订阅宿主 WHEA 事件日志（EvtSubscribe），数据源为宿主事件，方向 host→guest | 第 2 条 |
| `VidRegisterHypervisorRestartHandler` 注册路径（14020ea4c / 14020c130） | hypervisor 重启事件，宿主侧事件源 | 第 2 条 |
| `VmbComSnpServices`（`ExecutePspCommands`@1402264f0、`GetSecFwVersion`@140226ca0、`GetTcbVersion`@140226d60、`GetId`@140226930） | SEV-SNP / PSP 机密计算管理面，需宿主管理员配置 | 第 8 条 |
| `HDV::IPC::DeviceHostServices::Initialize`@140236b10 / `InitializeIpcCall`@14002f340 / `CallImpl::CallImpl`@1402361cc | 设备宿主 IPC 服务端，对端为宿主上其他进程（vmwp 自身无设备模型，仅代理） | 第 2 条 |
| `DeviceIoControl` 导入（api-ms-win-core-io-l1-1-0.dll） | vmwp 为 IOCTL 客户端（目标 vid.sys/vhdmp 等），解析器在内核驱动，非本二进制入口 | 不适用（方向相反） |
| `VidSavePartitionState` / `VidRestorePartitionState` / `VidEpfSave`/`VidEpfRestore` / 快照/PowerOnRestore 路径 | 保存/恢复由 vmms（宿主）触发，guest 不控制输入 | 第 2 条 |
| `PrepareForKeys`@140207c30（`VidSetMailboxKey`） | 宿主侧密钥邮箱管理 | 第 2 条 |
| `ConvertToIcVssLunInfo`@1400cf000 / `ReportGuestVssICError`@1400d06a8 | VSS 备份编排骨架（vmms/VSS 服务协调），vmwp 内无 guest 包解析 | 第 2 条 |
| `GuestCrashManager` 出站事件：`ComVirtualMachine::IndicateGuestCrash`@14007b140、`IndicateEvent<IVmGuestCrashEvents>`@140072988、`VirtualMachine::SignalGuestCrash`@1400aa640 | 出站通知（vmwp→vmms COM 事件），非输入入口 | 不适用（出站） |
| `VidInjectSyntheticMachineCheckEvent`（包装 `InjectSyntheticMachineCheckEvent`@1401fea20） | vmwp→guest 方向注入，非 guest→vmwp 入口 | 不适用（出站） |

---

## 四、完整性声明

- **函数总数**：16167（Ghidra FunctionManager 全量；清单导出见 `work\functions_ns.txt`）
- **符号**：**已加载**。`vmwp.pdb`（8.7MB，与二进制同目录配对）经 Ghidra 12.1.4 PDB Universal 加载，三个阶段（Main Symbols / Function Internals / Reporting）全部 "Terminated Normally"；表中函数名均为真实符号。存在少量 "Not enough space to create DataType" 类型应用警告（不影响函数名/地址）。
- **已覆盖入口层统计**：
  - **注册回调层**：vid.dll 全部 **11 个注册 API** 覆盖并定位调用点——`VidRegisterIoPortHandler`、`VidRegisterMsrAddressHandler`、`VidRegisterExceptionHandler`、`VidRegisterApicEoiHandler`、`VidRegisterCpuidHandler`、`VidRegisterTripleFaultHandler`、`VidRegisterHypervisorRestartHandler`、`VidCreateMmioGpaRange`、`VidCreateSynicPort`、`VidSetMemoryBlockNotificationQueue`、`VidSetMailboxKey`（最后一个为 host 侧，已排除）。回调实现定位 **16 个具名函数**（VmbCallback×4、VND_HANDLER_CONTEXT×4、Msr 适配×2、Exception×1、ApicEoi×1、GuestCrash MSR×2，及 doorbell/翻译/查表锚点），**3 个疑似**（CPUID 通知、三重故障的回调身份，经 `IEmulationCallbacks` vtable@140269f30 虚调用未追到具名目标）。
  - **消息类型层**：VID 消息泵全二进制唯一（#1）；`HandleVndCallback` switch **17 个消息类型全枚举**（1, 7, 8, 9, 0xa, 0xb, 0xc, 0xd, 0x1000002, 0x1000003, 0x1000004, 0x1000005, 0x1000006, 0x100000e, 0x100000f, 0x1000010, 0x1000011 + 子类型 0x210–0x215）。语义确认：0x1000004/0x1000005/0x1000010 = I/O 执行拦截；0x1000006+0x210–0x215 = 崩溃寄存器（结构对应 GuestCrashManager，疑似）。其余类型（8/0xb/0xd 等）分派对象已定位（this+0x10/0x18/0x20/0x30），最终 handler vtable 目标未解析（见"未覆盖"）。
  - **IOCTL 层**：0 个（用户态进程；`DeviceIoControl` 仅客户端方向，见排除表）。
  - **导出层**：0 个导出（PE 导出表为空）。
  - **反序列化层**：guest 可达 1 类（崩溃寄存器值/GUID/字符串 → dump，主表 #23/24）；host 本地 2 类（Marshal XML 配置、JSON attribution 响应，已排除）。
- **未覆盖部分及原因**：
  1. 消息类型 8/0xb/0xd 的最终处理函数——`HandleVndCallback` 中经对象 vtable（+0x20/+0x78/+0x80/+0x88/+0x150）间接调用，对象于构造期注入，静态未解析到具名函数；阶段 2 可直接从 `HandleVndCallback` 反编译运行时定位。
  2. CPUID 通知/三重故障回调的具体函数指针来源（`IEmulationCallbacks` vtable 消费方）——结构证据在，具名目标未确认（表中已标"疑似"）。
  3. 传统设备模型（ATA/串口/VGA/PS2/PIT 等）在本二进制内**无实现符号**（全量命名空间核查：仅泛型适配器 + 指令仿真器 + doorbell）；设备 I/O 的最终解析位于 `HDV::IPC` 对端的设备宿主（进程外组件/驱动），不在本二进制与本清单范围。
  4. `EmulationOnMemoryWriteHandler` 的写通知处理函数（`IVmMbNotificationHandler` 实现）未定位到具名函数（已标"疑似"）。
- **方法**：PE 导入/导出/延迟导入静态核查（pefile）→ Ghidra headless 导入+PDB 分析 → 全函数/全命名空间导出 → 11 个 vid.dll 注册 API xref → 3 轮批量反编译（39+6 函数，`work\decomp\`）→ 注册回调全引用（代码+数据/vtable）枚举 → RPC/socket/字符串旁证核对。
