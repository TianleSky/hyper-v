# storvsp.sys 真入口（已定位）

> 提取时间：2026-12-09
> 方法：Ghidra 12.1.4 headless + `FindEntry.java` / `DecompEntry.java`
> 项目：`ghidra-proj/HVEntry`
> ⚠️ **符号未加载**，函数名是 `FUN_xxx`。加载 `storvsp.pdb` 后会变成真实名字。

---

## 一、函数总数：378

storvsp.sys 只有 **378 个函数**。适合整体分析，不需要切片。

---

## 二、⭐ 主入口（guest 数据入口）

两个通道（主通道 + 次通道）注册的是**同一对回调**：

```c
// 通道 1（primary）— 反编译自 FUN_1c001d380 第 64 行
VmbChannelInitSetProcessPacketCallbacks(local_res8, FUN_1c00031f0, FUN_1c00037e0);

// 通道 2（secondary）— 反编译自 FUN_1c001d71c 第 287 行
VmbChannelInitSetProcessPacketCallbacks(local_138, FUN_1c00031f0, FUN_1c00037e0);
```

| 地址 | 推测角色 | 说明 |
|---|---|---|
| **`FUN_1c00031f0`** | `EvtVmbChannelProcessPacket` | ⭐ **单个数据包处理 —— 主战场** |
| **`FUN_1c00037e0`** | `EvtVmbChannelProcessPackets` | ⭐ **批量数据包处理 —— 主战场** |

> 推断依据：`VmbChannelInitSetProcessPacketCallbacks(Channel, ProcessPacket, ProcessPackets)` 的签名是
> `(VMBCHANNEL, PFN_VMB_CHANNEL_PROCESS_PACKET, PFN_VMB_CHANNEL_PROCESS_PACKETS)`。
> 加载 PDB 后可确认。

**这两个函数就是「一个个入口」——guest 发来的每个 VMBus 数据包都会进这里。**

---

## 三、状态变化回调（次要）

### 通道 1

```c
uStack_30 = 0;
pcStack_50 = FUN_1c001dc60;   // 推测 EvtVmbChannelOpened
local_48  = FUN_1c001dc40;    // 推测 EvtVmbChannelClosed
local_58  = 0x3000000001;
VmbChannelInitSetStateChangeCallbacks(local_res8, &local_58);
```

### 通道 2（4 个）

```c
uStack_d0 = 0;
pcStack_f0 = FUN_1c0002ed0;   // EvtVmbChannelOpened
local_e8   = FUN_1c0002c50;   // EvtVmbChannelClosed
local_d8   = FUN_1c0002f90;   // EvtVmbChannelSuspend
pcStack_e0 = FUN_1c0003190;   // EvtVmbChannelResume
local_f8   = 0x3000000001;
VmbChannelInitSetStateChangeCallbacks(local_138, &local_f8);
```

| 地址 | 推测 |
|---|---|
| `FUN_1c001dc60` / `FUN_1c0002ed0` | Opened |
| `FUN_1c001dc40` / `FUN_1c0002c50` | Closed |
| `FUN_1c0002f90` | Suspend |
| `FUN_1c0003190` | Resume |

> Suspend/Resume 与 VM 暂停/恢复相关，也可能与状态保存路径交叉。

---

## 四、⭐ 状态保存/恢复入口（盲区已证实）

```c
VmbChannelRestoreFromBuffer  <-  FUN_1c001c720 @ 1c001c79f
VmbChannelSaveBegin          <-  FUN_1c002283c @ 1c002285f
```

| 函数 | 作用 |
|---|---|
| **`FUN_1c001c720`** | ⭐ **从缓冲区恢复通道状态 = 反序列化入口** |
| `FUN_1c002283c` | 开始保存通道状态 |

> **这证实了攻击面清单第 4.2 章标为「盲区」的 VM 状态保存/恢复路径是真实存在的。**
> `FUN_1c001c720` 是典型反序列化入口：从缓冲区读出状态数据重建内部结构。
> **范围判定仍需验证**：需确认 guest 能否影响缓冲区内容，否则算宿主操作 = 出范围。

---

## 五、通道初始化配置（关键参数）

从反编译代码读出的实际配置：

```c
VmbChannelAllocate(DAT_1c0014388, 1, &local_res8);
VmbChannelInitSetMaximumPacketSize(local_res8, 0x40);              // 最大包 64 字节
VmbChannelInitSetMaximumExternalData(local_res8, *(param_1+0x28), 1);  // 外部数据上限来自配置
VmbChannelInitSetClientContextSize(local_res8, *(int*)(param_1+0x11c) + 0xe0);
VmbChannelSetTransactionQuota(local_res8, 0x100);                  // 256 个未完成事务
VmbServerChannelInitEnableDeferredPause(local_res8, 0x40);
```

### 值得注意的几点

| 参数 | 值 | 审计意义 |
|---|---|---|
| `MaximumPacketSize` | **0x40（64 字节）** | 内联包很小 → **guest 数据主要走 ExternalData** |
| `MaximumExternalData` | 来自 `param_1+0x28` | **外部数据上限可配置，需查默认值** |
| `TransactionQuota` | 0x100 | 256 个并发事务 → **并发/竞态测试点** |
| `ClientContextSize` | `*(param_1+0x11c) + 0xe0` | 客户端上下文大小 |

> ⭐ **`MaximumPacketSize = 64` 但有 `ExternalData` 机制** —— 说明 guest 数据通过
> `VmbChannelPacketGetExternalData` 获取，这正是高风险点。
> 该函数在导入表里（46 个之一），**优先审计它的调用者有没有校验长度**。

---

## 六、完整入口清单

| 类别 | 地址 | 优先级 |
|---|---|---|
| **数据包处理（单包）** | **`FUN_1c00031f0`** | ⭐⭐⭐ 最高 |
| **数据包处理（批量）** | **`FUN_1c00037e0`** | ⭐⭐⭐ 最高 |
| 状态恢复（反序列化） | `FUN_1c001c720` | ⭐⭐ 高 |
| 状态保存 | `FUN_1c002283c` | ⭐⭐ 高 |
| 通道打开 | `FUN_1c001dc60` / `FUN_1c0002ed0` | ⭐ 中 |
| 通道关闭 | `FUN_1c001dc40` / `FUN_1c0002c50` | ⭐ 中 |
| 挂起 | `FUN_1c0002f90` | ⭐ 中 |
| 恢复 | `FUN_1c0003190` | ⭐ 中 |
| 通道初始化 | `FUN_1c001d380` / `FUN_1c001d71c` | 低（配置代码） |
| DriverEntry | `0x1c000ed10` | 低（只做注册） |

**导出函数（5 个，宿主侧管理接口，非 guest 入口）：**
```
0x1c00019a0  VstorCompleteScsiRequest
0x1c000d000  VstorRegisterParser
0x1c000d020  VstorSendKsdNotification
0x1c000d040  VstorSendMediaNotification
0x1c000d070  VstorSendNotification
```

---

## 七、下一步

| # | 动作 | 目的 |
|---|---|---|
| 1 | **加载 `storvsp.pdb` 到 Ghidra** | 把 `FUN_xxx` 变成真实函数名，理解参数语义 |
| 2 | 反编译 `FUN_1c00031f0` + `FUN_1c00037e0` | 看数据包解析逻辑 |
| 3 | xref 查 `VmbChannelPacketGetExternalData` 的调用者 | 找外部数据长度校验 |
| 4 | xref 查 `VmbPacketGetPointer` 的调用者 | 找直接指针访问 |
| 5 | 反编译 `FUN_1c001c720` | 看状态恢复（反序列化）逻辑 |

## 八、复现命令

```bash
# 导入并分析
cmd /c "D:\Tools\AI\Msrc\hyper-v\05入口清单\run_ah.bat"

# 找入口 xref
cmd /c "D:\Tools\AI\Msrc\hyper-v\05入口清单\run_find.bat"

# 反编译指定函数（改 DecompEntry.java 里的 targets 数组）
cmd /c "D:\Tools\AI\Msrc\hyper-v\05入口清单\run_decomp.bat"
```

> **注意**：`analyzeHeadless` 必须用 Java 21。系统 `JAVA_HOME` 是 Java 8（`jdk1.8.0_341`），
> 所以 bat 里强制设了 `JAVA_HOME` 指向 `jdk21-home`。
