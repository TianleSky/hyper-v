
void FUN_fffff8000025b33c(longlong param_1)

{
  ulonglong uVar1;
  code *pcVar2;
  char cVar3;
  longlong lVar4;
  ulonglong uVar5;
  uint uVar6;
  ulonglong uVar7;
  undefined2 uVar8;
  longlong local_res8;
  uint uStackX_14;
  
  uVar1 = *(ulonglong *)(param_1 + 0x48);
  uVar5 = 0;
  local_res8 = 0;
  uVar6 = (uint)uVar1;
  if (((((uVar6 >> 0x10 & 1) != 0) || ((int)uVar6 < 0)) || ((uVar1 & 0x40004000) != 0)) ||
     ((*(ulonglong *)(param_1 + 0x50) & 0xfff) != 0)) {
    uVar8 = 3;
    goto LAB_fffff8000025b47e;
  }
  lVar4 = FUN_fffff8000023e59c(*(ulonglong *)(param_1 + 0x50) >> 0xc,6);
  if ((uVar1 & 0x8000) == 0) {
    uVar6 = uVar6 & 0x3fff;
    uVar8 = 2;
    if (uVar6 == 2) {
      FUN_fffff80000332348(1,0,0);
    }
    else if (uVar6 == 3) {
      uStackX_14 = (uint)(uVar1 >> 0x20);
      uVar6 = (uStackX_14 & 0xfff) - (uStackX_14 >> 0x10 & 0xfff);
      uVar7 = ((ulonglong)(uStackX_14 >> 0x10) & 0xfff) * 8 + 0x18 + lVar4;
      cVar3 = FUN_fffff8000023e540(uVar6,uVar7,1);
      uVar1 = uVar5;
      if (cVar3 == '\0') {
        uVar5 = (ulonglong)uVar6;
        uVar1 = uVar7;
      }
      FUN_fffff80000332348(cVar3 != '\0',uVar5,uVar1);
      local_res8 = ((ulonglong)uStackX_14 & 0xfff) << 0x20;
    }
    else if (uVar6 != 10) {
      if (uVar6 != 0xfe) goto LAB_fffff8000025b469;
      FUN_fffff80000277328(lVar4,lVar4 + 0x14,*(undefined4 *)(lVar4 + 0x10));
    }
    uVar8 = 0;
  }
  else {
    if ((uVar6 & 0x3fff | 0x8000) == 0x8015) {
      FUN_fffff800003234a4(lVar4);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    uVar8 = 2;
  }
LAB_fffff8000025b469:
  if (lVar4 != 0) {
    FUN_fffff80000279048(lVar4);
  }
LAB_fffff8000025b47e:
  local_res8 = CONCAT62(local_res8._2_6_,uVar8);
  *(longlong *)(param_1 + 0x40) = local_res8;
  return;
}

