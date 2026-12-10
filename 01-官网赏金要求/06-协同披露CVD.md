# 协同漏洞披露政策（Coordinated Vulnerability Disclosure, CVD）

> 抓取时间：2026-12-09（UTC 07:14）
> 官方来源：https://www.microsoft.com/en-us/msrc/cvd

---

## 一、微软的 CVD 做法（官网原文完整版）

> Under the principle of Coordinated Vulnerability Disclosure (CVD), researchers disclose newly discovered vulnerabilities or content-related issues in hardware, software, or services **directly to the vendors of the affected product**; to a national CERT or other coordinator who will report to the vendor privately; or to a private service that will likewise report to the vendor privately.

> **The researcher gives the vendor the opportunity to diagnose the issue and provides fully tested updates, workarounds, or other corrective measures before any party discloses detailed vulnerability or exploit information to the public.**

> **The vendor continues to coordinate with the researcher throughout the vulnerability investigation and provides the researcher with updates on case progress.**

> Upon release of an update, the vendor may recognize the finder for the research and privately reporting the issue.

> **If attacks are underway in the wild, and the vendor is still working on the update, then both the researcher and vendor work together as closely as possible to provide early public vulnerability disclosure to protect customers.**

> The aim is to provide timely and consistent guidance to customers to help them protect themselves.

---

## 二、CVD 的三种合法披露路径

| # | 路径 | 说明 |
|---|---|---|
| 1 | **直接报给受影响产品的厂商** | 微软场景 = MSRC Researcher Portal（https://msrc.microsoft.com/create-report） |
| 2 | 报给国家 CERT 或其他协调机构，由其私下转报厂商 | — |
| 3 | 报给会私下转报厂商的私有服务 | — |

> ⚠️ **Hyper-V 挖掘者只走路径 1。** 不得同时向第三方平台/中间人披露。

---

## 三、CVD 的核心时序

```
研究者发现漏洞
      ↓
研究者私下报告给厂商（MSRC Portal）—— 不公开任何细节
      ↓
厂商诊断问题，研发并完整测试更新/变通方案/其他纠正措施
      ↓  （期间厂商持续与研究者协调，通报案件进展）
厂商发布更新（Patch Tuesday）
      ↓
厂商可公开致谢发现者（Security Researcher Acknowledgments）
      ↓
修复后：研究者可公开高层级描述 + 不可逆演示
      ↓
修复后 30 天：可公开详细 PoC / exploit 代码（仍须先联系 bounty@microsoft.com）
```

**例外情况（在野攻击进行中）：**

> If attacks are underway in the wild, and the vendor is still working on the update, then both the researcher and vendor work together as closely as possible to provide **early public vulnerability disclosure** to protect customers.

即：若漏洞已被在野利用，微软会与研究者协作**提前公开**以保护客户。

---

## 四、CVD 相关官方引用

| 资源 | 链接 |
|---|---|
| ISO/IEC 29147:2018 漏洞披露标准 | https://www.iso.org/standard/72311.html |
| CERT 协同漏洞披露指南 | https://resources.sei.cmu.edu/asset_files/SpecialReport/2017_003_001_503340.pdf |

---

## 五、CVD 与其他官方条款的联动

| 条款 | 与 CVD 的关系 |
|---|---|
| **赏金条款 1.4** | "You must follow CVD when reporting all Vulnerabilities to Microsoft. **Submissions that do not follow CVD may not be eligible for Bounties and not following CVD could disqualify you from participating in the Program in the future.**" |
| **赏金条款 1.6（保密）** | 修复前完全保密，不得向第三方披露；修复后 30 天内不得公开详细 exploit |
| **赏金条款 1.11（行为准则）** | 威胁"不给钱就公开"属敲诈；但"按 CVD 政策披露"不算违反 |
| **FAQ Q10** | 公开前须联系 bounty@microsoft.com；建议修复后至少等 30 天 |
| **RoE** | 意外访问数据须立即停止、通知 MSRC、删除数据、在报告中承认 |

---

## 六、Hyper-V 挖掘者的 CVD 合规时间表

| 阶段 | 允许 | 禁止 |
|---|---|---|
| **挖掘中** | 在自建环境任意测试 | 不得对外提及正在挖的具体目标与进展细节 |
| **发现后** | 立即通过 MSRC Portal 提交 | 不得发推/博客/会议/论文；不得告诉第三方 |
| **评审中（约 2 周）** | 通过 Portal 补充材料（14 个工作日内响应） | 不得公开；不得设定修复 SLA（会丧失奖金资格） |
| **修复前** | 保持沉默；等待 MSRC 通知 | **一切公开披露** |
| **修复后 0–30 天** | 可公开高层级描述 + 不可逆演示 | 不得公开详细 PoC / exploit 代码 |
| **修复后 30 天+** | 可公开完整细节（**须先邮件 bounty@microsoft.com**） | — |

---

## 七、违规后果速查

| 违规行为 | 后果 |
|---|---|
| 不遵循 CVD | 可能丧失奖金资格 + 可能被未来禁赛 |
| 修复前向第三方披露 | 追回已付奖金 + 永久禁赛 |
| 修复后 30 天内公开详细 exploit | 追回已付奖金 + 永久禁赛 |
| 强行设定修复时限 / SLA | **直接丧失奖金资格** |
| 以公开披露相威胁索要更高奖金 | 敲诈 —— 立即永久除名 |
| 在 MSRC 渠道外讨论案件细节 | 违反行为准则 |
| 意外访问数据后继续操作/分享 | 违反 RoE + 保密条款 |
