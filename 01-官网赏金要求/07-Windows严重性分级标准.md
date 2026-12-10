# Microsoft Vulnerability Severity Classification for Windows（SDL Bug Bar）

> 抓取时间：2026-12-09（UTC 07:14）
> 官方来源：https://www.microsoft.com/en-us/msrc/sdlbugbar
> **Hyper-V 赏金计划要求漏洞必须是 Critical 或 Important 严重性** —— 本文件是判定依据。
> ⚠️ Hyper-V 页面脚注提醒：Hyper-V 计划下的产品分级**可能不同于**本页面所列，需以 MSRC 最终判定为准。

---

## 一、总则

> Our commitment to protecting customers from vulnerabilities in our software, services, and devices includes providing security updates and guidance that address those vulnerabilities when they are reported to Microsoft. We want to be transparent with our customers and security researchers in our approach. **The information listed in this bug bar is used by the Microsoft Security Response Center (MSRC) to triage bugs and determine bug severity in terms of security.**

> **When a vulnerability in one class (e.g. EOP) can be combined with By-Design behavior to achieve higher class vulnerability (e.g. RCE), the vulnerability is rated at the higher class.**

> The ratings are derived from MSRC advisory rating classifications. This bug bar describes different severities for **client software** (defined as software that runs locally on a single computer or software that accesses shared resources provided by a server over a network) and **server software** (computers configured to run software that await and fulfill requests from client processes running on other computers).

### 关键规则

| 规则 | 含义 |
|---|---|
| **跨类升级** | 低类漏洞（如 EoP）若能结合 By-Design 行为达成高类（如 RCE），**按高类定级** |
| **Server vs Client 双标准** | Hyper-V 宿主是服务器 → 主要看 Server 枢轴；但 guest 侧客户端场景看 Client 枢轴 |
| **用户交互影响定级** | Server 枢轴通常不适用于"需用户交互"的利用；若需用户交互可能从 Critical 降为 Important |

---

## 二、Server 枢轴 —— Hyper-V 最相关

> **Server – Severity Pivot**
> The server bar is usually not appropriate when user interaction is part of the exploitation process. If a Critical vulnerability exists only on our server products and is exploited in a way that requires user interaction and results in the compromise of the server, the severity may be reduced from Critical to Important in accordance with the definition of extensive user interaction presented at the start of the client severity pivot.

### 2.1 CRITICAL（Server）

> Summary: (Server) – "Network Worms or **unavoidable** cases where the server is 'compromised'"

| 漏洞类型 | 条目（原文） |
|---|---|
| **Elevation of Privilege (EoP)** | The ability to either execute arbitrary code OR obtain more privilege than authorized |
| — Remote Anonymous User | • Execution of Arbitrary code<br>• Unauthorized File System Access – Arbitrary writing to file system<br>• SQL Injection (that allows code execution)<br>• Exploitable memory corruption issues in remote anonymously callable code |
| — **Guest virtual machine** ⭐ | **In a virtualized environment, a vulnerability allows the guest VM to cause arbitrary code execution in the host machine, effectively defeating the virtualization security boundary.** |

> ⭐ **这是 Hyper-V 最高奖金档（$250,000 / $150,000）的定级依据。**
> guest VM → 宿主任意代码执行 = **Critical**。

### 2.2 IMPORTANT（Server）

> Summary: (Server) – "Non-default critical scenarios or cases where mitigations exist that can help **prevent** critical scenarios."

| 漏洞类型 | 条目（原文） |
|---|---|
| **Denial of Service (DoS)** | • Must be "easy to exploit" by sending a small quantity of data or executing another simple and reliable attack.<br>• **If connections have to be maintained for the DoS to persist, this will be a Moderate class issue.** |
| — Anonymous → Persistent DoS | • Against a service from the Server Roles list within the 'Add Roles and Features Wizard' of Windows Server<br>  – Sending a small number of packets that causes a service failure in one of the aforementioned services<br>• Causing a reboot<br>  – Sending a single malicious TCP packet results in a system crash |
| — Anonymous → Temporary DoS with amplification | Sending a small number of packets that causes the system to be unusable for a period of time. Example: A web server (like IIS) being down for a minute or longer. |
| — Authenticated → Persistent DoS **against a high value asset** | Sending a small number of packets that causes a service failure for a **high value asset** in server roles (ex: Certificate Server, Kerberos server, Domain Controller). For example, when a domain authenticated user can DoS a Domain Controller. |
| — **Guest virtual machine** ⭐ | **In a virtualized environment, a vulnerability allows the guest VM to cause denial of service in the host machine or another guest machine, effectively defeating the virtualization security boundary.** |
| **Elevation of Privilege** | The ability to either execute arbitrary code OR obtain more privilege than authorized<br>• Remote Authenticated User<br>• Local Authenticated User (Terminal Server)<br>  – Unauthorized File System Access - Arbitrary writing to file system<br>  – Execution of Arbitrary code<br>  – Exploitable memory corruption issues in code that can be accessed by remote or local authenticated users that are not administrators. (**Administrator scenarios do not have security concerns by definition**, but are still reliability issues) |
| **Information Disclosure (Targeted)** | • **Personally Identifiable Information (PII) disclosure:**<br>  – Disclosure of PII (examples: email addresses, phone numbers, credit card info)<br>  – Attacker can collect PII without user consent or in a covert fashion<br>• Unintentional read access to memory contents in kernel space from a non-administrative user mode process<br>• **In a virtualized environment, a vulnerability allows the guest VM to obtain current or previous memory contents of the host or another virtual machine, effectively defeating the virtual machine boundary.** ⭐ |
| **Spoofing** | An entity (computer, server, user, process) is able to masquerade **as a specific entity** (user or computer) of his/her choice.<br>• Web server uses client certificate authentication (SSL) improperly to allow an attacker to be identified as any user of his/her choice<br>• New protocol is designed to provide remote client authentication, but flaw exists in the protocol that allows a malicious remote user to be seen as a different user of his/her choice<br>• An **anonymous** user is able to coerce an endpoint to authenticate, with no user interaction, to an arbitrary, attacker-controlled machine, where the authentication could then be relayed to a vulnerable service |
| **Tampering** | • Modification of any **high value asset** data in **a common or default scenario** where the modification persists after restarting the affected software.<br>• Permanent or persistent modification of any user or system data used **in a common or default scenario.**<br>  – Modification of application data files or databases in a common or default scenario e.g. Authenticated SQL Injection<br>  – Proxy cache poisoning in a common or default scenario<br>  – Modification of OS or application settings without user consent in a common or default scenario |
| **Security Feature Bypass** | Breaking or bypassing any security feature provided<br>• Disabling or bypassing Windows Defender Application Guard without informing user or gaining consent<br>• **Disabling or bypassing Secure Boot without informing user or gaining consent**<br>• Windows Hello bypass<br>• **BitLocker bypass**, ex: not encrypting part of the drive |

### 2.3 MODERATE（Server）

| 漏洞类型 | 条目（原文） |
|---|---|
| **Denial of Service (DoS)** | • Anonymous → Temporary DoS without amplification in a default/common install<br>  – **Remote clients** consuming all available resources (sessions, memory, etc.) on a server by establishing sessions and keeping them open<br>• Authenticated → Persistent DoS<br>  – Logged in Exchange user can send a specific mail message and crash the Exchange Server, and the crash is **not** due to a Write AV, exploitable read AV, or integer overflow<br>• Authenticated → Temporary DoS with amplification in a default/common install<br>  – An ordinary SQL Server user executes a stored procedure installed by some product and consumes 100% of the CPU for a few minutes |
| **Information Disclosure (Targeted)** | Cases where the attacker can easily read information on the system **from specific locations**, including system information, that was not intended/designed to be exposed<br>• Targeted disclosure of anonymous data<br>• Targeted disclosure of the existence of a file<br>• Targeted disclosure of file version number |
| **Spoofing** | • An entity is able to masquerade as a different, random entity that cannot be specifically selected.<br>  – Client properly authenticates to server, but server hands back a session from another random user who happens to be connected to the server at the same time<br>  – MS04-002 (HTTP/NTLM & Exchange)<br>• An entity is able to masquerade *as a specific entity* of his/her choice<br>  – The issue can be triggered either by an **authenticated** user or through **user interaction**, resulting in an endpoint authenticating to an arbitrary, attacker-controlled machine |
| **Tampering** | • Permanent or persistent modification of any user or system data **in a specific scenario**<br>  – Modification of application data files or databases **in a specific scenario**<br>  – Proxy cache poisoning **in a specific scenario**<br>  – Modification of OS/application settings without user consent **in a specific scenario**<br>• Temporary modification of data **in a common or default scenario** that does not persist after restarting the OS/application/session |
| **Security Assurances** | A security assurance is either a security feature or another product feature/function that customers expect to offer security protection.<br>• Processes running with normal "user" privileges cannot gain "admin" privileges unless admin password/credentials have been provided via intentionally authorized methods<br>• Internet-based JavaScript running in Microsoft Edge or Internet Explorer cannot control anything the host operating system unless the user has explicitly changed the default browser security settings |

### 2.4 LOW（Server）

| 漏洞类型 | 条目（原文） |
|---|---|
| **Information Disclosure (Untargeted)** | Runtime information — Leak of non-sensitive memory |
| **Tampering** | Temporary modification of data **in a specific scenario** that does not persist after restarting the OS/application/session |

---

## 三、Client 枢轴（guest 侧与桌面场景参考）

### 3.1 "Extensive user interaction" 定义

> - "User interaction" usually happens in client scenarios
> - **Normal, simple user actions** like clicking links, previewing mail (including attachments), viewing local folders or file shares, opening a file (without any warning dialog) are **not** "extensive user interaction"
> - **Extensive:** User manually navigating to a particular web site (ex: typing in URL) or clicking through one or more decision dialogs
> - **NOT** Extensive: User clicking through email links

> Clarification: Note that the effect of "extensive user interaction" is **not "one level reduction in severity,"** but is and has been "a reduction in severity in certain circumstances" where the phrase "extensive user interaction" appears in the bug bar. **This bug bar does not allow us to reduce Elevation of Privilege below Important because of user interaction.**

### 3.2 CRITICAL（Client）

> Summary: (Client) – "Network Worms, or unavoidable common browsing/use scenarios where client is compromised **without** warnings or prompts."

| 漏洞类型 | 条目（原文） |
|---|---|
| **Elevation of Privilege (Remote)** | The ability to either execute arbitrary code OR obtain more privilege than intended<br>• Unauthorized File System Access – Writing to file system<br>• Execution of Arbitrary code – **without** extensive user action<br>• Exploitable memory corruption issues in remotely callable code (**without** extensive user action) |
| — **Guest virtual machine** ⭐ | **In a virtualized environment, a vulnerability allows the guest VM to cause arbitrary code execution in the host machine, effectively defeating the virtual machine boundary** |

### 3.3 IMPORTANT（Client）

> Summary: (Client) – "Common browsing/use scenarios where client is compromised **with** warnings or prompts, or via extensive actions without prompts." Note that this does not discriminate over the quality/usability of a prompt and likelihood a user might click through the prompt, but just that a prompt of some form exists.

| 漏洞类型 | 条目（原文） |
|---|---|
| **Elevation of Privilege (EoP)** | **Remote:**<br>• Execution of Arbitrary code – **with** extensive user action<br>• All Write AVs (Access Violations), all kernel-mode Read AVs (Access Violations), other exploitable read AVs, or integer overflows in **remote** callable code (**with** extensive user action)<br>• Windows Store and Mobile Applications<br>  – Execution of arbitrary code outside the restricted app container context without user interaction<br>  – Use of capabilities without informing the user (location, SMS)<br>**Local:**<br>• Local low privilege user can elevate his/her rights to those of another user, administrator, and/or local system<br>• All Write AVs (Access Violations), all kernel-mode Read AVs (Access Violations), and exploitable integer overflows |
| **Information Disclosure (Targeted)** | Any cases where the attacker can bypass a security boundary to read information on the system that was not intended or designed to be exposed<br>• Unauthorized File System Access - Reading from file system<br>• Unintentional read access to memory contents in kernel space from a user mode process<br>• In an environment where a client is connecting to a server, a vulnerability allows an attacker to collect information that facilitates predicting addressing of the memory layout → bypass DEP/ASLR for an additional RCE<br>• Exploitable memory corruption issues in code that can be accessed by remote or local authenticated users that are not administrators<br>• **In a virtualized environment, a vulnerability allows the guest VM to obtain current or previous memory contents of the host or another virtual machine, effectively defeating the virtual machine boundary** ⭐<br>• Disclosure of PII (example: email addresses, phone numbers) |
| **Denial of Service (DoS)** | System Corruption DoS that requires re-installation of the system and/or components<br>• Visiting a web page causes registry corruption that makes the machine un-bootable<br>• Drive-by DoS<br>• Criteria: Unauthenticated system DoS / Default exposure / No user interaction / No Audit and punish trail<br>• Example: Drive-by Bluetooth system DoS |
| **Spoofing** | Ability for an attacker to present UI that is different from but visually identical to UI which users **must rely on to make valid trust decisions** in a **default/common scenario**.<br>• Displaying a different URL in the browser's address bar<br>• Displaying a window over the browser's address bar that looks identical but displays bogus data<br>• Displaying a different file name in a "Do you want to run this program?" dialog box<br>• Display a "fake" login prompt to gather user or account credentials<br>• An **anonymous** user is able to coerce an endpoint to authenticate, with no user interaction, to an arbitrary, attacker-controlled machine |
| **Tampering** | Permanent or persistent modification of any user data or data used to make trust decisions in a common or default scenario<br>• Web browser cache poisoning<br>• Modification of significant OS/application settings without user consent<br>• Modification of user data<br>• Writing of arbitrary data outside of the app container context without user interaction |
| **Security Feature Bypass** | Breaking or bypassing any security feature provided<br>• Disabling or bypassing Windows Defender Application Guard without informing user or gaining consent<br>• Disabling or bypassing Secure Boot without informing user or gaining consent<br>• Windows Hello bypass<br>• BitLocker bypass, ex: not encrypting part of the drive |

### 3.4 MODERATE / LOW（Client）

| 级别 | 漏洞类型与条目 |
|---|---|
| **Moderate – DoS** | Permanent or persistent DoS – Requires cold reboot or causes system crash<br>• Opening a Word document causes the machine to crash<br>• Browsing the Internet causes machine to crash<br>• Launching a Windows Store app causes machine to crash |
| **Moderate – Info Disclosure (Targeted)** | Attacker can read information from **known locations**<br>• Targeted existence of file<br>• Targeted file version number |
| **Moderate – Info Disclosure (Unencrypted connection)** | Windows Store Applications<br>• Revealing user's personal information – email address, name, insurance number, medical information, national identification<br>• Revealing user's data – GPS coordinates, translator search, search queries<br>• Revealing internal IP addresses and device data (ID, name) |
| **Moderate – Info Disclosure (Third party)** | Information sent to third-party server<br>• Sending trackable information: user's email address, GPS coordinates, device data, internal IP |
| **Moderate – Spoofing** | • Ability to present UI visually identical to UI users **are accustomed to trust** in **a specific scenario**<br>  – Displaying an email attachment with a file extension different from the file's actual extension<br>• An entity masquerading *as a specific entity* of choice, triggered by **authenticated** user or through **user interaction**<br>• Windows Store Applications: displays web content from external server; fake login dialog box; loading data from local network IP |
| **Moderate – Security Assurances** | • Processes running with normal "user" privileges cannot gain "admin" privileges unless admin password provided<br>• Internet-based JavaScript in Edge/IE cannot control anything in the host OS unless user changed default browser security settings |
| **Low – DoS** | Temporary DoS – Requires restart of application<br>• Opening an HTML document causes Microsoft Edge to AV and crash<br>• Opening a jpeg file causes a Windows Store photo viewer app to crash |
| **Low – Spoofing** | Ability to present UI visually identical where that UI serves as a single part of a larger attack scenario |
| **Low – Info Disclosure (Untargeted)** | Leak of non-sensitive heap memory |
| **Low – Tampering** | Temporary modification of any data that does not persist after restarting the OS/application |

---

## 四、Hardware 枢轴（2026-01-05 新增）

> The following terms are used in the definitions of the vulnerabilities:
> - **Over-the-air (OTA):** Wi-Fi, Bluetooth, and other supported wireless communications
> - **External Devices:** Any devices which can be plugged into an existing external port. **This includes all PCIe devices (Thunderbolt, OCuLink), displays/screens, and batteries.** This excludes CPUs, RAM, and power supplies
> - **Expected user interaction:** User actions required to use a legitimate version of the type of device used in an attack. Includes: unplugging/plugging in the device; pressing buttons on the device; using an application made to work with this type of device (cameras/microphones used by Teams)
> - **Unexpected user interaction:** Any user actions not fitting the expected user interaction definition
> - **Any user interaction:** Both expected or unexpected user interaction

| 级别 | 漏洞类型与条目 |
|---|---|
| **Critical** | **EoP or RCE:** OTA drive-by attacks with expected user interaction only. The attacker only needs to be within range of the targeted device to trigger the vulnerability |
| **Important** | **EoP or RCE:** OTA attacks with unexpected user interaction; attacks requiring connecting an external device either: without any user interaction; with any user interaction but resulting code execution has higher privileges than the user triggering the interaction; with expected user interaction to use a legitimate device and code execution occurs in the context of the user<br>**DoS:** OTA drive-by attacks with expected user interaction<br>**Info Disclosure:** requires connecting an external device (with/without interaction, leaked data returned to device; with any interaction and data returned to user but from more privileged context); OTA drive-by attacks |
| **Moderate** | **EoP or RCE:** Attacks requiring connecting an external device with unexpected user interaction and code execution in the same context as the interacting user<br>**DoS:** OTA attacks with unexpected user interaction |
| **None** | **DoS:** Attacks requiring connecting an external device and not fitting the important or moderate definitions |

---

## 五、修订历史（官网原文）

| 日期 | 变更 |
|---|---|
| March 10, 2025 | Bug bar migration to MSRC publishing platform. Additional clarification added to Server - Important Denial of Service definitions |
| June 12, 2025 | Authentication relay scenarios added to Important and Moderate Spoofing |
| January 5, 2026 | Hardware severity pivot added |

---

## 六、虚拟化相关条目汇总 —— Hyper-V 定级速查

| 场景 | Server 定级 | Client 定级 | Hyper-V 奖金档 |
|---|---|---|---|
| **guest VM → 宿主任意代码执行** | **Critical** | **Critical** | L1: $250K/$200K/$20K<br>L2: $150K/$100K/$10K |
| **guest VM → 宿主 DoS**（或 → 另一 guest DoS） | **Important** | — | DoS: $15,000 / $1,500 |
| **guest VM → 宿主或另一 VM 内存内容泄露**（当前或历史） | **Important** | **Important** | Info Disclosure: $25,000 / $2,500 |
| 宿主内核内存被非管理员用户态进程意外读取 | Important | Important | 同上 |
| 非可利用的崩溃（非 Write AV / 非可利用 Read AV / 非整数溢出） | Moderate | Moderate | ❌ 不够格（需 Critical/Important） |
| 远程客户端靠占满资源（会话/内存）维持的 DoS | **Moderate** | — | ❌ 不够格 |
| 泄露非敏感堆内存 | **Low** | **Low** | ❌ 不够格 |
| 宿主管理员场景下的内存破坏 | 「管理员场景无安全问题，只是可靠性问题」 | 同 | ❌ 不够格 |
| 需维持连接才能持续存在的 DoS | **Moderate** | — | ❌ 不够格 |

### 6.1 关键定级陷阱（Hyper-V 挖掘者必读）

| 陷阱 | 说明 | 规避方法 |
|---|---|---|
| **DoS 必须是"非瞬时"的** | 需维持连接才能持续 → Moderate | 目标：单次小量数据造成**持久** DoS（宿主崩溃/重启） |
| **DoS 必须"易利用"** | 需大量数据或复杂操作 → 降级 | 用极简输入即可触发 |
| **管理员场景不算安全漏洞** | guest 内管理员？—— 注意 guest 内管理员**不是**宿主管理员 | 明确区分 guest 管理员 ≠ 宿主管理员 |
| **非可利用崩溃 → Moderate** | "crash is **not** due to a Write AV, exploitable read AV, or integer overflow" → Moderate | 争取证明是 Write AV / 可利用 Read AV / 整数溢出 |
| **信息泄露必须跨越 VM 边界** | 泄露非敏感堆内存 → Low | 目标：读到宿主或**另一台 VM**的内存内容 |
| **用户交互会降级** | Server 场景若需用户交互，Critical 可能降为 Important | 追求**零交互**（guest 内自动执行） |
| **Hyper-V 分级可能不同** | 官网脚注明确：Hyper-V 产品分级可能不同于本页面 | 提交时说明你的定级推理依据 |

### 6.2 提升到 Critical 的路径

```
Moderate（非可利用崩溃 / 需维持连接的 DoS）
    ↓ 证明是 Write AV / 可利用 Read AV / 整数溢出
Important（guest → 宿主 DoS、guest → 宿主内存泄露）
    ↓ 证明 guest → 宿主任意代码执行（可用 exploit 更佳）
Critical（guest → 宿主任意代码执行）→ $250,000 / $150,000
```

**关键跃迁证据：**
1. Crash dump 显示 Write AV / 可利用 Read AV / 整数溢出
2. 完整调用栈 + 符号
3. 根因分析（哪个校验缺失）
4. **可用 exploit**（从 $200,000 拉到 $250,000）
