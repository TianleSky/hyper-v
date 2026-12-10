# VmsProxyHNic.sys 入口清单

> 目标二进制：`VmsProxyHNic.sys`（VmSwitch NIC Proxy Driver，10.0.26100.34029，x64，ImageBase `0x140000000`）
> 来源：Hyper-V 赏金靶机 `MSRC-WS2025-HVHost`（26100.34029）在用文件
> 工具：Ghidra 12.1.4 headless + PDB Universal（`VmsProxyHNic.pdb` 符号已加载，全部函数名为真实符号）
> 生成日期：2026-12-10

## 二进制入口模型判定

**不是** 标准 WDM 驱动、**不是** StorPort 迷你端口、**不是** VMBus VSP、**不是** COM DLL。
本驱动是 **「NDIS 经典迷你端口 + NDIS LWM（LightWeight Miniport）+ vmswitch 私有注册通道」三重模型**：

1. **NDIS 经典迷你端口**：`DriverEntry` 调 `NdisMRegisterMiniportDriver`，注册 15 个 `Miniport*` 回调（NDIS 6.83，字节 `06 53`@+0x04/05）。
2. **NDIS LWM**：运行时 `NdisGetRoutineAddress("NdisLWMRegisterMiniportDriver")` 等 5 个 LWM API（NDIS 6.81，字节 `06 51`），若支持则用同一批回调二次注册（组件名 `VMSNPXY`）。
3. **vmswitch 私有通道**：`NdisRegisterDeviceEx` 创建控制设备 `\Device\VmsNicProxy`（SDDL `D:P(A;;GA;;;SY)(A;;GA;;;BA)`，仅 SYSTEM/Administrators）；`IRP_MJ_DEVICE_CONTROL` 处理 **唯一 IOCTL 0x220047**（`CTL_CODE(FILE_DEVICE_UNKNOWN, 0x11, METHOD_NEITHER, FILE_ANY_ACCESS)`），强制 `RequestorMode==KernelMode` —— 只有宿主内核 `vmswitch.sys` 能调用。该 IOCTL 做**双向函数表交换**：代理把 13 个回调写入 vmswitch 提供的表，同时把 vmswitch 的 18 个回调存入自身全局（`DAT_140008128`–`DAT_1400081d8`），此后数据面由 vmswitch 经 NDIS 驱动本驱动。

**guest→host 数据通路**：guest VMNIC → VMBus → 宿主 `vmswitch.sys`（NetVSP）→ NdisSend/OID → NDIS → 本驱动 miniport 回调 → （经 vmswitch 回调）→ 物理网卡。即 **VMSwitch 网络路径（赏金规则明示在范围内）**，无需打宿主监听端口。

---

## 入口清单

图例：`C`=NDIS classic 注册点（DriverEntry），`L`=NDIS LWM 注册点，`V`=vmswitch 函数表注册点（SwitchRegister），`⭐`=guest 数据直达入口。

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 14000c010 | `entry` / PE 入口点（调用 DriverEntry） | 导出（PE EP） | 宿主 PnP 加载时执行，无 guest 输入 | 排除（宿主侧加载触发，不跨 guest→host 边界） | entry point @14000c010；decomp: `entry→DriverEntry` |
| 2 | 14000c078 | `DriverEntry` / 注册中枢（NDIS+LWM+设备） | 回调（DriverInit） | 宿主 PnP 加载，无 guest 输入 | 排除（宿主侧触发） | xref: entry@14000c02e；decomp: 三处注册调用 @14000c4e7/14000c5ce/14000c69f |
| 3 | 140003230 | `VmsNicPxyUnload` / DriverObject→DriverUnload | 回调（DriverUnload） | 宿主管理员/驱动卸载操作 | 排除（宿主侧触发） | xref: DriverEntry@14000c720 写 `*(DriverObject+0x68)`；错误路径调用@14000c6ea |
| 4 | 140002d00 | `VmsNicPxySetOptionsHandler` / MiniportSetOptions（注册器：向 NdisSetOptionalHandlers 提交 NDKPI 处理器） | 回调（注册） | NDIS 加载时宿主侧调用；自身注册 NDK 入口（#37/#38） | 排除（宿主侧触发；角色为注册器） | xref: DriverEntry@14000c4d0(C)/14000c5b7(L)；decomp: `NdisSetOptionalHandlers` 调用，OpenNDK/CloseNDK 填表 |
| 5 | 140001de0 | `VmsNicPxyInitializeEx` / MiniportInitializeEx | 回调 | VMNIC 绑定/代理网卡实例初始化，由宿主 vmswitch/NDIS 发起（VM 启动为宿主操作） | 疑似 $15K（生命周期入口，guest 间接：VMNIC 生命周期；数据为宿主侧） | xref: DriverEntry@14000c400(C)；转发 vmswitch 初始化回调 DAT_140008140 |
| 6 | 140001a10 | `VmsNicPxyHaltEx` / MiniportHalt | 回调 | guest OS 关机/VM 停止 → vmswitch 拆除代理实例 → NDIS 调 Halt | $15K（guest 可触发的拆除路径，主要风险非瞬时 DoS） | xref: DriverEntry@14000c416(C)；转发 DAT_140008148；调 VmsNicPxyRemoveMiniport |
| 7 | 140001940 | `VmsNicPxyDriverUnload` / NDIS UnloadHandler | 回调 | NDIS/宿主侧卸载流程 | 排除（宿主侧触发） | xref: DriverEntry@14000c42b(C)；转发 DAT_140008150 |
| 8 | 1400027a0 | `VmsNicPxyPause` / MiniportPause | 回调 | guest OS 关机/VM 停止 → 绑定拆除 → Pause（间接） | $15K（生命周期 DoS 档） | xref: DriverEntry@14000c3f9→[RBP+0x70](C)/14000c54e(L)；转发 DAT_140008158 |
| 9 | 1400029d0 | `VmsNicPxyRestart` / MiniportRestart | 回调 | 绑定重建（VM 启动/vNIC 重连）时触发（间接） | $15K（生命周期，疑似 guest 间接触发） | xref: DriverEntry@14000c43d(C)/14000c547(L)；转发 DAT_140008160 |
| 10 ⭐ | 140002620 | `VmsNicPxyOidRequest` / MiniportOidRequest | 回调 | guest 经 VMNIC 驱动栈发起 OID（查询/设置），NetVSP/vmswitch 经 NDIS 下发；OID 内容 guest 可控 | $250K（OID 数据 guest 可控，宿主内核 ECE 潜力） | xref: DriverEntry@14000c452(C)/14000c55d(L)；转发 vmswitch OID 回调 DAT_140008168 |
| 11 | 140001380 | `VmsNicPxyCancelOidRequest` / MiniportCancelOidRequest | 回调 | guest 发起 OID 后取消（经 vmswitch）；仅取消时序可控，无 guest 数据 | 疑似 $250K（guest 可触发；竞态/UAF 潜力，数据不可控） | xref: DriverEntry@14000c460(C)/14000c573(L)；转发 DAT_1400081a8 |
| 12 ⭐ | 140001890 | `VmsNicPxyDirectOidRequest` / MiniportDirectOidRequest | 回调 | guest 快速路径 OID（RSS/过滤等）经 vmswitch 下发，内容 guest 可控 | $250K（同 #10） | xref: DriverEntry@14000c46e(C)/14000c580(L)；转发 DAT_1400081b0 |
| 13 | 1400012f0 | `VmsNicPxyCancelDirectOidRequest` / MiniportCancelDirectOidRequest | 回调 | 同 #11（direct 路径） | 疑似 $250K（同 #11） | xref: DriverEntry@14000c47c(C)/14000c58b(L)；转发 DAT_1400081b8 |
| 14 ⭐ | 140002ad0 | `VmsNicPxySendNetBufferLists` / MiniportSendNetBufferLists | 回调 | **guest 发包主通路**：guest VMNIC→VMBus→vmswitch→NdisSend→NDIS→本驱动；NBL 全部字节 guest 可控 | $250K（guest 数据直达，宿主内核 ECE 潜力——本驱动最高价值入口） | xref: DriverEntry@14000c48a(C)/14000c596(L)；decomp: 转发 vmswitch 发送回调 DAT_140008170（NBL 经寄存器透传） |
| 15 | 140002aa0 | `VmsNicPxyReturnNetBufferLists` / MiniportReturnNetBufferLists | 回调 | guest 消费接收环 → vmswitch 归还 NBL → NDIS 回调本驱动（间接，数据为宿主侧接收缓冲） | 疑似 $250K（guest 时序驱动；缓冲内容非 guest 控制） | xref: DriverEntry@14000c498(C)/14000c5a1(L)；转发 DAT_140008178 |
| 16 | 140001410 | `VmsNicPxyCancelSendNetBufferLists` / MiniportCancelSend | 回调 | guest 发包后取消（经 vmswitch）；仅时序可控 | 疑似 $250K（同 #11） | xref: DriverEntry@14000c4a6(C)/14000c5ac(L)；转发 DAT_140008180 |
| 17 | 1400017f0 | `VmsNicPxyDevicePnPEvent` / MiniportDevicePnPEventNotify | 回调 | 宿主物理网卡/PnP 事件（热拔、电源）；guest 无法触发宿主 PnP 事件 | 排除（宿主硬件/PnP 事件触发） | xref: DriverEntry@14000c4b4(C)；转发 DAT_140008198 |
| 18 | 140001020 | `VmsNicPxyAdapterShutdownEx` / MiniportAdapterShutdown | 回调 | 宿主系统关机/崩溃（ShutdownHandler） | 排除（宿主电源事件触发） | xref: DriverEntry@14000c4c2(C)；转发 DAT_1400081a0 |
| 19 | 1400016d0 | `VmsNicPxyCreate` / IRP_MJ_CREATE（\Device\VmsNicProxy） | IOCTL/IRP | 打开控制设备；SDDL 限 SYSTEM/Admin（宿主本地），仅计数+初始化，无 guest 路径 | 排除（需宿主本地权限，不跨 guest→host 边界） | xref: DriverEntry@14000c658 写派发表 slot 0（[RBP+0x130]）；SDDL 字符串@0x140007000（UNICODE_STRING len=0x36，`D:P(A;;GA;;;SY)(A;;GA;;;BA)`） |
| 20 | 140001440 | `VmsNicPxyClose` / IRP_MJ_CLOSE | IOCTL/IRP | 同 #19，仅减计数 | 排除（同 #19） | xref: DriverEntry@14000c66b 写派发表 slot 2（[RBP+0x140]，IRP_MJ_CLOSE=0x02） |
| 21 | 140001730 | `VmsNicPxyDeviceControl` / IRP_MJ_DEVICE_CONTROL | IOCTL/IRP | `RequestorMode` 必须为 KernelMode（Irp+0x40 校验）→ 仅宿主内核（vmswitch.sys）可调用 | 排除（需宿主内核调用者；guest 无法投递宿主 IRP） | xref: DriverEntry@14000c679 写派发表 slot 0xE（[RBP+0x1a0]，IRP_MJ_DEVICE_CONTROL=0x0E）；decomp: KernelMode 校验+IOCTL 比对 |
| 22 | —（命令码） | IOCTL **0x220047** = `CTL_CODE(FILE_DEVICE_UNKNOWN, 0x11, METHOD_NEITHER, FILE_ANY_ACCESS)` | 命令码 | 唯一 IOCTL；vmswitch→代理注册命令（双向函数表交换）；内核态限定 | 排除（仅宿主内核 vmswitch.sys 调用） | decomp VmsNicPxyDeviceControl: `*(int*)(*(longlong*)(Irp+0xB8)+0x18)==0x220047`；输入=Type3InputBuffer（栈位+0x20） |
| 23 | 140002d9c | `VmsNicPxySwitchRegister` / IOCTL 0x220047 处理器（写入 13 项代理函数表→vmswitch；保存 vmswitch 18 项回调→DAT_140008128..1c0；立即回调 DAT_140008138） | 命令处理 | 仅 vmswitch 内核调用；此后建立 guest 数据通路（#10–#16/#37/#38 的使能点） | 排除（宿主内核调用者） | xref: VmsNicPxyDeviceControl@14000178a；decomp: 表头 `{0x90,1,0xa8,1}`，代理表 slot +0x28..+0x88 |
| 24 | 140002b00 | `VmsNicPxySetMiniportAttributes`（表 slot+0x28）/ 转发 NdisMSetMiniportAttributes（type 0x9E 时改写 vmswitch 传入结构内嵌句柄） | 回调（vmswitch 表） | 宿主 vmswitch 调用，属性数据源自宿主 | 排除（宿主侧数据源） | xref: SwitchRegister@140002e8a 写 caller 表+0x28 |
| 25 | 140001cd0 | `VmsNicPxyIndicateStatus`（表+0x30）/ 转发 NdisMIndicateStatusEx（特判 0x40010017） | 回调（vmswitch 表） | 状态源自物理网卡/宿主 | 排除（宿主侧数据源） | xref: SwitchRegister@140002e95 写 +0x30 |
| 26 | 140001ac0 | `VmsNicPxyIMInitDevInstance`（表+0x38）/ NdisIMInitializeDeviceInstanceEx 创建代理迷你端口实例（按实例名查找/新建） | 回调（vmswitch 表） | 实例名由 vmswitch 提供；VMNIC 绑定时触发（guest 间接） | 疑似 $15K（VMNIC 绑定生命周期；实例名宿主侧） | xref: SwitchRegister@140002eab 写 +0x38；decomp: `NdisIMInitializeDeviceInstanceEx` + VmsNicPxyAllocateMiniport |
| 27 | 140002c10 | `VmsNicPxySetOptionalHandlers`（表+0x40）/ 保存 vmswitch 3 个完成回调（DAT_1400081c8/1d0/1d8，其中 1d0/1d8 为 NDK 开/关适配器委派） | 回调（vmswitch 表） | 宿主 vmswitch 调用 | 排除（宿主侧） | xref: SwitchRegister@140002eb6 写 +0x40 |
| 28 | 140002590 | `VmsNicPxyNetPnPEvent`（表+0x48）/ 转发 NdisMNetPnPEvent | 回调（vmswitch 表） | 宿主 PnP 事件 | 排除（宿主 PnP 触发） | xref: SwitchRegister@140002ea0 写 +0x48 |
| 29 | 140001f30 | `VmsNicPxyLWMInitialize`（表+0x50）/ LWM 网络接口初始化（按 GUID 对查找/新建，调 NdisLWMInitializeNetworkInterface） | 回调（vmswitch 表） | 宿主 PnP/vmswitch 为物理网卡建 LWM 接口；**若 LWM 接口实例含 guest NIC 代理则可达——未确认** | 疑似排除（倾向宿主侧触发；若为 guest NIC 代理实例则改判 $15K） | xref: SwitchRegister@140002eff 写 +0x50 |
| 30 | 1400020f0 | `VmsNicPxyLWMStart`（表+0x58）/ LWM 接口启动（NdisLWMStartNetworkInterface） | 回调（vmswitch 表） | 同 #29 | 疑似排除（同 #29） | xref: SwitchRegister@140002ef8 写 +0x58 |
| 31 | 1400021c0 | `VmsNicPxyLWMUninitialize`（表+0x60）/ LWM 接口拆除 | 回调（vmswitch 表） | 同 #29（拆除方向，guest OS 关机可间接驱动） | 疑似排除（同 #29） | xref: SwitchRegister@140002ef1 写 +0x60 |
| 32 | 140001ec0 | `VmsNicPxyIsMiniportReloaded`（表+0x68）/ 返回实例「是否重载」标志 | 回调（vmswitch 表） | 宿主 vmswitch 查询 | 排除（宿主侧） | xref: SwitchRegister@140002f1c 写 +0x68 |
| 33 | 1400015a0 | `VmsNicPxyConfigSave`（表+0x70）/ **反序列化类**：把 vmswitch 提供的 blob（任意长度→ExAllocatePool2 拷贝）存入迷你端口对象 | 反序列化入口 | blob 由宿主 vmswitch 提供，非 guest 数据 | 排除（数据源为宿主内核；若 vmswitch 转发 guest 数据则升级——未确认） | xref: SwitchRegister@140002ec1 写 +0x70；decomp: `memmove(_Dst,param_2,_Size)` |
| 34 | 140001540 | `VmsNicPxyConfigRestore`（表+0x78）/ 反序列化对偶：返回已存 blob 指针给 vmswitch | 反序列化入口 | 同 #33 | 排除（同 #33） | xref: SwitchRegister@140002ecc 写 +0x78 |
| 35 | 140002480 | `VmsNicPxyMiniportUnload`（表+0x80）/ 等待引用归零后调 vmswitch 拆除回调 | 回调（vmswitch 表） | 宿主 NIC 卸载流程 | 排除（宿主侧） | xref: SwitchRegister@140002e7c 写 +0x80 |
| 36 | 140003090 | `VmsNicPxySwitchUnregister`（表+0x88）/ 清空全局回调表（断开 vmswitch 通道） | 回调（vmswitch 表） | 宿主 vmswitch 注销流程 | 排除（宿主内核调用者） | xref: SwitchRegister@140002e6a 写 +0x88 |
| 37 ⭐ | 1400026e0 | `VmsNicPxyOpenNDKAdapterHandler` / NDKPI NdkOpenAdapter（经 NdisSetOptionalHandlers 注册） | 回调（NDK 可选处理器） | guest RDMA（NDKPI）操作经 vmswitch/NetVSP 代理打开宿主 NDK 适配器；NDK 参数 guest 可控（依赖 vSwitch RDMA 配置） | $250K（guest RDMA 数据面；疑似：可达性取决于 guest RDMA 虚拟化开启） | xref: SetOptionsHandler@140002d34/140002d3b 写 NDIS_OPTIONAL_HANDLERS{size 0x18}；转发 vmswitch NDK 委派 DAT_1400081d0 |
| 38 ⭐ | 1400014a0 | `VmsNicPxyCloseNDKAdapterHandler` / NDKPI NdkCloseAdapter | 回调（NDK 可选处理器） | 同 #37（关闭路径，含 NdkOpenRef 递减） | $250K（同 #37） | xref: SetOptionsHandler@140002d45/140002d57；转发 DAT_1400081d8 |
| 39 | 140004a20 | `WppClassicProviderCallback` / ETW classic provider 回调（WppInitKm 经 EtwRegisterClassicProvider 注册） | 回调（ETW） | 宿主本地 ETW 日志控制，guest 不可达 | 排除（宿主本地日志基础设施） | xref: WppInitKm@14000b13e 区段（`EtwRegisterClassicProvider` 参数）；decomp WppInitKm |
| 40 | 14000b2e0 | `WppTraceCallback` / WMI WPP 回调（仅 TraceSuite==2 传统路径注册） | 回调（WMI） | 宿主本地 WMI 路径；26100 上 WppLoadTracingSupport 选 ETW 套件（TraceSuite=4），此回调实际不注册 | 排除（宿主本地 + 当前构建实际未注册） | decomp WppInitKm: `_WPP_MAIN_CB = WppTraceCallback`（TraceSuite==2 分支）；WppLoadTracingSupport: `WPPTraceSuite=4` |

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| #1 entry、#2 DriverEntry、#3 VmsNicPxyUnload、#7 VmsNicPxyDriverUnload、#4 SetOptionsHandler、#35 MiniportUnload | 宿主 PnP 加载/卸载/NDIS 生命周期触发，攻击者需宿主侧能力，无 guest 输入 | 出范围第 2 条（需宿主侧代码执行/能力才能触发） |
| #19 Create、#20 Close | 控制设备 SDDL `D:P(A;;GA;;;SY)(A;;GA;;;BA)` 仅宿主 SYSTEM/Admin 可打开；且无数据处理逻辑（纯计数） | 宿主本地提权类（攻击者已在宿主，不跨 guest→host 边界） |
| #21 DeviceControl、#22 IOCTL 0x220047、#23 SwitchRegister、#36 SwitchUnregister | Irp→RequestorMode 强制 KernelMode 校验（decomp 明示 `*(char*)(Irp+0x40)=='\0'`）；仅宿主内核 vmswitch.sys 持有设备句柄 | 出范围第 2 条（需宿主内核代码执行才能触发） |
| #24 SetMiniportAttributes、#25 IndicateStatus、#27 SetOptionalHandlers、#28 NetPnPEvent、#32 IsMiniportReloaded、#35 MiniportUnload | 仅 vmswitch.sys 经注册的函数表调用；输入数据（属性/状态/blob/实例名）全部源自宿主内核 | 出范围第 2 条（数据源为宿主，不构成 guest→host 攻击面） |
| #33 ConfigSave、#34 ConfigRestore | 反序列化入口，但 blob 来源为宿主 vmswitch 内核调用方（METHOD_NEITHER 缓冲由 vmswitch 构造）；guest 不直接控制内容（vmswitch 是否透传 guest 数据未确认——若确认透传则升级为在范围，标⚠️供阶段 2 复核） | 出范围第 2 条（当前证据下数据源为宿主） |
| #17 DevicePnPEvent、#18 AdapterShutdownEx | 宿主物理网卡 PnP 事件、宿主系统电源事件触发；guest 无法产生宿主 PnP/电源事件 | 出范围第 2 条（宿主硬件/电源事件） |
| #29 LWMInitialize、#30 LWMStart、#31 LWMUninitialize | LWM 网络接口生命周期由宿主 PnP/vmswitch 驱动；LWM 实例是否包含 guest NIC 代理映射未确认（若含则改判 $15K，标⚠️供阶段 2 复核） | 出范围第 2 条（宿主侧触发；含疑似项） |
| #39 WppClassicProviderCallback、#40 WppTraceCallback、24 个 `WPP_RECORDER_*` | WPP/ETW/WMI 日志基础设施，宿主本地；无 guest 通路 | 出范围第 2 条（宿主本地日志）＋非攻击面 |
| 6 个内部辅助：VmsNicPxyAllocateMiniport@1400010bc、VmsNicPxyFindMiniportByHandle@140001988、VmsNicPxyMiniportRef@140002308、VmsNicPxyMiniportDeref@140002268、VmsNicPxyMiniportRefOpen@1400023d0、VmsNicPxyRemoveMiniport@140002878 | 非入口：仅被上表入口内部调用（xref 全部为 UNCONDITIONAL_CALL，无任何注册点） | 非入口（清单完整性说明，非条款排除） |
| 24 个 WPP_RECORDER_*、18 个 CRT/CFG/内存函数（guard/gs/mem*）、WppInitKm@14000b0b8、WppCleanupKm@14000b008、WppLoadTracingSupport@14000b194、__security_init_cookie@14000c044 | 非入口：WPP 录制宏展开、CRT/CFG 运行时、WPP 初始化内部 | 非入口（清单完整性说明） |

> ⚠️ 阶段 2 需复核的两个疑似点：
> 1. **#33/#34 ConfigSave/ConfigRestore**：vmswitch 传入的 blob 是否包含 guest 可影响的内容（如 VMNIC 迁移/重载配置）；
> 2. **#29–#31 LWM 三件套**：LWM「网络接口」实例是否映射 guest VMNIC 代理（Server 2025 嵌入式组合模型）。

---

## 完整性声明

- **函数总数**：90（Ghidra FunctionIterator，含 all sub-routines；PDB 符号加载后无未命名 `FUN_*`）
- **符号状态**：**已加载**（`VmsProxyHNic.pdb` 与二进制同目录配对，Ghidra PDB Universal 加载成功——90/90 函数均为真实符号名，SourceType=IMPORTED）
- **已覆盖入口层计数**：
  - 回调注册层：**31 个唯一回调** = NDIS 经典迷你端口 15（#4–#18，其中 10 个在 LWM 通道二次注册，xref 双引用已标注）＋ NDKPI 可选处理器 2（#37/#38）＋ vmswitch 函数表 13（#24–#36）＋ DriverObject→DriverUnload 1（#3）
  - IRP 分发层：**3**（IRP_MJ_CREATE/CLOSE/DEVICE_CONTROL，派发表 28 槽 memset 置零、仅 3 槽有值——其余 major 不支持）
  - IOCTL/命令码：**1**（0x220047，全驱动唯一）
  - 导出函数：**0**（无导出表，PE exports 为空）
  - 反序列化层：**1 对**（ConfigSave/ConfigRestore blob 保存/恢复）
  - ETW/WMI 回调：**2**（#39/#40）
  - 注册/加载入口：**2**（entry、DriverEntry）
  - 合计：入口表 **40 行（39 个唯一函数 + 1 个 IOCTL 码）**
- **未覆盖部分**：**无**。90 个函数全部归类：入口表 39 函数 ＋ 非入口 51（内部辅助 6、WPP_RECORDER 宏 24、WPP 初始化 3、CRT/CFG/内存 18）。所有 VmsNicPxy 函数的 xref 均已核验：非注册引用仅为 .pdata（RVA 0x9000 函数表）与 GFIDS（RVA 0xd000 CFG 目标表），不存在未登记的注册点。
- **证据基线**：`work\decomp_all.c`（48 函数完整反编译）、`work\disasm_sites.txt`（注册点逐指令）、`work\xref2.log`（全量 xref）。Ghidra 项目：`ghidra-proj\HVEntry`。
- **判定依据**：入口模型=「NDIS 经典迷你端口＋NDIS LWM＋vmswitch 私有 IOCTL 注册通道」（详见文首模型判定节）；guest 可达性经由 vmswitch.sys 数据通路（VMSwitch 例外条款在范围内）；IOCTL 层强制 KernelMode，guest 无 IRP 投递通路，故排除。
