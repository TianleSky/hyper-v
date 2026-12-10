# vmdynmem.dll 入口清单（MSRC-WS2025-HVHost，26100.34029）

> 生成日期：2026-12-10。工具：Ghidra 12.1.4 headless（项目 `ghidra-proj/HVEntry`）。
> **符号已加载**：`vmdynmem.pdb`（Ghidra PDB Universal 正常解析，函数名/虚表/类型为真实符号；1279 个函数中 413 个带 PDB IMPORTED 名称，其余为 Ghidra 推断的库/CRT 代码）。
> 所有地址均为 Ghidra 默认镜像基址 `0x180000000` 下的 VA。中间证据文件在 `work\`（`functions.tsv`、`details.txt`、`final_out.txt`、`dec_*.c`、`dec2_*.c`、`dec3_*.c`）。

---

## 0. 组件判定（决定用哪种入口模型）

| 项 | 结论 | 证据 |
|---|---|---|
| 二进制类型 | **COM 进程内 DLL（用户态）**，由宿主 `vmwp.exe`（每 VM 一个 VM 工作进程）以 COM 方式加载 | 导出仅 4 个 COM 标准函数；导入全部为 CRT/Win32 + XmlLite/OLEAUT32/`vmprox!SetVmErrInfo`；无任何 VMBus 内核 API |
| 入口模型 | **模型 4（COM DLL）+ VMBus VSP COM 承载**：真入口 = COM 类厂创建的 `DynMemDevice` 虚表 + VMBus 管道回调虚表 + DM 协议消息分发 | RTTI：`.?AV?$VirtualDevice@U?$ConfigurationSchema@UDynamicMemoryDevice@DynamicMemory@Devices@Config@@...`（`vmdynmem.dll` `.rdata`） |
| COM 类（唯一 CLSID） | `DynMemDevice`，**CLSID `{E3C82929-EDB4-475E-85A4-29AAA2A30C2D}`** | `g_ObjectMap` @ `0x18004e010`，唯一表项 CLSID `DYNMEM_DEVICE_ID` @ `0x180040358`（`DllGetClassObject` @ `0x180006e14` 遍历） |
| 无 IOCTL | 组件无设备对象/无 `MajorFunction`，**不存在 IOCTL 入口** | 无内核导入；PE 子系统 3（用户态） |
| Guest 数据通道 | **VMBus 管道（pipe）DM 协议**：guest 动态内存客户端（dmvsc）→ 宿主 vmwp 的 VMBus 管道传输服务 → `VMBusPipeIO`（实现 `IVMBusTransportClient`）→ `DynMemDevice`（实现 `IVMBusPipeIOCallbacks`）→ `DynMemProtocolHandler` | `vftable{for_IVMBusTransportClient}` @ `0x18003ac80`；`vftable{for_IVMBusPipeIOCallbacks}` @ `0x18003a990`；断言串 `VMBusPipeIO::…`、`DynMemProtocolHandler::…` |

**Guest 可达主路径（唯一一条，所有 guest 入口都在这条链上）**：

```
guest VM 内动态内存客户端 (dmvsc)
  └─ VMBus 动态内存通道发包
      └─ vmwp.exe VMBus 管道传输服务（宿主进程内）
          └─ VMBusPipeIO::OnCompletion (0x180031c10)              ← IVMBusTransportClient 回调
              └─ HandleCompletions (0x180031214)
                  └─ ProcessCompletionList (0x180032634)
                      └─ OnReadCompletion (0x180031d94)           ← guest 字节落地
                          └─ DynMemDevice::OnMessageReceived (0x18001bd80)  ← IVMBusPipeIOCallbacks
                              └─ DynMemProtocolHandler::OnMessageReceived (0x18002c5a4)
                                  ├─ ProtocolVerifyMessage (0x18002ca9c) 头校验
                                  └─ 按 Type(短整型@0)+协议状态机(this+0x24) 分发 → TryProcessMessage<T> ×7
                                      └─ EvtReceived* ×7 → IDynMemDevice 回调组 → DynMemTask 队列
                                          └─ DispatchTask / FastDispatchWorkCallback → 宿主内存服务（出站）
```

---

## 1. 入口清单

**赏金档位说明**：本组件是 guest→host 的标准 Hyper-V VSP 攻击面（vmwp.exe，宿主用户态）。`$150K`（L2→L1）线不适用于本组件——L2 guest 无法直接触达 L1 宿主的 vmdynmem.dll。对 guest 可达入口，最终赔付档位由阶段 2 判定的后果决定：代码执行 `$250K`、内存泄露 `$25K`、非瞬时 DoS `$15K`；表中按当前证据给出主档并注明可选档。

### 1.1 Guest 可达入口（赏金范围内）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | `0x180031c10` | `VMBusPipeIO::OnCompletion(int,ulong,u64,OVERLAPPED*)` — 管道 I/O 完成回调（读/写完成，guest 数据到达的第一站） | 回调 | guest 发包 → vmwp 管道传输服务回调此虚表槽 | `$250K`（若 RCE；泄露 $25K；DoS $15K） | `vftable{for_IVMBusTransportClient}` @ `0x18003ac80` 槽[0]；xref `0x18003c704` |
| 2 | `0x180031214` | `VMBusPipeIO::HandleCompletions` — 完成队列分发 | 分发函数 | 同上（链路内部） | `$250K`（同上三线） | xref：`0x180031231 CALL ProcessCompletionList` |
| 3 | `0x180032634` | `VMBusPipeIO::ProcessCompletionList` — 逐项分发完成（读完成→OnReadCompletion，错误→OnError/SetState） | 分发函数 | 同上 | `$250K`（同上三线） | xref：`0x180032970/0x180032981 CALL OnReadCompletion` |
| 4 | `0x180031d94` | `VMBusPipeIO::OnReadCompletion(ulong status,ulong bytes)` — 读完成：status=0x6d(断管)/0x3e3(中止)/0=数据；数据经回调虚表槽[3] 提交 | 分发函数 | guest 每个管道读完成都经过 | `$250K`（同上三线） | `dec_PipeIO_OnReadCompletion.c`：`(**(code**)(**(this+0x2e0)+0x18))(...)` → 槽 0x18=槽[3] |
| 5 | `0x18001b9c0` | `DynMemDevice::OnClientConnected()` — guest 连接动态内存管道 | 回调 | guest 打开 DM 通道即触发 | `$15K`（DoS/状态线；若可升级 RCE 则 $250K） | `vftable{for_IVMBusPipeIOCallbacks}` @ `0x18003a990` 槽[0]；xref `0x18003a990` |
| 6 | `0x18001ba40` | `DynMemDevice::OnClientDisconnected()` — guest 断开（清标志+`Disconnect` @ 0x18002b744） | 回调 | guest 关闭通道触发 | `$15K`（同上） | 同上虚表槽[1]（`0x18003a998`）；xref `0x18002c713`（PH::OnMessageReceived 亦调 Disconnect） |
| 7 | `0x18001bd80` | `DynMemDevice::OnMessageReceived(uchar* data,u64 len,uint* out)` — **guest 消息总入口**：转发协议处理器，失败则 `DynMemDeviceKill` | 回调 | guest 每条 DM 消息 | `$250K`（若 RCE；泄露 $25K；DoS $15K） | 虚表槽[3]（`0x18003a9a8`）；xref `0x18001bd91 CALL PH::OnMessageReceived`、`DynMemDeviceKill(this)` |
| 8 | `0x18001be50` | `DynMemDevice::OnMessageSent()` — host→guest 发送完成通知 | 回调（出站） | guest 断开/不接收可影响其错误路径 | 疑似 `$25K/$15K`（出站方向，无 guest 输入数据；阶段2复核回显范围） | 虚表槽[4]（`0x18003a9b0`） |
| 9 | `0x180024100` | `DynMemDevice::SendNextMessage()` — 管道就绪时从队列取消息发送（→`DynMemProtocolHandler::SendNextMessage` @ `0x18002df44`） | 回调（出站） | 同上 | 疑似 `$25K/$15K`（同上） | 虚表槽[2]（`0x18003a9a0`） |
| 10 | `0x18001ba70` | `DynMemDevice::OnError(long hr)` — 管道错误回调 → `DynMemDeviceKill` | 回调 | guest 断管/中止 I/O 可触发 | `$15K`（DoS 线；若错误路径可利用则 $250K） | 虚表槽[5]（`0x18003a9b8`）；`dec_Dev_OnError.c` |
| 11 | `0x18002c5a4` | `DynMemProtocolHandler::OnMessageReceived(uchar*,u64)` — **协议总分发**：`ProtocolVerifyMessage` 校验后按 Type/状态机 switch | 分发函数 | guest 每条 DM 消息 | `$250K`（若 RCE；泄露 $25K；DoS $15K） | `dec_PH_OnMessageReceived.c`（switch @ `0x18002c732..0x18002c7d5`）；xref `0x18001bd91` |
| 12 | `0x18002ca9c` | `DynMemProtocolHandler::ProtocolVerifyMessage` — 消息头/尺寸校验（所有消息必经） | 分发函数（校验） | 同上 | `$250K`（同上三线） | xref `0x18002c5e2`（PH::OnMessageReceived 首调） |
| 13 | `0x18002ac78` | `TryProcessMessage<_DYNMEM_VERSION_REQUEST_MESSAGE>` — **消息类型 Type=1**（尺寸≥0x10，状态==2），→ EvtReceivedVersionRequest | 消息类型 | guest 发 DM_VERSION_REQUEST | `$250K`（若 RCE；泄露 $25K；DoS $15K） | xref `0x18002c7d5`（分发）；类型检查 `*(short*)msg!=1`；xref `0x18002ad9e` → Evt |
| 14 | `0x18002a674` | `TryProcessMessage<_DYNMEM_CAPABILITIES_REPORT_MESSAGE>` — **Type=3**（尺寸≥0x20，状态==6） | 消息类型 | guest 发 DM_CAPABILITIES_REPORT | `$250K`（同上三线） | xref `0x18002c7c8`；`*(short*)msg!=3`；xref `0x18002a79a` → Evt |
| 15 | `0x18002aa10` | `TryProcessMessage<_DYNMEM_STATUS_REPORT_MESSAGE>` — **Type=5**（尺寸≥0x30，状态 9..14） | 消息类型 | guest 发内存压力状态报告 | `$250K`（同上三线） | xref `0x18002c732`；`*(short*)msg==5`（分发处直查）；xref `0x18002ab36` → Evt |
| 16 | `0x18002a540` | `TryProcessMessage<_DYNMEM_BALLOON_RESPONSE_MESSAGE>` — **Type=7**（尺寸≥0x10，状态==0xb 且 this[0x30] 位 0x40=0） | 消息类型 | guest 发气球操作响应 | `$250K`（同上三线） | xref `0x18002c7b4`；`*(short*)msg!=7`；xref `0x18002a666` → Evt |
| 17 | `0x18002ab44` | `TryProcessMessage<_DYNMEM_UNBALLOON_RESPONSE_MESSAGE>` — **Type=9**（状态==0xd） | 消息类型 | guest 发取消气球响应 | `$250K`（同上三线） | xref `0x18002c7a1`；`*(short*)msg!=9`；xref `0x18002ac6a` → Evt |
| 18 | `0x18002a7a8` | `TryProcessMessage<_DYNMEM_HOT_ADD_RESPONSE_MESSAGE>` — **Type=0xB(11)**（尺寸≥0x10，状态==0xe） | 消息类型 | guest 发热加内存响应 | `$250K`（同上三线） | xref `0x18002c794`；`*(short*)msg!=0xb`；xref `0x18002a8ce` → Evt |
| 19 | `0x18002a8dc` | `TryProcessMessage<_DYNMEM_REMOVE_RESPONSE_MESSAGE>` — **Type=0xE(14)**（尺寸≥0x18，状态==0xb 且 this[0x30] 位 0x40=1） | 消息类型 | guest 发热移除响应 | `$250K`（同上三线） | xref `0x18002c7bb`；`*(short*)msg!=0xe`；xref `0x18002aa02` → Evt |
| 20 | `0x18002bec8` | `EvtReceivedVersionRequest(_DYNMEM_VERSION_REQUEST_MESSAGE*)` — 版本协商处理（→SendVersionResponse） | 消息处理 | guest Type=1 消息 | `$250K`（同上三线） | xref `0x18002ad9e`（TryProcess 调用）；`dec2_EvtReceivedVersionRequest.c` |
| 21 | `0x18002b980` | `EvtReceivedCapabilitiesReport(_DYNMEM_CAPABILITIES_REPORT_MESSAGE*)` — guest 能力上报处理（→TryToSetCapabilities @ 0x18002e1e0/SendCapabilitiesResponse @ 0x18002da88） | 消息处理 | guest Type=3 消息 | `$250K`（同上三线） | xref `0x18002a79a` |
| 22 | `0x18002be04` | `EvtReceivedStatusReport(_DYNMEM_STATUS_REPORT_MESSAGE*)` — guest 压力/提交页状态处理（→StatusReportReceived） | 消息处理 | guest Type=5 消息 | `$250K`（同上三线） | xref `0x18002ab36` |
| 23 | `0x18002b7b4` | `EvtReceivedBalloonResponse(_DYNMEM_BALLOON_RESPONSE_MESSAGE*)` — 气球结果处理（页范围来自 guest） | 消息处理 | guest Type=7 消息 | `$250K`（同上三线） | xref `0x18002a666`；`dec2_EvtReceivedBalloonResponse.c` |
| 24 | `0x18002be90` | `EvtReceivedUnballoonResponse` — 取消气球结果处理 | 消息处理 | guest Type=9 消息 | `$250K`（同上三线） | xref `0x18002ac6a` |
| 25 | `0x18002ba58` | `EvtReceivedHotAddResponse(_DYNMEM_HOT_ADD_RESPONSE_MESSAGE*)` — 热加结果处理（guest 报告实际加页数/GPA） | 消息处理 | guest Type=0xB 消息 | `$250K`（同上三线） | xref `0x18002a8ce` |
| 26 | `0x18002bc38` | `EvtReceivedRemoveResponse(_DYNMEM_REMOVE_RESPONSE_MESSAGE*)` — 热移除结果处理 | 消息处理 | guest Type=0xE 消息 | `$250K`（同上三线） | xref `0x18002aa02` |
| 27 | `0x18002b744` | `DynMemProtocolHandler::Disconnect` — 状态机断开复位（错误型消息或 guest 断开时） | 分发函数 | guest 发错状态 Type=1/尺寸 0x10 消息或断开 | `$15K`（状态复位/DoS 线） | xref `0x18002c713`、`0x18001ba62`（OnClientDisconnected） |
| 28 | `0x180016ee0` | `FastDispatchWorkCallback` — 线程池回调，执行 fast-dispatch 上下文（承载 guest 消息派生的任务） | 回调（线程池） | 处理 guest 消息时由 dispatch 管线投递 | `$250K`（同主入口三线） | xref `0x180015a0e`（CreateFastDispatchContext @ 0x1800159d0 注册） |
| 29 | `0x180016450` | `DynMemDevice::DispatchTask` — DynMemTask 任务队列执行（气球/热加/热移除任务，源头是 guest 响应消息） | 分发函数 | guest 响应消息 → 入队 → 此处分发 | `$250K`（同主入口三线） | keyfuncs；`dec2_DispatchTask.c` |
| 30 | `0x18003a928` | `VmDispatcher` 实现虚表组：`CreateFastDispatchContext @ 0x1800159d0`、`DeleteFastDispatchContext @ 0x180016250`、`FastDispatch @ 0x180016eb0`、`Dispatch @ 0x180016310`、`SetMaximumThreadCount @ 0x180024a90` | 分发函数（接口组） | guest 消息处理路径内部使用 | `$250K`（同主入口三线） | vftable @ `0x18003a928` 槽[0..4]（details.txt） |
| 31 | `0x18003a8c0` | `IDynMemDevice` 回调组（协议处理器→设备的 delegate，处理 guest 消息时调用）：`ReturnPages @ 0x180023910`、`PassComplete @ 0x18001ce10`、`StatusReportReceived @ 0x1800256a0`、`SendProtocolMessage @ 0x1800241d0`、`LogProtocolVersionMismatch @ 0x18001acc0`、`ProtocolIsReady @ 0x1800201e0`、`SetCapabilities @ 0x1800247d0`、`SuppressPressureReportsOnGuest @ 0x1800259c0`、`DeviceVersionSupportsNonBalancedPressureReports @ 0x1800162f0`、`DeviceVersionMaxSupportedProtocolVersion @ 0x1800162d0`、`GetMemoryOperationAlignmentPageCount @ 0x1800182b0` | 回调（内部接口组） | guest 消息处理的下游（非独立边界） | `$250K`（随调用者；泄露 $25K / DoS $15K） | `vftable{for_IDynMemDevice}` @ `0x18003a8c0` 槽[0..11]（CombinedDump） |

### 1.2 反序列化入口（清单要求层，均非 guest 直接触发 → 见排除清单）

| # | 地址 | 名称/角色 | 入口类型 | 数据来源 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 32 | `0x180023074` | `DynMemDevice::Restore(IVirtualDeviceRepository*)` — 设备保存状态反序列化 | 反序列化 | 宿主侧保存状态（.vmrs / 存储库），由 `PowerOnHandler @ 0x18001f490`（xref `0x18001f6bc`）调用，`PowerOnRestore @ 0x18001fb70` 触发 | 排除（需宿主侧还原操作；条款 2） | vftable `0x18003a628` 生命周期；xref `0x18001f6bc` |
| 33 | `0x18002d130` | `DynMemProtocolHandler::Restore(void* buf,uint,u64)` — 协议状态缓冲反序列化（页范围等） | 反序列化 | 同上（`DynMemDevice::Restore` 内调用，xref `0x1800234c9`） | 排除（同上；条款 2） | xref `0x1800234c9` |
| 34 | `0x180023b00` | `DynMemDevice::Save`（→ `DynMemProtocolHandler::Save @ 0x18002d770`，序列化出缓冲） | 反序列化（序列化方向） | 宿主侧保存操作（虚表槽[13]） | 排除（宿主侧保存操作触发；条款 2） | vftable `0x18003a628` 槽[13]（`0x18003a690`）；xref `0x180023ca8/0x180023da6` |
| 35 | `0x18000ed98` / `0x18000f3bc` | `FromConfigurationXml<DynamicMemoryDevice>` / `FromRepositoryXml<…>` — VM 配置 XML 反序列化 | 反序列化 | vmms/vmwp 提供的 VM 配置（宿主侧） | 排除（宿主配置源；条款 2/8） | keyfuncs（PDB 符号） |

---

## 2. 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| `DllGetClassObject` 导出 `0x18000da90`（实现 `0x180006e14`） | COM 基础设施，仅由宿主 COM 运行时在 vmwp 加载设备时调用；guest 无法触达 | 条款 2（需宿主侧操作触发，不跨 guest→host） |
| `DllRegisterServer` `0x18000dac0`（实现 `0x180006f84`）/ `DllUnregisterServer` `0x18000dad0`（实现 `0x180007120`） | COM 注册（写 `InprocServer32`/`ThreadingModel` 注册表，@ `0x180006fea..0x180007084`），安装/卸载时由宿主管理进程调用 | 条款 2 / 条款 8 |
| `DllCanUnloadNow` `0x18000da60` | COM 基础设施，无 guest 输入 | 条款 2 |
| `IClassFactory` 虚表 `0x18003aa38`：`QueryInterface @ 0x180029b60`、`AddRef @ 0x1800296a0`、`Release @ 0x180029c00`、`CreateInstance @ 0x1800296d0`、`LockServer @ 0x180029980` | 类厂由 vmwp `CoCreateInstance`（宿主侧）调用；实例化时宿主已持有控制权 | 条款 2 |
| `entry`（DllMain CRT 派发）`0x180002a20`（内部 `VmDllModule::DllMain @ 0x180006f20`）、`tls_callback_0` `0x180002a70` | 模块加载/线程分离生命周期回调，宿主加载器触发，无 guest 输入 | 条款 2 |
| `IVirtualDevice` 生命周期虚表 `0x18003a628`（vmwp 设备管理器调用，全部槽位）：`GetDependencies @ 0x180017da0`、`Initialize @ 0x180019a90`、`Teardown @ 0x180025a40`、`StartReservingResources @ 0x180025630`、`FinishReservingResources @ 0x180017220`、`FreeReservedResources @ 0x180017340`、`SaveReservedResources @ 0x1800240b0`、`PowerOnCold @ 0x18001f380`、`PowerOnRestore @ 0x18001fb70`、`PowerOff @ 0x18001f2a0`、`Save @ 0x180023b00`、`Resume @ 0x180023810`、`Pause @ 0x18001d3b0`、`EnableOptimizations @ 0x180016aa0`、`StartDisableOptimizations @ 0x180025590`、`FinishDisableOptimizations @ 0x1800171b0`、`Reset @ 0x180022eb0`、`PostReset @ 0x18001f110` | VM 电源/状态转换由宿主（vmwp/vmms）发起；guest 只能间接（如拒绝连接 DM 管道）影响 `Initialize`/`Pause` 内部行为，入口数据为宿主提供 | 条款 2 |
| `IMemoryOperations` 虚表 `0x18003a488`：`IncreaseMemory @ 0x180019290`、`DecreaseMemory @ 0x180015d20`、`OnServiceReset @ 0x18001beb0`、`OnMemoryParametersUpdated @ 0x18001bd60` | 由宿主内存管理/平衡服务调用（气球与热加的宿主侧决策入口）；guest 压力报告仅间接影响宿主决策，不构成对这两个函数的直接调用 | 条款 2 |
| `IVirtualDeviceMemoryInfo`（`GetMemoryInfo @ 0x180018290`、`GetTelemetryProviderHandle @ 0x18001b250`，虚表 `0x18003a6e0`）、`IQueryableResourceDevice`（`QueryResource @ 0x180020420`，虚表 `0x18003a848`）、`IModifiableResourceDevice`（`AddResource @ 0x180014be0`、`RemoveResource @ 0x180022180`、`ModifyResource @ 0x18001adf0`，虚表 `0x18003a5b8`） | 设备资源/信息查询与修改接口，仅由宿主设备树管理代码调用 | 条款 2 |
| 反序列化入口 #32–#35（`Restore`×2、`Save`×2、配置 XML×2） | 数据源为宿主侧保存状态文件/VM 配置（攻击者需宿主侧控制权才可投毒），guest 只能间接影响保存时的内容 | 条款 2（需宿主侧操作/代码执行） |
| `PipeConnectionTimerCallback @ 0x18001ea30`、`PipeConnectionTimedOut @ 0x18001e978`（`Initialize` @ `0x180019dec` 注册的线程池计时器） | 宿主侧计时器回调（guest 不连接时超时杀设备）；无 guest 数据输入 | 条款 2 |
| `VMBusPipeIO` 自身生命周期/辅助：`PrepareSelf @ 0x180032560`、`UnprepareSelf @ 0x1800335b0`、`QuiesceSelf @ 0x1800215a0`、`TerminateWorkCallback @ 0x1800334f0`（线程池）、`QueueReceiveJob @ 0x1800329c0`、`SetState @ 0x180032ff4`、`PipePause @ 0x180032154`、`PipeResume @ 0x180032368`、`PipeSendMessage @ 0x180032420`、`InitializePerformanceCounters @ 0x18003170c` | 传输引擎内部管理/出站路径；无 guest 控制的输入（ guest 仅能间接触发状态迁移） | 条款 2 |
| COM 引用计数/接口层：`DynMemDevice::QueryInterface @ 0x180020300`（及各 adjustor 变体）、`InnerQueryInterface @ 0x18001aa20`、AddRef/Release 族、`VmSharableObject` 基类虚表 `0x18003a4c8` | COM/引用基础设施，数据不含 guest 输入 | 条款 2 |
| COM 模块对象 `VmDynMemModule` 虚表 `0x18003aa68`（`InitializeSelf @ 0x18000865c`、`Finalize @ 0x180007404`、`GetTelemetryProviderGuid @ 0x18001b250` 等）及注册表抽象接口虚表 `0x18003a4f8`（Read/Write/Open/QueryValue 族） | DLL 模块级生命周期与宿主注册表封装，仅由 vmwp/COM 运行时调用 | 条款 2 |
| 保存状态流对象（ISequentialStream，虚表 `0x18003a9c8`：QI/AddRef/Release/Read/Write）与 perf 计数器接收器 `IStatisticsRegistrar` 虚表 `0x18003ad80`/`0x18003adf8` | 保存/还原数据搬运与性能统计，数据源/目的地均在宿主侧 | 条款 2 |
| 本组件全部入口在 `$150K` 线的适用性 | L2 guest 无法直接触达 L1 宿主的 vmdynmem.dll（需先经 L1 guest 协议栈）；本清单入口均按 L1 guest→宿主 赔付线评估 | $150K 线定义 |

---

## 3. 完整性声明

- **函数总数**：1279（Ghidra 分析出的全部函数；其中 413 个带 PDB IMPORTED 真实名，其余 866 个为 Ghidra 推断的 CRT/WIL/Marshal/ETW/STL 库代码）。
- **符号**：`vmdynmem.pdb` **已加载**（Ghidra PDB Universal，与二进制同目录配对；解析日志 `resolveCount: 0 / Terminated Normally`，见 `work\import_out.txt`）。所有类成员/虚表标签来自真实 PDB。
- **已覆盖入口层**：
  - **导出**：4/4（`DllCanUnloadNow`、`DllGetClassObject`、`DllRegisterServer`、`DllUnregisterServer`）+ PE entry `0x180002a20` + TLS 回调 `0x180002a70` —— 全部列出并排除。
  - **COM 注册**：`g_ObjectMap` 仅 1 个 CLSID（`{E3C82929-EDB4-475E-85A4-29AAA2A30C2D}`）；`IClassFactory` 5 槽全列出。
  - **注册回调**：
    - `IVMBusPipeIOCallbacks`（vftable `0x18003a990`）：6/6 槽全列出（#5–#10）。
    - `IVMBusTransportClient`（vftable `0x18003ac80`）：`OnCompletion`（#1）+ 生命周期槽（PrepareSelf/UnprepareSelf/QuiesceSelf 等，已排除清单）。
    - `IVirtualDevice`（vftable `0x18003a628`）：18/18 生命周期槽全列出（排除清单）。
    - `IMemoryOperations`（`0x18003a488`，4 方法）、`IVirtualDeviceMemoryInfo`（`0x18003a6e0`）、`IQueryableResourceDevice`（`0x18003a848`）、`IModifiableResourceDevice`（`0x18003a5b8`）：全列出（排除清单）。
    - 线程池回调：`FastDispatchWorkCallback`（#28）、`TerminateWorkCallback`、`PipeConnectionTimerCallback`（排除清单）。
  - **消息类型**：7/7（Type 1 版本请求、3 能力报告、5 状态报告、7 气球响应、9 取消气球响应、0xB 热加响应、0xE 热移除响应）——分发 switch + 每个 `TryProcessMessage<T>` 的类型/尺寸检查均有反编译证据；**无其他消息类型**（switch 默认分支直接返回 `0x8007139f`）。
  - **命令码 / IOCTL**：本组件无 IOCTL/命令码入口（用户态 COM DLL，无设备对象）——已验证（导入表无 VMBus/内核 API）。
  - **反序列化**：4 个（`DynMemDevice::Restore`、`DynMemProtocolHandler::Restore`、`Save`×2）+ 2 个配置 XML 解析模板实例，全部列出并注明排除依据。
  - **其余虚表**：`.rdata` 全部带 RTTI 标签的虚表（约 60 组）已逐一归类——除上述入口外均为 COM 引用计数/模块生命周期/注册表封装/保存状态流/perf 统计接收器（见排除清单），无遗漏的 guest 边界虚表。
- **未覆盖部分**：无已知缺口。CRT/WIL/Marshal(JSON)/ETW/perf-counter 库内部函数（约 866 个 ANALYSIS 函数主体）未列为入口——它们不是攻击边界，且本清单按入口层（导出/注册回调/消息类型/反序列化）已穷尽。
- **DoS/RCE 判定留待阶段 2**：本清单仅定位入口与 guest 可达性，未做校验缺口分析（按要求）。
