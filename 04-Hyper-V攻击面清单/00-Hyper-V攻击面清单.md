# Hyper-V 攻击面清单

> 建立时间：2026-12-09
> 数据基础：`02-Hyper-V-CVE/Hyper-V-CVE-清单.md`（255 核心 CVE，2023-01 ~ 2026-12，48 个补丁月全量）
> 范围依据：`01-官网赏金要求/`（Hyper-V 赏金计划官方范围与出范围条款）
> **本清单不是 CVE 统计的复述，而是从历史缺陷分布反推攻击面结构，并标出历史数据看不见的盲区。**

---

> ## ⚠️ 重要修正通知（2026-12-09）
>
> **本文件第 6 章「优先级矩阵」不是钱视角，请以 [01-钱视角重排.md](01-钱视角重排.md) 为准。**
>
> 本文件第 6 章的评分维度包含「历史密度」—— **这是方向性错误**：密度高意味着已被反复审计，命中率反而低。它是负相关指标，不应作为加分项。
>
> 修正后的排序（详见 01-钱视角重排.md）：
>
> | 本文件原排序 | 钱视角修正 | 理由 |
> |---|---|---|
> | P0 = 零 CVE 的五个 VSP | ❌ **降为 P3** | 命中率最高，但协议太简单（时间同步/心跳/键值对），几乎不可能产出 guest→host 代码执行，上限锁死在 $15K–$25K |
> | P0 = vTPM | ✅ **保持 P0** | 唯一 CVSS 9.8 guest→host RCE + TCG 规范公开可系统化 fuzz |
> | P0 = VHDMP | ✅ **保持 P0** | 纯文件格式 fuzz，自动化最高，且已证实 guest 可达 |
> | P1 = storvsp | ✅ 保持，但 P(命中) 下调 | 已被密集审计 |
>
> **另新增两个本文件遗漏的关键计算：**
> 1. **赏金表只有 4 条赔付线**（L1 RCE / L2 RCE / Info Disc / DoS）—— **无 EoP 线、无 SFB 线、无 Spoofing 线**
> 2. **129 个 EoP 占核心 CVE 的 50.6%**，但只有 guest→host 的值钱；SFB/Spoofing/Tampering 共 19 个**拿不到 Hyper-V 赏金**
>
> **本文件第 1–5 章（边界模型、攻击面剖析、盲区）仍然有效且是 01 文件的基础。**
> **第 6 章优先级请以 01-钱视角重排.md 为准。**

---

## 第 0 章　方法论：为什么 CVE 统计 ≠ 攻击面

CVE 数量衡量的是「**过去被找到的**」，攻击面衡量的是「**可能被找到的**」。两者之间有三层系统性偏差，如果直接按 CVE 数量排优先级，会严重误判。

### 0.1 偏差一：赏金范围偏差（最致命，02 清单没有做这个过滤）

Hyper-V 赏金计划出范围条款第 2 条：

> Vulnerabilities that can only be triggered by an attacker **running code on the host**.

而 02 清单里占 20% 的三个标签 —— `VBS Enclave`(23) + `Windows Secure Kernel Mode`(22) + `Credential Guard`(4) + `HVCI`(2) = **51 个 CVE** —— 绝大多数的攻击前提是**攻击者已在宿主内核（VTL0）**。这类漏洞触发的是 VTL0→VTL1 边界，**不是 guest→host 边界**。

**结论：这 51 个 CVE 里的绝大多数不在 Hyper-V 赏金范围内，应改投 Windows Insider Preview 赏金。**
按 CVE 数量排序会把人引到一条赔不到钱的路上。

> 例外要单独甄别：CVE-2026-21255 的 FAQ 写明 "requires an attacker who already has local execution on a **VBS-enabled guest VM**" —— 这是 guest 侧的，属于范围内。所以不能按标签一刀切，必须逐条读 FAQ。

### 0.2 偏差二：标签口径偏差

`Windows Hyper-V` 一个标签吃掉 **117 个 CVE（45.9%）**，它是个垃圾桶标签 —— hvix64.exe、winhv.sys、vmwp.exe、vmbus 宿主侧、Hyper-V 管理服务全混在一起。**按标签排优先级等于没有优先级。**

必须按 FAQ 措辞做二次分类。本清单第 3 章就是做这件事。

### 0.3 偏差三：审计投入偏差

2026 年 9–12 月爆发（见第 5 章）说明微软在某个时间点投入了大规模审计。**被密集审计过的面，短期内容易出，但长期看是"正在被摇干净的树"**；而 2026 年之前几乎没被审过的面，才是真正的处女地。

---

## 第 1 章　信任边界模型（攻击面的骨架）

Hyper-V 的全部攻击面都是"**不可信数据跨过某条边界**"。先把边界画清楚，再谈攻击面。

```
┌─────────────────────────── 宿主 Root Partition ───────────────────────────┐
│                                                                          │
│  ┌──────────────┐   ┌───────────┐   ┌──────────────┐   ┌─────────────┐  │
│  │ vmwp.exe     │   │ vmswitch  │   │ storvsp/     │   │ vhdmp.sys   │  │
│  │ (VM 工作进程) │   │ .sys      │   │ netvsc 等VSP │   │ (VHD 解析)  │  │
│  └──────▲───────┘   └─────▲─────┘   └──────▲───────┘   └──────▲──────┘  │
│         │                 │                │                  │         │
│  ═══════╪═════════════════╪════════════════╪══════════════════╪════════ │ ← 边界 B3/B4/B8
│         │                 │                │                  │         │
│  ┌──────┴─────────────────┴────────────────┴──────────────────┴──────┐  │
│  │                    VMBus / 共享内存 / Hypercall                     │  │
│  └──────────────────────────────▲──────────────────────────────────────┘  │
│                                 │                                        │
│  ═══════════════════════════════╪═══════════════════════════════════════ │ ← 边界 B2
│                                 │                                        │
│  ┌──────────────────────────────┴──────────────────────────────────────┐  │
│  │              hvix64.exe / hvax64.exe（Hypervisor 本体）              │  │
│  └──────────────────────────────▲──────────────────────────────────────┘  │
│                                 │                                        │
│  ═══════════════════════════════╪═══════════════════════════════════════ │ ← 边界 B1
│                                 │                                        │
│  ┌──────────────────────────────┴──────────────────────────────────────┐  │
│  │                        Guest VM（攻击者在这里）                       │  │
│  └─────────────────────────────────────────────────────────────────────┘  │
│                                                                          │
│  ┌─────────────────────────────────────────────────────────────────────┐  │
│  │ VTL1：securekernel.exe / VBS Enclave / Credential Guard / HVCI      │  │
│  └──────────────────────────────▲──────────────────────────────────────┘  │
│  ═══════════════════════════════╪═══════════════════════════════════════ │ ← 边界 B6
│                          VTL0 宿主内核                                    │
└──────────────────────────────────────────────────────────────────────────┘
```

### 边界清单与赏金判定

| 边界 | 名称 | 不可信侧 | 跨越的机制 | 赏金范围内？ |
|---|---|---|---|---|
| **B1** | Guest 内核 → Hypervisor | Guest 内核 | **Hypercall**（约 400+ 个调用号） | ✅ **是**（最高价值） |
| **B2** | Hypervisor → Root Partition | Guest（经 hypervisor 转发） | Hypercall 返回、VM Exit 处理 | ✅ 是 |
| **B3** | Guest → Root Partition（存储/设备） | Guest 内核 | **VMBus 通道 + 环形缓冲区** | ✅ **是**（历史最高产） |
| **B4** | Guest → Root Partition（网络） | Guest 网卡 | **vmswitch.sys 报文处理** | ✅ 是（VMSwitch 明确在范围） |
| **B5** | Guest → Host（增强会话/RDP） | Guest | RDP over vmbus、剪贴板/输入通道 | ❌ **否**（官方明确出范围） |
| **B6** | VTL0 → VTL1 | 宿主内核 | Secure Kernel 调用、VBS Enclave API | ❌ **否**（需宿主代码执行） |
| **B7** | 宿主用户态 → 宿主内核 | vmwp.exe 被攻破后 | IOCTL | ⚠️ 间接（vmwp.exe 逃逸本身在范围） |
| **B8** | 磁盘文件 → 宿主内核 | **磁盘镜像内容** | VHD/VHDX 解析 | ⚠️ **需仔细判定**（见 2.5） |
| **B9** | 宿主管理 API | 宿主管理员 | WMI / Hyper-V 管理服务 | ❌ 否（需宿主权限） |

> **这张表是本清单的核心。** 255 个 CVE 里，真正落在 B1/B2/B3/B4 上的才是能拿 Hyper-V 赏金的。

---

## 第 2 章　攻击面逐项清单

每项给出：**二进制 → 边界 → guest 可达路径 → 历史密度 → 弱点模式 → 赏金档位 → 挖掘方法 → 难度**。

---

### 2.1 虚拟存储设备路径（storvsp / 虚拟磁盘 I/O）

| 项 | 内容 |
|---|---|
| **边界** | B3 |
| **宿主侧二进制** | `storvsp.sys`（VSP，宿主侧存储提供程序） |
| **guest 侧入口** | `storvsc.sys`（guest 内），经 VMBus 通道发 SCSI 请求 |
| **可达路径** | guest 内核态 → VMBus 环形缓冲区 → 宿主 storvsp → 宿主 SCSI/磁盘栈 |
| **历史密度** | ⭐⭐⭐⭐⭐ **最高**。MSRC FAQ 反复出现同一措辞 **"send specially crafted file operation requests on the VM to hardware resources on the VM"** —— 在 255 个 CVE 中出现 **7 次**（CVE-2023-36408 / 2024-21407 / 2024-43624 / 2024-49117 / 2026-45607 / 2026-45641 / 2026-69910） |
| **弱点模式** | TOCTOU 竞态、UAF、堆溢出、整数溢出 |
| **赏金档位** | RCE → **$250,000 / $200,000**；DoS → $15,000 |
| **挖掘方法** | ① guest 内写驱动直接构造恶意 SCSI CDB / SRB<br>② 变异 VMBus 环形缓冲区消息（长度字段、偏移字段、ScsiRequestBlock 各字段）<br>③ 补丁差分（`lab/tools/hvdiff/`）对比 7 个 CVE 的修复点，找共性缺失校验 |
| **难度** | 中。guest 内核态驱动是常规能力；难点是 VMBus 协议细节 |

> **为什么这是 P0：** 同一句 FAQ 措辞出现 7 次意味着**同一条代码路径被反复修补**。这只有两种解释 —— 要么每次修复都不完整（漏了相邻分支），要么该路径的校验架构本身有缺陷。两种情况都意味着**还有未修的兄弟漏洞**。

---

### 2.2 虚拟机工作进程（vmwp.exe）

| 项 | 内容 |
|---|---|
| **边界** | B3 / B7 |
| **宿主侧二进制** | `vmwp.exe`（每台 VM 一个进程） |
| **guest 可达路径** | 虚拟化图形（GPU 虚拟化）、动态内存（Dynamic Memory）、虚拟输入设备、VMConnect 控制台服务 |
| **历史密度** | ⭐⭐⭐⭐⭐ 2026-12 单月密集爆发（CVE-2026-144367/144368/144369/144371/144372 等） |
| **CVSS 指纹** | 极稳定：**`PR:H` + `S:C`** = "客户机内管理员 → 宿主机"。FAQ 明确"不构成宿主内核或其他 VM 的访问"= **进程级逃逸** |
| **弱点模式** | 堆溢出、UAF、竞态 |
| **赏金档位** | 进程级逃逸 = 拿到 vmwp.exe 权限。**注意：vmwp.exe 通常以 SYSTEM 跑，且不同 VM 的 vmwp 相互隔离** → 需判断是否算"逃逸到宿主"。CVE-2026-116711 FAQ："execute code with SYSTEM privileges" |
| **挖掘方法** | ① 虚拟化图形面（GPU paravirtualization 命令流）<br>② 动态内存 ballooning 协议（guest 可控的内存页状态上报）<br>③ 虚拟输入设备（inputvsc）事件流 |
| **难度** | 中高。图形虚拟化协议复杂 |

> **⚠️ 赏金判定陷阱：** vmwp.exe 逃逸拿到的是"该 VM 工作进程在宿主上的权限"，**不等于宿主内核**。需评估 MSRC 把它算 L1 逃逸还是普通 EoP。CVE-2026-116711 的 FAQ 用了 "execute code with SYSTEM privileges"，倾向算逃逸。

---

### 2.3 虚拟交换机（vmswitch.sys / vfp.sys）

| 项 | 内容 |
|---|---|
| **边界** | B4 |
| **宿主侧二进制** | `vmswitch.sys`、`vfp.sys` |
| **guest 可达路径** | guest 网卡发出的一切以太网帧 → 宿主 vmswitch 解析 |
| **历史密度** | ⭐⭐⭐ 8 个核心 CVE + HNV 邻近面 |
| **代表 CVE** | CVE-2024-43625（VMSwitch UAF，CVSS 8.1，FAQ 明写 "use after free vulnerability in the Hyper-V host"）<br>CVE-2026-57092（VMSwitch EoP，**CVSS 9.9**）<br>CVE-2026-83728（MAC 地址欺骗绕过） |
| **赏金档位** | **官方明确 VMSwitch 在范围内**（出范围条款第 3 条原文："Attacks against the virtualized network stack (for example, this includes, without limitation VMSwitch) are in scope"） |
| **挖掘方法** | ① 恶意以太网帧 fuzz（VLAN tag、SR-IOV 元数据、OVS 扩展头）<br>② VFP 规则匹配逻辑（HNV/SDN 转发面）<br>③ MAC 学习表 / ARP 代理状态机 |
| **难度** | 中。报文构造成熟，fuzzer 易写 |

> **⚠️ 范围边界：** 打宿主监听端口（TCP/SMB/RPC）= 出范围；打 vmswitch 虚拟化网络栈 = **在范围**。这条线必须分清。

---

### 2.4 虚拟 TPM（vTPM）

| 项 | 内容 |
|---|---|
| **边界** | B3 |
| **宿主侧二进制** | vTPM 组件（Shielded VM 密钥保护） |
| **guest 可达路径** | guest 向虚拟 TPM 发送 **TPM 2.0 命令流** |
| **历史密度** | ⭐⭐ 5 个核心 CVE，但**含最高危的一个** |
| **代表 CVE** | **CVE-2026-69910（CVSS 9.8，RCE）** —— FAQ："By leveraging malicious TPM commands from a guest VM to a target running Hyper-V, an attacker can cause an **out of bounds write in the root partition**"<br>CVE-2023-36718（vTPM RCE，7.8） |
| **赏金档位** | **$250,000**（L1 guest → root partition RCE） |
| **挖掘方法** | ⭐ **TPM 2.0 命令集是公开规范（TCG 规范），可系统化 fuzz**：<br>① 遍历全部命令码（Command Code）<br>② 每个命令的参数区长度/计数/偏移字段变异<br>③ 重点：TPMS_* 结构体的 size 字段与实际数据长度不一致<br>④ 已知高危命令：`TPM2_Unseal`、`TPM2_Import`、`TPM2_LoadExternal`（涉及外部数据解封） |
| **难度** | **低-中。规范公开、命令集有限、状态机明确 —— 这是投入产出比最高的面** |

> **为什么这是 P0：** 唯一的 CVSS 9.8 guest→host RCE，且**攻击协议完全公开**。相比之下 storvsp 需要逆向 VMBus 协议，vTPM 有 TCG 规范可以直接照着写 fuzzer。

---

### 2.5 VHD/VHDX 解析（vhdmp.sys）

| 项 | 内容 |
|---|---|
| **边界** | B8（**需仔细判定范围**） |
| **宿主侧二进制** | `vhdmp.sys` |
| **历史密度** | ⭐⭐⭐⭐ **20 个 CVE**（13+2+4+1 四个标签归并），2026-09~11 集中爆发 11 个 |
| **弱点模式** | 堆溢出（CWE-122）、越界读（CWE-125）、UAF（CWE-416）—— 典型文件格式解析 |
| **挖掘方法** | ⭐ **最容易**：纯文件格式 fuzz<br>① VHD（Fixed/Dynamic/Differencing）三型<br>② VHDX（BAT 表、Log、Region Table、Metadata）<br>③ 重点字段：BAT 索引计算、动态盘 sector 分配表、差分盘 parent 链 |

#### ⚠️ 范围判定（关键，必须想清楚）

**问题：guest 能不能让宿主解析恶意 VHD？**

直接路径（宿主管理员挂载 VHD）→ **出范围**（需宿主权限）。

但存在 **guest 可达的间接路径**：

| 路径 | 机制 | 可达性判定 |
|---|---|---|
| **共享虚拟磁盘（CSV / Shared Virtual Disk）** | guest 对共享 VHDX 的写入会影响宿主侧的元数据解析 | ✅ CVE-2024-43624 正是 "Windows Hyper-V **Shared Virtual Disk** EoP"，且判定为 **guest→host 可达** |
| **动态 VHDX 扩容** | guest 写盘导致宿主侧 VHDX 文件增长，触发元数据/BAT 重新解析 | ✅ guest 可控 |
| **差分盘链** | guest 侧操作影响 parent 链解析 | ⚠️ 待验证 |

> **结论：VHDMP 是一个"看起来出范围、实际有 guest 可达路径"的面。** CVE-2024-43624 已经证明 Shared Virtual Disk 路径是 guest→host 可达的。
> **这是本清单最有价值的发现之一** —— 大多数人会因为"VHD 解析需要宿主权限"而直接跳过这个面。

---

### 2.6 Hypercall 接口（hvix64.exe / hvax64.exe）

| 项 | 内容 |
|---|---|
| **边界** | **B1 —— 最深的边界** |
| **宿主侧二进制** | `hvix64.exe`（Intel）/ `hvax64.exe`（AMD） |
| **guest 可达路径** | guest 内核直接执行 hypercall 指令（`VMCALL`/`VMMCALL`），调用号由 guest 完全控制 |
| **历史密度** | ⭐⭐ **无法从 02 清单精确分离**（被 `Windows Hyper-V` 垃圾桶标签吞掉） |
| **赏金档位** | **$250,000**（guest → hypervisor 妥协 = 最高档） |
| **弱点模式** | 输入校验缺失、整数溢出、指针验证（CWE-822） |
| **挖掘方法** | ① 枚举 hypercall 表（`winhv.sys` 中有 `HvCallCode` 数组）<br>② 对每个调用号 fuzz 输入寄存器（RCX/RDX/R8/R9/R10/R11）<br>③ **重点：嵌套虚拟化专属 hypercall**（L1 guest 通过 L0 转发） |
| **难度** | **高**。需要内核调试 + hypervisor 符号；但一旦找到 bug 就是 $250K |

> **盲区说明：** 02 清单里 117 个 `Windows Hyper-V` CVE 中，哪些是 hypercall 相关的**没有区分**。这是一个数据缺口 —— 建议后续从 FAQ 措辞里筛 "hypercall" / "hypercalls" 关键词重新分类。

---

### 2.7 VMBus 通道协议（vmbus.sys / 集成服务）

| 项 | 内容 |
|---|---|
| **边界** | B3 |
| **宿主侧二进制** | `vmbus.sys`（宿主侧）、各 VSP |
| **guest 可达路径** | guest 发起通道建立、版本协商、环形缓冲区读写、中断注入 |
| **历史密度** | ⭐⭐ 5 个核心 CVE，但含**唯一在野利用 + CISA KEV 的漏洞族** |
| **代表 CVE** | CVE-2025-29833（VMBus TOCTOU → RCE，7.7）<br>CVE-2024-26254（VMBus DoS）<br>**CVE-2025-21333/21334/21335（NT Kernel Integration VSP，在野利用 + KEV）** |
| **弱点模式** | TOCTOU（guest 共享内存被并发修改）、环形缓冲区索引校验 |
| **挖掘方法** | ① VMBus 协议状态机 fuzz（CHANNELMSG_* 消息类型）<br>② 环形缓冲区读/写索引边界<br>③ **双取（double-fetch）**：宿主读 guest 共享内存两次，guest 中间改值 |
| **难度** | 中高 |

#### 容器型 VM 的 VSP —— 独立的高价值子面

CVE-2025-21333/21334/21335 是**唯一被在野利用的 Hyper-V 漏洞族**，但 MSRC FAQ 明确否认是 guest→host 逃逸：

> "No, this is a local elevation of privilege, not any type of guest to host escape"

它们用于 **Windows Sandbox / Microsoft Defender Application Guard (MDAG)** 这类容器型 VM。

> **含义：容器型 VM 的隔离边界弱于传统 Hyper-V VM。** 这是一个独立面，且**在野已被利用** = 现实攻击者认为它值得打。
> 但注意：Windows Sandbox 相关漏洞官方指向 Windows Insider Preview 赏金计划（出范围条款第 7a 条）。

---

### 2.8 Host Guardian Service（Shielded VM 证明服务）

| 项 | 内容 |
|---|---|
| **边界** | B3 / 管理面 |
| **历史密度** | ⭐⭐ 6 个 CVE，**全部集中在 2026-09 ~ 2026-12** |
| **弱点类型** | Tampering / EoP / DoS |
| **特点** | **新出现的高密度面** —— 组件较新、审计覆盖不足、6 个 CVE 在 4 个月内集中出现 |
| **挖掘方法** | ① 证明（attestation）协议消息<br>② Shielded VM 密钥保护流程<br>③ 与 vTPM 的交互路径 |
| **难度** | 中高 |

> **为什么值得看：** 6 个 CVE 挤在 4 个月 = 刚开始被审计的处女地。审计刚启动的面通常还有大量未发现的问题。

---

### 2.9 虚拟化图形（GPU 虚拟化）

| 项 | 内容 |
|---|---|
| **边界** | B3 |
| **guest 可达路径** | guest GPU 驱动 → 虚拟化 GPU 命令流 → 宿主图形栈 |
| **历史密度** | ⭐⭐ 2 个 CVE 明确提及 |
| **代表 CVE** | **CVE-2026-145330**（EoP 8.2）—— FAQ："An attacker with kernel-level access within a guest virtual machine could send specially crafted requests through the **virtualized graphics features**" |
| **弱点模式** | 命令流解析、共享内存、GPU 内存管理 |
| **难度** | 高（GPU 虚拟化协议复杂，文档少） |

---

### 2.10 动态内存（Dynamic Memory / Ballooning）

| 项 | 内容 |
|---|---|
| **边界** | B3 |
| **guest 可达路径** | guest 内 balloon 驱动与宿主协商内存页状态（hot add/remove） |
| **历史密度** | ⭐⭐ |
| **代表 CVE** | **CVE-2026-144372**（RCE 7.5）—— FAQ 要求 "**Dynamic Memory enabled 或运行时扩容内存**" |
| **弱点模式** | 内存页状态机、页表操作、并发 |
| **挖掘方法** | ① balloon 协议消息 fuzz<br>② 热添加/热移除内存时的边界条件<br>③ 与 guest 内存回收的竞态 |
| **难度** | 中 |

> **可操作提示：** 这个面需要**在 VM 配置里开启动态内存**才能触发。官方攻击模型假设"宿主不会非常规交互 VM"，但动态内存是**常规托管配置**，不算非常规 → **在范围内**。

---

### 2.11 剪贴板 / 虚拟输入通道（增强会话）

| 项 | 内容 |
|---|---|
| **边界** | **B5** |
| **历史密度** | 3 个 CVE（Clipboard 2 + Virtual Input 1） |
| **代表 CVE** | CVE-2024-38131（Clipboard Virtual Channel Extension RCE，8.8） |
| **❌ 赏金范围** | **出范围！** 官方条款第 5 条："Vulnerabilities that can only be triggered when the guest is connected to via the RDP protocol. For example, this includes, without limitation RDP or **Enhanced Session Mode**." |

> **⚠️ 这是一个陷阱面。** 它有 CVE、有 RCE（8.8），看起来很诱人，但**官方明确排除**。改投 Windows Insider Preview 赏金。
> **同理：Legacy Network Adapter（Gen1）、Fibre Channel Adapter、RemoteFX 全部出范围。**

---

## 第 3 章　数据驱动的三个反直觉结论

### 结论一：「Windows Hyper-V」标签是垃圾桶 —— 117 个 CVE 无法定位

45.9% 的核心 CVE 挤在一个标签下。按标签排优先级完全失效。

**必须按 FAQ 措辞二次分类。** 本清单第 2 章的分类依据是 FAQ 原文措辞：

| FAQ 措辞模式 | 出现次数 | 对应攻击面 |
|---|---|---|
| `specially crafted file operation requests on the VM to hardware resources` | **7** | 虚拟存储路径（storvsp） |
| `application on a Hyper-V guest` / `on a vulnerable Hyper-V guest` | **6** | 泛指 guest→host（需再细分） |
| `requests to the host` | 2 | 通用 |
| `requests through the virtualized graphics features` | 2 | 虚拟化图形 |
| `virtual TPM state data` / `malicious TPM commands` | 2 | vTPM |
| `Code Integrity policy` | 1 | VBS/HVCI（**出范围**） |
| `hypervisor's overlay handling` | 1 | VBS overlay（guest 侧，**在范围**） |

---

### 结论二：存储路径被反复修 7 次 —— 结构性缺陷信号

同一句 FAQ 措辞 `file operation requests on the VM to hardware resources` 在 255 个 CVE 中出现 **7 次**，跨越 2023-11 → 2026-09 三年：

| CVE | 日期 | 类型 | CVSS |
|---|---|---|---|
| CVE-2023-36408 | 2023-11 | EoP | 7.8 |
| CVE-2024-21407 | 2024-03 | RCE | 8.1 |
| CVE-2024-43624 | 2024-11 | EoP | 8.8 |
| CVE-2024-49117 | 2024-12 | RCE | 8.8 |
| CVE-2026-45607 | 2026-06 | RCE | 8.4 |
| CVE-2026-45641 | 2026-06 | RCE | 8.4 |
| CVE-2026-69910 | 2026-09 | RCE | **9.8** |

**三年内同一条路径被修 7 次，且严重性从 7.8 一路升到 9.8。**

两种解释，都指向"还有东西可挖"：

1. **修复不完整** —— 每次只补了触发 CVE 的那个分支，相邻分支仍缺校验
2. **架构性缺陷** —— 该路径的校验是"逐点检查"而非"统一入口校验"，新代码必然再漏

**行动：用 `lab/tools/hvdiff/` 对这 7 个 CVE 的补丁做差分，找共性缺失的校验点。** 如果 7 个补丁都在同一类位置加检查，那这类位置的其他分支就是高概率目标。

---

### 结论三：67 个「疑似」是最大的信息盲区

02 清单 §4.3 显示 **67 个 CVE** 被判为「疑似（CVSS S:C 作用域变更，MSRC 未明示 guest）」。

**这 67 个占核心总数 26%，是最大的未开发地带。**

为什么有价值：

| 原因 | 含义 |
|---|---|
| **S:C 是硬信号** | CVSS 作用域变更 = 明确跨越了安全边界，不是普通本地提权 |
| **MSRC 没写攻击位置** | 文档不足 → 你可以自己定义叙事 |
| **同族漏洞大概率存在** | 一个 S:C 漏洞意味着该路径有跨界数据流，同路径其他分支可能同类 |

**行动：把这 67 个 CVE 按组件 + 弱点类型聚类，找出"同一路径被 S:C 命中多次"的簇 —— 那里就是攻击面。**

---

## 第 4 章　零 CVE 盲区（历史数据看不见的攻击面）

**这是本清单最重要的部分。** CVE 统计只能告诉你哪里被找过，不能告诉你哪里没被找过。以下攻击面在 255 个 CVE 里几乎没有痕迹，但结构上风险极高。

### 4.1 嵌套虚拟化专属路径（L2）

| 项 | 内容 |
|---|---|
| **为什么是盲区** | 02 清单里没有任何 CVE 明确标注为 L2/nested 专属 |
| **结构风险** | L1 hypervisor 需要**模拟 hypervisor 指令**（VMCALL 拦截与转发）、**模拟 VMCS**、**转发 EPT 违规**。这是一整套额外的复杂解析逻辑 |
| **额外攻击面** | ① L2 → L1 的 hypercall 转发<br>② VMCS 字段校验（L1 构造的 VMCS 传给 L0）<br>③ 嵌套 EPT（EPT02）违规处理<br>④ L1 报告的 VM exit 原因伪造 |
| **赏金档位** | **L2 Guest Escape = $150,000 / $100,000** |
| **判定** | ⭐⭐⭐ **高价值 + 低竞争**。原因：需要嵌套环境（内存开销大），多数猎人跳过 |

---

### 4.2 虚拟机状态保存/恢复（Live Migration / Save-Restore）

| 项 | 内容 |
|---|---|
| **为什么是盲区** | 02 清单无相关 CVE |
| **结构风险** | VM 状态（寄存器、内存、设备状态）被**序列化**再**反序列化**。反序列化是不可信数据进入宿主解析器的经典入口 |
| **攻击面** | ① 迁移过程中的状态文件格式<br>② 设备状态快照（每个 VSP 都要存/恢复自己的状态）<br>③ 内存页拷贝时的并发 |
| **范围判定** | ⚠️ 需宿主发起迁移 = 可能出范围。但**若 guest 能影响自己 VM 的状态序列化内容**，则可能可达 |

---

### 4.3 guest 可控的 ACPI / 设备树 / 固件表

| 项 | 内容 |
|---|---|
| **结构风险** | guest 可见的 ACPI 表、CPUID 结果、MSR 仿真值都由宿主生成。若 guest 能通过某种方式影响宿主生成的表，或宿主在生成时信任了 guest 提供的值 → 注入 |
| **具体点** | ① CPUID 仿真（guest 请求特定 CPUID leaf）<br>② MSR 仿真（guest 写 MSR，宿主拦截）<br>③ ACPI 表生成（guest 可见但宿主构造）<br>④ VM Generation ID |

---

### 4.4 VMBus 环形缓冲区协议本身

| 项 | 内容 |
|---|---|
| **结构风险** | VMBus 用**共享内存环形缓冲区**（Ring Buffer）通信。guest 完全控制这块内存的内容和读写索引 |
| **经典弱点** | **双取（Double-Fetch）** —— 宿主先读索引校验，再读数据执行，guest 在两次读之间改值 → TOCTOU |
| **证据** | CVE-2025-29833 就是 VMBus TOCTOU → RCE |
| **判定** | ⭐⭐⭐ **系统性风险**。所有 VSP（storvsp/netvsc/inputvsc/timesync/heartbeat/KVP/shutdown）都建立在同一个环形缓冲区之上 |

> **推论：每个 VSP 驱动都继承同一套环形缓冲区风险。** 已知的 VSP 有十几个，但 02 清单里只有 storvsp/vmswitch/vmbus 相关的 CVE。**其他 VSP 可能是未被审计的处女地。**

#### 完整 VSP 清单（值得逐个审计）

| VSP | 功能 | guest 侧驱动 | 02 清单中有 CVE？ |
|---|---|---|---|
| **storvsp** | 虚拟存储 | storvsc | ✅ 多个 |
| **netvsp** | 虚拟网络 | netvsc | ✅ vmswitch 相关 |
| **vmbus** | 通道基础 | vmbus | ✅ 2 个 |
| **inputvsc** | 虚拟输入 | hid_hyperv | ⚠️ 1 个（且出范围） |
| **timesync** | 时间同步 | hv_utils | ❌ **无** |
| **heartbeat** | 心跳 | hv_utils | ❌ **无** |
| **KVP** | 键值对交换 | hv_kvp | ❌ **无** |
| **shutdown** | 关机 | hv_utils | ❌ **无** |
| **vss** | 卷影复制 | hv_vss | ❌ **无** |
| **dynamic memory** | 动态内存 | hv_balloon | ⚠️ 1 个 |
| **RDP-VSock** | 增强会话 | — | ❌ 出范围 |
| **GPU** | 图形虚拟化 | — | ⚠️ 2 个 |

> ⭐ **timesync / heartbeat / KVP / shutdown / vss 这五个 VSP 在 255 个 CVE 中零命中。** 它们都跑在同一套 VMBus 环形缓冲区上，都处理 guest 完全可控的数据。
> **这是本清单最值得立即投入的盲区。**

---

### 4.5 Hypercall 的完整性

| 项 | 内容 |
|---|---|
| **现状** | 02 清单未区分 hypercall 相关 CVE（被标签吞掉） |
| **结构风险** | Hypercall 是 guest → hypervisor 的**最直接通道**，调用号 + 6 个寄存器全由 guest 控制 |
| **建议动作** | 从 `winhv.sys` 导出 hypercall 分发表，逐个调用号审计输入校验 |

---

## 第 5 章　2026 Q4 爆发的解读

### 5.1 数据

| 月份 | 核心 CVE 数 | 趋势 |
|---|---|---|
| 2026-01 | 7 | 平稳 |
| 2026-02 | 5 | |
| 2026-03 | 1 | |
| 2026-04 | 5 | |
| 2026-05 | 2 | |
| 2026-06 | 7 | |
| 2026-07 | 11 | ↑ |
| 2026-08 | 7 | |
| **2026-09** | **27** | ↑↑ 爆发起点 |
| **2026-10** | **53** | ↑↑↑ |
| **2026-11** | **32** | |
| **2026-12** | **69** | ↑↑↑↑ |

**前 8 个月合计 45 个，后 4 个月合计 181 个 —— 增长 4 倍。**

### 5.2 爆发期组件分布（2026-09 ~ 12）

| 组件 | CVE 数 |
|---|---|
| `Windows Hyper-V`（垃圾桶标签） | **93** |
| `Virtual Hard Disk (VHD) Miniport Driver` | **11** |
| `VBS Enclave` | 10 |
| `Secure Kernel Mode` | 10 |
| `Host Guardian Service` | **6**（全部在此期间） |
| `Credential Guard` | 3 |
| `VFP` / `VMSwitch` | 2 + 2 |
| vTPM | 1 |

### 5.3 三种解释与验证方法

| 解释 | 验证方法 | 对猎人的含义 |
|---|---|---|
| **A. 微软启动大规模内部审计** | 看 CVE 分布是否集中在少数组件（审计战役通常集中） | 被审计的面 = 摇干净的树；但**审计刚启动的面（Host Guardian 6 个、VHDMP 11 个）= 处女地** |
| **B. 新增了攻击面** | 检查 2026 Q3 有无 Hyper-V 新功能发布 | 新代码 = 新 bug |
| **C. MSRC 定级口径变化** | 对比同期 Windows 内核 CVE 数量是否同样暴涨 | 若只有 Hyper-V 暴涨 → 真实审计投入 |

### 5.4 结论

**我的判断：A + B 混合。** 依据：

1. `Host Guardian Service` 的 6 个 CVE **100% 落在 2026-09~12** —— 典型的"新组件/新审计"特征
2. VHDMP 11 个集中在 3 个月 —— 典型的"文件格式专项 fuzz 战役"
3. 垃圾桶标签 `Windows Hyper-V` 93 个 —— 说明审计覆盖面广，不是单点

**对猎人的行动含义：**

- ✅ **不要**去挤 storvsp（已被反复修 7 次，且刚被密集审计）
- ✅ **优先**去 VHDMP（文件格式 fuzz 回报率最高，且正在被审计说明代码确实脏）
- ✅ **优先**去 Host Guardian（审计刚启动，密度上升期）
- ✅ **最优先**去**零 CVE 的 VSP**（timesync / heartbeat / KVP / shutdown / vss）—— 审计战役还没覆盖到

---

## 第 6 章　优先级矩阵

### 6.1 评分维度

| 维度 | 说明 |
|---|---|
| **赏金档位** | L1 RCE $250K / L2 $150K / Info $25K / DoS $15K |
| **历史密度** | 该面在 255 个 CVE 中的命中数（高 = 已被摇过） |
| **guest 可达性** | 是否明确从 guest 内触发 |
| **挖掘成本** | 需要多少先决条件（协议文档、逆向量、硬件） |
| **竞争度** | 有多少人在这条路上 |

### 6.2 排序

| 优先级 | 攻击面 | 赏金档位 | 历史密度 | 挖掘成本 | 竞争度 | 综合理由 |
|---|---|---|---|---|---|---|
| **P0** | **零 CVE 的 VSP**（timesync/heartbeat/KVP/shutdown/vss） | $250K/$200K | **0** | 中 | **极低** | 继承 VMBus 环形缓冲区全部风险，但从未被审计 |
| **P0** | **vTPM 命令处理** | **$250K** | 5（含 9.8） | **低**（TCG 规范公开） | 中 | 最高危 + 协议公开 + 可系统化 fuzz |
| **P0** | **VHD/VHDX 解析** | $250K/$200K | 20 | **低**（纯文件 fuzz） | 中 | 投入产出比最高；且已证明 guest 可达（Shared Virtual Disk） |
| **P1** | **Host Guardian Service** | $200K/$25K | 6（4个月内） | 中高 | **低** | 审计刚启动，密度上升期 |
| **P1** | **嵌套虚拟化 L2 专属路径** | **$150K** | **0** | 高 | **极低** | 需嵌套环境，多数人跳过；L2 档位独立 |
| **P1** | **Hypercall 接口** | **$250K** | 未知（被标签吞） | **高** | 低 | 最深边界；需先做分类补齐数据 |
| **P2** | **storvsp 存储路径** | $250K | **7（被反复修）** | 中 | **高** | 已被密集审计 + 竞争激烈；但结构性缺陷仍可能有货 |
| **P2** | **vmswitch / vfp** | $250K/$200K | 8 | 中 | 中 | 明确在范围；报文 fuzz 成熟 |
| **P2** | **vmwp.exe（图形/动态内存）** | $200K | 高 | 中高 | 中 | 需注意进程级 vs 内核级逃逸的赏金判定 |
| **P3** | 虚拟化图形 | $200K | 2 | 高 | 低 | 协议复杂，文档少 |
| **P3** | VM 状态保存/恢复 | ? | **0** | 高 | **极低** | 范围判定存疑，需先验证 guest 可达性 |
| **P3** | guest 可控 ACPI/CPUID/MSR | $250K | **0** | 高 | 低 | 需先证明 guest 能影响宿主生成的表 |
| **❌ 排除** | 剪贴板/虚拟输入（增强会话） | — | 3 | — | — | **官方明确出范围** |
| **❌ 排除** | VBS Enclave / Secure Kernel / Credential Guard / HVCI | — | 51 | — | — | **需宿主内核权限，出范围** → 改投 WIP 赏金 |
| **❌ 排除** | Legacy NIC / Fibre Channel / RemoteFX | — | — | — | — | **官方明确出范围** |
| **❌ 排除** | 宿主管理 API（WMI/Hyper-V 服务） | — | — | — | — | 需宿主权限，出范围 |

---

## 第 7 章　每个攻击面的可执行入口

### 7.1 零 CVE 的 VSP（最高优先级）

**第一步：确认驱动与通道**

```powershell
# 在 L1 宿主上：列出所有 VMBus 设备
Get-PnpDevice | Where-Object { $_.FriendlyName -like "*Hyper-V*" } |
    Select-Object Status, Class, FriendlyName, InstanceId

# 查看 vmbus 通道
Get-ChildItem 'HKLM:\SYSTEM\CurrentControlSet\Enum\VMBUS'
```

**第二步：guest 侧发包**

- guest 内加载 `hv_utils.sys` 相关驱动
- 用 `vmbus` 协议发送对应通道的 `VMBUS_CHANNEL_MSG_*` 消息
- 变异消息中的所有长度/计数/偏移字段

**第三步：重点找双取**

- 宿主代码读 guest 共享内存时，若同一字段被读两次且中间无锁 → TOCTOU
- 用 Ghidra 在 `vmbus.sys` / 各 VSP 中搜"同一偏移的两次读取"

### 7.2 vTPM

```
入口：TPM 2.0 命令流（TCG 规范公开）
命令码枚举：TPM_CC_* 全集（约 100+ 个）
重点命令：
  - TPM2_Unseal / TPM2_Import / TPM2_LoadExternal（外部数据解封）
  - TPM2_NV_Read / TPM2_NV_Write（NV 索引操作，size 字段）
  - TPM2_Sign / TPM2_RSA_Decrypt（签名/解密路径）
变异策略：
  - 参数区 length 与实际不符
  - TPMS_* 结构体的 size/count 字段
  - 命令链（command chaining）边界
```

**参考 CVE-2026-69910（CVSS 9.8）**：恶意 TPM 命令 → root partition 越界写。

### 7.3 VHD/VHDX

```
VHD（传统格式）：
  - Fixed / Dynamic / Differencing 三型
  - Footer、Header、BAT（Block Allocation Table）
  - 重点：BAT 索引计算、动态盘 sector 分配

VHDX：
  - Header（4 个副本）
  - Region Table
  - BAT（Block Allocation Table）
  - Log（事务日志）
  - Metadata（文件参数、磁盘大小、虚拟磁盘 ID）

变异策略：
  - BAT 索引 = (ByteOffset / BlockSize)，检查上界
  - Region 偏移/长度交叉校验
  - Log 条目重放
  - 差分盘 parent 定位符（parent locator）
```

**已有工具基础**：`lab/tools/hvdiff/`（11 个 diff/审计脚本）、Ghidra 12.1.4（headless 34 秒/vhdmp）

### 7.4 嵌套虚拟化 L2

```
前提：L1 宿主开启 ExposeVirtualizationExtensions
      L1 来宾内装 Hyper-V 角色
      L2 来宾启动

攻击点：
  - L2 → L1 的 hypercall（L1 拦截后转发到 L0）
  - L1 构造的 VMCS 传给 L0 时的字段校验
  - 嵌套 EPT（EPT02）违规处理
  - L1 伪造的 VM exit 原因
```

### 7.5 Hypercall

```
第一步：从 winhv.sys 导出 hypercall 分发表
第二步：枚举调用号（注意 Fast hypercall vs Slow hypercall）
第三步：对每个调用号变异输入寄存器（RCX/RDX/R8/R9/R10/R11）
第四步：重点关注涉及内存访问/指针传递的调用（需 GPA→HPA 转换）
```

---

## 第 8 章　与现有资源的衔接

| 本清单的结论 | 对应现有资源 | 动作 |
|---|---|---|
| storvsp 被修 7 次 | `lab/tools/hvdiff/` | 对 7 个 CVE 补丁做差分，找共性缺失校验 |
| VHDMP 高价值 | `hv-lab/evidence/storvsp-hunt/`、`hv-lab/tools/find-vmrs-parser.ps1` | 已有 VHDMP 相关脚本 |
| 67 个"疑似"待聚类 | `02-Hyper-V-CVE/Hyper-V-CVE-清单.md` §4.3 | 按组件+弱点类型聚类 |
| 零 CVE VSP | 无 | **新建线索** |
| 嵌套虚拟化 | `lab/LAB-READY.md`（L1 来宾已开嵌套虚拟化） | 需重建靶机后启用 |
| HyperDbg / LiveCloudKd | `lab/tools/hv-research/` | hypervisor 级断点，用于 hypercall 审计 |

> **建议：** 把本清单的 P0 项登记到 `hv-lab/knowledge/LEADS.md`，用 `board.py promote` 拉进黑板图。

---

## 第 9 章　本清单的局限与后续动作

### 9.1 已知局限

| 局限 | 影响 | 后续动作 |
|---|---|---|
| `Windows Hyper-V` 标签 117 个 CVE 未按 FAQ 细分 | 无法精确量化 hypercall / vmwp / 各 VSP 的密度 | 从 FAQ 措辞二次分类 |
| 67 个"疑似"未聚类 | 错过簇状攻击面 | 按组件+弱点聚类 |
| 零 CVE 的 VSP 是**结构推断**，非历史证据 | 需实际验证 | 先做可达性验证 |
| VHDMP 的 guest 可达路径只确认了 Shared Virtual Disk | 其他路径（动态扩容、差分盘）待验证 | 实验验证 |
| 嵌套虚拟化路径无 CVE 数据支撑 | 纯结构推理 | 审计 L1 hypercall 转发逻辑 |
| VM 状态保存/恢复的范围判定存疑 | 可能出范围 | 验证 guest 能否影响序列化内容 |

### 9.2 立即可做的三件事（不依赖靶机重建）

| # | 动作 | 成本 | 收益 |
|---|---|---|---|
| 1 | 对 7 个 storvsp CVE 做补丁差分 | 低（已有 hvdiff + Ghidra + 符号） | 找共性缺失校验 |
| 2 | 把 67 个"疑似"S:C CVE 聚类 | 低（纯数据分析） | 定位簇状攻击面 |
| 3 | 从 `winhv.sys` 导出 hypercall 分发表 | 中（需符号） | 补齐 hypercall 面数据 |

---

## 附录 A　关键论断的核验记录

本清单的核心结论都经过对 `02-Hyper-V-CVE/Hyper-V-CVE-清单.md` 的实际检索核验（2026-12-09）。

### B.1 「五个 VSP 零 CVE」—— 已核验 ✅

| 检索词 | 命中次数 | 结论 |
|---|---|---|
| `timesync` | **0** | ✅ 零 CVE |
| `heartbeat` | **0** | ✅ 零 CVE |
| `KVP` / `key value pair` | **0** | ✅ 零 CVE |
| `shutdown` | **0** | ✅ 零 CVE |
| `hv_utils` | **0** | ✅ 零 CVE |
| `volume shadow` / `卷影` | **0** | ✅ 零 CVE |

> ⚠️ **检索陷阱记录**：`VSS` 关键词命中 **232 次**，但**全部是 `CVSS`（Common Vulnerability Scoring System）的假阳性**。
> 排除 `CVSS` 后真实命中 = **0**。
> 教训：检索 VSP 相关词必须排除 `CVSS` 子串，否则会得出完全错误的结论。

### B.2 「存储路径被修 7 次」—— 已核验 ✅

检索 `specially crafted [a-z ]+` 得到的 FAQ 措辞频次：

| 措辞 | 次数 |
|---|---|
| `file operation requests on the VM to hardware resources` | **7**（含 2 次变体拼写） |
| `application on a Hyper-V guest` / `on a vulnerable Hyper-V guest` | 6 |
| `requests to the host` | 2 |
| `requests through the virtualized graphics features` | 2 |
| `virtual TPM state data` / `malicious TPM commands` | 2 |
| `Code Integrity policy` | 1 |

### B.3 「67 个疑似 S:C」—— 已核验 ✅

检索 `疑似（CVSS S:C` → **67 次命中**，占 255 核心 CVE 的 26.3%。

### B.4 「2026 Q4 爆发」—— 已核验 ✅

| 期间 | CVE 数 |
|---|---|
| 2026-01 ~ 2026-08 | **45** |
| 2026-09 ~ 2026-12 | **181** |

增长 **4.0 倍**。

### B.5 其他盲区核验

| 检索词 | 命中 | 含义 |
|---|---|---|
| `hypercall` | 2 | **稀疏** —— 说明 hypercall 面在 02 清单中基本未被单独记录（被 `Windows Hyper-V` 标签吞掉） |
| `nested` / `嵌套` / `L2 ` | 1 | **几乎为零** —— 嵌套虚拟化路径无 CVE 数据 |
| `migration` / `迁移` | **0** | **完全为零** —— VM 状态保存/恢复路径无 CVE 数据 |

> 这三项核验结果**支持了第 4 章的盲区判断**：hypercall、嵌套虚拟化、状态迁移三个面在历史 CVE 中几乎无痕迹，但结构风险都很高。

### B.6 本清单中属于「结构推断」而非「历史证据」的部分

诚实标注以下结论**没有 CVE 数据直接支撑**，属于从架构推理得出，需实验验证：

| 结论 | 依据 | 风险 |
|---|---|---|
| 五个 VSP 是高价值处女地 | 它们继承 VMBus 环形缓冲区风险（CVE-2025-29833 证明该协议层有 TOCTOU） | 需验证这些 VSP 的实际攻击面复杂度 |
| 嵌套虚拟化路径高风险 | L1 需模拟 hypervisor 指令 / VMCS / EPT02，逻辑复杂 | 需实际审计 |
| VM 状态迁移可被 guest 影响 | 反序列化是不可信数据入口 | **范围判定存疑**，可能出范围 |
| guest 可影响 ACPI/CPUID/MSR 仿真 | 宿主生成但 guest 可请求 | 需验证 guest 能否真正控制值 |

---

## 附录 B　范围速查（防踩坑）

| ❌ 出范围 | 官方条款 |
|---|---|
| 需宿主侧代码执行 | 第 2 条 |
| 需打宿主监听端口（TCP/SMB/RPC） | 第 3 条（**但 VMSwitch 在范围**） |
| Legacy Network Adapter（Gen1） | 第 4 条 |
| Fibre Channel Adapter | 第 4 条 |
| RDP / 增强会话模式 | 第 5 条 |
| RemoteFX 等弃用功能 | 第 6 条 |
| 传统 VM/隔离容器下无法触发 | 第 7 条 |
| Windows Sandbox | 第 7a 条 → 改投 WIP |
| 需宿主管理员改配置（未文档化功能） | 第 8 条 |
| Docker / Kubernetes | 第 9 条 |
| 非最新全补丁版本 | 通用条款 |

| ✅ 明确在范围 | 官方原文 |
|---|---|
| **VMSwitch 虚拟化网络栈** | "Attacks against the virtualized network stack (for example, this includes, without limitation VMSwitch) are in scope" |
| Hyper-V 隔离容器 | 范围第 3 项 |
| 传统 VM（Gen1 / Gen2） | 范围说明 |
