# vmsifproxystub.dll 入口清单（Hyper-V 赏金）

> 目标文件：`D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifproxystub.dll`（50,608 字节，x64，ImageBase 0x180000000，文件版本 10.0.26100.3037）
> 来源：赏金靶机 `MSRC-WS2025-HVHost`（Windows Server 2025 Datacenter，26100.34029）实际在用文件
> 工具：Ghidra 12.1.4 headless（项目 `ghidra-proj\HVEntry`）+ PDB（`vmsifproxystub.pdb`，已加载，函数与数据符号均为真实名）
> 日期：2026-12-10

---

## 一、入口模型判定

**模型：普通/COM DLL 的变体 —— MIDL 生成的 RPC/COM 代理-存根 DLL（Proxy/Stub，"stubless/NDR64 数据驱动"形态）**

判定证据（全部实测）：

| 判定点 | 结果 |
|---|---|
| 版本资源 FileDescription | `IVmsManagementEvents Interface Proxy/Stub` |
| 导出表（5 个） | `DllCanUnloadNow / DllGetClassObject / DllRegisterServer / DllUnregisterServer / GetProxyDllInfo`（COM 标准代理 DLL 五件套） |
| 导入表 | 除 CRT 外**仅有 RPCRT4.dll 的 6 个 Ndr 函数**（NdrDllCanUnloadNow/NdrOleFree/NdrOleAllocate/NdrDllUnregisterProxy/NdrDllRegisterProxy/NdrDllGetClassObject），无其他业务依赖 |
| PDB 数据符号 | `vmsmanagementevents_ProxyFileInfo`(0x40C0)、`_vmsmanagementevents_ProxyVtblList`(0x4110)、`_vmsmanagementevents_StubVtblList`(0x43D0)、`_IVmsManagementEventsProxyVtbl`(0x4448)、`_IVmsManagementEventsStubVtbl`(0x4500)、`IID_IVmsManagementEvents`(0x5128)、`_RpcTransferSyntax_2_0`(0x4B88)、`_NDR64_RpcTransferSyntax_1_0`(0x50C8) |
| 接口 IID = PS CLSID | `{71710533-BEBA-4937-8319-B5DBEF9CCC36}`（0x5128，DllGetClassObject 直接把它当 pProxyClsid 传给 NdrDllGetClassObject —— MIDL 默认 CLSID==IID） |
| .text 内容 | 仅 CRT + 5 个导出壳，**没有任何 per-method 封送/解封函数**（.pdata 40 个 RUNTIME_FUNCTION 全部对上号） |

**关键结构结论**：本 DLL 是数据驱动的 NDR64+NDR20 双语法代理-存根。每个接口方法的"入口"不是本 DLL 里的函数，而是 `.rdata` 中的 **NDR64 过程格式块**（26 个方法 × 各 1 块，指针表在 0x4300）。真正的解释执行体（`Ndr64StubCall`/`NdrProxyCall` 一族）与代理/存根对象的 COM vtable（QI/AddRef/Release/Connect/Invoke）全部由 RPCRT4 提供；本 DLL 贡献格式数据 + MIDL 结构。

**组件在宿主侧的使用方（可达路径依据）**：`vmcompute.exe`（Hyper-V Host Compute Service）二进制中含本 IID `{71710533-...}` 的 3 处引用（本机 19041 版实测；26100 未验证——`未确认`）。`vmsif.dll`/`vmsifcore.dll`（"Hyper-V Virtual Switch Driver Interface Library"，同族组件）不含该 IID。

---

## 二、入口清单

> 共 33 行：7 个代码入口 + 26 个方法级反序列化入口。
> 「guest 可达路径」对方法级入口统一为下述路径 A（各行仅写差异）：
>
> **路径 A（疑似，未确认）**：guest VM 内的操作改变虚拟机/vSwitch 状态 → 宿主 vmcompute.exe 侧产生 `IVmsManagementEvents` 事件回调 → 跨进程/跨套间 COM 调用经 RPCRT4 封送 → 宿主侧进程加载本 DLL（DllGetClassObject→PSFactoryBuffer），RPCRT4 NDR64 解释器按本 DLL 中该方法对应的格式块解组参数并分发给宿主 sink 对象。**guest 只能影响参数"值"（疑似通道），NDR 框架由宿主侧封送器生成；guest 对框架字节的直接控制未确认。**

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 0x1800013C0 | `entry`（_DllMainCRTStartup，CRT 启动） | PE 入口点 | 无（宿主进程加载时由加载器调用） | 排除（需宿主侧代码执行才能触发——第 2 条；无 guest 数据） | .pdata 0x1800013C0-0x1800013FD；反编译：`if (param_2==1) __security_init_cookie(); dllmain_dispatch(...)` |
| 2 | 0x180001F8C | `DllMain`（ATTACH 时仅 `DisableThreadLibraryCalls`，存 `hProxyDll`） | 回调（进程/线程附加） | 无（宿主 COM/加载器调用） | 排除（第 2 条；仅 4 行，无 guest 数据） | 反编译 0x180001F8C：`hProxyDll=param_1; DisableThreadLibraryCalls(param_1)`；hProxyDll@0x180006698（PDB 符号） |
| 3 | 0x180001F20 | `DllCanUnloadNow`（导出序号 1）→ `NdrDllCanUnloadNow(&gPFactory)` | 导出 | 无（宿主 COM 运行时调用；`gPFactory` 为宿主侧状态） | 排除（第 2 条） | 0x180001F20: `lea rcx,[rip+0x4751]`→0x6678(gPFactory)；`call [0x180004910]`=__imp_NdrDllCanUnloadNow；反编译一致 |
| 4 | 0x180001F40 | `DllGetClassObject`（导出序号 2）→ `NdrDllGetClassObject(rclsid, riid, ppv, &aProxyFileList@0x40A8, &IID@0x5128, &gPFactory@0x6678)`。**整条链路的总闸**：宿主进程激活 `{71710533-...}`（PSFactoryBuffer）时执行，此后 RPCRT4 才能按本 DLL 的格式数据创建代理/存根对象 | 导出 | 无直达（rclsid/riid 由宿主 COM 运行时传入；仅做 IID/CLSID 指针比对，不解析 guest 数据） | 排除（第 2 条） | 0x180001F74 `call [0x180004938]`=__imp_NdrDllGetClassObject；参数链（raw 字节）：`mov rax,[rip+0x215D]`→0x40A8，`mov r10,[r10]`→StubVtbl.piid=0x5128，`lea r9`→0x6678；反编译一致 |
| 5 | 0x180001FC0 | `DllRegisterServer`（序号 3）→ `NdrDllRegisterProxy(hProxyDll, &aProxyFileList, &IID)`，写 HKCR\Interface\{71710533-...} 与 PS CLSID 注册项 | 导出 | 无（宿主管理员/servicing 执行 regsvr32/servicing 才调用） | 排除（第 8 条：需宿主管理员操作；且属 Tampering/配置类，无赔付档位） | 0x180001FE7 `call [0x180004930]`=__imp_NdrDllRegisterProxy；`mov rcx,[0x6698]`(hProxyDll)、`lea rdx,[0x40A8]`、r8=0x5128（raw 字节逐条核对） |
| 6 | 0x180002000 | `DllUnregisterServer`（序号 4）→ `NdrDllUnregisterProxy(hProxyDll, &aProxyFileList, &IID)` | 导出 | 无（同上，宿主管理员/servicing） | 排除（第 8 条） | 0x18000202E `call [0x180004928]`=__imp_NdrDllUnregisterProxy；其余同上（raw 字节核对） |
| 7 | 0x180002040 | `GetProxyDllInfo`（序号 5）→ 返回 `&aProxyFileList`(0x40A8) 与 `&IID`(0x5128)，调试/枚举辅助 | 导出 | 无（宿主侧调用；只回传内部指针） | 排除（第 2 条） | 0x180002040 raw：`lea rax,[rip+0x2061]`→0x40A8→`mov [rcx],rax`；`mov rax,[r8]`→0x5128→`mov [rdx],rax` |
| 8 | 0x1800046C8 | 方法格式块 #0（表槽 0x180004300，1 参数，栈 0x00） | 反序列化（NDR64 方法格式） | 路径 A（疑似） | 疑似 $250K/$25K/$15K（后果未确认，见注） | 表槽 0x180004300→0x46C8（重定位确认）；块头 raw `43 01 08 00 10 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 01 00 00 00 ec 50 00 80 01 00 00 00`（FormatCode 0x4301，参数表→0x50EC） |
| 9 | 0x1800046F0 | 方法格式块 #1（槽 0x180004308，3 参数，栈 0x00） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004308→0x46F0；块头 `43 01 0c 00 20 00 … 03 00 00 00 c4 50 00 80 01` |
| 10 | 0x180004798 | 方法格式块 #2（槽 0x180004310，2 参数，栈 0x00；被 9 个槽共用，见 #16-#23） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004310→0x4798；块头 `43 01 0c 00 18 00 … 02 00 00 00 c4 50 00 80 01` |
| 11 | 0x1800045B0 | 方法格式块 #3（槽 0x180004318，3 参数，栈 0x48） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004318→0x45B0；块头 `43 01 0c 00 20 00 48 00 … 03 00 00 00` |
| 12 | 0x1800045B0 | 方法格式块 #4（槽 0x180004320，同块复用） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004320→0x45B0 |
| 13 | 0x180004530 | 方法格式块 #5（槽 0x180004328，6 参数，栈 0x0D） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004328→0x4530；块头 `43 01 0c 00 38 00 00 00 0d 00 00 00 08 00 … 06 00 00 00` |
| 14 | 0x1800046F0 | 方法格式块 #6（槽 0x180004330，同块 #1 复用） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004330→0x46F0 |
| 15 | 0x180004620 | 方法格式块 #7（槽 0x180004338，9 参数，栈 0xA4，flags 0x2C——全接口最大的一个；#8 同块） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004338→0x4620；块头 `43 01 2c 00 50 00 00 00 a4 00 00 00 08 00 … 09 00 00 00 c4 50 00 80 01`；参数内含→0x4BD4/0x4B80/0x45F8 |
| 16 | 0x180004620 | 方法格式块 #8（槽 0x180004340，同块 #7 复用） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004340→0x4620 |
| 17 | 0x180004290 | 方法格式块 #9（槽 0x180004348，5 参数，栈 0x90） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004348→0x4290；块头 `43 01 0c 00 30 00 90 00 … 05 00 00 00` |
| 18 | 0x180004150 | 方法格式块 #10（槽 0x180004350，6 参数，栈 0x16） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004350→0x4150；块头 `43 01 0c 00 38 00 16 00 … 06 00 00 00` |
| 19 | 0x1800043E0 | 方法格式块 #11（槽 0x180004358，5 参数，栈 0x16） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004358→0x43E0；块头 `43 01 0c 00 30 00 16 00 … 05 00 00 00` |
| 20 | 0x1800041D0 | 方法格式块 #12（槽 0x180004360，6 参数，栈 0x16；#13 同块） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004360→0x41D0；块头与 #18 同型（`38 00 16 00`，6 参数） |
| 21 | 0x1800041D0 | 方法格式块 #13（槽 0x180004368，同块复用） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004368→0x41D0 |
| 22 | 0x180004740 | 方法格式块 #14（槽 0x180004370，4 参数，栈 0x00） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004370→0x4740；块头 `43 01 0c 00 28 00 … 04 00 00 00` |
| 23 | 0x180004798 | 方法格式块 #15（槽 0x180004378，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004378→0x4798 |
| 24 | 0x180004798 | 方法格式块 #16（槽 0x180004380，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004380→0x4798 |
| 25 | 0x180004798 | 方法格式块 #17（槽 0x180004388，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004388→0x4798 |
| 26 | 0x180004798 | 方法格式块 #18（槽 0x180004390，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004390→0x4798 |
| 27 | 0x180004798 | 方法格式块 #19（槽 0x180004398，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x180004398→0x4798 |
| 28 | 0x180004798 | 方法格式块 #20（槽 0x1800043A0，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x1800043A0→0x4798 |
| 29 | 0x180004798 | 方法格式块 #21（槽 0x1800043A8，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x1800043A8→0x4798 |
| 30 | 0x180004798 | 方法格式块 #22（槽 0x1800043B0，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x1800043B0→0x4798 |
| 31 | 0x180004798 | 方法格式块 #23（槽 0x1800043B8，2 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x1800043B8→0x4798 |
| 32 | 0x1800046F0 | 方法格式块 #24（槽 0x1800043C0，3 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x1800043C0→0x46F0 |
| 33 | 0x1800046F0 | 方法格式块 #25（槽 0x1800043C8，3 参数） | 反序列化 | 路径 A（疑似） | 疑似 $250K/$25K/$15K | 槽 0x1800043C8→0x46F0 |

**「疑似 $250K/$25K/$15K」说明**：这 26 个格式块是本组件唯一的攻击面层。若后续在 NDR64 解释路径（RPCRT4 解释器 + 本 DLL 格式数据 + 宿主 sink）发现可利用缺陷，后果决定档位：宿主进程代码执行→$250K；内存信息泄露→$25K；宿主非瞬时 DoS→$15K。**当前未确认任何缺陷**；且 guest 对进入解组的字节只有"值"层面的疑似影响力（框架由宿主封送器生成），可利用性存疑——这正是阶段 2 要裁决的问题，本清单不做漏洞判断。

---

## 三、支撑数据结构（非入口，供阶段 2 定位；不重复计入入口）

| 地址 | PDB 符号/推断角色 | 说明 |
|---|---|---|
| 0x180004010 | MIDL_STUB_DESC | pfnAllocate=NdrOleAllocate(0x1EF0)、pfnFree=NdrOleFree(0x1EE0)、TypeFormats→0x50F2、RpcInterfaceInformation=NULL |
| 0x1800040A8 | `aProxyFileList`（gProxyFileList[]） | {0x40C0, NULL}；GetProxyDllInfo/DllGetClassObject/RegisterServer 全部引用 |
| 0x1800040C0 | `vmsmanagementevents_ProxyFileInfo` | {pProxyVtblList=0x4110, pStubVtblList=0x43D0, pNamesList=NULL, pIIDList=NULL, …, cInterfaces=1, ThunkVersion=0x1000}——**接口名字符串/方法名不存在于本二进制** |
| 0x180004110 | `_vmsmanagementevents_ProxyVtblList` | {0x4448, NULL} |
| 0x1800043D0 | `_vmsmanagementevents_StubVtblList` | {0x4500, NULL} |
| 0x180004120 | 代理侧解释器描述（疑似 NDR20 语法表） | {StubDesc=0x4010, ProcString=0x4BE2, FmtOffsets=0x4B9A, NDR20语法=0x4B88, count=2, 0x4460} |
| 0x180004250 | 存根侧解释器描述（疑似 MIDL_SERVERINFO，NDR64） | {StubDesc=0x4010, DispatchTable=NULL（印证无 per-method 代码）, 0x4BE2, 0x4B9A, 0, NDR64语法=0x50C8, count=2, 0x4460} |
| 0x180004448 | `_IVmsManagementEventsProxyVtbl`（仅头） | {解释器描述=0x4120, piid=0x5128}；方法槽由 RPCRT4 运行时构造 |
| 0x180004500 | `_IVmsManagementEventsStubVtbl`（仅头） | {piid=0x5128, ServerInfo=0x4250, 0x1D}——0x1D=29（疑似 vtable 槽总数，含 IUnknown 前三槽；`未确认`） |
| 0x180005128 | `IID_IVmsManagementEvents` | `{71710533-BEBA-4937-8319-B5DBEF9CCC36}`；0x44B0 另有一份内联副本（语法 ID 形式，版本 1.0） |
| 0x180004B9A | 偏移表（ushort ×29，至 0x4BD4） | 26 个非零项单调递增（0x20…0x4B2），疑似每方法在 0x4BE2 字节流中的偏移；前导 3 项语义未确认 |
| 0x180004BE2 | NDR64 格式字节流（疑似 ProcFormatString 基址） | 偏移表 26 项都落到 `33 6c` 开头的同类条目上（0x4BE2/0x4C02/0x4C2E…已抽查吻合）；精确角色待阶段 2 |
| 0x1800050F2 | TypeFormatString（MIDL_STUB_DESC.pFmtTypes） | 类型格式字节流 |
| 0x180004B88 / 0x1800050C8 / 0x180004460 | `_RpcTransferSyntax_2_0` / `_NDR64_RpcTransferSyntax_1_0` / NDR20 语法 ID 副本 | 证明 NDR20+NDR64 双语法支持 |
| 0x180006678 / 0x180006698 | `gPFactory` / `hProxyDll` | PSFactoryBuffer 实例与模块句柄（.data） |

---

## 四、排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| `entry`(0x1800013C0) / `DllMain`(0x180001F8C) | 由宿主进程加载器调用，触发依赖宿主侧代码执行；无 guest 可控数据 | 第 2 条（需宿主侧代码执行才能触发） |
| `DllCanUnloadNow`(0x180001F20) | 宿主 COM 运行时调用；仅查询 gPFactory 引用计数 | 第 2 条 |
| `DllGetClassObject`(0x180001F40) | 宿主进程 COM 激活时调用（guest 无直达路径）；仅做 CLSID/IID 比对与工厂返回，不解析 guest 数据。虽是全链路总闸，本身不构成 guest→host 攻击面 | 第 2 条 |
| `DllRegisterServer`(0x180001FC0) / `DllUnregisterServer`(0x180002000) | 仅宿主管理员/servicing 执行；写/删注册表属配置类操作 | 第 8 条（需宿主管理员改配置）；且 Tampering 无赔付档位 |
| `GetProxyDllInfo`(0x180002040) | 宿主侧辅助接口，仅回传内部指针 | 第 2 条 |
| 26×方法格式块（0x180004300 表）之外的全部 .rdata 结构（0x4010/0x40A8/0x40C0/0x4110/0x41D0 间接、0x4120/0x4250/0x4448/0x4500/0x4B9A/0x4BE2/0x50F2/0x5128 等） | 数据结构/支撑表，非独立入口（方法级入口已按 #8-#33 计入） | 非入口（不计赔付线） |
| CRT 全体（69 个函数中的 62 个：`dllmain_*`、`__scrt_*`、`__security_*`、`_initterm*`、`fin$/filt$` 等） | 编译器/CRT 标准代码，无接口面 | 非入口 |

**明确不适用本项目但如实说明**：本组件没有 IOCTL 层、没有 VMBus/Guest 业务回调、没有内核分发函数——它是纯用户态宿主侧 COM 封送组件；"guest → host" 的界面上，guest 影响力仅能经宿主服务的**事件载荷值**间接进入（路径 A，疑似）。

---

## 五、完整性声明

- **函数总数**：69（Ghidra 函数表）。构成：CRT/安全/EH 62 个 + 5 个导出壳 + `entry` + `DllMain` + CFG thunk/EH filter 5 个。**无任何 per-method MIDL 代码函数**——与 .pdata 的 40 个 RUNTIME_FUNCTION 完全对账（无遗漏代码段）；.text(0x1180)/fothk(1 个 CFG thunk) 全覆盖。
- **已覆盖的入口层**：
  - 导出：**5/5**（DllCanUnloadNow、DllGetClassObject、DllRegisterServer、DllUnregisterServer、GetProxyDllInfo）
  - PE 入口点 + DllMain：2/2
  - 注册回调：**0**（本组件不注册任何回调；代理/存根对象的 COM vtable 由 RPCRT4 的 CStdPSFactoryBuffer 机制运行时提供——已用 ProxyFileInfo/VtblList 结构核实）
  - IOCTL：**0**（非驱动，无 IRP/IOCTL 层）
  - 消息/方法码：**26/26**（NDR64 每方法格式指针表 0x180004300 全部 26 槽逐条列出；对应 NDR20 偏移表 0x4B9A 中 26 个非零偏移一致对账）
  - 反序列化入口：即上述 26 个方法格式块 + 格式数据（0x4BE2 流、0x50F2 类型格式）——已全部定位
- **未覆盖的部分及原因**：
  1. 26 个方法的**方法名/语义**：二进制无字符串、ProxyFileInfo.pNamesList=NULL、PDB 无 per-method 符号（MIDL 代理天然不含）→ `未确认`，需阶段 2 依据格式块参数 + 目标机动态验证恢复；
  2. guest 到事件载荷的**具体数据通道**（哪些 guest 操作最终变成哪几个方法的参数值）→ 疑似，需在靶机动态确认；
  3. 0x4300 指针表在映像内**无任何入站指针**（引擎如何经 0x4120/0x4250/ProxyFileInfo 到达该表的确切运行时路径）→ 未确认（阶段 2 可用 windbg 在宿主上断 Ndr64 解释器验证）；
  4. StubVtbl 头部字段 0x1D（29）与 26 格式条目的差值解释（疑似含 IUnknown 三槽）→ 未确认。
- **符号**：**已加载**（Ghidra 12 PDB Universal Analyzer 成功解析 `vmsifproxystub.pdb`，与二进制同目录配对；函数名与数据符号均为真实符号名，非推断值）。日志：`PDB analyzer parsing file: …vmsifproxystub.pdb … Processing Terminated Normally`。
