# hvix64.exe 赏金入口清单

> 目标文件：`hvix64.exe`（Hyper-V hypervisor 本体，Intel/VMX 版）
> 来源：MSRC-WS2025-HVHost（Windows Server 2025 Datacenter，build 26100.34029，BuildLabEx `26100.1.amd64fre.ge_release.240331-1435`，GitEnlistment `26100.0.GitEnlistment(IMProdBldB).261204-2004`）
> 分析工具：Ghidra 12.1.4 headless（项目 `ghidra-proj\HVEntry`，无符号，函数名均为 `FUN_xxx` 推断值）
> Ghidra 镜像基址：`0xfffff80000000000`；.text = RVA `0x200000`–`0x3b2894`；Ghidra 识别函数总数 **5538**
> 分析日期：2026-12-10

---

## 入口模型判定

hvix64.exe **不是 Windows 驱动，也不是 DLL**：无 DriverEntry / IRP / IOCTL / COM。它的 guest 可达入口由硬件虚拟化机制决定：

1. **VM-exit 分发层** —— guest 执行敏感指令/触发拦截 → VMX root HOST_RIP 处的 asm 蹦床 → 保存寄存器 → `FUN_fffff8000035d240`（主分发器，按 VM-exit reason 分发）→ `FUN_fffff8000035c480`（二级分发器，默认路径）→ 各 reason 处理函数
2. **合成 MSR 层** —— guest RDMSR/WRMSR 0x40000000–0x400001xx → exit reason 31/32 → 读引擎 `FUN_fffff800002ca900` / 写引擎 `FUN_fffff800002cadb0` → `FUN_fffff800002cc190`（合成 MSR 分发，含 SynIC/定时器/VSM MSR）
3. **hypercall（VMCALL 命令码）层** —— guest 通过 HYPERCALL MSR（0x40000001）映射 hypercall 页后执行 `vmcall` → exit reason 12 → 主分发器 case 12 → 三条路径（嵌套反射 / 拦截消息 / VTL 切换）
4. **嵌套虚拟化层** —— L1 guest 执行 VMX 指令（exit reason 13–21）或 L2 guest VM-exit 被反射给 L1（`FUN_fffff8000022b490` → `FUN_fffff800002d18e8` → `FUN_fffff8000038baf4` → `FUN_fffff8000034d658`）
5. **导出**：仅 2 个 boot-time 数据结构（host 侧，排除）

> **入口类型列的约定**：本二进制无 IOCTL/消息类型/回调注册表，故按 hypervisor 语义标注：`VM-exit(reason)`、`合成MSR(0x…)`、`hypercall`、`嵌套反射`、`导出`、`反序列化(GPA页)`。证据列中的 rN.out / asmN.txt 为 `work\` 目录下的 Ghidra 反编译/反汇编存档；`xrefsN.txt` 为调用链存档。

---

## 入口清单

### A. VM-exit 蹦床与分发器

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| A1 | `fffff800003a7444`（保存块，起点疑似与 HOST_RIP 一致） | VM-exit asm 蹦床：保存 guest GP/XMM 寄存器到 VP 上下文 → `CALL FUN_fffff800003a4930`（LFENCE 屏障）→ VMREAD exit reason（enc 0x4402 / 影子 VMCS +0x2b4）→ `CALL FUN_fffff8000035d240` | VM-exit(全部 reason 的总入口) | guest 任何触发 VM-exit 的操作（所有下层入口都经此） | $250K（所有 guest→host 解析的汇聚点） | asm2.txt:0x3a7444-0x3a7581；0x3a7586 起为 vmlaunch/vmresume 失败路径（HVSTATUS 0x80001011/0x80001012）。HOST_RIP 具体写入值未直接确认（写入经由 `FUN_fffff80000340630`，enc 0x6C16，r3.out）——**疑似** |
| A2 | `fffff8000035d240` | VM-exit 主分发器 `(ctx, exit_reason, status)`：显式 case 1/7/12/18/30/32/40/43/44/45/48/49/56，其余走 `FUN_fffff8000035c480`；合法 reason 集合 {1,7,9,10,11,12,13–32,36,39,40,43–48,50,51,53,54,55,56,57,58,59,60,63,64}，非法 reason → HVSTATUS 0x80000700 | VM-exit 分发 | 同上 | $250K | exit_dispatcher.txt（r4.out 提取）：`param_2 == 0xc`@0x35d6e7、`==0x20`@0x35d534 等 |
| A3 | `fffff8000035c480` | VM-exit 二级分发器：case 0（异常/NMI）、2、3（INIT）、8、9、10（CPUID）、13–16/19–27（嵌套 VMX 指令及 INVLPG/RDPMC/抢占定时器/RDRAND）、28（CR）、29（DR）、31（RDMSR）、33/34、36（MWAIT）、37（MTF）、39（MONITOR）、41、46/47（描述符表）、50（INVEPT）、51（INVVPID）、53（XSETBV）、54、55、57（ENCLS）、59、63/64、67/68、74/75 | VM-exit 分发(默认) | 同上 | $250K | secondary_dispatcher.txt（r5.out 提取）562 行 |
| A4 | `fffff800003a6781` | VMX 抢占定时器 exit 着陆桩：保存状态 → RDTSC → 置 RAX=0x10 → vmresume（根调度器时间片抢占） | VM-exit(24 抢占定时器，推断) | guest VP 运行中被时间片抢占（根调度模式） | $15K（纯调度/DoS 线；不解析 guest 数据） | asm1.txt:0x3a6781-0x3a67a0；调用 `FUN_fffff80000340630`/`FUN_fffff80000340660` |

### B. VM-exit 各 reason 处理器（主分发器 FUN_fffff8000035d240 显式 case）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| B1 | `fffff8000021bcd0` / `fffff800002c2320` | 外部中断 exit（reason 1）：中断注入/挂起处理 | VM-exit(1) | guest 运行期间宿主注入外部中断 | $250K | exit_dispatcher.txt:`param_2 == 1` |
| B2 | `fffff800003520d0` + `fffff800002c91dc` | 中断窗口 exit（reason 7）与 NMI 窗口（8）：清除窗口位、注入挂起中断 | VM-exit(7, 8) | guest 开中断/STI 后的窗口 exit | $250K | exit_dispatcher.txt:`param_2 == 7`；secondary: case 8 |
| B3 | `fffff800002c77c8`（→`FUN_fffff800002c9f98`） | 三重故障 exit（reason 2）与 MTF（37）路径：根 VP 则 "Root virtual processor shutdown; rebooting"，否则按 pending-VTL 处理/阻塞 VP | VM-exit(2, 37 疑似共用) | guest 三重故障（可由 guest 主动触发） | $15K（DoS 线——根 VP 崩溃语义为宿主侧；guest 侧为阻塞） | secondary: case 2→LAB_35d166；r6.out FUN_0x2c9f98 |
| B4 | `fffff800002c8f48` | INIT 信号 exit（reason 3）：打印 "Received INIT; rebooting." 并重启 | VM-exit(3) | **疑似仅根 VP 语义**：guest VP 的 INIT 不走此重启路径（guest INIT 语义未逐一确认） | $15K（若 guest 可达则宿主重启=DoS；**标注疑似**） | r9.out FUN_0x2c8f48；字符串 0xcfc8 "[%d]: Received INIT; rebooting." |
| B5 | `fffff8000035b014` | 任务切换 exit（reason 9）：guest 任务切换拦截（Hyper-V 对 guest 任务切换注入异常语义） | VM-exit(9) | guest 执行 TSS 切换（32 位 guest） | $250K | secondary: case 9 |
| B6 | `fffff800002c6df0` → `fffff800002c6c84` → `fffff800002aafbc` | CPUID exit（reason 10）：读 guest RAX 叶号，写回 EAX/EBX/ECX/EDX。`FUN_fffff800002aafbc` = hypervisor 叶 0x40000000–0x4000000C（返回 "Microsoft Hv"），其余叶走标准 CPUID 模拟 | VM-exit(10) | guest `cpuid` 指令（任意叶号 guest 完全可控） | $250K | r9.out FUN_0x2c6df0；r2.out FUN_0x2aafbc（0x7263694d/0x666f736f/0x76482074） |
| B7 | `fffff800002c4fd4`（HLT 阻塞路径，**疑似**） | HLT exit（reason 11）：阻塞 VP 直至中断 | VM-exit(11) | guest `hlt` | $15K（阻塞/调度线） | secondary: LAB_35cc44 前后 `FUN_fffff800002c4fd4(plVar1,1)` |
| B8 | `fffff800002c714c` / `fffff800002c77c8` / `fffff8000038baf4`+`fffff8000034d658` | VMCALL exit（reason 12）三分支：(a) 嵌套活动(+0x15e0==3) → `FUN_fffff8000038baf4` 把 exit 写入 L1 的影子 VMCS(+0x2b4) 并由 `FUN_fffff8000034d658` 向 L1 注入 VM-exit；(b) 分区无 hypercall 能力(分区+0x128 & 0x8000000 ==0) → `FUN_fffff800002c714c`：构造拦截消息 `FUN_fffff800002c9bb8` + `FUN_fffff800002c5558`（状态 0x80010007）并阻塞；(c) 有 hypercall 能力 → `FUN_fffff800002c77c8` → `FUN_fffff800002c9f98`（pending-VTL 调度路径） | VM-exit(12) = hypercall 总入口 | guest `vmcall`（hypercall 页 stub） | $250K（VTL 切换引擎同在路径 c；VtlCall/VtlReturn 经此） | exit_dispatcher.txt case 0xc；r5.out/r6.out；asm5.txt |
| B9 | 命令码层 `HvCallXxx` 处理器集合 | **hypercall 命令码（命令码层）分发**：TLFS 文档的 HvCallCreatePartition/CreateVp/Get/SetVpRegisters/PostMessage/SignalEvent/FlushVirtualAddress*/SendSyntheticClusterIpi/VtlCall/VtlReturn 等全部命令码处理 | hypercall(命令码) | guest 填 hypercall 输入页后执行 `vmcall`，RCX 低 16 位=命令码 | $250K（RCE 线）/ $25K（跨分区消息/寄存器读取线）/ $15K（DoS 线） | **未静态确认**：命令码→处理器映射表为运行时构建（文件无静态表；.data 文件外区域 RVA 0x123000–0x220000 为零填充运行时数据）。入口汇聚点已确认（B8）；GFIDS CFG 间接目标池（gfids.txt，513 项）含处理器候选池。已确认的下游处理器示例：Get/SetVpRegisters 寄存器引擎 `FUN_fffff800002806e0`（r2.out，寄存器名 4/0x260/0x270/0x10002–0x10005）；SetVpRegisters 校验 `FUN_fffff800002749f8`（特权位→HVSTATUS 0xf85/0xf93/0xfa5） |
| B10 | `fffff80000285af0` / `fffff80000285a90` | 嵌套 VMRESUME exit（reason 18）：校验 L2 VMCS launch 状态（`FUN_fffff8000027bcac`）后由 `FUN_fffff80000285ce4` 模拟 resume 进入 L2 | VM-exit(18，嵌套) | L1 guest（开嵌套虚拟化）执行 `vmresume` | $150K（L2→L1 线）/ $250K（破坏 hypervisor 本体） | r5.out FUN_0x285af0/FUN_0x285a90 |
| B11 | `fffff8000038b024`（+`fffff800002d87e4` 拒绝路径，`fffff800002c2f04`/`fffff800002c3234` 完成） | I/O 指令 exit（reason 30）：解出端口/宽度/读写，模拟或转发；受保护端口返回 0x1007 | VM-exit(30) | guest `in/out`（端口号 guest 可控；MMIO/VDDK 设备端口） | $250K | exit_dispatcher.txt case 0x1e |
| B12 | `fffff800002ca900`（→`fffff800002cb408`） | RDMSR exit（reason 31）：MSR 读引擎（先过 L1 MSR 位图 `FUN_fffff8000038b178`） | VM-exit(31) + 合成MSR(读) | guest `rdmsr`（ECX 任意，含 0x4000xxxx 合成段） | $250K | secondary case 0x1f；r10.out FUN_0x2ca900 |
| B13 | `fffff800002cadb0` → `fffff800002cc190` | WRMSR exit（reason 32）：MSR 写引擎；`FUN_fffff800002cc190` 为合成 MSR 分发（见 D 节逐条） | VM-exit(32) + 合成MSR(写) | guest `wrmsr`（ECX 任意） | $250K | exit_dispatcher case 0x20；r8.out/r9.out FUN_0x2cc190 |
| B14 | `fffff800002c8f70` | reason 41（VM-entry 期间 #MC/状态错，推断）路径：VMPTRLD/VMCLEAR 当前 VMCS 复位 + `FUN_fffff800002c8f70` | VM-exit(41，推断) | guest 状态导致 VM-entry 失败 | $15K（DoS 线）**标注推断** | secondary case 0x29 |
| B15 | `fffff800002c91dc` | TPR 低于阈值 exit（reason 43）与中断窗口共用注入路径 | VM-exit(43) | guest 写 APIC TPR/`cli`-`sti` | $250K | exit_dispatcher case 0x2b |
| B16 | `fffff8000022b490` | APIC 访问 exit（reason 44）：判定 APIC 页访问（qualification & 0xf000 <0x2000 → 指令模拟），挂起事件注入；同一函数也是 **VM-exit 反射/事件投递引擎**（被 `FUN_fffff8000035d240`、异常分发 `FUN_fffff8000035e3dc`、`FUN_fffff800002c1d34` 调用） | VM-exit(44) | guest 访问被拦截的 APIC 页（APICv=off 或 APIC access bitmap 命中） | $250K | exit_dispatcher case 0x2c；xrefs5.txt |
| B17 | `fffff800002fdb74` | 虚拟化 EOI exit（reason 45）：APICv EOI 虚拟化（按向量查 SVI/PPR） | VM-exit(45) | guest 发 EOI（APICv 开启） | $250K | exit_dispatcher case 0x2d |
| B18 | `fffff8000038a19c` / `fffff8000038a434` | 描述符表访问 exit（reason 46/47）：GDTR/IDTR、LDTR/TR 读写模拟 | VM-exit(46, 47) | guest `sgdt/sidt/lgdt/lidt/sldt/lldt/str/ltr` | $250K | secondary cases 0x2e/0x2f |
| B19 | `fffff8000035aecc` | EPT violation exit（reason 48）：GPA/GVA 解析、MMIO 指令模拟（含指令流反汇编执行）、按需建映射（"Memory mapping created. Retrying."） | VM-exit(48) | guest 访问任意受保护/MMIO GPA（数据、取指均可） | $250K | exit_dispatcher case 0x30；字符串 0x10470/0x104b0 |
| B20 | `fffff800002d9d04` | EPT misconfiguration exit（reason 49）：exit reason==0x10000031 时进入处理 | VM-exit(49) | guest 触发 EPT misconfig（保留位/缓存类型非法） | $250K | exit_dispatcher case 0x31 |
| B21 | `fffff8000038aa14` | 嵌套 VMX 指令及杂项 exit 组（reason 13–16、19–27、50、51、53 经 LAB_35cf57 汇入）：VMCLEAR/VMLAUNCH/VMPTRLD/VMPTRST/VMWRITE/VMXOFF/VMXON/INVLPG/RDPMC/抢占定时器/RDRAND/INVEPT/INVVPID/XSETBV 按 L1 位图反射或模拟 | VM-exit(13–27, 50, 51, 53) | L1 guest 执行对应 VMX 指令 / guest `invlpg`/`rdpmc`/`xsetbv` 等 | $150K（L2→L1 线）/ $250K（hypervisor 本体） | secondary: LAB_35cf57→FUN_0x38aa14；XSETBV 校验簇 r2.out（0x327824/0x327c50/0x328b98/0x3295a0） |
| B22 | `fffff800002ef01c`（+`fffff800002ef510`） | APIC 写 exit（reason 54，APICv virtualize-APIC-access 时）：按偏移模拟 APIC 寄存器写（含 ICR +0x300 特判） | VM-exit(54) | guest 写 APIC 页寄存器（含 ICR 发 IPI） | $250K | exit_dispatcher case 0x38 |
| B23 | `fffff800002c7878` | reason 55（INVPCID，推断）：`FUN_fffff800002c7878` 处理 | VM-exit(55，推断) | guest `invpcid` | $250K | secondary case 0x37 |
| B24 | `fffff8000038ba3c` | ENCLS exit（reason 57）：SGX 虚拟化转发/模拟 | VM-exit(57) | guest `encls`（SGX 启用时） | $250K | secondary case 0x39→LAB_35ca78 |
| B25 | `fffff80000331dd4` | PML 满 exit（reason 59，推断）：脏页日志满处理 | VM-exit(59，推断) | guest 大量脏页触发 PML 满 | $250K（内存管理线） | secondary case 0x3b→LAB_35c68b |
| B26 | `fffff8000035b12c` / `fffff800002c4f2c` | reason 63/64（TPAUSE/LOADIWKEY，推断）：guest wait/key 指令拦截 | VM-exit(63, 64，推断) | guest `tpause`/`loadiwkey` | $250K | secondary cases 0x3f/0x40 |
| B27 | `fffff80000352754` | reason 67/68（推断）：高级 wait/key 扩展路径 | VM-exit(67, 68，推断) | 同上扩展 | $250K | secondary cases 0x43/0x44 |
| B28 | `fffff8000035aaa4`（bugcheck `FUN_fffff8000021f20c(0x33,…)`） | reason 74/75（未知扩展，推断）：直接 bugcheck | VM-exit(74, 75，推断) | 触发未知扩展 exit | $15K（DoS 线）**标注推断** | secondary cases 0x4a/0x4b |
| B29 | `fffff8000022b490` → `fffff800002d18e8` → `fffff8000038baf4` → `fffff8000034d658` | **L2→L1 VM-exit 反射引擎**：按 L1 的 MSR/IO/CPUID 位图（`FUN_fffff8000038b178` 位图查询、`FUN_fffff8000034ebac` IO 位图）逐 reason 决定反射/模拟（`FUN_fffff800002d18e8` 状态机内含 CPUID 引擎 `FUN_fffff800002c6c84` 复用、`FUN_fffff800002d731c` rep 循环），把 exit 写入 L1 影子 VMCS 后注入 | 嵌套反射 | L2 guest 任何 VM-exit（CPUID/MSR/CR/IO/EPT…）转发给 L1 owner | $150K（L2→L1 线） | xrefs5.txt：FUN_0x2d18e8 ← FUN_0x22b490 ← FUN_0x35d240；r10.out FUN_0x2d18e8 |
| B30 | `fffff800002d9d04` 调用簇（reason 0x31 变体 0x10000031） | EPT misconfig 细分（大页/缓存类型），**疑似**含 MMIO 保护页语义 | VM-exit(49 变体) | guest 访问错误配置页 | $250K | exit_dispatcher `local_b0 == 0x10000031` |

### C. 合成 MSR 层（guest RDMSR/WRMSR 0x40000000–0x400001xx；写引擎 FUN_fffff800002cc190 / 读引擎 FUN_fffff800002ca900）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| C1 | `fffff800002be610` | HV_X64_MSR_GUEST_OS_ID (0x40000000) 写：记录 guest OS 标识 | 合成MSR | guest `wrmsr 0x40000000` | $250K | r9.out FUN_0x2cc190 case 0x40000000 |
| C2 | 内部寄存器 0x90001 路径（case 0x40000001 → LAB_cce19 → `FUN_fffff800002cae5c`） | HV_X64_MSR_HYPERCALL (0x40000001) 写：注册 hypercall 页 GPA 并启用 hypercall 接口（内部合成寄存器 0x90001） | 合成MSR | guest `wrmsr 0x40000001`（启用 hypercall 页） | $250K（hypercall 接口总开关） | r9.out FUN_0x2cc190 case 0x40000001 |
| C3 | LAB_ced20f 路径 | HV_X64_MSR_VP_INDEX (0x40000002) 写/存（VP 序号） | 合成MSR | guest `wrmsr 0x40000002` | $250K | 同上 case 0x40000002 |
| C4 | case 0x40000003 → `fffff8000021f64c(0)` | HV_X64_MSR_RESET (0x40000003) 写 1 → **重启（`FUN_fffff8000021f64c`）** | 合成MSR | guest `wrmsr 0x40000003` =1（TLFS 文档的 guest 请求重启路径；写 0x80 位语义见反编译） | $15K（DoS 线——设计行为即重启，缺陷则扩大） | 同上 case 0x40000003 |
| C5 | case 0x40000004 → 0x90007 | HV_X64_MSR_VP_RUNTIME (0x40000004) 写（运行时间计数，内部寄存器 0x90007） | 合成MSR | guest `wrmsr 0x40000004` | $250K | 同上 |
| C6 | case 0x40000021 → 0x90017 | HV_X64_MSR_REFERENCE_TSC (0x40000021) 写：参考 TSC 页注册（反序列化 GPA 页） | 合成MSR + 反序列化(GPA页) | guest `wrmsr 0x40000021` | $250K | 同上 case 0x40000021 |
| C7 | case 0x40000040 → `fffff800002b6644` | 0x40000040 写（GuestOsId 之后的隐藏 MSR，语义未确认） | 合成MSR | guest `wrmsr 0x40000040` | $250K | 同上 case 0x40000040 |
| C8 | `fffff800002b5d44` | HV_X64_MSR_ICR 相关（0x40000072/73）写：中断控制器寄存器 | 合成MSR | guest `wrmsr 0x40000072/0x40000073` | $250K | 同上 cases 0x40000072/73 |
| C9 | `fffff800002ef910` | **SynIC/定时器 MSR 写引擎**：SCONTROL(0x80)/SVERSION(0x81)/SIFP(0x82)/SIMP(0x83)/EOM(0x84)/0x85/SINT0–15(0x90–0x9F)/STIMER0–3 配置与计数(0xB0–0xB7) —— 消息页/事件页 GPA 注册 + 定时器装备（**反序列化 GPA 页**） | 合成MSR + 反序列化(GPA页) | guest `wrmsr 0x40000080–0x400000B7` | $250K（解析 guest 提供的 GPA 页与 SINT 掩码）/ $25K（消息跨分区投递） | r9.out FUN_0x2cc190 大 case 组 → FUN_0x2ef910 |
| C10 | `fffff800002b4f24`（0x4d0 关联） | 0x400000C2 写（VSM/隐藏 MSR，语义未确认） | 合成MSR | guest `wrmsr 0x400000C2` | $250K | 同上 case 0x400000C2 |
| C11 | `fffff80000277000` 区域（`FUN_fffff800002771d4`，0x40000114/0x40000115/0x40000118） | 嵌套 SINT overlay MSR（VSM VTL 合成中断嵌套映射；"Failed to update nested SINT overlay MSR"） | 合成MSR | VTL>0 的 guest `wrmsr 0x40000114–18` | $250K | r2.out FUN_0x2771d4（0x40000080–85 影子链） |
| C12 | `fffff8000031bc90` 簇（0x40000100/101/102/103/104/106/107/118） | VSM/VTL MSR 组（HV_X64_MSR_VSM_*：SIEFP_VSM/SIMP_VSM/VpVtlControl 等，语义按号位推断） | 合成MSR | VSM guest `wrmsr 0x40000100–0x40000118` | $250K | r2.out FUN_0x31bc90/FUN_0x31c000/FUN_0x31c020 |
| C13 | `fffff800002ca900`（读引擎，MSR 读侧对称实现） | 合成 MSR 读分发（GUEST_OS_ID/VP_INDEX/TIME_REF_COUNT/REFERENCE_TSC/TSC_FREQ 0x40000022/APIC_FREQ 0x40000023/EOI 0x40000070/ICR 0x40000071/SynIC 全组/STIMER 全组/VSM 组） | 合成MSR(读) | guest `rdmsr 0x40000000–0x400001xx` | $250K / $25K（跨分区时间/信息读取） | secondary case 0x1f→FUN_0x2ca900；r10.out |
| C14 | `fffff8000031b2f0` | EOI MSR (0x40000070) 路径（合成 APIC EOI） | 合成MSR | guest `wrmsr 0x40000070` | $250K | r2.out（含 `wrmsr(0x40000070,0)` 宿主侧对称实现） |

### D. 嵌套虚拟化专用层（L1 guest = 开启嵌套的 Hyper-V/VBS 宿主）

| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |
|---|---|---|---|---|---|---|
| D1 | `fffff800002c9ed0` | L1 `vmclear`（reason 13）与 `vmlaunch`（14）exit 处理：L2 VMCS 状态机管理 | VM-exit(13,14，嵌套) | L1 guest 执行 VMCLEAR/VMLAUNCH | $150K/$250K | r10.out FUN_0x2c9ed0；secondary case 0xd |
| D2 | `fffff800002c7400` | L1 `vmptrld`（reason 15）：载入 L2 VMCS、`FUN_fffff80000334f80` 校验 | VM-exit(15，嵌套) | L1 `vmptrld` | $150K/$250K | r10.out FUN_0x2c7400 |
| D3 | `fffff800002c7550` | L1 `vmptrst`（reason 16）：存当前 VMCS 指针 | VM-exit(16，嵌套) | L1 `vmptrst` | $150K/$250K | secondary case 0x10 |
| D4 | `fffff8000028b0b0` 区域（Get/SetVpRegisters VP 寄存器引擎 `fffff800002806e0`） | L1/L2 VP 寄存器读写引擎（合成寄存器名空间 0x10002–0x10005/0x260/0x270 等；VTL 嵌套 overlay `fffff800002771d4`） | hypercall(命令码，Get/SetVpRegisters) | L1 通过 HvCallGet/SetVpRegisters 操作 VTL/Vp 寄存器 | $150K/$250K | r2.out FUN_0x2806e0；xrefs.txt FUN_0x280498→FUN_0x27c008 链 |
| D5 | `fffff8000029f184`/`fffff800002b2fc0` 簇 | L2 生命周期管理（launch/terminate/restore，嵌套分区状态机） | 嵌套管理(推断) | L1 创建/销毁 L2 VP | $150K | xrefs.txt（多 caller 汇聚 FUN_0x2b2fc0→FUN_0x27c008/FUN_0x2b35e0） |

---

## 排除清单

| 入口 | 排除原因 | 官方条款 |
|---|---|---|
| PE 入口 `entry` @`fffff800003a56d0`（wrmsr EFER/GDT/IDT→`FUN_fffff80000231f30`/`FUN_fffff80000247e00` 初始化→int3） | boot 时由 hvloader 调起，guest 无法触达 | 算入口条件第 1 条（攻击者须在 guest 内） |
| AP 启动循环 `FUN_fffff800003a57d0`（monitor/mwait AP 自旋、rdmsr 0x400000f0 唤醒） | 宿主 AP 初始化，host 侧 | 第 1 条 |
| 导出 `HvImageInfo` @`fffff800000052a0`、`VmxBootInfo` @`fffff800000af160` | boot-time 数据接口（hvloader/hvboot 消费），非代码入口、guest 不可达 | 第 1 条；入口类型=导出仅此 2 项，均排除 |
| 导入 `KdInitializeLibrary`（KDSTUB.dll） | 宿主内核调试初始化 | 第 1 条 |
| 自虚拟化桩簇：`FUN_fffff800003a64d0`（裸 vmcall 包装）、`fffff800003a6870`（自 hypercall 循环，code 0x8000）、`fffff800003a68a0`（VMCS enc 0x6c14 助手）、`fffff800003a6760`/`fffff800003a67d0`（vmlaunch/vmresume 回调桩）、`fffff800003a64f0`（ENCLS 包装）、`fffff800003a6840`（PCONFIG）、`fffff800003a6820`（VERW 刷新）、`fffff800003a4930`/`fffff800003a493f`（LFENCE 延迟）、`fffff800003a4960`（PAUSE 空转）、`fffff800003a6390`（DR0–3 读）、`fffff800003a63f0`（FXRSTOR）、`fffff800003a6520`/`fffff800003a6530`（INVEPT/INVVPID 包装）、`fffff8000034d658`（向 L1 注入 exit 的宿主侧执行者） | hypervisor 自身运行于外层 hypervisor（host 分区/热补丁/镜像场景）时的基础原语；攻击路径起点不是 guest | 第 1 条；需宿主侧代码执行才能触达（排除项表第 1 行） |
| 根 VP MinimalLoop exit 处理器 `FUN_fffff80000225920`（字符串 "MinimalLoop EXITCODE_IOIO…"/"VMX_EXIT_REASON_INIT_INTR"/"MinimalLoop EPT violation. Rebooting"） | 根调度器下 **根（宿主）VP 空转循环**的 exit 处理；语义均面向 root（"the root is writing a keyboard reset command"）；guest VP 用 A2/A3 通用分发器 | 第 1 条；出范围第 2 条（需宿主侧状态） |
| proto hypercall 接口（"Invalid proto hypercall code"/"Could not negotiate ABI version"/分区镜像 proto 调用） | 宿主内核（ntoskrnl）与 hypervisor 的启动/镜像专用接口，guest 无权发起 | 第 1 条；需宿主侧代码执行（第 2 条） |
| 分区镜像/休眠恢复/livedump/微码更新/热补丁路径（字符串簇 0x11601–0x11f2c："Partition mirroring"/"Resumed from Sleep/Hibernation"/"Livedump completed"/"AP microcode update"/"Hypervisor hotpatch state"） | 宿主动作（电源转换、宿主管员/内核发起），guest 不可达 | 第 1 条；第 8 条（需宿主操作） |
| IOMMU 故障处理路径（字符串 0xd430–0xd677：设备 DMA/中断拦截打印） | 设备侧/宿主侧事件，非 guest 指令触发 | 第 1 条 |
| hypervisor 上下文 MCE 处理（"A fatal machine check exception occured in hypervisor context"） | 硬件机器检查，guest 无法主动注入宿主 MCE | 第 1 条 |
| 根分区内存拦截语义（"The root partition has encountered a memory intercept…"、"protected MMIO range"） | 语义主体为根分区（宿主）VTL0 行为；guest 侧内存拦截由 B19/B29 覆盖 | 第 1 条（该路径的触发者为宿主内核） |
| `FUN_fffff80000344900`/`fffff80000357b34`/`fffff80000363654`（引用 0x40000000 常量簇） | 宿主侧自描述/初始化（hvix64 自身作为外层 hypervisor 的 guest 时的对称实现），guest 不可达 | 第 1 条 |
| Windows Sandbox / Docker / K8s 场景 | 不适用：本清单按入口枚举，上述功能不在本二进制实现 | 第 7/7a/9 条（记录性排除） |
| RemoteFX/RDP/增强会话 | hvix64.exe 无相关代码面（不在该二进制实现） | 第 5/6 条（记录性排除） |

> 注：Legacy Network Adapter（Gen1）/Fibre Channel（第 4 条）由宿主内核驱动（vmswitch/storvsc 等）实现，不在 hvix64.exe 内，无需列出。

---

## 完整性声明

- **函数总数**：Ghidra 自动分析识别 **5538** 个函数（无符号；名称均为 `FUN_xxx` 推断值，本文角色名为行为推断，非符号名）。
- **符号**：无 PDB/公开符号（微软不发布 hypervisor 符号）；导入表仅 KDSTUB.dll!KdInitializeLibrary；导出表仅 2 个 boot 数据结构。
- **已覆盖入口层与数量**：
  - **VM-exit 分发层（回调）**：完整枚举。主分发器显式 case 12 个 + 二级分发器 case ≈35 个；binary 合法 reason 集合 {1,7,9,10,11,12,13–32,36,39,40,43–48,50,51,53,54,55,56,57,58,59,60,63,64} 全部落到具体处理函数或处理组（B1–B30，其中 reason 63/64/67/68/74/75 的具体角色为**推断**，标注"推断"）。asm 蹦床→分发器→处理器的调用链有反汇编级证据（asm2.txt）。
  - **合成 MSR 层（消息类型）**：写引擎 `FUN_fffff800002cc190` 的 0x40000000–0x40000118 case 逐条枚举（C1–C14）；读引擎 `FUN_fffff800002ca900` 已定位，其内层 per-MSR 子 case 未逐一展开（与写侧对称，标注）。
  - **hypercall 命令码层（命令码）**：VMCALL exit 入口三分支已定位（B8），TLFS 命令码族（分区/VP/寄存器/内存/端口/消息/IPI/刷新/VTL/嵌套）在文档中按族标注；**命令码→处理器函数的静态映射未完成**——分发表为运行时构建，文件内无静态指针表（.data 文件外区域 RVA 0x123000–0x220000 为运行时零填充区；已扫描 .rdata/.data 文件内所有连续代码指针，仅 5 张小表，均非 hypercall 表，见 tables.txt）。已确认的命令码下游处理器：Get/SetVpRegisters 引擎 `FUN_fffff800002806e0`/`FUN_fffff800002749f8`（D4）。**这是本清单唯一未闭合的层**，建议阶段 2 用动态跟踪（kd：在 FUN_fffff8000035d240 case 12 设点）或重建初始化路径补全。
  - **导出**：2 个（HvImageInfo、VmxBootInfo），均为 boot 数据，排除（见排除清单）。
  - **反序列化入口（RestoreFromBuffer 类）**：hvix64.exe 无宿主侧 save/restore 缓冲解析入口（分区保存/恢复为宿主侧流程，已排除）。guest 提供的 **GPA 页反序列化**（hypercall 输入页、SynIC SIMP/SIEFP 消息/事件页、REFERENCE_TSC 页、VP assist 页、嵌套 SINT overlay）经 C2/C6/C9/C11 与 B8/B9 覆盖——解析体在其下游引擎中。
  - **guest 可达路径标注**：A/B/C/D 每行已标注（guest 什么操作 → 哪个 exit/MSR/hypercall → 本函数）。
  - **赏金档位标注**：每行已标注。默认 $250K = 解析 guest 可控数据、运行于 VMX root（缺陷即 guest→host RCE 线）；嵌套专属行加标 $150K（L2→L1 线）；跨分区消息/寄存器读取加标 $25K；纯调度/阻塞/重启语义行为 $15K（DoS 线）。
- **未覆盖部分及原因**：
  1. hypercall per-code 处理器逐一枚举（见上，运行时分发表无法静态读取；时间与内存约束下未做初始化路径重建）。
  2. reason 63/64/67/68/74/75、55、41、24 等边缘 exit reason 的精确 Intel 名称（二进制内无名称字符串，编号→语义为推断，已标"推断"）。
  3. 二级分发器 case 13–16/19–27 内部再分（VMREAD/VMWRITE 的 L1 位图查询细节）——属阶段 2 字段级工作。
  4. Ghidra 无法反汇编 VMREAD/VMWRITE/部分 ENCLS 编码（反汇编显示 `??`），已用 VMCS 编码常量扫描（0x4402/0x6C14/0x6C16）+ 调用链交叉验证补齐，但个别字节序判断为推断。
- **判定方法说明**：hvix64.exe 为 hypervisor 本体——按 VM-exit reason / hypercall 命令码 / 合成 MSR 三层枚举（而非驱动模型）。三条算入口条件（guest 内攻击者、跨 guest→host 边界、Critical/Important）对 A/B/C/D 全部成立：所有行均为 guest 指令直接触达、解析 guest 可控数据、运行于 VMX root 特权级；故除明确标注 $150K/$25K/$15K 线的行外均为 $250K 线。
- **证据文件**（`work\` 目录）：`tables.txt`（静态指针表）、`vmx-instrs.txt`（VMX 指令分布）、`entry.out`（boot 入口+VM 桩）、`r2.out`–`r10.out`（逐函数反编译）、`exit_dispatcher.txt`/`secondary_dispatcher.txt`（两级分发器全文）、`asm1–asm5.txt`（asm 蹦床区反汇编）、`gfids.txt`（CFG 间接目标池 513 项）、`xrefs*.txt`（调用链）、`strings.txt`（全字符串）。
