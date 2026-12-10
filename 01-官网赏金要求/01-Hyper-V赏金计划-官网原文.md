# Microsoft Hyper-V 赏金计划 —— 官网原文完整收录

> 抓取时间：2026-12-09（UTC 07:13）
> 官方来源：https://www.microsoft.com/en-us/msrc/bounty-hyper-v
> 本文件为官网正文完整收录（英文原文逐条保留）+ 中文要点对照。
> **注意：微软随时可能更新页面，提交前务必重新核对官网。**

---

## 一、计划简介（PROGRAM DESCRIPTION）

**官网原文：**

> The Microsoft Hyper-V bounty program invites eligible researchers to find and submit vulnerabilities that reproduce in eligible product versions of Microsoft Hyper-V. Qualified submissions are eligible for bounty awards from $1,500 to $250,000 USD. This includes third-party and open-source components included in the service. Please note that qualifying reports must demonstrate a qualifying security impact on the specified service.

**中文要点：**

| 项目 | 内容 |
|---|---|
| 计划名称 | Microsoft Hyper-V Bounty Program |
| 奖金区间 | **$1,500 – $250,000 USD** |
| 覆盖范围 | 合格产品版本中的 Hyper-V 漏洞，**包含服务中集成的第三方与开源组件** |
| 核心前提 | 报告必须证明对指定服务造成**合格的安全影响** |
| 提交入口 | MSRC Researcher Portal（https://aka.ms/secure-at / https://msrc.microsoft.com/create-report） |

**IMPORTANT（官网重要声明）：** 本计划受以下文件约束，请务必全部阅读：

| 文件 | 链接 |
|---|---|
| Microsoft Bounty Terms and Conditions | https://www.microsoft.com/en-us/msrc/bounty-guidelines#terms |
| Microsoft Bounty Legal Safe Harbor | https://www.microsoft.com/en-us/msrc/bounty-guidelines#safeharbor |
| Rules of Engagement | https://www.microsoft.com/en-us/msrc/pentest-rules-of-engagement |
| Coordinated Vulnerability Disclosure (CVD) | https://www.microsoft.com/en-us/msrc/cvd |
| Bounty Program Guidelines | https://www.microsoft.com/en-us/msrc/bounty-guidelines |
| Microsoft Bounty Program page | https://www.microsoft.com/en-us/msrc/bounty |

---

## 二、合格提交（ELIGIBLE SUBMISSIONS）

**官网原文：**

> The goal of the Microsoft Bug Bounty program is to uncover significant technical vulnerabilities that have a direct and demonstrable impact on the security of our customers.
>
> In addition to the eligibility requirements listed on the Bounty Program Guidelines page, vulnerability submissions must meet the following criteria to be eligible for bounty awards:
>
> - Such vulnerability must be of **Critical or Important severity**. For an example of how Microsoft classifies vulnerability severity levels, please see the Microsoft Vulnerability Severity Classification for Windows.
> - **Include the impact of the vulnerability**
> - **Include an attack vector if not obvious**
>
> We request researchers include the following information to help us quickly assess their submission:
>
> - Submit through the MSRC Researcher Portal
>
> Microsoft may accept or reject any submission at our sole discretion that we determine does not meet the above criteria.

**中文要点（硬门槛）：**

1. 严重性必须是 **Critical 或 Important**（低于此不赔）。
2. 报告必须**写明漏洞影响（Impact）**。
3. 报告必须**写明攻击向量（Attack Vector）**，除非显而易见。
4. 必须通过 **MSRC Researcher Portal** 提交。
5. 微软对是否合格拥有**最终自由裁量权**。

> 脚注 1：漏洞严重性分级因产品而异。Hyper-V 赏金计划下的产品分级**可能不同于** "Microsoft Vulnerability Severity Classification for Windows" 页面所列。
> 也就是说：**Hyper-V 的定级标准比通用 Windows 标准更特殊，不能直接套用**。

---

## 三、范围（SCOPE）

**官网原文：**

> Vulnerabilities submitted in the following Product(s) are eligible under this bounty program
>
> - Hyper-V on the **latest build of Windows on the Windows Insider Preview slow ring**
> - Hyper-V on the **latest available version of Windows Server**
> - Hyper-V **isolation containers**
>
> The Hyper-V Bounty Program is specifically aimed at finding vulnerabilities in Hyper-V that affect **server hosting scenarios** (such as Azure). Various Hyper-V client scenarios are covered under different bounties.
>
> The Hyper-V bounty is focused on:
>
> - Components and features of Hyper-V that are used in **server hosting scenarios** (both traditional virtual machines and Hyper-V Isolation Containers).
> - The assumption that the **Virtual Machine is on a separate VLAN than the host** so there is no possibility to attack network services that are running on the host.
> - The assumption that the **host will not be interacting with the Virtual Machine in a manner that is atypical when hosting servers**. For example, the host will not use enhanced session mode to interact with the virtual machine.

### 3.1 在范围内的产品（3 项）

| # | 在范围目标 | 说明 |
|---|---|---|
| 1 | **Windows Insider Preview 慢速通道（Slow Ring）最新构建上的 Hyper-V** | 必须用最新 Insider 慢速版 |
| 2 | **最新可用版本 Windows Server 上的 Hyper-V** | 版本列表：https://docs.microsoft.com/en-us/windows-server/get-started/windows-server-release-info |
| 3 | **Hyper-V 隔离容器（Isolation Containers）** | 文档：https://docs.microsoft.com/en-us/virtualization/windowscontainers/about/ |

### 3.2 攻击模型假设（极其关键 —— 决定你的 PoC 是否合格）

| 假设 | 含义 | 对挖掘的直接影响 |
|---|---|---|
| 目标是**服务器托管场景**（如 Azure） | 不是桌面客户端场景 | 客户端场景（如 Windows Sandbox）走别的赏金计划 |
| **VM 与宿主在不同 VLAN** | 攻击者**无法**攻击宿主上监听的网络服务 | 宿主 TCP/SMB/RPC 栈攻击 = 出范围；但**虚拟化网络栈（VMSwitch）在范围内** |
| 宿主**不会**以非常规方式与 VM 交互 | 例如宿主**不会**使用增强会话模式（Enhanced Session Mode） | RDP / 增强会话模式相关 = 出范围 |

### 3.3 GETTING STARTED

**官网原文：**

> Please create a test account for security testing and probing. Please follow the Research Rules of Engagement to avoid harm to customer data, privacy, and service availability.

---

## 四、奖金（BOUNTY AWARDS）

**官网原文：**

> Bounty awards range from $1,500 up to $250,000 USD. Higher awards are possible, at Microsoft's sole discretion, based on the severity and impact of the vulnerability and the completeness of the submission as outlined on the Requirements for Complete Vulnerability Reports page. **If a single submission is eligible for multiple awards, the submission will be awarded the single highest qualifying award.**
>
> A Complete report provides the information necessary for an engineer to quickly reproduce, understand, and fix the issue. This typically includes a concise write-up containing any required background information, a description of the bug, and a proof of concept that reproduces **without relying on a debugger for purposes such as suspending threads or modifying memory/code**.

### 4.1 远程代码执行 —— L1 Guest Escape（最高 $250,000）

**定义原文：**

> An eligible submission includes a Remote Code Execution (RCE) vulnerability in Microsoft Hyper-V that enables a **L1 guest virtual machine to compromise the hypervisor, escape from the guest virtual machine to the host, or escape to another L1 guest virtual machine.**

| 漏洞类型 | 可用 Exploit（Functioning Exploit） | 报告完整度（Report Completeness） | 最高奖金 |
|---|---|---|---|
| RCE | **Yes** | Complete | **$250,000** |
| RCE | **No** | Complete | **$200,000** |
| RCE | **No** | Not Complete | **$20,000** |

### 4.2 远程代码执行 —— L2 Guest Escape（最高 $150,000）

**定义原文：**

> An eligible submission includes an RCE vulnerability in Microsoft Hyper-V that enables an **L2 guest virtual machine to compromise the L1 hypervisor, escape to the L1 host, or escape from one L2 guest virtual machine to another L2 guest virtual machine.**

| 漏洞类型 | 可用 Exploit | 报告完整度 | 最高奖金 |
|---|---|---|---|
| RCE | **Yes** | Complete | **$150,000** |
| RCE | **No** | Complete | **$100,000** |
| RCE | **No** | Not Complete | **$10,000** |

### 4.3 拒绝服务与信息泄露（Denial of Service and Information Disclosure）

**官网原文（漏洞必须导致以下之一）：**

> - Crashing the host machine, resulting in a **non-transient denial of service condition**
> - Causing a **failure to start and/or stop VMs or the host**, requiring manual intervention or rendering the host unusable for **15 minutes or more**
> - **Gaining sensitive information from the host machine or another guest**

| 漏洞类型 | 报告完整度 | 最高奖金 |
|---|---|---|
| DOS | Complete | **$15,000** |
| DOS | Not Complete | **$1,500** |
| Info Disclosure | Complete | **$25,000** |
| Info Disclosure | Not Complete | **$2,500** |

### 4.4 奖金汇总速查表

| 漏洞类型 | Complete 报告 | Not Complete 报告 |
|---|---|---|
| L1 Guest Escape RCE（有可用 exploit） | **$250,000** | — |
| L1 Guest Escape RCE（无可用 exploit） | **$200,000** | **$20,000** |
| L2 Guest Escape RCE（有可用 exploit） | **$150,000** | — |
| L2 Guest Escape RCE（无可用 exploit） | **$100,000** | **$10,000** |
| 拒绝服务 DoS | **$15,000** | **$1,500** |
| 信息泄露 Info Disclosure | **$25,000** | **$2,500** |

### 4.5 奖金关键规则

1. **完整报告 + 可用 exploit = 顶格奖金**。从 $200,000 到 $250,000 的差额靠 functioning exploit 拉开。
2. **报告不完整会断崖式扣款**（$200,000 → $20,000，差 10 倍）。
3. 一个提交符合多个奖项时，**只发最高的一项**，不叠加。
4. **完整报告的定义**：简洁的 write-up + 必要背景 + bug 描述 + **不依赖调试器挂起线程/改内存/改代码即可复现的 PoC**。
5. 微软可自行决定给出**更高**奖金（基于严重性、影响、提交完整度）。

---

## 五、出范围（OUT-OF-SCOPE SUBMISSIONS AND VULNERABILITIES）

**官网原文：**

> Microsoft is happy to receive and review every submission on a case-by-case basis, but some submission and vulnerability types may not qualify for bounty award.
>
> If your submission is evaluated as out-of-scope for this individual bounty program, it may still qualify for an award under the **Standard Award Policy**.

**常见低危/出范围问题（原文逐条）：**

| # | 出范围类型（原文） | 中文说明 | 备注 |
|---|---|---|---|
| 1 | Publicly-disclosed vulnerabilities which have already been reported to Microsoft or are already known to the wider security community. | 已公开披露 / 已被报告 / 社区已知 | — |
| 2 | Vulnerabilities that can only be triggered by an attacker running code on the host. | 只能由**宿主上已执行代码的攻击者**触发 | 宿主侧代码执行不算 |
| 3 | Vulnerabilities that require the Hyper-V VM to send network traffic to host listeners. | 需要 VM 向**宿主监听端口**发网络流量 | 如攻击宿主 TCP/SMB/RPC 栈。**但虚拟化网络栈（VMSwitch）在范围内** |
| 3a | — | 宿主网络服务漏洞可改投 Windows Insider Preview 赏金计划 | https://www.microsoft.com/en-us/msrc/bounty-windows-insider-preview |
| 4 | Vulnerabilities in **Legacy Network Adapter (Generation 1)** and **Fibre Channel Adapter**. | 第 1 代旧式网卡、光纤通道适配器 | 完全出范围 |
| 5 | Vulnerabilities that can only be triggered when the guest is connected to via the RDP protocol. | 只能通过 RDP 连接 guest 才能触发 | 含 RDP 与增强会话模式 |
| 5a | — | RDP 漏洞可改投 Windows Insider Preview 赏金计划 | 同上 |
| 6 | Vulnerabilities in **deprecated features**. | 已弃用功能，如 **RemoteFX** | 2020-04-13 已从范围移除 |
| 7 | Vulnerabilities that cannot be triggered when Hyper-V is used to host traditional virtual machines (Generation 1 or 2) or Hyper-V isolation containers. | 在传统 VM（Gen1/Gen2）或 Hyper-V 隔离容器下**无法触发**的漏洞 | — |
| 7a | — | 需要 Windows Sandbox 的漏洞可改投 Windows Insider Preview 计划 | 同上 |
| 8 | Vulnerabilities that require the following **configuration changes by a Hyper-V administrator**: | 需要 Hyper-V 管理员做以下配置变更： | — |
| 8a | Enabling an undocumented feature or undocumented configuration. | 启用**未文档化**的功能或配置（如实验性功能、故意使系统不安全的配置） | — |
| 8b | Enabling a feature/configuration that is only intended for out-of-scope scenarios. | 启用**仅用于出范围场景**的功能/配置（如仅供 WDAG 在传统 VM 上使用的功能） | — |
| 9 | Vulnerabilities based on third parties that do not demonstrate a qualifying security impact on the specified service. | 第三方漏洞但**未对指定服务造成合格安全影响** | 明确含 **Docker 和 Kubernetes** |
| 10 | Training, documentation, samples, and community forum sites related to Microsoft Hyper-V bounty program products and services. | 培训、文档、示例、社区论坛站点 | — |

**结尾声明原文：**

> Microsoft reserves the right to reject any submission that we determine, at our sole discretion, falls into any of these categories of vulnerabilities even if otherwise eligible for a bounty.

### 5.1 出范围速查（挖掘时直接排除）

| 类别 | 具体项 |
|---|---|
| 攻击面本身出范围 | Legacy Network Adapter（Gen1）、Fibre Channel Adapter、RemoteFX 等弃用功能 |
| 前提条件出范围 | 需宿主侧代码执行、需宿主管理员改配置、需 RDP/增强会话、需 Windows Sandbox、需 Docker/K8s |
| 网络路径出范围 | 需打宿主监听端口（TCP/SMB/RPC）；但 **VMSwitch 在范围内** |
| 状态出范围 | 已公开 / 已被报 / 社区已知 |
| 触发环境出范围 | 在传统 VM（Gen1/Gen2）和 Hyper-V 隔离容器下都触发不了的 |
| 内容出范围 | 培训/文档/示例/论坛站点 |

### 5.2 出范围后可改投的计划

| 漏洞类型 | 改投计划 |
|---|---|
| 宿主网络服务（TCP/SMB/RPC） | Windows Insider Preview Bounty |
| RDP | Windows Insider Preview Bounty |
| 需要 Windows Sandbox | Windows Insider Preview Bounty |
| 其他 Critical/Important 且影响微软自有域名/云服务 | **Standard Award Policy**（$250–$5,000）—— **但该政策明确不适用于 Endpoint & On-Prem 项目** |

---

## 六、附加信息（ADDITIONAL INFORMATION）

> For additional information please see our FAQ.
> https://www.microsoft.com/en-us/msrc/bounty-guidelines#faqs

---

## 七、修订历史（REVISION HISTORY）—— 完整原文

| 日期 | 变更内容 |
|---|---|
| May 31, 2017 | Program Launch.（计划启动） |
| December 7, 2018 | Revision History added.（加入修订历史） |
| January 22, 2019 | Added Hyper-V isolation containers to the bounty scope.（Hyper-V 隔离容器纳入范围） |
| March 15, 2019 | Added examples to Tier 2 definition and specified third party code vulnerabilities as out-of-scope.（Tier 2 定义加示例；第三方代码漏洞出范围） |
| April 13, 2020 | Removed RemoteFX® from bounty scope.（RemoteFX 移出范围） |
| February 23, 2021 | Changed RCE vulnerabilities that only occur when all virtual processors are stopped to Tier 3 unless a working exploit is demonstrated.（仅在所有虚拟处理器停止时发生的 RCE 降为 Tier 3，除非有可用 exploit） |
| November 8, 2021 | Clarified in-scope products and clarified out-of-scope issues.（澄清范围内产品与出范围问题） |
| January 25, 2022 | Consolidated Scope and Bounty Awards, and added researcher guidance.（合并范围与奖金章节，加入研究者指引） |
| June 11, 2025 | Added details to the Bounty Program Awards section for submissions that rely on debugger intervention.（补充依赖调试器干预的提交的奖金细节） |
| August 25, 2025 | Updated Denial of Service and Information Disclosure requirements.（更新 DoS 与信息泄露要求） |
| December 11, 2025 | Updated hyperlinks and standardized language.（更新链接、统一措辞） |
| **April 2, 2026** | **Updated section in Bounty Program Awards for RCE vulnerabilities.**（更新 RCE 奖金章节） |
| April 7, 2026 | Updated Getting Started section.（更新入门章节） |
| **October 20, 2026** | **Updated bounty awards section to reference the Requirements for Complete Vulnerability Reports page.**（奖金章节改为引用"完整报告要求"页） |

### 7.1 修订历史对挖掘的实战含义

- **2021-02-23 起**：只在"所有虚拟处理器全部停止"时才触发的 RCE 被降级（Tier 3），除非能给出可用 exploit。→ 竞争条件/全 vCPU 停摆型漏洞要谨慎。
- **2025-06-11 起**：依赖调试器干预的提交有专门规定。→ **PoC 不能依赖调试器挂线程/改内存**。
- **2025-08-25 起**：DoS 与信息泄露要求收紧。→ DoS 必须是**非瞬时**的；宿主不可用需 **≥15 分钟**。
- **2026-10-20 起**：报告完整度按新的《Requirements for Complete Vulnerability Reports》评定（**2026-10-20 08:00 PT 之后的提交全部适用新规**）。

---

## 八、挖掘前必须自检的清单

| # | 检查项 | 判定标准 |
|---|---|---|
| 1 | 目标版本对吗？ | Windows Insider Preview **Slow Ring 最新构建** / **最新 Windows Server** / Hyper-V 隔离容器 |
| 2 | 严重性够吗？ | 必须 Critical 或 Important（按 Hyper-V 口径，不一定等同通用 Windows） |
| 3 | 触发方在哪？ | 必须从 **guest VM 内部**（L1 或 L2）触发，不能靠宿主侧代码 |
| 4 | 网络路径对吗？ | 攻击的是**虚拟化网络栈（VMSwitch）**可以；打宿主监听端口不行 |
| 5 | 组件在范围内吗？ | Legacy NIC / Fibre Channel / RemoteFX 一律排除 |
| 6 | 需要 RDP 或增强会话吗？ | 需要 = 出范围 |
| 7 | 需要宿主管理员改配置吗？ | 需要 = 出范围 |
| 8 | 传统 VM（Gen1/Gen2）或隔离容器下能复现吗？ | 不能 = 出范围 |
| 9 | PoC 不依赖调试器能跑吗？ | 必须能自动可靠复现 |
| 10 | 影响写清楚了吗？ | Impact + Attack Vector 必须明确 |
| 11 | 报告完整吗？ | 见《03-完整报告要求.md》—— 缺一项即判 Not Complete |
| 12 | DoS 是非瞬时的吗？ | 宿主不可用 ≥15 分钟，或需人工介入才能启停 VM/宿主 |

---

## 九、相关官方页面索引

| 页面 | 链接 | 本目录对应文件 |
|---|---|---|
| Hyper-V 赏金计划（本页） | https://www.microsoft.com/en-us/msrc/bounty-hyper-v | 本文件 |
| 赏金计划总览 | https://www.microsoft.com/en-us/msrc/bounty | — |
| 全部赏金项目列表 | https://www.microsoft.com/en-us/msrc/bounty-programs | — |
| 赏金条款与安全港 | https://www.microsoft.com/en-us/msrc/bounty-guidelines | 02-赏金条款与安全港.md |
| 完整报告要求（2026-10-20 新规） | https://www.microsoft.com/en-us/msrc/requirements-for-complete-vulnerability-reports | 03-完整报告要求.md |
| 报告质量分级（旧规，2026-10-20 前提交适用） | https://www.microsoft.com/en-us/msrc/bounty-example-report-submission | 04-报告质量分级与示例.md |
| 测试交战规则（RoE） | https://www.microsoft.com/en-us/msrc/pentest-rules-of-engagement | 05-测试交战规则.md |
| 协同漏洞披露（CVD） | https://www.microsoft.com/en-us/msrc/cvd | 06-协同披露CVD.md |
| Windows 严重性分级（SDL Bug Bar） | https://www.microsoft.com/en-us/msrc/sdlbugbar | 07-Windows严重性分级标准.md |
| Windows 安全服务标准 | https://www.microsoft.com/en-us/msrc/windows-security-servicing-criteria | — |
| Windows Insider Preview 赏金 | https://www.microsoft.com/en-us/msrc/bounty-windows-insider-preview | — |
| 研究者认可计划 | https://www.microsoft.com/en-us/msrc/researcher-recognition-program | — |
| 提交漏洞（Researcher Portal） | https://msrc.microsoft.com/create-report | — |
| 研究者资源中心 | https://www.microsoft.com/en-us/msrc/msrc-researcher-resource-center | — |
| MSRC 安全更新指南 | https://msrc.microsoft.com/update-guide | — |
| 研究者排行榜 | https://msrc.microsoft.com/leaderboard | — |
| 漏洞报告后流程说明 | https://msrc.microsoft.com/blog/2023/07/what-to-expect-when-reporting-vulnerabilities-to-microsoft/ | — |
