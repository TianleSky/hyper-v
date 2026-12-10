
void FUN_fffff8000033c8e4(longlong param_1)

{
  undefined8 uVar1;
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined8 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  uint uVar7;
  
  if ((DAT_fffff800000a3b50 != 2) || (*(longlong *)(param_1 + 0x58) == 0)) {
    uVar1 = *(undefined8 *)(param_1 + 0x29ea8);
    vmsave(uVar1);
    vmload(uVar1);
    vmrun(uVar1);
    vmsave(uVar1);
    uVar4 = rdtsc();
    uVar7 = (uint)((ulonglong)uVar4 >> 0x20);
    uVar5 = (undefined4)((ulonglong)uVar1 >> 0x20);
    lVar6 = 0x10;
    do {
      vmload(uVar1);
      vmrun(uVar1);
      vmsave(uVar1);
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
    uVar1 = rdtsc();
    stgi();
    auVar2._8_8_ = 0;
    auVar2._0_8_ = *(ulonglong *)(param_1 + 0x28);
    auVar3._8_8_ = 0;
    auVar3._0_8_ = (CONCAT44(uVar5,(int)uVar1) |
                   CONCAT44(uVar7,(int)((ulonglong)uVar1 >> 0x20)) << 0x20) -
                   (CONCAT44(uVar5,(int)uVar4) | (ulonglong)uVar7 << 0x20) >> 4;
    lVar6 = SUB168(auVar2 * auVar3,8) + 1;
    *(longlong *)(param_1 + 0x58) = lVar6;
    *(longlong *)(*(longlong *)(param_1 + 0x2e9c0) + 0x58) = lVar6;
  }
  return;
}

