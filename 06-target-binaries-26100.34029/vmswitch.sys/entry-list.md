# vmswitch.sys 入口清单（Windows Server 2025, build 26100.34029）

> 生成时间：2026-12-10　工具：Ghidra 12.1.4 headless（项目 `ghidra-proj\HVEntry`）
> 符号：`vmswitch.pdb` 已加载（PDB Universal，resolveCount=926，3713 个函数中 3712 个有真实符号名）
> 证据文件：`work\dump_entries.txt`、`work\dump_batch2.txt`、`work\dump_batch3.txt`、`work\dump_batch4.txt`、`work\pe_dump.txt`

## 一、入口模型判定

`vmswitch.sys` **无导出表**（pefile 实测），导入表含 `vmbkmclr.sys`(59 个 VMBus API)、`ndis.sys`(94 个 NDIS API)、`netio.sys`(NMR/PD)、`winhvr.sys`。它是**多角色复合驱动**，不是单一模型：

| 角色 | 注册方式 | 回调族 |
|---|---|---|
| **VMBus VSP**（guest 合成网卡 netvsc 的宿主侧 VSP，"VMSVSP"） | `VmbChannelInitSetProcessPacketCallbacks` 等 | `VmsVmNicPvtKmcl*`、`RndisDevHost*`、NVSP/RNDIS 消息表 |
| **NDIS 微端口**（vmswitch 自身） | `NdisMRegisterMiniportDriver`（DriverEntry@140084b58 → 140085146） | `VmsExtMp*` |
| **NdisSwitch 转发 API + PacketDirect Provider** | `NdisSetOptionalHandlers`（140085330） | `VmsExtMpNdisSwitch*`、`VmsIoExtMpNdisPDExtProvider*` |
| **NDIS 过滤器**（"Hyper-V Virtual Switch Extension Filter"/VMSVSF） | `NdisFRegisterFilterDriver`（1400854b0） | `VmsExtFilter*` |
| **NDIS 协议**（绑定物理网卡） | `NdisRegisterProtocolDriver`（1400855ba） | `VmsExtPt*` |
| **vNIC 微端口处理器集**（经 IOCTL 0x220047 **移交 VmsProxyHNic.sys 代注册**） | `VmsCdNicProxyRegister`@140086dbc | `VmsMpNic*` |
| **交换机管理面（Cdp）**（IRP 级回调 **移交 VmsProxy.sys**） | `VmsProxyRegister`@14008722c → IOCTL 0x220040 | `VmsCdp*`（Create/Close/Read/Write/DeviceControl） |
| WDM IRP 分发 | **无**：全程序扫描 0 处 MajorFunction 写入（DumpBatch2 第 5 节 found=0）；ndis.sys 代管 | — |

- `\Device\VmSwitch`（接收 Cdp IRP）与 `\Device\VmsNicProxy`（代注册 vNIC 微端口）**不是本驱动创建的**——本驱动只创建 `\Device\VmSwitchInternal`（IoCreateDevice@140085654，无分发函数）。设备归属推断为 `VmsProxy.sys` / `VmsProxyHNic.sys`（**疑似**：同批目标文件 06-target-binaries 目录含这两个驱动，名称与角色对应，未反汇编确认）。
- WMI：仅有 WPP 追踪注册（WppInitKm/WppCleanupKm），**无业务 WMI Provider**。
- 赏金档位说明：档位填该入口**可达的最严重赔付线（潜在上限）**；实际档位取决于阶段 2 发现的具体漏洞（同一入口可落在 $250K/$25K/$15K 任意一条）。**若攻击者位于 L2 guest（嵌套），同一入口对应 $150K 线。**

---

## 二、入口清单

### A. VMBus VMNic VSP 通道层（guest 直达——合成网卡数据面）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 1 | 140031930 | `VmsVmNicPvtKmclProcessPacket` — VMBus 通道包处理总入口 | 回调(ProcessPacket) | guest netvsc 经 VMBus ring buffer 发送 NVSP 消息/RNDIS 包，vmbkmclr 调本回调；校验 NVSP 头（NvspFormatsCheckNvspMessage）后按消息类型分发 | $250K | VmsVmNicChannelInitializeCallbacks@140084a2c 在 140084a4a 调 VmbChannelInitSetProcessPacketCallbacks 注册；反编译 dump_batch2.txt |
| 2 | 140043b60 | `VmsVmNicPvtKmclProcessingComplete` — 批处理完成回调 | 回调 | 同上（每批 guest 包处理完成后） | $15K | 注册点 140084a4a（第 2 参） |
| 3 | 140192990 | `VmsVmNicPvtKmclChannelOpened` — 通道打开（guest 发起 Offer/OpenChannel） | 回调(状态变化) | guest 打开合成网卡 VMBus 通道 | $15K | VmbChannelInitSetStateChangeCallbacks 注册（140084ab5） |
| 4 | 1401927c0 | `VmsVmNicPvtKmclChannelClosed` — 通道关闭 | 回调(状态变化) | guest 关闭通道/VM 关机 | $15K | 140084ab5 注册 |
| 5 | 140193f30 | `VmsVmNicPvtKmclChannelSuspend` — 子通道暂停（VRSS） | 回调(状态变化) | guest 子通道操作（仅子通道注册，`*(short*)(ctx+0x10)==0` 分支） | $15K | VmsVmNicChannelInitializeCallbacks 反编译（dump_batch2.txt） |
| 6 | 140193d00 | `VmsVmNicPvtKmclChannelStarted` — 子通道启动（VRSS） | 回调(状态变化) | guest 子通道操作（仅子通道） | $15K | 同上 |
| 7 | 1401938e0 | `VmsVmNicPvtKmclChannelSavePacket` — 通道包保存 | 反序列化(保存回调) | 无 guest 直达路径：VM 保存时由宿主 vmbkmclr 回调 | 排除（宿主保存操作触发） | VmbServerChannelInitSetSaveRestorePacketCallbacks 注册（140084add） |
| 8 | 140192bb0 | `VmsVmNicPvtKmclChannelRestorePacket` — 通道包恢复 | 反序列化(恢复回调) | 无 guest 直达路径：VM 恢复时由宿主回放宿主生成的检查点数据 | 排除（宿主恢复操作触发） | 140084add 注册 |
| 9 | 140053b40 | `VmsVmNicPvtKmclPacketSent` — 发送完成（完成类型 1） | 回调(完成) | guest 发包的宿主侧发送完成 | $15K | 完成分发表 1401fad78（类型 1→本函数） |
| 10 | 140199070 | `VmsVmNicPvtControlMesgSent` — 控制消息发送完成（类型 2–5） | 回调(完成) | guest 控制消息的发送完成 | $15K | 完成分发表 1401fad88–1401fada8 |
| 11 | 1401a3a30 | `VmsVmNicPvtKmclPdPacketSent` — PD 包发送完成（类型 6） | 回调(完成) | PD 队列数据（**疑似**：需 PD 场景） | $15K | 完成分发表 1401fadc8 |

### B. NVSP 控制消息层（消息类型层，guest netvsc → host；通道对象+0x2b8 分发表，索引=消息类型−100）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 12 | 14019a2c8 | `VmsVmNicPvtHandleInitMessage` — NVSP_INIT（类型 1，协议版本协商） | 消息类型 | guest netvsc 首条 NVSP 初始化消息 | $250K | ProcessPacket@14003216b 直接调用；dump_batch3.txt |
| 13 | 14019d2f0 | `VmsVmNicPvtVersion1HandleSendNdisVersionMessage` — 类型 100 | 消息类型 | guest 发送 NDIS 版本 | $15K | 静态分发表 1401fac50 槽 0；ProcessPacket 分发式 `(**)(channel+0x2b8)[msg-100]` |
| 14 | 14019d500 | `VmsVmNicPvtVersion1HandleSendReceiveBufferMessage` — 类型 101（guest 提供接收缓冲区 GPADL） | 消息类型 | guest 发送接收缓冲区 GPADL ID | $250K | 表 1401fac58 槽 1；14019d60c 调 VmsVmNicPvtSetReceiveBuffers |
| 15 | 14019d090 | `VmsVmNicPvtVersion1HandleRevokeReceiveBufferMessage` — 类型 103（撤销接收缓冲区） | 消息类型 | guest 撤销缓冲区（未决包引用下的撤销=UAF 类） | $250K | 表 1401fac68 槽 3 |
| 16 | 14019d740 | `VmsVmNicPvtVersion1HandleSendSendBufferMessage` — 类型 104（guest 提供发送缓冲区 GPADL） | 消息类型 | guest 发送发送缓冲区 GPADL ID | $250K | 表 1401fac70 槽 4；14019d8a3 调 VmsVmNicPvtSetSendBuffers |
| 17 | 14019d240 | `VmsVmNicPvtVersion1HandleRevokeSendBufferMessage` — 类型 106（撤销发送缓冲区） | 消息类型 | guest 撤销缓冲区 | $250K | 表 1401fac80 槽 6 |
| 18 | 140032a74 | `VmsVmNicPvtVersion1HandleRndisSendMessage` — 类型 107（RNDIS 数据/控制包，数据面入口） | 消息类型 | guest 发送 RNDIS 包（所有网络流量） | $250K | ProcessPacket@140031a70（msg==0x6b 分支） |
| 19 | 14019d9b0 | `VmsVmNicPvtVersion2HandleSendNdisConfigMessage` — 类型 117（NDIS 配置：MTU 等） | 消息类型 | guest 发送 NDIS 配置 | $15K | 表 1401fad18 槽 17 |
| 20 | 14019dcd0 | `VmsVmNicPvtVersion4HandleSwitchDataPathMessage` — 类型 129（数据路径切换） | 消息类型 | guest 请求切换数据路径 | $15K | 表 1401fad38 槽 29 |
| 21 | 14019df80 | `VmsVmNicPvtVersion5HandleOidQueryEx` — 类型 131（**guest OID 请求**） | 消息类型 | guest 发送 NDIS OID 查询/设置（OID 码+OID 数据缓冲区均 guest 控制） | $250K | 表 1401fad48 槽 31；dump_batch3.txt |
| 22 | 14019e280 | `VmsVmNicPvtVersion5HandleSubChannelMessage` — 类型 133（VRSS 子通道） | 消息类型 | guest 请求子通道 | $15K | 表 1401fad58 槽 33 |
| 23 | —（运行期槽位） | 消息 109/125 显式进入表分发但静态表槽位为 0 | 消息类型（疑似） | guest 发送对应类型消息 | $15K | ProcessPacket 反编译：0x6d/0x7d 分支 → LAB_1400320a2；1401fac98/1401fad18 为 0（疑似运行期安装 handler） |

### C. GPADL / guest 内存映射层

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 24 | 140042968 | `VmsVmNicPvtSetSendBuffers` — 映射 guest 发送缓冲区 GPADL（VmbChannelMapGpadl） | 反序列化/映射 | guest 经消息 104 提供 GPADL → 宿主把 guest 物理页映射进宿主地址空间 | $250K | VmbChannelMapGpadl 调用点 1400429fe；caller 14019d8a3 |
| 25 | 14019cb94 | `VmsVmNicPvtSetReceiveBuffers` — 映射 guest 接收缓冲区 GPADL | 反序列化/映射 | guest 经消息 101 提供 GPADL | $250K | 调用点 14019ccda；caller 14019d60c |
| 26 | 14006900c | `VmsVmNicPvtDestroySendBuffers` — 解除发送缓冲区映射（VmbChannelUnmapGpadl） | 映射撤销 | guest 撤销缓冲区（消息 106）/VM 变更 | $250K | 调用点 14006915d、140042fe4 |
| 27 | 140199f48 | `VmsVmNicPvtDestroyReceiveBuffers` — 解除接收缓冲区映射 | 映射撤销 | guest 撤销缓冲区（消息 103） | $250K | 调用点 14019a09a、14019cc62 |

### D. RNDIS 消息层（消息类型层，guest 直达；分发器 RndisDevHostDispatchControlMessage → 表 1401c40e0）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 28 | 1401a92b8 | `RndisDevHostDispatchControlMessage` — RNDIS 控制消息分发器 | 命令码分发 | guest RNDIS 控制消息（经 E18 → RndisDevHostIndicateMessages@140043fcc） | $250K | 表 1401c40e0（8 槽）；caller RndisDevHostIndicateMessages |
| 29 | 1401a9820 | `RndisDevHostHandleInitializeMessage` — RNDIS_INITIALIZE | 消息类型 | guest 发送 RNDIS 初始化（版本/尺寸字段 guest 控制，分配按 guest 尺寸） | $250K | 表 1401c40e0 槽 0；反编译 dump_batch2.txt |
| 30 | 1401a9770 | `RndisDevHostHandleHaltMessage` — RNDIS_HALT（释放 NIC 状态） | 消息类型 | guest 发送 RNDIS_HALT（可反复触发释放） | $250K | 表 1401c40e8 槽 1 |
| 31 | 1401a9d50 | `RndisDevHostHandleQueryMessage` — RNDIS_QUERY（OID 查询，响应写回 guest 缓冲区） | 消息类型 | guest 查询 OID | $250K | 表 1401c40f0 槽 2 |
| 32 | 1401aa4a0 | `RndisDevHostHandleSetMessage` — RNDIS_SET（OID 设置） | 消息类型 | guest 设置 OID（OID 数据 guest 控制） | $250K | 表 1401c40f8 槽 3 |
| 33 | 1401aa1f0 | `RndisDevHostHandleSetExMessage` — RNDIS_SET_EX | 消息类型 | guest 扩展设置 | $250K | 表 1401c4118 槽 7 |
| 34 | 1401aa080 | `RndisDevHostHandleResetMessage` — RNDIS_RESET | 消息类型 | guest 重置网卡状态 | $250K | 表 1401c4100 槽 4 |
| 35 | 1401a9b00 | `RndisDevHostHandleKeepAliveMessage` — RNDIS_KEEPALIVE | 消息类型 | guest 保活 | $15K | 表 1401c4110 槽 6 |
| 36 | 140044018 | `RndisDevHostHandlePacketMessages` — RNDIS_PACKET 数据包路径（含 `RndisDevHostInternalParseRndisPacket`@14004471c、`InternalParsePerPacketInfo`@140044894） | 消息类型(数据) | guest 任意网络包内容（以太帧头、per-packet info 均为 guest 数据） | $250K | RndisDevHostIndicateMessages@140043f37 调用 |

### E. PacketDirect (PD) 通道（VmsVmPDPvtAllocateChannel@1401a5db8 注册，VmsVmPDCreateQueue@1401a4c00 启用）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 37 | 1401a3e50 | `VmsVmNicPvtVersion6HandleRxPdBatch` — PD 通道 ProcessPacket（RX 批） | 回调(ProcessPacket) | PD 队列的 guest 侧数据（**疑似**：PD 场景受限/少见） | $250K | VmsVmPDPvtAllocateChannel@1401a5fec 注册 |
| 38 | 1401a45c0 | `VmsVmNicPvtVersion6HandleTxPdBatch` — PD 通道 ProcessPacket（TX 批） | 回调(ProcessPacket) | 同上（TX 方向） | $250K | 1401a5fec 注册（param_3==0 分支） |
| 39 | 1401a66a0 | `VmsVmPDPvtKmclChannelOpened` — PD 通道打开 | 回调(状态变化) | guest PD 通道打开（疑似） | $15K | 1401a602d 注册（state change） |
| 40 | 1401a6610 | `VmsVmPDPvtKmclChannelClosed` — PD 通道关闭 | 回调(状态变化) | guest PD 通道关闭（疑似） | $15K | 1401a602d 注册 |

### F. NdisSwitch 转发 API（NdisSetOptionalHandlers@140085330 注册；ndis.sys/上层交换机扩展在 NBL 转发时调用，guest TX NBL 流经）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 41 | 1400d36d0 | `VmsExtMpNdisSwitchAllocateNblForwardingContext` | 回调(转发API) | guest TX NBL 转发路径（间接） | $250K | DriverEntry CREF 140085182 |
| 42 | 1400d3f90 | `VmsExtMpNdisSwitchFreeNblForwardingContext` | 回调(转发API) | 同上（释放时机错误=UAF 类） | $250K | CREF 140085197 |
| 43 | 1400d4790 | `VmsExtMpNdisSwitchSetNblSource` | 回调(转发API) | 同上 | $250K | CREF 1400851b6 |
| 44 | 140064130 | `VmsExtMpNdisSwitchAddNblDestination` | 回调(转发API) | 同上 | $250K | CREF 1400851c4 |
| 45 | 1400d4140 | `VmsExtMpNdisSwitchGrowNblDestinations` | 回调(转发API) | 同上 | $250K | CREF 1400851d2 |
| 46 | 140069510 | `VmsExtMpNdisSwitchGetNblDestinations` | 回调(转发API) | 同上 | $25K | CREF 1400851e0 |
| 47 | 1400d4a00 | `VmsExtMpNdisSwitchUpdateNblDestinations` | 回调(转发API) | 同上 | $250K | CREF 1400851ee |
| 48 | 1400d3a50 | `VmsExtMpNdisSwitchCopyNblInfo` | 回调(转发API) | 同上 | $250K | CREF 1400851fc |
| 49 | 1400d42a0 | `VmsExtMpNdisSwitchReferenceSwitchNic` | 回调(转发API) | 同上（引用计数） | $250K | CREF 14008520a |
| 50 | 1400d3e80 | `VmsExtMpNdisSwitchDereferenceSwitchNic` | 回调(转发API) | 同上（引用计数/UAF） | $250K | CREF 140085218 |
| 51 | 14005ecf0 | `VmsExtMpNdisSwitchReferenceSwitchPort` | 回调(转发API) | 同上 | $250K | CREF 140085226 |
| 52 | 14005ee90 | `VmsExtMpNdisSwitchDereferenceSwitchPort` | 回调(转发API) | 同上 | $250K | CREF 140085234 |
| 53 | 1400d44a0 | `VmsExtMpNdisSwitchReportFilteredNbls` | 回调(转发API) | 同上 | $15K | CREF 140085242 |
| 54 | 1400d4920 | `VmsExtMpNdisSwitchSetNetBufferListSwitchContext` | 回调(转发API) | 同上 | $15K | CREF 140085250 |
| 55 | 1400d4120 | `VmsExtMpNdisSwitchGetNetBufferListSwitchContext` | 回调(转发API) | 同上 | $15K | CREF 14008525e |

### G. PacketDirect Provider API（同一 NdisSetOptionalHandlers 结构注册；PD 客户端经 ndis 调用）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 56 | 1400d7cb0 | `VmsIoExtMpNdisPDExtProviderRegisterClient` | 回调(PD Provider) | 宿主 PD 客户端注册（无 guest 直达路径；PD 缓冲区可含 guest 包，**疑似**） | $25K | DriverEntry CREF 14008526c |
| 57 | 1400d7630 | `VmsIoExtMpNdisPDExtProviderDeregisterClient` | 回调(PD Provider) | 同上 | $15K | CREF 14008527a |
| 58 | 1400d7730 | `VmsIoExtMpNdisPDExtProviderGetFreePDBuffer` | 回调(PD Provider) | PD 数据面（缓冲区可承载 guest 包，疑似） | $250K | CREF 140085288 |
| 59 | 1400d8010 | `VmsIoExtMpNdisPDExtProviderReturnPDBuffer` | 回调(PD Provider) | 同上 | $250K | CREF 140085296 |
| 60 | 1400d7bd0 | `VmsIoExtMpNdisPDExtProviderInjectPDBuffer` | 回调(PD Provider) | 同上（注入数据） | $250K | CREF 1400852a4 |
| 61 | 1400d73d0 | `VmsIoExtMpNdisPDExtProviderCopyPDBufferInfo` | 回调(PD Provider) | 同上 | $250K | CREF 1400852b2 |
| 62 | 1400d7940 | `VmsIoExtMpNdisPDExtProviderGetPDBufferClientContext` | 回调(PD Provider) | 同上 | $15K | CREF 1400852c0 |
| 63 | 1400d7970 | `VmsIoExtMpNdisPDExtProviderGetPDBufferDestinations` | 回调(PD Provider) | 同上 | $25K | CREF 1400852ce |
| 64 | 1400d7260 | `VmsIoExtMpNdisPDExtProviderAddPDBufferDestination` | 回调(PD Provider) | 同上 | $250K | CREF 1400852dc |
| 65 | 1400d8060 | `VmsIoExtMpNdisPDExtProviderUpdatePDBufferDestinations` | 回调(PD Provider) | 同上 | $250K | CREF 1400852ea |
| 66 | 1400d79e0 | `VmsIoExtMpNdisPDExtProviderGetPDBufferForwardingDetail` | 回调(PD Provider) | 同上 | $25K | CREF 1400852f8 |
| 67 | 1400d8030 | `VmsIoExtMpNdisPDExtProviderSetupBufferFromPDBuffer` | 回调(PD Provider) | 同上 | $250K | CREF 140085306 |
| 68 | 1400d7ae0 | `VmsIoExtMpNdisPDExtProviderGrowPDBufferDestinations` | 回调(PD Provider) | 同上 | $250K | CREF 140085314 |
| 69 | 1400d79f0 | `VmsIoExtMpNdisPDExtProviderGetSwitchInfo` | 回调(PD Provider) | 同上 | $15K | CREF 140085322 |

### H. NDIS 过滤器（"Hyper-V Virtual Switch Extension Filter"/VMSVSF，挂物理网卡绑定）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 70 | 1400d9430 | `VmsExtFilterAttach` — 过滤模块附加（NdisFSetAttributes@1400d94d0） | 回调 | 无 guest 直达路径：宿主 PnP 绑定 | 排除（宿主 PnP 事件） | DriverEntry CREF 1400853f2 |
| 71 | 1400d95e0 | `VmsExtFilterDetach` | 回调 | 同上 | 排除（宿主 PnP 事件） | CREF 140085410 |
| 72 | 14006ca90 | `VmsExtFilterRestart` | 回调 | 同上 | 排除（宿主 PnP 事件） | CREF 14008542c |
| 73 | 1400d96c0 | `VmsExtFilterPause` | 回调 | 同上 | 排除（宿主 PnP 事件） | CREF 140085444 |
| 74 | 14000df00 | `VmsExtFilterSendNetBufferLists` — 宿主栈下行帧（内部 VmsExtFilterEgressFilterNetBufferLists） | 回调 | 宿主协议栈发起的发送；guest 不能向宿主栈发送路径注入帧（guest TX 经 VSP 直接下行） | 排除（宿主协议栈发起） | CREF 140085459 |
| 75 | 14000a7c0 | `VmsExtFilterSendNetBufferListsComplete` | 回调 | 无（发送完成） | 排除（内部完成路径） | CREF 140085467 |
| 76 | 14002b820 | `VmsExtFilterReceiveNetBufferLists` — 物理网卡上行帧进入交换机（内部 VmsExtFilterIngressFilterNetBufferLists 等） | 回调 | guest 构造以太帧 → 经外部网络/宿主外部 IP → 物理网卡上行 → 本回调（间接：需经物理网卡路径；帧头可被交换机解析逻辑处理） | $250K | CREF 140085475 |
| 77 | 14000a760 | `VmsExtFilterReturnNetBufferLists` | 回调 | 无（上层归还） | 排除（内部归还路径） | CREF 14008548b |

### I. NDIS 协议（VMSVSP，绑定物理网卡/LBFO 团队成员）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 78 | 1400daa40 | `VmsExtPtBindAdapterEx`（NdisOpenAdapterEx@1400dab5e） | 回调 | 无：宿主 PnP 绑定 | 排除（宿主 PnP 事件） | DriverEntry CREF 140085532 |
| 79 | 1400dce50 | `VmsExtPtUnbindAdapterEx` | 回调 | 同上 | 排除（宿主 PnP 事件） | CREF 140085548 |
| 80 | 1400db850 | `VmsExtPtOpenAdapterCompleteEx` | 回调 | 同上 | 排除（宿主 PnP 事件） | CREF 140085559 |
| 81 | 1400daf00 | `VmsExtPtCloseAdapterCompleteEx` | 回调 | 同上 | 排除（宿主 PnP 事件） | CREF 140085568 |
| 82 | 14000a400 | `VmsExtPtSendNetBufferListsComplete` | 回调 | 无（发送完成） | 排除（内部完成路径） | CREF 140085573 |
| 83 | 14000f6f0 | `VmsExtPtReceiveNetBufferLists` — 网卡方向帧（经 LBFO 协议层入交换机） | 回调 | 同 E76：guest 构造帧经物理网卡上行（间接） | $250K | CREF 14008557e |
| 84 | 1400db670 | `VmsExtPtOidRequestComplete` | 回调 | 无（本驱动所发 OID 的完成，OID 目标为宿主网卡） | 排除（宿主侧 OID 流程） | CREF 140085589 |
| 85 | 1400db120 | `VmsExtPtDirectOidRequestComplete` | 回调 | 同上 | 排除（宿主侧 OID 流程） | CREF 140085594 |
| 86 | 1400dc9b0 | `VmsExtPtStatusEx` | 回调 | 无（网卡状态指示） | 排除（宿主网卡驱动发起） | CREF 14008559f |
| 87 | 1400db140 | `VmsExtPtNetPnPEvent` | 回调 | 无：宿主 PnP | 排除（宿主 PnP 事件） | CREF 1400855aa |

### J. NDIS 微端口 #1（vmswitch 自身 NDIS 微端口，NdisMRegisterMiniportDriver@140085146）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 88 | 1400d32b0 | `VmsExtMpInitializeEx`（NdisMSetMiniportAttributes@1400d342a/1400d3547） | 回调 | 无：宿主 PnP 初始化 | 排除（宿主 PnP 事件） | DriverEntry CREF 140085066 |
| 89 | 1400d2ec0 | `VmsExtMpHaltEx` | 回调 | 无：宿主 PnP | 排除（宿主 PnP 事件） | CREF 14008507b |
| 90 | 1400d2e80 | `VmsExtMpDriverUnload` | 回调 | 无：宿主卸载 | 排除（宿主操作） | CREF 140085090 |
| 91 | 1400d4d10 | `VmsExtMpPause` | 回调 | 无：宿主 PnP | 排除（宿主 PnP 事件） | CREF 1400850a2 |
| 92 | 1400d5a00 | `VmsExtMpRestart` | 回调 | 无：宿主 PnP | 排除（宿主 PnP 事件） | CREF 1400850ad |
| 93 | 14002f250 | `VmsExtMpOidRequest` — 微端口 OID 分发（内部表 VmsExtMpOidHandlers@1401fa7d8，31 项 → VmsExtMppOid* 处理器） | 回调 | OID 来自宿主 NDIS 协议栈；guest OID 走消息 131（#21）路径，不经此入口 | 排除（宿主协议栈 OID） | CREF 1400850b8；反编译 dump_batch2.txt |
| 94 | 1400d2d70 | `VmsExtMpDirectOidRequest` | 回调 | 同上 | 排除（宿主协议栈 OID） | CREF 1400850d4 |
| 95 | 14000d5a0 | `VmsExtMpSendNetBufferLists` — 宿主栈 → 交换机（发往 guest/外部） | 回调 | 帧由宿主协议栈构造（guest 仅能间接影响载荷内容，如诱发宿主服务响应）；非 guest 直控帧 | 排除（宿主协议栈发起） | CREF 1400850f0 |
| 96 | 14000a820 | `VmsExtMpReturnNetBufferLists` | 回调 | 无（上层归还） | 排除（内部归还路径） | CREF 1400850fe |
| 97 | 1400d2d10 | `VmsExtMpDevicePnPEvent` | 回调 | 无：宿主 PnP | 排除（宿主 PnP 事件） | CREF 14008511a |
| 98 | 1400d2b00 | `VmsExtMpAdapterShutdownEx` | 回调 | 无：宿主关机事件 | 排除（宿主事件） | CREF 140085128 |

### K. MpNic 微端口处理器集（经 IOCTL 0x220047 移交 \Device\VmsNicProxy（VmsProxyHNic.sys，疑似）代注册；返回 NdisMiniportHandle）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 99 | 1400e2fc0 | `VmsMpNicInitializeEx`（调用 VmsNdkRequestRdma@1400e3db6） | 回调 | 无：宿主 PnP 初始化 | 排除（宿主 PnP 事件） | VmsCdNicProxyRegister 结构填充（140086dbc）；CREF 1400e3db6 |
| 100 | 1400e29c0 | `VmsMpNicHaltEx` | 回调 | 无：宿主 PnP | 排除（宿主 PnP 事件） | VmsCdNicProxyRegister 结构填充 |
| 101 | 1400e2740 | `VmsMpNicDriverUnload` | 回调 | 无 | 排除（宿主操作） | 同上 |
| 102 | 1400e44f0 | `VmsMpNicPause` | 回调 | 无 | 排除（宿主 PnP 事件） | 同上 |
| 103 | 1400e5e50 | `VmsMpNicRestart` | 回调 | 无 | 排除（宿主 PnP 事件） | 同上 |
| 104 | 14003cf70 | `VmsMpNicOidRequest` | 回调 | OID 来自宿主协议栈（guest OID 经 #21；guest OID 内部最终到达 VmsMpNicPvtOid*Request@140050854/140051104——阶段 2 范围） | 排除（宿主协议栈 OID） | VmsCdNicProxyRegister 结构填充 |
| 105 | 14006d580 | `VmsMpNicDirectOidRequest` | 回调 | 同上 | 排除（宿主协议栈 OID） | 同上 |
| 106 | 1400090b0 | `VmsMpNicSendNetBufferLists` — 宿主栈经 vNIC 微端口向 guest 发帧 | 回调 | 帧由宿主协议栈构造（guest 间接影响载荷）；guest TX 不经此入口 | 排除（宿主协议栈发起） | VmsCdNicProxyRegister 结构填充 |
| 107 | 140009f20 | `VmsMpNicReturnNetBufferLists` | 回调 | 无 | 排除（内部归还路径） | 同上 |
| 108 | 1400e2500 | `VmsMpNicDevicePnPEvent` | 回调 | 无 | 排除（宿主 PnP 事件） | 同上 |
| 109 | 1400e19a0 | `VmsMpNicAdapterShutdownEx` | 回调 | 无 | 排除（宿主事件） | 同上 |
| 110 | 1400e6c10 | `VmsMpNicSetOptionsHandler` | 回调 | 无 | 排除（宿主注册流程） | 同上 |
| 111 | 1400e4190 | `VmsMpNicOpenNDKAdapterHandler`（→ VmsNdkOpenNDKAdapterHandler） | 回调(NDKPI) | 宿主 NDKPI 客户端/ndis 触发（角色**疑似**：注册机制未完全确认） | 排除（宿主 NDKPI 流程） | CREF 1400e43ee |
| 112 | 1400e19e0 | `VmsMpNicCloseNDKAdapterHandler`（→ VmsNdkCloseNDKAdapterHandler） | 回调(NDKPI) | 同上 | 排除（宿主 NDKPI 流程） | CREF 1400e1be9 |

### L. NDKPI（RDMA）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 113 | 14002a8fc | `VmsNdkHandleOidRequest` — RDMA 相关 OID 处理（由 VmsMpCommonPvtQueryRequestNdis6@140051c20 / SetRequestNdis6@140052415 调用） | 内部 OID 处理 | **疑似** guest 可达：若 guest OID（消息 131）转发至 RDMA OID 分支 | $250K | CREF 140051c20/140052415 |
| 114 | 140138208 | `VmsNdkOpenNDKAdapterHandler`（NdisOpenNDKAdapter@1401386e0） | 回调(NDKPI 客户端) | 无：宿主 NDKPI/PnP（打开底层物理网卡 RDMA 能力） | 排除（宿主 NDKPI 流程） | NdisOpenNDKAdapter XREF；CREF 1400e43ee |
| 115 | 140137870 | `VmsNdkCloseNDKAdapterHandler` | 回调(NDKPI 客户端) | 同上 | 排除（宿主 NDKPI 流程） | CREF 1400e1be9 |
| 116 | 140138c44 | `VmsNdkRequestRdmaForVmNic` — 为 vNIC 请求 RDMA | 内部流程 | **疑似**：经 #113 OID 路径可达（guest 发 RDMA 类 OID） | $15K | CREF 14002aae6 等 |

### M. OID 处理器表（31 项，VmsExtMpOidHandlers，表基 1401fa7d8）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 117 | 1400d5f10–1400d7070 | `VmsExtMppOid*` 族（SwitchNicArrayHandler@1400d5f10、SwitchNicOidRequestHandler@1400d5fb0、SwitchNicRestoreHandler@1400d62f0、SwitchNicSaveHandler@1400d64c0、SwitchNicStateChange@1400d65c0、SwitchParametersHandler@1400d69d0、SwitchPortArrayHandler@1400d6b20、SwitchPortPropertiesEnumHandler@1400d6bc0、SwitchPortStateChange@1400d6dc0、SwitchPropertiesEnumHandler@1400d6e90、SwitchPropertyUpdateHandler@1400d7070 + 表内其余项） | 命令码(OID 分发表) | OID 由宿主协议栈/交换机扩展发起（#93 分发）；guest OID 不经此表 | 排除（宿主协议栈 OID） | DREF 1401fa7d8；VmsExtMpOidRequest@14002f250 反编译（31 项循环匹配 OID 码+类型） |

### N. Cdp 交换机管理面（IRP 级回调移交 \Device\VmSwitch（VmsProxy.sys，疑似）；宿主用户态 vmwp/VMMS 发起；含 237 个 IOCTL）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 118 | 140056110 | `VmsCdpCreate` — IRP_MJ_CREATE 等价（解析打开名、VmsOmPortCheckUserPermission ACL 检查、IofCompleteRequest） | 回调(IRP) | 无：guest 不能向宿主设备 \Device\VmSwitch 发送 IRP；需宿主侧进程（vmwp/VMMS） | 排除（需宿主侧代码执行才能触发——出范围第 2 条） | VmsProxyRegister@140087324 注册；反编译 dump_batch3.txt |
| 119 | 14008b990 | `VmsCdpClose` — IRP_MJ_CLOSE 等价 | 回调(IRP) | 同上 | 排除（同上） | 140087328 注册 |
| 120 | 14008bfd0 | `VmsCdpRead` — IRP_MJ_READ 等价（转发至对象 read 分发槽 +0xc70） | 回调(IRP) | 同上 | 排除（同上） | 140087333 注册；反编译 |
| 121 | 14008c110 | `VmsCdpWrite` — IRP_MJ_WRITE 等价 | 回调(IRP) | 同上 | 排除（同上） | 14008733e 注册 |
| 122 | 140039040 | `VmsCdpDeviceControl` — IRP_MJ_DEVICE_CONTROL 等价，**IOCTL 总分发器：237 个唯一 IOCTL 码（0x222004–0x2235d0，FILE_DEVICE_NETWORK）** | IOCTL 分发 | 同上（宿主管理面） | 排除（需宿主侧代码执行才能触发） | 140087349 注册；分发器反编译提取 237 码（dump_batch3.txt） |
| 123 | 140069738 等 | Cdp 命令处理器族（~35 个）：SwitchCreate@1400958a4、SwitchDelete@140095e00、SwitchSetInfo、PortCreate@1400af968、PortDelete@1400b0078、NicConnect@14009ccd8、NicDisconnect@14009ddc8、NicGetInfo@140046da4、NicSetInfo@1400a55d8、MigrationComplete@1400957f8、EnumSwitches@140069738、GetVRSSInfo@14009b5dc、GetInternalStats@1400954ac、GetVersionCapabilities@1400add84、SwitchFeatureStatusGet@1400bc6d8、SwitchDeregisterProtocolDriver@140096168、NicSuspendVmNic@1400a6a64、NicResumeVmNic@1400a40c4、NicUplinkChangeNotify@1400a6d14、NicSendIcmpEchoRequest@1400a437c、NicSendStatus@1400a4be8、EnumVmqGroups@1400ba310、DeleteMiniportNic@14009a528、SwitchPropertyAdd@1400bd194、PortProperty{Add/Set/Get/Delete/Enum}@14008faa8/140091520/140090cb4/1400904e0/140048594 等 | 命令码 | 无：宿主管理面（创建/删除交换机、端口、迁移、VM 保存/恢复等均为宿主操作） | 排除（需宿主侧代码执行才能触发） | VmsCdpDeviceControl 分发目标（CREF 14003928a–1400398bb） |
| 124 | 1401fa028–1401fa7d8 | 端口/交换机**属性类分发表**：17 个属性族（Bandwidth、Security、ScPortAcl、Offload、Vlan、Profile、Isolation、RoutingDomain、ScExtendedPortAcl、Rdma、TeamMapping、QueuePlan、SwitchBandwidth、SwitchNicTeaming、SwitchOffload、SwitchPerformance、SwitchExtension），每族 Add/Set/Get/Delete/Validate/GetSize 等，共 ~90 个处理器（如 VmsCdpPortPropertyVlanAdd@1400c4880、VmsScPortAclAddEntry@14014d6e0） | 命令码(属性表) | 无：宿主管理面（#123 的下游） | 排除（需宿主侧代码执行才能触发） | DREF 1401fa028–1401fa7d8 |
| 125 | 1401c16b8 | `VmsIoctlInitialize` — **LibIoctl 版本化 IOCTL 载荷反序列化库**引导（84 条 g_VmsIoctlLegacyInfo 记录、g_VmsIoctlDispatchTable、LibIoctl* 28 个函数：GetRecordInfoFromLegacyBuffer/CopyRecordToVersionedBuffer 等） | 反序列化 | 无：仅服务 #122 Cdp IOCTL 载荷（宿主管理面） | 排除（需宿主侧代码执行才能触发） | VmsCdInitialize@14008b910 调用（140084fbb）；dump_batch3.txt |

### O. 保存/恢复反序列化（宿主 VM 保存/恢复操作触发——VMMS/vmwp）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 126 | 14019e550 | `VmsVmNicRestore` — 通道恢复（VmbChannelRestoreFromBuffer@14019e773；→ VmsVmNicPvtRestoreVmNicBase@14019af44 重映射缓冲区） | 反序列化 | 无 guest 直达：宿主恢复 VM 时由 VMMS/vmbkmclr 提供**宿主生成的**检查点数据 | 排除（宿主恢复操作触发） | VmbChannelRestoreFromBuffer XREF |
| 127 | 1401ab3e4 / 1401aacf0 | `RndisDevHostSave` / `RndisDevHostRestore`（+SaveMessage@1401ab65c / RestoreMessage@1401aaf6c） | 反序列化 | 同上 | 排除（宿主保存/恢复操作触发） | 函数族列表；调用链 |
| 128 | 1400d64c0 / 1400d62f0 | `VmsExtMppOidSwitchNicSaveHandler` / `RestoreHandler` — OID 层 NIC 保存/恢复 | 反序列化 | 同上 | 排除（宿主保存/恢复操作触发） | 函数族列表 |
| 129 | 14009c5a0 / 14009d4bc / 14009e6b8 / 1400a3ca0 | `VmsCdpNicBeginSaveVmNic` / `ContinueSaveVmNic` / `EndSaveVmNic` / `VmsCdpNicRestoreVmNic` | 命令码(保存/恢复) | 同上（Cdp 命令，宿主管理面） | 排除（宿主保存/恢复操作触发） | VmsCdpDeviceControl 分发目标 |

### P. NMR 客户端（pktmon / pktcap 数据包诊断——宿主管理员功能）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 130 | 1401bdf60 / 1401be030 | `PktCapAttachProvider` / `PktCapDetachProvider`（每交换机，VmsOmSwitchCreate@1400e9011 NmrRegisterClient） | 回调(NMR 客户端) | 无：宿主 pktmon.exe 抓包配置（需宿主管理员） | 排除（需宿主管理员改配置/操作——第 8 条） | NmrRegisterClient XREF 1400e9011；DREF 1401c4168/1401c4170 |
| 131 | 1401be070 / 1401be350 / 1401be320 | `PktCapGetSourceInfo` / `PktCapSetEnabledLayers` / `PktCapRundownNotification` | 回调(NMR 客户端) | 同上 | 排除（同上） | DREF 1401c4148–1401c4158 |
| 132 | 1401ba960 / 1401baf10 | `PktMonAttachProvider` / `PktMonDetachProvider`（PktMonClientInitialize@1401badff 注册） | 回调(NMR 客户端) | 同上 | 排除（同上） | NmrRegisterClient XREF 1401badff；DREF 1401fadd8 |
| 133 | 1400788f0 / 1401baeb0 / 140085b40 | `PktMonClientEnableCallback` / `PktMonCompEnableCallback` / `VmsPktMonRegisterComponentsCallback` | 回调(pktmon 组件) | 同上 | 排除（同上） | DREF 1401c4128/1401c4130；CREF 1401badf1 |

### Q. 内部调度回调（DPC/定时器/工作项/系统线程——由本驱动自身状态触发，无独立攻击者入口）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 134 | （9 处） | DPC：VmsScQospInitializeTimerUnit@14014b894、VmsQsCpuInitialize@1401ade2c(×2)、VmsRouterSwitchAdded@1401532b8、VmsScIPsecOffloadStateInit@140146a68、lbfoDInit@140164ad0、VmsVrssInitializeRssQueue@1401b40dc(×3 含 ThreadedDpc)、VmsOmpPortInitializeFlowTable@1400fe3f8、VmsOmSwitchCreate@1400e8d3b | 回调(DPC) | 无独立入口（处理的数据入口已在 A–F 层列出） | 排除（内部调度，无攻击者可控输入） | KeInitializeDpc/ThreadedDpc XREF 全列 |
| 135 | （12 处） | 定时器：VmsScExtendedPortAclAddEntry@14014fb60、VmsScQospSetTimer@14014bfd8、VmsRouterSwitchAdded@1401532b8、VmsScIPsecOffloadStateInit@140146a68、VmsQsCpuStartTimer@140008bc0、VmsCdpPortPropertySecurityUpdate@1400c2500(×2)、CreateTlgAggregateSession@140227518、EnableFlushTimer@1401bdd80 等 | 回调(Timer) | 同上 | 排除（内部调度） | ExAllocateTimer/ExSetTimer/KeSetTimerEx/KeInitializeTimerEx XREF |
| 136 | （6 处） | 工作项：VmsNvioWorkItemPostEnqueueCallBack@140038ed0、VmsNvioWorkItemPreProcessCallBack@140038df0、VmsNvioWorkItemPostProcessCallBack@1400f4b40（表@1401fa9c8–d8）、lbfoQueueUpdateNicMacAddrWorkItem@14015fcc4、lbfoLACPTransmitMachine@14016a464、lbfoLBSrIovAddNic@14016d1d0、TlgAggregateInternalFlushTimerCallbackKernelMode@1401bdef0 | 回调(WorkItem) | 同上 | 排除（内部调度） | NdisQueueIoWorkItem/ExQueueWorkItem XREF |
| 137 | （4 处） | 系统线程：VmsPDPvtRunEC@14011d12c（PD 执行上下文）、VmsQsMgmtInitializeDeferredQueue@1401b2d00、VmsVrssPvtCreateWorkerThread@1401b43f4（VRSS 工作线程，处理 guest 包但入口在 #1）、NvIoEnvCreateThread@1400685e0 | 线程入口 | 同上 | 排除（内部调度） | PsCreateSystemThread XREF 全列 |

### R. 其他

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| 138 | 140229010 / 140084b58 | PE 入口 `entry` → `DriverEntry`（完成全部注册：NDIS×3、NdisSetOptionalHandlers、VMBus 回调、控制设备、代理注册） | 导出/入口点 | 无：宿主加载时执行 | 排除（宿主加载时执行） | EP 140229010；反编译 dump_entries.txt |
| 139 | 140200408 | `\Device\VmSwitchInternal` 控制设备对象（IoCreateDevice@140085654：DeviceType=0x22、扩展 8 字节） | IOCTL(设备) | 无 IRP 处理函数：全程序扫描无 MajorFunction 写入（ndis.sys 代管通用分发）；无符号链接；仅创建（DriverEntry）与删除（VmsUninitializeDriver@1400862bb） | 排除（无可达处理函数） | IoCreateDevice XREF；DumpBatch2 第 4/5 节 |
| 140 | 14008722c / 140086dbc | `VmsProxyRegister`（IOCTL 0x220040 → \Device\VmSwitch，移交 Cdp 回调）/ `VmsCdNicProxyRegister`（IOCTL 0x220047 → \Device\VmsNicProxy，移交 MpNic 微端口集、收回 VmsMiniportHandle） | IOCTL(出站) | 无：宿主加载时执行（本驱动作为客户端） | 排除（宿主加载时执行） | ZwDeviceIoControlFile XREF 1400873a4/140086f7e |
| 141 | 140186cc8 等 | ETW/WPP/遥测：VmsEtwStartTrace、McGenEventRegister、TraceLoggingRegisterEx、WppInitKm/WppCleanupKm（IoWMIRegistrationControl 仅用于 WPP）、wil_/Telemetry/Velocity | 回调(追踪注册) | 无：追踪/遥测设施 | 排除（宿主管理员诊断设施——第 8 条；无业务 WMI Provider） | EtwRegister/IoWMIRegistrationControl XREF |

---

## 三、排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| Cdp IRP 回调（#118–122）、Cdp 命令处理器（#123）、属性表（#124）、LibIoctl 反序列化（#125） | 由 \Device\VmSwitch（VmsProxy.sys，疑似）转发宿主用户态（vmwp/VMMS）IRP；guest 无法向宿主设备发送 IRP，需先获得宿主侧代码执行 | 出范围第 2 条（需宿主侧代码执行才能触发） |
| 保存/恢复反序列化（#7、#8、#126–129） | VM 保存/恢复由宿主 VMMS 发起；检查点数据为宿主生成/管控，guest 不可写 | 出范围第 2 条（需宿主侧操作） |
| NDIS miniport/protocol/filter 的 PnP/OID/Status/回调（#70–75、#77、#78–82、#84–87、#88–98、#99–110） | 触发者为宿主 PnP/宿主 NDIS 协议栈；guest OID 走 NVSP 路径（#21），不经这些回调 | 出范围第 2 条（需宿主侧状态/代码触发） |
| MpNic/NDKPI 处理器（#111–115） | 宿主 NDKPI 客户端/ndis/PnP 触发（#113 标疑似：若 guest RDMA OID 转发可达，升 $250K 线重评） | 出范围第 2 条 |
| pktmon/pktcap NMR 客户端（#130–133） | 宿主 pktmon.exe 诊断，需宿主管理员 | 第 8 条（需宿主管理员） |
| ETW/WPP/遥测（#141） | 追踪设施；无业务 WMI Provider（IoWMIRegistrationControl 仅为 WPP 服务） | 第 8 条 |
| 内部调度回调（#134–137） | DPC/定时器/工作项/线程由本驱动自身状态触发，无独立攻击者可控输入 | 不跨 guest→host 边界（非攻击入口） |
| DriverEntry/加载流程/出站注册（#138、#140） | 宿主加载时执行 | 不跨 guest→host 边界 |
| \Device\VmSwitchInternal（#139） | 无本驱动 IRP 处理函数（扫描 0 处 MajorFunction 写入），无符号链接，无可达入口 | 无攻击面 |
| 宿主栈发送路径（#74、#95、#106） | 帧由宿主协议栈构造，guest 仅能间接影响载荷；非 guest 直控输入 | 出范围第 2 条（弱；如阶段 2 发现深解析可复议） |

**在册（拿钱线）合计**：guest 直达入口 #1–#69（VMBus VSP/NVSP/RNDIS/GPADL/PD/转发 API，其中 #23 为疑似运行期槽位、#37–40/#56–69 为 PD 场景疑似）+ 间接可达 #76、#83（经物理网卡路径）+ 疑似可达 #113（RDMA OID 转发）；其余全部排除并列明依据。最高赔付线 $250K（L1 guest→宿主 EoP）；L2 guest 场景对应 $150K 线。

---

## 四、完整性声明

- **函数总数**：3713（Ghidra 函数管理器）；其中 3712 个有 PDB 真实符号名，1 个 `FUN_` 未命名。**符号已加载**（vmswitch.pdb，Ghidra PDB Universal，resolveCount=926，无冲突）。
- **已覆盖入口层**：
  - **回调**：NDIS 微端口×11（#88–98）、NdisSetOptionalHandlers 之 NdisSwitch 转发 API×15（#41–55）+ PDExtProvider×14（#56–69）、NDIS 过滤器×8（#70–77，其余 11 槽为 NULL 直通——VmsExtFilterOidRequest 等函数不存在，已核实）、NDIS 协议×10（#78–87）、MpNic 微端口集×12+NDK×2（#99–112）、VMBus VMNic 通道回调×8（#1–8）+ 发送完成×3（#9–11）、VMBus PD 通道×4（#37–40）、Cdp IRP 回调×5（#118–122）、NMR 客户端×10（#130–133）、内部调度 ~28 处（#134–137）。
  - **IOCTL 码**：Cdp 管理面 **237 个唯一 IOCTL**（0x222004–0x2235d0，FILE_DEVICE_NETWORK，由 VmsCdpDeviceControl 分发，#122）；出站注册 IOCTL 2 个（0x220040→VmsProxy、0x220047→VmsProxyHNic，#140）。本驱动自身设备（VmSwitchInternal）**无 IOCTL 分发**（#139）。
  - **消息类型**：NVSP 控制消息 1/100/101/103/104/106/107/117/129/131/133（#12–22，通道+0x2b8 表驱动，索引=类型−100；109/125 疑似运行期安装，#23）；RNDIS 消息 INITIALIZE/HALT/QUERY/SET/RESET/KEEPALIVE/SET_EX/PACKET（#28–36，表 1401c40e0，INDICATE 槽为 NULL——宿主→guest 方向）。
  - **命令码**：Cdp 命令处理器 ~35 个（#123）、交换机/端口属性类表 17 族 ~90 处理器（#124）、微端口 OID 表 31 项（#117）。
  - **导出**：0（无导出目录，pefile 实测）——"导出层"不适用。
  - **反序列化**：VMBus 通道恢复（VmbChannelRestoreFromBuffer，#126）+ 通道包 Save/Restore 回调（#7/#8）、RNDIS Save/Restore×4（#127）、OID 层 Save/Restore×2（#128）、Cdp VM NIC Save/Restore×4（#129）、LibIoctl 版本化 IOCTL 载荷库（84 条记录描述，#125）。
  - **WDM MajorFunction**：0（全程序扫描无写入；ndis.sys 因 NDIS 三重注册代管）。
- **未覆盖部分及原因**：
  1. 237 个 IOCTL → 处理器的逐一映射表未展开（分发器与处理器族已全部列出，阶段 2 按需展开）；
  2. NVSP 表运行期槽位（消息 109/125 等）静态不可见（疑似运行期按协商协议版本安装）——标疑似；
  3. `\Device\VmSwitch` / `\Device\VmsNicProxy` 的属主（VmsProxy.sys / VmsProxyHNic.sys）为同批文件推断，未反汇编确认——标疑似；
  4. guest 数据流经的**内部解析函数**（非注册入口，属阶段 2 范围）已抽查记录：VmsMpNicPvtReceiveRssProcessNblGroup@140008760、VmsMpNicPvtDoReceiveChecksum@140015690、VmsMpNicPvtPacketForward@140013b10、VmsExtFilterIngressFilterNetBufferLists@14000df18、VmsExtFilterEgressFilterNetBufferLists@14002b840、VmsExtFilterSourceProcessing@14000e440、VmsExtFilterDestinationProcessing@14002bd44、NvLibRscUncoalesceNbls@140009d70 等。
- **判定约束**：本清单仅做入口枚举与分类，未做字段级校验缺口分析或漏洞判断（阶段 2 工作）。
