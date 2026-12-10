# vmtpm.dll 入口清单（Hyper-V 赏金）

> 目标：`vmtpm.dll` 10.0.26100.33296（"Microsoft TPM Device"），来自赏金靶机 MSRC-WS2025-HVHost（26100.34029）实际在用文件。
> 工具：Ghidra 12.1.4 headless（项目 `ghidra-proj\HVEntry`），`vmtpm.pdb` **已加载**（697/697 函数全部有名，非推断名）。
> 所有地址为 Ghidra 加载地址（ImageBase 0x180000000），阶段 2 可直接定位。

---

## 一、二进制判定（为什么这么找入口）

| 项 | 结论 |
|---|---|
| 组件角色 | Hyper-V **vTPM 虚拟设备**，由 **vmwp.exe（VM 工作进程，宿主用户态）** 经 VML（`onecore\vm\common\vml`）虚拟设备框架加载。PDB 源路径：`onecore\vm\dv\tpm\vdev\dll\vtpmdevice.cpp` / `vtpmemulator.cpp` |
| 入口模型 | **模型 4（COM DLL）为外壳，真正入口 = VML 虚拟设备回调**。导出仅 4 个 COM 标准函数 + entry + TLS 回调；`DllGetClassObject → g_ObjectMap`（仅 **1 个类**：`VTPM_DEVICE_ID` = `{A96A6E73-F8A3-C049-9550-A963214D259A}`，@0x180024320）→ `IClassFactory::CreateInstance`（0x180014370）→ `VTpmDevice` 对象 |
| 对象接口 | `VTpmDevice` 实现 `VirtualDevice<ServiceDependencies<ISecurityManager, IVmAmd64EmulationServices, IVmGuestMemoryAccess>>` + `IVndMmioHandler` + `IVndIoPortHandler` + `IOnlineCompatibilityInfo`（RTTI/??_7 证实） |
| **guest 触面（实测注册点）** | `VTpmDevice::PowerOn`（0x180011a60）向模拟服务注册 **IO 端口 0x1040/0x1044**（PowerOn.c:31-43）；`MapSharedMemory`（0x180013810）注册 **MMIO 页 0xFED40 = 0xFED40000**（经典 TPM TIS 基址，MapSharedMemory.c:54）并映射 guest 提供的 GPA 命令/响应页。guest 的 ACPI TPM 设备访问经 VM-exit → vmwp 分发到 IVndMmioHandler / IVndIoPortHandler 回调 |
| 引擎侧 | TPM 命令实际执行走 **RPC client**（接口 `{A4B04892-B1E0-A35C-A5E4-098751B2B4C2}`，NdrClientCall3）到宿主 vTPM 引擎服务（secure handle/trustlet 语义）；本 DLL 内嵌 `tpm12class`（TPMW8_*，微软 TPM 2.0 参考实现类）仅用于宿主发起的 NV/PPI/EK 子命令构建与响应解析 |

**档位说明**：主表各入口的档位 = 该入口被攻破时可走的**最高**赔付线（guest 数据进入宿主进程解析 → 理论上限 $250K）；同一入口若只达成信息泄露按 $25K、宿主非瞬时 DoS（vmwp 挂死 ≥15 分钟/需人工启停）按 $15K 赔付。标「疑似」的行是本清单阶段无法证实该线可达的。

---

## 二、入口清单（guest 可达 = 在赏金范围）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 0x180013db0 | `VTpmDevice::NotifyMmioWrite` | 回调（IVndMmioHandler 槽5） | guest 对 MMIO 0xFED40000 页写：偏移 0x08 → `CancelTpmCommand(值)`；偏移 0x0C → 置标志并 SetEvent 唤醒命令工作线程（提交 TPM 命令） | $250K | vtable 0x1800256f0+0x28 = 0x180013db0（Ghidra vtable dump）；NotifyMmioWrite.c:34-66 |
| 2 | 0x180013cc0 | `VTpmDevice::NotifyMmioRead` | 回调（IVndMmioHandler 槽4） | guest 读 MMIO 寄存器页：偏移 {0x00,0x08,0x0C,0x30}（启用副 bank 后 0x40-0x6F），返回 emulated ID/状态（0x81/0x82、0x4011），`memcpy` 到读缓冲（偏移钳制 <0x30） | $25K（疑似：需越界拷贝泄露宿主内存才达线） | vtable 0x1800256f0+0x20 = 0x180013cc0；NotifyMmioRead.c:22-49 |
| 3 | 0x180013ba0 | `VTpmDevice::NotifyIoPortWrite` | 回调（IVndIoPortHandler 槽5） | guest 写 IO 端口 **0x1040**（索引/数据协议）：索引 1 → `MapSharedMemory(guest GPA)`；索引 7 → `ProcessPPIOperations(值)`；索引 8/0x20/0x41 → 存设备状态（索引寄存器值由 guest 控制） | $250K | vtable 0x180025728+0x28 = 0x180013ba0；NotifyIoPortWrite.c:26-47；注册见 PowerOn.c:31-34 |
| 4 | 0x180013a60 | `VTpmDevice::NotifyIoPortRead` | 回调（IVndIoPortHandler 槽4） | guest 读 IO 端口 **0x1044**，按已存索引选择子 {2,3,5,6,7,8,0x40} 返回值；**选择子 8 直接调用 `ProcessPPIOperations`** | $250K | vtable 0x180025728+0x20 = 0x180013a60；NotifyIoPortRead.c:27-53 |
| 5 | 0x180013810 | `VTpmDevice::MapSharedMemory` | 命令码分发（共享内存映射） | guest 经 IO 端口协议（索引 1）提交**任意 guest GPA** → 把 GPA 和 GPA+0x1000 两个 0x1000 页（"VTpm" 命令/响应缓冲）映射进 vmwp 进程；此后 `ExecuteTpmCommandFromGuest` 直接从该映射读 guest 数据 | $250K（GPA 完全由 guest 提供） | NotifyIoPortWrite.c:33 调用（xref 0x180013c5d）；MapSharedMemory.c:40-83 |
| 6 | 0x180011de4 | `VTpmDevice::ProcessPPIOperations` | 命令码分发（PPI） | guest IO 端口协议触发（NotifyIoPortRead 选择子 8 / NotifyIoPortWrite 索引 7）；`IsSupportedPPIOperation` 白名单校验（{0-5,9,10,0xB,0xE,0xF,0x10,0x15,0x16,0x17}）后登记 pending PPI 操作（this+0x1a4） | $250K | NotifyIoPortRead.c:45 / NotifyIoPortWrite.c:36（xref 0x180013b0b、0x180013c50）；ProcessPPIOperations.c；IsSupportedPPIOperation.c:10-51 |
| 7 | 0x18000f538 | `VTpmDevice::ExecutePendingPPI` | 命令码分发（PPI 执行） | 执行 guest 上电前请求的 pending PPI（下次 PowerOnCold 冷启动时执行，无宿主管理员介入）：op 5/0xE/0x15/0x16 → `Tpm2ClearControl`+`Tpm2Clear`；op 0x17 → `Tpm2SetPcrBanks` → 进入本地 tpm12class 引擎构建/解析子命令 | $250K | InitializeDeviceStateCold（0x180010a6b）调用（xref）；ExecutePendingPPI.c:19-34 |
| 8 | 0x18000ea10 | `VTpmDevice::CancelTpmCommand` | 命令码分发（取消） | guest MMIO 写偏移 0x08 触发 → RPC opnum 7（`RpcVTpmSetCancelFlag`）发给引擎服务 | $250K（链路；本体仅转发 1 个 flag，疑似低危） | NotifyMmioWrite.c:44（xref 0x180013f14）；CancelTpmCommand.c:23 |
| 9 | 0x180013690 | `VTpmDevice::s_ExecuteTpmCommand`（静态工作线程） | 回调（worker 线程主循环） | `StartIo` 为其 CreateThread 的线程体；WaitForMultipleObjects 3 事件：timer → `RenewEkCert`；**guest 命令事件 → `ExecuteTpmCommandFromGuest`**；事件 2 → 退出 | $250K | StartIo.c:50 `CreateThread(s_ExecuteTpmCommand)`；s_ExecuteTpmCommand.c:26-37 |
| 10 | 0x18000f604 | `VTpmDevice::ExecuteTpmCommandFromGuest` | 命令码分发（TPM2 命令提交） | 从 guest 共享映射页读 TPM2 命令头（+2 处大端 size，guest 控制），`size < 0x1001` 才放行 → RPC opnum 4 `RpcVTpmExecuteCommand`（命令体跨进程交引擎服务解析，MIDL 编组在本 DLL 内运行） | $250K | s_ExecuteTpmCommand.c:33 调用（xref 0x1800136ff）；ExecuteTpmCommandFromGuest.c:27-44 |

---

## 三、排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| `entry` 0x1800017f0（_DllMainCRTStartup）、`DllMain` 0x18000b144（真体，thunk 0x18000c564）、`tls_callback_0` 0x180001840 | PE/TLS 加载回调，仅宿主 loader 触发，无 guest 数据 | 不跨 guest→host 边界（攻击者非 guest） |
| `DllCanUnloadNow` 0x18000c520 | COM 内务，无攻击面 | 无对应赔付档位 |
| `DllGetClassObject` 0x18000c550（真体 0x18000b038） | COM 类厂查找（`g_ObjectMap`@0x18002c010，唯一 CLSID `{A96A6E73-F8A3-C049-9550-A963214D259A}`），仅 vmwp/VML 框架在宿主进程内调用；guest 无法触发 COM 装载 | 出范围第 2 条（需宿主侧代码执行才能触发） |
| `IClassFactory::CreateInstance` 0x180014370、`LockServer` 0x180014800、类厂 QI/AddRef/Release 0x180014a60/0x1800141c0/0x180014b00、`CreateUnknown` 0x180014500、`OnFirstUserAdded` 0x180014888、`LockServerForClassObject` 0x180014870 | 同上：宿主 COM 创建路径；是到达主表对象的**必经网关**但本身无 guest 数据 | 出范围第 2 条 |
| `VTpmDevice::QueryInterface` 0x180011e40（IID：`0693ED7D-8A8A-4D87-A468-1103B8C63D9C`→主接口、`52604D3A-B620-4CB7-AB32-9950E6F4A809`→IVndIoPortHandler(+0xF8)、`DCF3C21F-A132-4220-A215-483ECB01C00A`→IVndMmioHandler(+0x100)、`E072ACFD-591D-4623-84E9-53D6EB948815`→IOnlineCompatibilityInfo(+0x108)）、`InnerQueryInterface` 0x180011020/0x180014780、AddRef/Release 及 adjustor 系列 0x18000e840/0x180011f40/0x18000e880/0x180011f90/0x18000e8a0/0x180011fb0/0x18000e8c0/0x180011fd0、`InnerAddRef`/`InnerRelease` 0x180010ff0/0x180011110、`OnAddRefBounce` 0x180011520、`OnReleaseUnderflow` 0x180011720、`OnLastUserRemoved` 0x180011618、`QuiesceSelf` 0x180011ed0/0x180014a88、`UnprepareSelf` 0x180014bb0/0x180014bc8、`NotifyUnregistered` 0x180013f50/0x180011510、`NotifyUnprepared` 0x180011468、`VmSharableObject` 引用计数（vtable 0x18001f1b0） | VML/VmCom 对象生命周期管线，由宿主框架调用，不处理 guest 数据 | 不跨 guest→host 边界 |
| VirtualDevice 生命周期回调（vtable 0x180025638，槽位已映射）：`GetDependencies` 0x18000f880、`Initialize` 0x180010160、`Teardown` 0x1800130f0、`StartReservingResources` 0x180013010、`FinishReservingResources` 0x18000f7a0、`FreeReservedResources` 0x18000f810、`SaveReservedResources` 0x180012b30、`PowerOnCold` 0x180011c20、`PowerOnRestore` 0x180011d10、`PowerOff` 0x180011960、`Save` 0x180012570、`Resume` 0x18000f730（vtable 槽14 与槽18 同实现，槽18 疑似 Restore/冻结变体，未确认）、`Pause` 0x180011760、`EnableOptimizations` 0x18000f4d0、`StartDisableOptimizations` 0x180012d00、`Reset` 0x1800124e0、`PostReset` 0x180011880 | vmwp 设备框架在**宿主侧**按 VM 电源/暂停/保存流程调用（PowerOn→注册 guest 端口→主表入口激活）。guest 不能发起 | 出范围第 2 条（需宿主侧操作） |
| `InitializeDeviceStateCold` 0x180010964 | 宿主冷启动路径（调 StartIo/ExecutePendingPPI/DefineNvRamForEkCert/Tpm2HierarchyControl/Tpm2SetPcrBanks）；其子调用对 guest 的影响已由主表 #7 覆盖 | 出范围第 2 条 |
| **`InitializeDeviceStateRestore` 0x180010b88 —— 反序列化入口** | 从 VM 仓库（宿主保存状态）读取 `vtpm_engine_runtime_state`（SHA-256 哈希校验，"Engine runtime state corrupted" 路径）与 `vtpm_device_saved_state`，并按仓库保存的 GPA 重建共享映射。触发需宿主执行**保存/还原/检查点**操作（管理员/编排动作），缓冲帧由宿主引擎服务写入，guest 不能直接控制缓冲 → 排除。**疑似备注**：若阶段 2 证明 guest 可影响 runtime_state 内容且还原可在无管理员动作下发生，需复核 | 出范围第 2/8 条 |
| `StartIo` 0x180012d68 | 宿主框架调用（PowerOn/Restore 末尾）；创建等待定时器 + 命令工作线程（guest 命令环的**启动点**，本身不解析 guest 数据）；版本 >0x801 时 RPC opnum 9 CreateReport | 出范围第 2 条 |
| `RenewEkCert` 0x180011fe4 | worker 定时器触发（宿主配置节奏），delay-load `ext-ms-win-hyperv-hgs-l1-1-0.dll!HgsIssueCertificate`（HGS 主机证明网络功能） | 出范围第 2 条；宿主网络功能 |
| `LogEkPubHash` 0x1800111ac、`SaveCompatibilityInfo` 0x180012950（IOnlineCompatibilityInfo vtable 0x180025760）、`SetVirtualMachineId` 0x180012b74、`VerifyVdevVersion` 0x1800133c8、`VmEventReportCommon` 0x1800134e8、`VmCreateDataDescriptors` 0x18000dc74、`CleanupDeviceState` 0x18000eb10、`VmEventReportCommon` 系列 | 宿主诊断/兼容性/事件上报辅助，宿主框架调用 | 不跨 guest→host 边界 |
| `DefineNvRamForEkCert` 0x18000f3c4、`DefineNvIndex` 0x18000c62c、`UndefineNvIndex` 0x18000d490、`WriteNvIndex` 0x18000d700 | EK/CA 证书 NV 索引管理，宿主冷启动/证书供给路径调用（经本地 tpm12class 构建子命令）；guest 无直接调用路径 | 出范围第 2 条 |
| `Tpm2Clear` 0x18000c864、`Tpm2ClearControl` 0x18000c9f4、`Tpm2SetPcrBanks` 0x18000d104、`Tpm2HierarchyControl` 0x18000cd74、`Tpm2ResetDevice` 0x18000cf88、`Tpm2GetPcrSha384Enabled` 0x18000cb8c、`Tpm2LogResponse` 0x18000cf14 | PPI/冷启动路径的**内部子分发**（对 guest 的可达性已由主表 #6/#7 覆盖，入口不算独立条目） | —（非独立入口） |
| `TrustletExecuteCommand` 0x18000d3bc、`ConnectTrustlet` 0x18000ec48（含 RPC opnum 0 OpenSecureHandle / opnum 8 SetTargetVersion） | vTPM 引擎服务安全通道（宿主本地 RPC/secure handle），Initialize 时建立；数据来自宿主引擎侧 | 出范围第 2 条 |
| **RPC client 接口** `{A4B04892-B1E0-A35C-A5E4-098751B2B4C2}`（NDR20 传输语法；RPC_CLIENT_INTERFACE@0x18001fc40，GUID 静态解码标「疑似」）opnum：0 `RpcVmspOpenSecureHandle`、1 关闭 secure handle（Teardown，0x1800130f0 内）、2 `RpcVTpmInitialize` 0x18000a06c、3 `RpcVTpmShutdown`（Tpm2ResetDevice 内）、4 `RpcVTpmExecuteCommand` 0x18000a00c、5/6 `RpcVTpmGetRuntimeSize/GetRuntimeState`（Save 0x180012570 内）、7 `RpcVTpmSetCancelFlag`（CancelTpmCommand 内）、8 `RpcVTpmSetTargetVersion`（ConnectTrustlet 内）、9 `RpcVTpmCreateReport`（StartIo 内） | ncalrpc **宿主本地** RPC（RpcBindingSetAuthInfoExW），只有已具宿主代码执行的进程能直接调用；guest 的命令仅经 opnum 4 转发，解析在引擎服务（另一个二进制，不在本清单范围） | 出范围第 2 条 |
| **RPC server（回调）接口**：dispatch 表 0x18001f0e8-0x18001f100（`NdrServerCall2`/`NdrServerCallAll`），manager `RpcPersistVTpmDataCallback` 0x1800137f0 → `VTpmDevice::PersistState` 0x180011800，`MIDL_user_allocate/free` 0x1800137a0/0x1800137c0 | 宿主本地引擎服务回调进 vmwp 持久化 TPM 数据；注册由宿主 RPC 基础设施完成（映像中 RPC_SERVER_INTERFACE@0x180035a40 为空、无 RpcServerRegisterIf 导入 → GUID 未确认），guest 无法到达 | 出范围第 2 条 |
| `VmTpmModule` 模块对象（vtable 0x18001f2a8）、`_RegisterClass` 0x180014c60、`_UnregisterClass` 0x180015170、`DllRegisterServer` 0x18000c580（真体 0x18000b1a8）、`DllUnregisterServer` 0x18000c590（真体 0x18000b344）、`Initalize` 0x18000b790（模块初始化）、`Finalize` 0x18000b384 | VML 模块 COM 自注册/生命周期，宿主 regsvr/加载路径，需宿主管理员 | 出范围第 8 条 |
| `tpm12class` 引擎类族：`TPMW8_COMMAND::Execute` 0x180018e34、`TPMW8_SESSION`（KDFa 0x18001951c、Authenticate 0x180017c10、CalcSessionKey 0x18001809c 等）、`TPMW8_NV_*`、`CmdBuf*`（0x18001c9cc-0x18001ce30）、`TpmApi*` 平台回调（0x18001bd38-0x18001c518） | 进程内 TPM2 参考实现的命令构建/响应解析，供宿主发起的 NV/PPI/EK 子命令使用；输入来自宿主引擎服务（可信侧）。TPM2_CC_* 的**完整命令分派在引擎服务**，不在本二进制 | —（内部，非入口；stage-2 若查引擎服务另立项） |
| WIL/VML/CRT/ETW/延迟加载机制（`VmlDebugTrace`、`LogFailure`、`DelayLoad_HgsIssueCertificate` 等 ~450 函数） | 支撑库，无攻击面入口 | — |

---

## 四、完整性声明

- **函数总数**：697（FunctionManager 统计），其中 39 个 thunk；**全部有符号名** —— `vmtpm.pdb` 经 Ghidra 12 PDB Universal **加载成功**（0 个 `FUN_xxxxxxxx`），函数名与角色均为真实符号，非推断。
- **入口层覆盖**：
  - **注册回调**：4 个 COM/设备接口 vtable 逐槽映射完毕 —— IClassFactory（0x180025608，5 槽）、VirtualDevice（0x180025638，21 槽）、IVndMmioHandler（0x1800256f0，6 槽）、IVndIoPortHandler（0x180025728，6 槽）、IOnlineCompatibilityInfo（0x180025760，4 槽）+ VmComObject/VmSharableObject/VmTpmModule（0x18001f1b0/0x18001f1e8/0x18001f2a8）+ 工作线程 `s_ExecuteTpmCommand` + TLS 回调。映像内全部 16 组 `??_7`/vftable 符号（含 tpm12class 11 组与异常类组）均已枚举并归类。
  - **命令码层**（本组件的"消息类型"）：① MMIO 寄存器偏移：读 {0x00,0x08,0x0C,0x30}、副 bank 0x40-0x6F、写 {0x08,0x0C}；② IO 端口协议：0x1040 写索引/数据（索引 {1,7,8,0x20,0x41}）、0x1044 读选择子 {2,3,5,6,7,8,0x40}；③ PPI 操作码白名单 {0,1,2,3,4,5,9,10,0xB,0xE,0xF,0x10,0x15,0x16,0x17}（IsSupportedPPIOperation）；④ RPC client opnum 0-9（已逐一对应调用点）；⑤ RPC server op：PersistVTpmData（1 个 manager）。
  - **导出**：6/6 全列（DllCanUnloadNow、DllGetClassObject、DllRegisterServer、DllUnregisterServer、entry、tls_callback_0）。
  - **反序列化入口**：`InitializeDeviceStateRestore`（仓库恢复，SHA-256 校验）、`PersistState`、`Save`/`SaveReservedResources`/`SaveCompatibilityInfo`（序列化方向）——均已定位并排除（见排除清单）。
  - **guest 可达路径**：每条均已用注册点反编译坐实（IO 0x1040/0x1044 注册于 PowerOn.c:31-43；MMIO 页 0xFED40 注册于 MapSharedMemory.c:54；命令线程 StartIo.c:50）。
- **未覆盖部分及原因**：
  1. **TPM2_CC_* 命令码全集**：TPM2 命令的真正分派/解析在宿主 vTPM 引擎服务（独立二进制，RPC 接口 `{A4B04892-...}` 对端），不在 vmtpm.dll —— 需对引擎服务另出清单。
  2. RPC server 接口 GUID：静态映像中 RPC_SERVER_INTERFACE（0x180035a40）为空、无 RpcServerRegisterIf 导入 → **未确认**（运行时由宿主 RPC 基础设施注册）；client 接口 GUID 为静态结构解码，标「疑似」。
  3. VirtualDevice vtable 槽 18（与 Resume 同实现 0x18000f730）对应的虚函数名**未确认**（PDB 中无独立符号，疑似 Restore/冻结变体）。
- **符号**：已加载（PDB Universal，函数/类型真实）。
- **方法记录**：Ghidra headless 导入+全量分析 13s；自写脚本 `work\Inventory.java`、`Dump1.java`（vtable 逐槽 + 全 xref）、`Dump2.java`（g_ObjectMap + RPC 表）、`Dump3.java`（GUID 字节），85 个关键函数反编译存于 `work\decomp\`。
