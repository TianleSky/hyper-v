# 目标

**列出 `storvsp.sys` 中所有「能提交微软 Hyper-V 赏金」的入口点。**

这是**清单任务**，不是分析任务。不要深入分析任何入口的内部逻辑——后续每个入口会单独派
agent 深挖。你只需保证两件事：

1. **全** —— 一个不漏
2. **准** —— 赏金分类正确

方法你自己定。不同二进制入口结构差异很大（标准驱动 / 迷你端口驱动 / VMBus VSP / COM DLL），
判定错了就找不到真入口。

---

# 赏金分类规则

Hyper-V 赏金只有 4 条赔付线：

| 后果 | 档位 |
|---|---|
| guest → 宿主任意代码执行 | **$250K** |
| L2 guest → L1 宿主任意代码执行 | $150K |
| guest → 宿主或其他 VM 内存泄露 | $25K |
| guest → 宿主非瞬时 DoS（不可用 ≥15 分钟，或需人工介入启停 VM/宿主） | $15K |

## 算入口的条件（三条同时满足）

1. 攻击者位于 **guest VM 内部**
2. 结果**跨过 guest → host 边界**
3. 严重性达 **Critical 或 Important**

## ❌ 排除（拿不到钱的）

| 排除项 | 依据 |
|---|---|
| 需宿主侧代码执行才能触发 | 出范围第 2 条 |
| 需打宿主监听端口（TCP/SMB/RPC） | 第 3 条（**VMSwitch 例外，在范围**） |
| Legacy Network Adapter（Gen1）/ Fibre Channel | 第 4 条 |
| RDP / 增强会话模式 | 第 5 条 |
| RemoteFX 等弃用功能 | 第 6 条 |
| 传统 VM 或隔离容器下无法触发 | 第 7 条 |
| Windows Sandbox | 第 7a 条 |
| 需宿主管理员改配置 / 未文档化功能 | 第 8 条 |
| Docker / Kubernetes | 第 9 条 |
| **Security Feature Bypass / Spoofing / Tampering** | 赏金表无档位 |
| **宿主本地提权**（攻击者已在宿主） | 不跨 guest→host 边界 |

## ⚠️ EoP 陷阱

标签写「权限提升」**不等于拿不到钱**，看 impact：
- guest → host **代码执行** → 按 **$250K** 赔
- 只到宿主本地 → 排除

---

# 完成定义

清单要覆盖到这几层，每层都要有 Ghidra 证据：

- [ ] 所有注册的回调 / 分发函数
- [ ] 所有 IOCTL 码 / 消息类型 / 命令码（若该组件有）
- [ ] 所有导出函数（若该组件有）
- [ ] 所有**反序列化入口**（如 `RestoreFromBuffer` 类）
- [ ] 每个入口标注 guest 可达路径（怎么从 guest 走到这里）
- [ ] 每个入口标注赏金档位，或排除并给依据

**不要做**：字段级枚举、校验缺口分析、漏洞判断——那是阶段 2 的事。

---

# 输出
**交付方式**：把下面三张表和完整性声明完整写入当前目录的 `entry-list.md`（UTF-8），并在最后一条消息里原样再输出一遍。


## 入口清单

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|

- **地址**：Ghidra 地址，阶段 2 的 agent 靠这个定位
- **名称/角色**：函数名（无符号时写推断的角色）
- **入口类型**：回调 / IOCTL / 消息类型 / 命令码 / 导出 / 反序列化
- **guest 可达路径**：从 guest 什么操作能触发到这里
- **赏金档位**：只能填 `$250K` / `$150K` / `$25K` / `$15K` / `排除（原因）`
- **证据**：xref 地址或反编译代码行

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|

## 完整性声明

- 函数总数
- 已覆盖的入口层（回调 / 消息码 / 导出 / 反序列化）各有多少
- 未覆盖的部分及原因
- 符号是否已加载

---

# 约束

1. **不许编造。** 每个地址都要有 Ghidra 证据。查不到写「未确认」。
2. **不许提前收工。** 浅尝辄止等于没做。清单不全，阶段 2 就漏掉漏洞。
3. **排除项也要列。** 不能静默丢弃——否则无法判断你是漏了还是判定排除了。
4. **不确定就标「疑似」**，写明依据。
5. **不要深入分析。** 保持清单形态，别写漏洞报告。

---

# 环境

- **当前目录就是这次任务的工作区**：`D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\storvsp.sys`。里面只有：二进制 `storvsp.sys`、它的符号 `storvsp.pdb`、本提示词 `prompt.md`。自己写的脚本和中间文件放进当前目录下的 `work\` 子目录，不要写到别处。
- **这个二进制的来源**：给赏金的 Hyper-V 靶机 `MSRC-WS2025-HVHost`（Windows Server 2025 Datacenter，构建 `26100.34029`，BuildLabEx `26100.1.amd64fre.ge_release.240331-1435`）上实际在用的文件。
- **先读 `D:\Tools\AI\Msrc\hyper-v\05入口清单\00-入口清单总览.md`**：五种入口模型（标准 WDM 驱动 / StorPort 迷你端口驱动 / VMBus VSP / COM DLL / 普通 DLL）怎么判定、每种模型的入口在哪。判定错了就找不到真入口。
- **Ghidra 12.1.4（无界面运行）**：安装目录 `D:\Tools\AI\Msrc\lab\tools\re-suite\ghidra-home\ghidra_12.1.4_PUBLIC`。导入并分析：`support\analyzeHeadless.bat <项目目录> <项目名> -import <二进制> -overwrite`；之后跑自己的脚本：`support\analyzeHeadless.bat <项目目录> <项目名> -process <程序名> -noanalysis -scriptPath <脚本目录> -postScript <脚本>.java`。
- **必须先把 `JAVA_HOME` 指到 Java 21 再跑 Ghidra**：`D:\Tools\AI\Msrc\lab\tools\re-suite\jdk21-home\jdk-21.0.12.1+1`，并把它的 `bin` 放到 PATH 最前面。系统默认的 `JAVA_HOME` 是 Java 8，Ghidra 12 起不来。可照抄样例：`D:\Tools\AI\Msrc\hyper-v\05入口清单\run_ah.bat`、`run_find.bat`、`run_decomp.bat`；脚本样例 `FindEntry.java`、`DecompEntry.java` 在同一目录。
- **Ghidra 项目只用你自己的**：在当前目录新建 `ghidra-proj`，项目名 `HVEntry`。一个项目同时只能被一个进程打开：不要打开 `05入口清单\ghidra-proj`，不要进别的二进制的目录。
- **符号**：`storvsp.pdb` 和二进制在同一个目录，与本二进制配对（已校验）。Ghidra 12 自带 PDB 分析器（PDB Universal）：导入分析时把当前目录加进符号搜索路径，能加载就加载，函数名和类型都会是真实的。加载不了就在完整性声明里写明「符号未加载」，函数名用 `FUN_xxxxxxxx` 推断值。
- **内存**：这台物理机内存很紧，Ghidra 的堆上限已经由环境变量 `GHIDRA_HEADLESS_MAXMEM=1500M` 限住（你的 shell 里没有这个变量就自己设上），不要调高；同一时间只跑一个 Ghidra 进程。
- **前期结果**：`D:\Tools\AI\Msrc\hyper-v\05入口清单\02-storvsp-真入口.md` 是在**另一个文件**上做的：`run_ah.bat` 导入的是当时运行它的那台物理机（Win10 19045）自己的 `C:\Windows\System32\drivers\storvsp.sys`，构建和本二进制不同，**里面的地址对本二进制全部作废**。只能参考它的方法（通道初始化处注册 `VmbChannelInitSetProcessPacketCallbacks` 回调，回调里按消息类型分发），每个地址都必须在本二进制上重新确认，不要照抄。

---

**核心目标：一份完整、分类准确的入口清单。不漏、不编、不深挖。**
