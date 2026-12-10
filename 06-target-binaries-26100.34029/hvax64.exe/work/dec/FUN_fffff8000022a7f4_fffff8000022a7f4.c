
ulonglong FUN_fffff8000022a7f4(longlong param_1,uint param_2,uint param_3,undefined1 *param_4)

{
  ulonglong uVar1;
  ushort uVar2;
  ulonglong uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  longlong lVar7;
  void *pvVar8;
  ulonglong uVar9;
  uint uVar10;
  
  uVar3 = 0;
  uVar9 = 0;
  if (*(int *)(*(longlong *)(param_1 + 0x3c0) + 0x1498) == 2) {
    lVar7 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x3c0) + 0x14b8) + 8);
    if ((*(uint *)(lVar7 + 0xc) & 0x8000000) == 0) {
      *param_4 = 0;
    }
    else {
      param_2 = param_2 & 0xffff;
      uVar10 = (param_3 & 0xff) + param_2;
      FUN_fffff80000221a4c();
      uVar1 = *(ulonglong *)(lVar7 + 0x40);
      uVar3 = uVar3 & 0xffffffff;
      while (uVar5 = (uint)uVar3, uVar5 < 3) {
        uVar6 = uVar5 * 0x8000;
        if ((param_2 <= uVar6 + 0x7fff) && ((uVar6 <= param_2 || (uVar6 <= uVar10)))) {
          uVar2 = FUN_fffff800002e7a30
                            (param_1,(ulonglong)(uVar5 << 0xc) + (uVar1 & 0xfffffffffffff000),1);
          pvVar8 = ExceptionList;
          uVar9 = (ulonglong)uVar2;
          if (uVar2 != 0) goto LAB_fffff8000022a94a;
          uVar4 = param_2;
          if (param_2 <= uVar6) {
            uVar4 = uVar6;
          }
          for (; (uVar4 < uVar10 && (uVar4 <= uVar6 + 0x7fff)); uVar4 = uVar4 + 1) {
            uVar3 = (ulonglong)(uVar4 + uVar5 * -0x8000);
            if ((*(byte *)((longlong)uVar3 >> 3) >> (uVar3 & 7) & 1) != 0) {
              *param_4 = 1;
              FUN_fffff80000240ad4(pvVar8,0,0);
              *(undefined1 *)((longlong)pvVar8 + 0x380) = 1;
              goto LAB_fffff8000022a94a;
            }
          }
          FUN_fffff80000240ad4(ExceptionList,0,0);
          *(undefined1 *)((longlong)pvVar8 + 0x380) = 1;
        }
        uVar3 = (ulonglong)(uVar5 + 1);
      }
      *param_4 = 0;
LAB_fffff8000022a94a:
      FUN_fffff80000223990(param_1);
    }
  }
  else {
    *param_4 = 0;
  }
  return uVar9 & 0xffff;
}

