import struct, sys

BASE = 0xfffff80000000000
DEFAULT = 0x245480
BIN = r'D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvax64.exe\hvax64.exe'
OUT = r'D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvax64.exe\entry-list.md'

NAMES = {
 0x001: ('HvCallSendSyntheticClusterIpi', '文档推断'),
 0x002: ('HvCallFlushVirtualAddressSpace', '文档推断'),
 0x003: ('HvCallFlushVirtualAddressList', '文档推断'),
 0x004: ('疑似 HvCallSwitchVirtualAddressSpace', '疑似'),
 0x005: ('疑似 HvCallFlushLogicalAddressSpace', '疑似'),
 0x006: ('疑似 HvCallFlushLogicalAddressList', '疑似'),
 0x008: ('HvCallNotifyLongSpinWait', '文档推断'),
 0x00D: ('疑似 VTL/VSM 管理（EnablePartitionVtl 族）', '疑似'),
 0x00E: ('疑似 VTL/VSM 管理', '疑似'),
 0x00F: ('疑似 VTL/VSM 管理（输入0xF0，似 EnableVpVtl）', '疑似'),
 0x010: ('疑似 VTL/VSM 管理', '疑似'),
 0x011: ('疑似 HvCallVtlCall', '疑似'),
 0x012: ('疑似 HvCallVtlReturn', '疑似'),
 0x013: ('HvCallFlushVirtualAddressSpaceEx', '文档推断'),
 0x014: ('HvCallFlushVirtualAddressListEx', '文档推断'),
 0x015: ('HvCallSendSyntheticClusterIpiEx', '文档推断'),
 0x01D: ('疑似 HvCallGpaPageSetVisibility', '疑似'),
 0x041: ('HvCallCreatePartition', '文档推断'),
 0x042: ('HvCallDeletePartition', '文档推断'),
 0x043: ('HvCallGetPartitionProperty', '文档推断'),
 0x044: ('HvCallSetPartitionProperty', '文档推断'),
 0x046: ('疑似 HvCallGetPartitionId', '疑似'),
 0x047: ('疑似 HvCallGetVpIndexFromApicId', '疑似'),
 0x04B: ('HvCallMapGpaPages', '文档推断'),
 0x04C: ('HvCallUnmapGpaPages', '文档推断'),
 0x04D: ('HvCallCreatePort', '文档推断'),
 0x04E: ('HvCallCreateVp', '文档推断'),
 0x04F: ('HvCallDeleteVp', '文档推断'),
 0x050: ('HvCallGetVpRegisters', '文档推断'),
 0x051: ('HvCallSetVpRegisters', '文档推断'),
 0x055: ('疑似 HvCallConnectPort', '疑似'),
 0x056: ('疑似 HvCallDeletePort', '疑似'),
 0x05C: ('HvCallPostMessage（VMBus 通道消息）', '文档推断'),
 0x05D: ('HvCallSignalEvent（VMBus 事件）', '文档推断'),
 0x05E: ('HvCallPostMessageDirect', '文档推断'),
 0x05F: ('HvCallSignalEventDirect', '文档推断'),
 0x06C: ('疑似 HvCallMapVpStateBuffer', '疑似'),
 0x06D: ('疑似 HvCallMapVpStateBufferLarge', '疑似'),
 0x06E: ('疑似 HvCallUnmapVpStateBuffer', '疑似'),
 0x07E: ('HvCallRetargetDeviceInterrupt', '文档推断'),
 0x082: ('疑似 HvCallMapDeviceInterrupt', '疑似'),
 0x083: ('疑似 HvCallUnmapDeviceInterrupt', '疑似'),
 0x099: ('疑似 HvCallTranslateVirtualAddressEx', '疑似'),
 0x114: ('疑似（L2 快速调用白名单成员，能力位 0x2000000000）', '疑似'),
}

def fn(rva):
    return 'FUN_%016x' % (BASE + rva)

def hc_rows():
    data = open(BIN, 'rb').read()
    base = 0x2000
    rows = []
    for i in range(0x132):
        off = base + i * 0x18
        h = struct.unpack_from('<Q', data, off)[0]
        hrva = h - BASE
        insz = struct.unpack_from('<H', data, off + 0xC)[0]
        rep = struct.unpack_from('<H', data, off + 0xE)[0]
        w14 = struct.unpack_from('<H', data, off + 0x14)[0]
        if hrva == DEFAULT:
            continue
        name, _ = NAMES.get(i, ('未确认（表项 #0x%03X）' % i, 0))
        ev = '表 .rdata RVA 0x2000+%03X*0x18 槽→%s；in=%d rep=%d stats=%d；分发器 FUN_fffff80000220a20（控制字&0x3fff，界0x132）' % (
            i, fn(hrva), insz, rep, w14)
        path = 'guest 在 VMMCALL（hypercall page）中发控制字 code=0x%03X' % i
        rows.append((i, fn(hrva), name, path, ev))
    return rows

H = hc_rows()

L = []
A = L.append

A('# hvax64.exe 赏金入口清单（MSRC-WS2025-HVHost，build 26100.34029）')
A('')
A('> 生成时间：2026-12-10。目标：`hvax64.exe`（1,990,024 字节，ImageBase `0xFFFFF80000000000`，AMD SVM 实现，无公开符号）。')
A('> 工具：Ghidra 12.1.4 headless（项目 HVEntry，全函数自动分析）+ PE 头/重定位/原始字节辅助扫描。')
A('> 所有地址均为 Ghidra 加载基址 `0xFFFFF80000000000` 下的 VA。')
A('')
A('## 入口模型判定')
A('')
A('本二进制是 **hypervisor 本体（-2 层）**，不是 Windows 驱动：无 DriverEntry/IRP/IOCTL，无 VMBus 回调注册，')
A('导出表仅 2 个数据符号（hvloader 读取）。真实入口由 **AMD SVM VM-exit（VMCB exit code）** 和 **hypercall（VMMCALL, 控制字 code）** 决定：')
A('')
A('- **VM-exit 分发链**：`FUN_fffff80000395000`（生产 VP 循环：VMLOAD→VMRUN→VMSAVE→STGI）→ `FUN_fffff8000020ec10`（主 exit 分发器）→ `FUN_fffff800002228dc`（次级 exit 分发器，exit 0x00–0x5F/0x61–0x8E/0x400–0x403）。')
A('- **Hypercall 分发**：exit 0x81（VMMCALL）→ `FUN_fffff800002208cc` → `FUN_fffff80000220a20` → **静态 hypercall 表 `.rdata RVA 0x2000`，306 槽 × 0x18 字节，按 `控制字 & 0x3FFF` 索引（上界 0x132），221 个实现项**（未实现槽统一指向默认拒绝函数 `FUN_fffff80000245480`）。')
A('- **快速路径**（第二条 VMRUN 循环）：`FUN_fffff800002bf540` → `FUN_fffff80000338bcc` → `FUN_fffff80000394840`（VMRUN 循环，exit 0x60 快速重入）→ `FUN_fffff80000336050`（快速分发：0x81/0x61/0x52/0x5E）→ 非自身调用走 `FUN_fffff8000025b33c`（内联处理 guest flush 族码 0x2/0x3/0x10/0xFE）。')
A('- VMRUN 指令在镜像内编码为保留字节 `0F 01 D8`（hvloader 加载时打补丁），Ghidra 已按 `vmrun()` 正确反编译。')
A('- 赏金档位约定：本清单按**可达最高档**填写——handler 解析完全 guest 控制的输入，位于 -2 层（宿主本体），任何内存破坏即 guest→宿主任意代码执行线 **$250K**（嵌套入口逃逸目标若阶段 2 证明仅到 L1 宿主则记 $150K）；若后续证明仅信息泄露记 $25K、仅非瞬时 DoS 记 $15K。')
A('')
A('## 入口清单')
A('')
A('### A. 分发层（回调/分发函数）')
A('')
A('| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |')
A('|---|---|---|---|---|---|---|')
n = 0
def row(name, addr, typ, path, tier, ev):
    global n
    n += 1
    A('| %d | `%s` | %s | %s | %s | %s | %s |' % (n, addr, name, typ, path, tier, ev))

row('VP 生产运行循环（VMRUN 循环 + exit 分发入口）', 'FUN_fffff80000395000', '分发/循环',
    'guest 任意导致 VM-exit 的操作最终回到此循环', '$250K（潜在）',
    '反编译 work/dec/FUN_…395000….c：vmload/vmrun/vmsave 后调 FUN_fffff8000020ec10；xref 自 FUN_fffff8000020ec10 内 0x395415')
row('主 VM-exit 分发器（0x403/0x7C/0x60/0x81/0x78/0x64/0x7B，其余→次级分发器）', 'FUN_fffff8000020ec10', '分发',
    '所有 VM-exit（除快速路径处理的 0x60/0x81自身/0x61/0x52/0x5E）', '$250K（潜在）',
    '反编译：读 VMCB副本+0x70 exit code，分支 0x403/0x7c/0x60/0x78/0x64(=100)/0x7b/0x81，else→FUN_fffff800002228dc')
row('次级 VM-exit 分发器（CR/DR/异常/指令类 exit 0x00–0x8E、0x400–0x403）', 'FUN_fffff800002228dc', '分发',
    '主分发器 else 分支的各类 guest 指令 exit', '$250K（潜在）',
    '反编译：分支 0x61/0x62/0x63/0x65/0x66–0x6D/0x6E/0x6F/0x70/0x71/0x72/0x73/0x74/0x75/0x76/0x77/0x79/0x7A/0x7D/0x7F/0x80/0x82/0x83/0x84/0x85/0x86/0x87/0x88/0x89/0x8A/0x8B/0x8D/0x8E/0xA0/0xA1/0x400/0x401/0x402/0xF0000000/0xFFFFFFFF')
row('VM-exit 快速分发器（VMRUN 循环内联：0x81/0x61/0x52/0x5E）', 'FUN_fffff80000336050', '分发',
    '快速循环中 guest 的 VMMCALL/NMI/#MC 等 exit', '$250K（潜在）',
    '反编译 work/dec：exit 0x81 且 exitinfo1≠0x8000→FUN_fffff8000025b33c；0x52→FUN_fffff8000024d400；0x5E→FUN_fffff8000024beb8；默认置标志返回 0x1001 交主循环')
row('快速 VMRUN 循环（exit 0x60 INTR 快速重入 + 快速分发）', 'FUN_fffff80000394840', '分发/循环',
    '快速路径下的 guest 执行', '$250K（潜在）',
    '反编译：clgi/vmload/vmrun/vmsave/stgi；exit≠0x60→FUN_fffff80000336050；调用者 FUN_fffff80000338bcc（xref 0x338c42）')
row('快速循环宿主入口（调度→快速 VMRUN 循环）', 'FUN_fffff800002bf540', '分发',
    '同上', '$250K（潜在）',
    '反编译：调 FUN_fffff80000338bcc（0x2bf56e）')
row('Hypercall 出口包装（exit 0x81 → hypercall 分发）', 'FUN_fffff800002208cc', '分发',
    'guest VMMCALL（exit 0x81）', '$250K（潜在）',
    '反编译：调 FUN_fffff80000220a20（0x220a72/0x220a7d）或 FUN_fffff80000244374')
row('Hypercall 主分发器（索引静态表）', 'FUN_fffff80000220a20', '分发/命令码',
    'guest VMMCALL 控制字 code ∈ [0,0x132)', '$250K（潜在）',
    '反编译：`PTR_FUN_fffff80000002000 + (控制字&0x3fff)*3`；界检查 <0x132；能力位校验（分区+0x6090）；慢路径 FUN_fffff80000221414 / 快路径 FUN_fffff8000021d330；未知码→状态 7')
row('Hypercall 慢路径执行器（映射输入/输出页并调用 handler）', 'FUN_fffff80000221414', '分发',
    '慢 hypercall（非 fast 位）', '$250K（潜在）',
    '反编译 FUN_220a20 @0x221414 调用；默认 handler FUN_fffff8000029d670')
row('Hypercall 快路径执行器（寄存器传参直调 handler）', 'FUN_fffff8000021d330', '分发',
    'fast 位 hypercall（bit16）', '$250K（潜在）',
    '反编译 FUN_220a20 @0x221d33 附近调用')
row('内部 VMMCALL 处理器（快速循环路径：guest flush 族 + 拒绝其它）', 'FUN_fffff8000025b33c', '命令码',
    'guest VMMCALL（快速循环路径）：码 0x2/0x3（TLB flush，rep 解析）内联，0x10 空实现，0xFE 内部，0x8015→FUN_fffff800003234a4；其余→状态2', '$250K（潜在）',
    '反编译 work/dec/FUN_…25b33c….c；调用方 FUN_fffff80000336050 @0x3360ae')

A('')
A('### B. VM-exit 层（VMCB exit code → 处理函数）')
A('')
A('| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |')
A('|---|---|---|---|---|---|---|')

def xrow(code, name, addr, ev, tier='$250K（潜在）', path='guest 执行对应指令/事件触发 VM-exit'):
    global n
    n += 1
    A('| %d | `%s` | %s（exit %s） | 命令码（VMCB exit） | %s | %s | %s |' % (n, addr, name, code, path, tier, ev))

xrow('0x00–0x0F', '读 CR0–CR15 拦截处理', 'FUN_fffff800002288d8', 'FUN_2228dc：exit<0x20→此函数（0xf5 字节）；AMD exit 码表', path='guest 读 CRx（被 CR 拦截位命中）')
xrow('0x10–0x1F', '写 CR0–CR15 拦截处理', 'FUN_fffff800002288d8', '同上分支', path='guest 写 CRx')
xrow('0x20–0x2F', '读 DR0–DR15 拦截处理', 'FUN_fffff80000229264', 'FUN_2228dc：0x20≤exit<0x30，校验 VMCB+4 拦截位图（bit=exit+0xE0）', path='guest 读 DRx')
xrow('0x30–0x3F', '写 DR0–DR15 拦截处理', 'FUN_fffff80000229264', 'FUN_2228dc：0x30≤exit<0x40，校验 VMCB+6 位图', path='guest 写 DRx')
xrow('0x40–0x5F', '异常/NMI exit（vector=code-0x40）', 'FUN_fffff80000354a84', 'FUN_2228dc：0x40≤exit<0x60→FUN_fffff80000354a84（0x431 字节）', path='guest 内异常（#DB/#BP/#GP/#SS/#UD/#PF 等）或 NMI')
xrow('0x52', '#MC 机器检查快速处理', 'FUN_fffff8000024d400', 'FUN_336050：exit==0x52→FUN_fffff8000024d400（0x53 字节）后重入', path='guest 触发 #MC exit（快速路径）')
xrow('0x5E', '合成停机 exit（快速路径）', 'FUN_fffff8000024beb8', 'FUN_336050：exit==0x5E→FUN_fffff8000024beb8（0x45c 字节，noreturn）', path='宿主/合成事件（guest 不可直接构造 exit 码）', tier='排除（exit 码由 hypervisor 合成，guest 无法构造；列此备查）')
xrow('0x60', 'INTR 外部中断窗口 exit', 'FUN_fffff8000021fcd0 / FUN_fffff800002188d0', 'FUN_20ec10：==0x60→FUN_fffff8000021fcd0（取注入向量）/FUN_fffff800002188d0（0x3f1 字节）；VMRUN 循环内 0x60 直接快速重入（FUN_394840）', path='外部中断到达（guest 运行期间）')
xrow('0x61', 'NMI exit', 'FUN_fffff800002228dc（直通）/ FUN_fffff80000336050', 'FUN_2228dc：0x61→直接 return；FUN_336050：0x61→重入（GIF 下投递）', path='NMI 到达')
xrow('0x62', 'SMI exit', 'FUN_fffff800002228dc', 'FUN_2228dc：0x62→置 0x21 重入', path='SMI（系统侧）', tier='排除（系统管理事件，非 guest 可控数据面）')
xrow('0x63', 'INIT exit', 'FUN_fffff800002d87b8', 'FUN_2228dc：0x63(=99)→FUN_fffff800002d87b8（0x1f 字节）', path='INIT IPI 到达 guest VP')
xrow('0x65', 'CR0 选择写 trap', 'FUN_fffff800002288d8', 'FUN_2228dc：0x65→LAB_23389→FUN_fffff800002288d8', path='guest 写 CR0（trap 配置时）')
xrow('0x66–0x6D', 'IDTR/GDTR/LDTR/TR 读写', 'FUN_fffff80000228fd0', 'FUN_2228dc：0x66–0x6D→FUN_fffff80000228fd0（0x86 字节，子码映射 5/7/9/11/4/6/8/10）', path='guest 访问描述符表寄存器')
xrow('0x6E', 'RDTSC exit', 'FUN_fffff800002d6de8', 'FUN_2228dc：0x6E→FUN_fffff800002d6de8（0x293 字节，TSC 缩放）或拦截转发', path='guest 执行 RDTSC（被拦截位命中）')
xrow('0x6F', 'RDPMC exit', 'FUN_fffff800002d6afc', 'FUN_2228dc：0x6F→FUN_fffff800002d6afc（0x165 字节）', path='guest 执行 RDPMC')
xrow('0x70/0x71', 'PUSHF/POPF exit', 'FUN_fffff800002d50bc', 'FUN_2228dc：0x70/0x71→默认路径 FUN_fffff800002d50bc（0xb7 字节）或 BUGCHECK 路径 FUN_fffff8000024b394', path='guest 执行 PUSHF/POPF（拦截配置时）')
xrow('0x72', 'CPUID exit → CPUID 模拟分发', 'FUN_fffff80000224a94', 'FUN_2228dc：0x72→FUN_fffff80000224a94→FUN_fffff80000223b48→FUN_fffff80000222464；详见 D 层', path='guest 执行 CPUID（所有叶）')
xrow('0x73', 'RSM exit', 'FUN_fffff80000228fd0', 'FUN_2228dc：0x73→FUN_228fd0(·,0x14)', path='guest 执行 RSM（SMM）', tier='排除（guest 无 SMM 上下文，正常配置下不可达；列此备查）')
xrow('0x74', 'IRET exit', 'FUN_fffff800002d87e0', 'FUN_2228dc：0x74→FUN_fffff800002d87e0（0x7e 字节）', path='guest 执行 IRET（拦截位 0x100000）')
xrow('0x75', 'INTn 软中断 exit', 'FUN_fffff800002df454 / FUN_fffff800002c7c8c / FUN_fffff800002d8994', 'FUN_2228dc：0x75→取 imm8 向量→事件注入路径（FUN_fffff800002df454 0x80/FUN_fffff800002c7c8c 0x7c/FUN_fffff800002d8994 0x29）', path='guest 执行 INT n')
xrow('0x76', 'INVD exit', 'FUN_fffff800002d9478', 'FUN_2228dc：0x76→FUN_fffff800002d9478（0xd3 字节）', path='guest 执行 INVD')
xrow('0x77', 'PAUSE exit', 'FUN_fffff800002228dc 内联', 'FUN_2228dc：0x77→RIP 前进+统计（0x56），拦截位 0x800000 时转发 FUN_fffff800002443d8', path='guest 执行 PAUSE（PAUSE 循环拦截配置时）')
xrow('0x78', 'HLT exit', 'FUN_fffff80000220594', 'FUN_20ec10：0x78→FUN_fffff80000220594（0x185 字节）；嵌套拦截位 0x1000000 时→FUN_fffff800002443d8 转发', path='guest 执行 HLT')
xrow('0x79', 'INVLPG exit（嵌套）', 'FUN_fffff800002d69ac', 'FUN_2228dc：0x79→嵌套拦截位 0x2000000 校验→FUN_fffff800002d69ac（0x96 字节）', path='guest/L2 执行 INVLPG')
xrow('0x7A', 'INVLPGA exit', 'FUN_fffff8000037f35c', 'FUN_2228dc：0x7A→FUN_fffff8000037f35c（0x17d 字节，带 ASID）', path='guest 执行 INVLPGA')
xrow('0x7B', 'IOIO 端口 exit → 端口分发', 'FUN_fffff8000023c468 + FUN_fffff8000022a7f4', 'FUN_20ec10：0x7B→解码 exitinfo1（端口/方向/串）→FUN_fffff8000022a7f4（0x17f 字节）→端口处理器；未处理→FUN_fffff800002443d8 转发根分区', path='guest 执行 IN/OUT（IOPM 命中）', tier='$250K（潜在）')
xrow('0x7C', 'RDMSR/WRMSR exit → MSR 分发', 'FUN_fffff800002da424 / FUN_fffff8000021f0e0→FUN_fffff800002db10c', 'FUN_20ec10：0x7C 内联预处理（0x40000000 段判断）→读 FUN_fffff800002da424（0xcde）/写 FUN_fffff8000021f0e0（0xa8）→FUN_fffff800002db10c（0xd50）；失败→FUN_fffff800002443d8 转发；详见 C 层', path='guest 执行 RDMSR/WRMSR（含 0x40000000 段合成 MSR）')
xrow('0x7D', '任务切换 exit', 'FUN_fffff800002dcae4', 'FUN_2228dc：0x7D→FUN_fffff800002dcae4（反编译引用；拦截位 0x20000000 时转发）', path='guest 任务切换（含 TSS 机制）')
xrow('0x7F', 'Shutdown exit', 'FUN_fffff8000037bd1c / FUN_fffff800002d7084', 'FUN_2228dc：0x7F→嵌套 FUN_fffff8000037bd1c（0x38）/常规 FUN_fffff800002d7084（0x8e）', path='guest 触发三重故障/shutdown')
xrow('0x80', 'VMRUN exit（L1 运行 L2）⭐嵌套虚拟化', 'FUN_fffff8000037fb2c', 'FUN_2228dc：0x80→FUN_fffff8000037fb2c（0x315 字节，嵌套 SVM 进入）', path='L1 guest（宿主模式）执行 VMRUN 启动 L2 guest', tier='$250K（潜在；若阶段2证明仅 L1 宿主暴露则 $150K）')
xrow('0x82/0x83', 'VMLOAD/VMSAVE exit（L2）', 'FUN_fffff8000037fe48', 'FUN_2228dc：0x82/0x83→FUN_fffff8000037fe48（0x2df）', path='L1/L2 执行 VMLOAD/VMSAVE', tier='$250K（潜在）')
xrow('0x84/0x85', 'STGI/CLGI exit（L2）', 'FUN_fffff8000037fa18 / FUN_fffff8000037f248', 'FUN_2228dc：0x84→FUN_fffff8000037fa18（0x10b）、0x85→FUN_fffff8000037f248（0x10d）', path='L1/L2 执行 STGI/CLGI', tier='$250K（潜在）')
xrow('0x86', 'SKINIT exit', 'FUN_fffff800002228dc 内联', 'FUN_2228dc：0x86→注入异常（-0xEAC=6，#UD 族）', path='guest 执行 SKINIT', tier='$15K（潜在；处理为注入，判定疑似的攻击面小）')
xrow('0x87', 'RDTSCP exit', 'FUN_fffff800002d6de8（变体）', 'FUN_2228dc：0x87→同 RDTSC 路径（参数 1）或拦截转发（0x13）', path='guest 执行 RDTSCP')
xrow('0x88', 'ICEBP/INT1 exit', 'FUN_fffff800002228dc 内联', 'FUN_2228dc：0x88→FUN_228fd0(·,7)（异常注入路径）', path='guest 执行 ICEBP')
xrow('0x89', 'WBINVD exit', 'FUN_fffff800002d9478', 'FUN_2228dc：0x89→同 INVD 处理或拦截转发', path='guest 执行 WBINVD')
xrow('0x8A/0x8B', 'MONITOR/MWAIT exit', 'FUN_fffff800002228dc 内联', 'FUN_2228dc：拦截位（+0x10）0x400/0x800 命中→FUN_fffff800002443d8 转发根分区；否则注入 #UD', path='guest 执行 MONITOR/MWAIT')
xrow('0x8D', 'XSETBV exit', 'FUN_fffff800002d711c', 'FUN_2228dc：0x8D→FUN_fffff800002d711c（0x19b 字节）；嵌套拦截 0x2000 时转发', path='guest 执行 XSETBV（写 XCR0）')
xrow('0x8E', 'RDPRU exit', 'FUN_fffff800002d6c68', 'FUN_2228dc：0x8E→FUN_fffff800002d6c68（0x176 字节）', path='guest 执行 RDPRU')
xrow('0x8F–0x9F / 0xA2–0x3FF', '未登记 exit 默认处理', 'FUN_fffff800002d50bc / FUN_fffff8000024b394', 'FUN_2228dc 默认→FUN_fffff800002d50bc（0xb7）或 BUGCHECK（FUN_fffff8000024b394）', path='guest 触发未登记 exit 码', tier='$15K（潜在 DoS/BUGCHECK 线）')
xrow('0xA0/0xA1', 'exit 0xA0/0xA1（疑似嵌套相关）', 'FUN_fffff8000037f4e0', 'FUN_2228dc：0xA0/0xA1→FUN_fffff8000037f4e0（0x531 字节，嵌套模块）；AMD 码表未定义，角色未确认', path='疑似 L1/L2 运行相关事件', tier='$250K（潜在）')
xrow('0x400', 'NPF 嵌套页错误 ⭐内存访问主入口', 'FUN_fffff80000354fec', 'FUN_2228dc：0x400→FUN_fffff80000354fec（0x271 字节，exitinfo1/2 传入）；0x354xxx 为 NP/异常模块（AVIC 同簇）', path='guest/L2 任一内存访问在 NPT 缺页/权限失败/被 GPA 拦截（含根分区注册的内存 intercept）')
xrow('0x401', 'AVIC 不完整 IPI exit', 'FUN_fffff80000354ebc', 'FUN_2228dc：0x401→FUN_fffff80000354ebc（0x126）', path='guest 通过 AVIC 发 IPI 未加速完成')
xrow('0x402', 'AVIC 未加速访问 exit', 'FUN_fffff80000355268', 'FUN_2228dc：0x402→FUN_fffff80000355268（0x25b）', path='guest 访问 AVIC APIC 后备页未加速区域')
xrow('0x403', 'VMGEXIT exit ⭐SEV-ES/SNP', 'FUN_fffff8000037c464', 'FUN_20ec10：0x403 且嵌套激活→FUN_fffff8000037c464（0x5e7 字节，GHCB 分发）；否则改写为 0x81 走 hypercall', path='SEV-ES/SNP guest 通过 GHCB 发 VMGEXIT 请求（ 密文 guest 场景）')
xrow('0xF0000000（info1=1）', '合成 exit（上下文切换/commit）', 'FUN_fffff800002e76d8', 'FUN_2228dc：→FUN_fffff800002e76d8（0x7c）', path='hypervisor 合成（guest 不可构造 exit 码）', tier='排除（合成 exit 码，非 guest 可控）')
xrow('0xFFFFFFFF', '合成重入标记', 'FUN_fffff800002228dc 内联', 'FUN_2228dc：→GIF/重入逻辑', path='hypervisor 合成', tier='排除（合成 exit 码）')

A('')
A('### C. Hypercall 层（VMMCALL 控制字命令码，221 个实现项）')
A('')
A('guest 通过 hypercall page 执行 VMMCALL，控制字（RCX）低 14 位为调用码。表：`.rdata RVA 0x2000`，306 槽 × 0x18B，')
A('未实现槽统一指向默认拒绝函数 `FUN_fffff80000245480`（2 段 ret，0x6 字节）。以下为全部 221 个实现项：')
A('')
A('| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |')
A('|---|---|---|---|---|---|---|')
for code, hva, name, path, ev in H:
    n += 1
    A('| %d | `%s` | %s | 命令码（hypercall 0x%03X） | %s | $250K（潜在） | %s |' % (n, hva, name, code, path, ev))

A('')
A('### D. 合成 MSR 层（exit 0x7C 的 0x40000000 段）')
A('')
A('| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |')
A('|---|---|---|---|---|---|---|')
n += 1
A('| %d | `FUN_fffff800002da424` | 合成/架构 MSR 读分发（RDMSR） | 命令码（MSR 索引） | guest RDMSR 任意 MSR，索引进 switch | $250K（潜在） | 反编译 0xcde 字节；处理索引集：IA32 {0x10,0x17,0x1B,0x3A,0x3B,0x48,0x49,0x8B,0x8C–0x8F,0xCE,0xE1,0xE7–0xE8,0xFE,0x102,0x10A,0x10B,0x122,0x123,0x174,0x175,0x176,0x179,0x17A,0x1A0,0x1C4–0x1C5,0x1D9,0x200–0x21F,0x250,0x258,0x259(位掩码0xff000301),0x277,0x2FF,0x329,0x345,0x480–0x490,0x492}；合成 {0x40000000–0x40000004,0x4000000F,0x40000010,0x40000020–0x40000023,0x40000040,0x40000073,0x400000F0,0x400000FF,0x40000106,0x40000107,0x40000108,0x4000010F,0x40000113,0x40000116,0x40000118,0x40000200} |' % n)
n += 1
A('| %d | `FUN_fffff800002db10c` | 合成/架构 MSR 写分发（WRMSR） | 命令码（MSR 索引） | guest WRMSR 任意 MSR | $250K（潜在） | 反编译 0xd50 字节（经 FUN_fffff8000021f0e0 包装）；处理索引集：合成 {0x40000000–0x40000004,0x4000000F,0x40000021,0x40000040,0x40000072,0x40000073,0x400000C2,0x400000FF,0x40000106,0x40000107,0x40000108,0x4000010F,0x40000113,0x40000116,0x40000118,0x40000200} + IA32 常规集（GUEST_OS_ID/HYPERCALL/SINT 类等） |' % n)
A('')
A('注：GUEST_OS_ID=0x40000000、HYPERCALL=0x40000001、VP_INDEX=0x40000002、RESET=0x40000003、VP_RUNTIME=0x40000004、TIME_REF_COUNT=0x40000020、REFERENCE_TSC=0x40000021、TSC_FREQ=0x40000022、APIC_FREQ=0x40000023、VP_ASSIST_PAGE=0x40000073 为 TLFS 文档名；其余（0x4000000F/0x40000010/0x40000040/0x400000F0/0x400000FF/0x40000106–0x40000118/0x40000200）名称未确认（含嵌套 SINT overlay 相关，见字符串 "Failed to update nested SINT overlay MSR"）。')
A('')
A('### E. CPUID 层（exit 0x72）')
A('')
A('| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |')
A('|---|---|---|---|---|---|---|')
n += 1
A('| %d | `FUN_fffff80000222464` | CPUID 叶分发（标准+扩展叶） | 命令码（CPUID 叶） | guest CPUID，EAX=叶号 | $25K（潜在；CPUID 面主要为信息泄露线，若存在内存破坏升级 $250K） | 反编译 0x380 字节：处理叶 {0x0,0x1,0x2,0x3,0x4,0x5,0x6,0x7(子叶),0x9,0xA,0xB,0xD(子叶),0x10,0x12,0x14,0x15,0x1A,0x1C,0x1D,0x1E,0x1F,0x20,0x80000000–0x80000008,0x8000000A,0x80000019–0x8000001C,0x8000001D,0x8000001E,0x80000026} |' % n)
n += 1
A('| %d | `FUN_fffff800002bc420` | hypervisor CPUID 叶（0x40000000 段，"Hv#1"） | 命令码（CPUID 叶） | guest CPUID EAX≥0x40000000 | $25K（潜在） | FUN_222464：叶≥0x40000000→此函数（0xc9 字节）；含写入签名 0x31237648（"Hv#1"）@0x2bc4b0 |' % n)
n += 1
A('| %d | `FUN_fffff80000223b48` / `FUN_fffff80000224a94` | CPUID exit 包装（含 VTL 重定向检查） | 回调/分发 | guest CPUID（exit 0x72） | $25K（潜在） | FUN_224a94（0x144）→FUN_223b48（0x169）→FUN_222464 |' % n)
A('')
A('### F. IOIO / 端口层（exit 0x7B）')
A('')
A('| # | 地址 | 名称/角色 | 入口类型 | guest 可达路径 | 赏金档位 | 证据 |')
A('|---|---|---|---|---|---|---|')
n += 1
A('| %d | `FUN_fffff8000022a7f4` | 端口 IO 分发（IN/OUT） | 命令码（I/O 端口） | guest IN/OUT 指令（IOPM 命中的端口） | $250K（潜在） | FUN_20ec10 @0x20a7f4 附近调用（0x17f 字节）；成功→RIP 前进，失败→FUN_fffff800002e61dc |' % n)
A('')
A('模拟 COM 调试口处理函数（需宿主调试控制台配置）见排除清单。')
A('')
A('## 排除清单')
A('')
A('| 入口 | 排除原因 | 官方条款 |')
A('|---|---|---|')
A('| 导出 `HvImageInfo`（RVA 0x52A0，序数1）、`SvmBootInfo`（RVA 0xAF150，序数2） | 数据符号（指向 .rdata 静态结构），hvloader/宿主侧读取，guest 无法触达 | 出范围第 2 条（需宿主侧） |')
A('| PE 入口点（AddressOfEntryPoint，hvloader 启动调用） | 宿主侧初始化路径，非 guest 输入面 | 出范围第 2 条 |')
A('| `.data` 自调用 VMMCALL thunk 模板（RVA 0x2A8C0–0x2A8F9：`mov eax,码; vmmcall; ret`，码 0x11/0x12 等） | hypervisor 自身内部调用模板（.data 为 RWX，运行期生成），guest 不经此路径 | 不跨 guest→host 边界 |')
A('| 模拟 COM 调试口 ops（`.data` RVA 0x230E0–0x23258 函数表 → `FUN_fffff8000032a8xx–0x32b7xx`；12 项 IN 桩表 RVA 0x23200 → `FUN_fffff8000026d000–0x26d0b0`，基础口 0x3F8/0x2F8/0x1000/0x2E8） | 需宿主配置 VM 调试控制台/COM 口才能注册为 guest 可见 | 第 8 条（需宿主管理员改配置） |')
A('| 合成 exit 码 0x5E/0xF0000000/0xFFFFFFFF 的专用处理 | exit 码由 hypervisor 自身写入，guest 无法构造 | 不跨 guest→host 边界 |')
A('| exit 0x62 SMI、0x73 RSM 处理 | SMI/SMM 为系统侧事件，标准 guest 配置不可达 | 第 7 条（传统 VM 场景不可触发） |')
A('| `.rdata` RVA 0x5A50–0x5D50（97 项指向 .rdata 的表）与 0x53A8–0x53F0 | 指向数据结构（非代码）的静态表，角色未确认，无直接 guest 输入面 | ——（备查项，未确认） |')
A('')
A('## 完整性声明')
A('')
A('- **函数总数**：5,219（Ghidra 全自动分析，无符号；文件清单 `work/functions.txt`）。')
A('- **已覆盖入口层**：')
A('  - 分发函数：11 个（A 层，全列）。')
A('  - VM-exit 命令码：VMCB exit code 处理路径 47 行（B 层，全列，含 0x400 NPF/0x401/0x402 AVIC/0x403 VMGEXIT/嵌套 0x80–0x85；含 2 行排除备查）。')
A('  - Hypercall 命令码：表 306 槽全部 dump，**221 个实现项全列**（C 层；85 个未实现槽=默认拒绝，不构成入口）。')
A('  - MSR 命令码：RDMSR/WRMSR 2 个分发函数 + 各自处理的 MSR 索引集合（D 层）。')
A('  - CPUID 命令码：全部叶（标准/扩展/hypervisor 段）（E 层）。')
A('  - IOIO：端口分发入口（F 层）；模拟 COM 口 ops 已列出并排除。')
A('  - 导出：2 个（全部，均排除）。')
A('  - 反序列化入口：未发现 guest 可达的独立 "RestoreFromBuffer" 类入口——hypervisor 的状态保存/恢复（VP state、SINT overlay、镜像类）经根分区 hypercall 界面进入，已含于 C 层（0x6C–0x6E 等）；字符串证据 "Failed to map hypercall buffer"/"Mirror hypercall failure" 所指路径均在 hypercall 界面内。')
A('- **未覆盖部分及原因**：')
A('  - 221 个 hypercall 实现项中，仅 ~40 个给出名称/角色推断（依据 TLFS/hvhdk 公开调用码 + 表内输入尺寸互证），其余以「未确认（表项 #0xNN）」+ handler 地址给出——无符号且无名称字符串，不做无据猜测。')
A('  - MSR 索引未逐个展开为表行（以覆盖集合形式给出；逐 MSR 展开属字段级枚举，按任务约定留给阶段 2）。')
A('  - `FUN_fffff8000025b33c` 快速路径（guest flush 族内联）的确切启用条件（何种分区/VP 走快速 VMRUN 循环）未确认，标「疑似」。')
A('  - exit 0xA0/0xA1 处理函数 `FUN_fffff8000037f4e0` 的语义未确认（嵌套模块内）。')
A('  - host 侧初始化/调度/统计函数（约 4,900 个）未逐个列出——它们不构成 guest→host 输入面。')
A('- **符号**：无（微软不发布 hypervisor 符号；镜像内仅 `hvax64.pdb` 路径字符串，无 PDB 可用）。所有名称均为推断（FUN_ 地址名 + 角色注记），疑义项已标注。')
A('- **方法备查**：中间产物均在 `work\\`：函数清单、指针表/重定位扫描、立即数扫描（imms.txt）、hypercall 表 dump（hctable.txt/hcrows.md）、关键函数反编译（work/dec/）。')

open(OUT, 'w', encoding='utf-8').write('\n'.join(L) + '\n')
print('rows=%d -> %s' % (n, OUT))
