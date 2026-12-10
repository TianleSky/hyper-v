
undefined8
FUN_fffff80000223b48
          (undefined4 *param_1,int param_2,undefined4 param_3,undefined8 param_4,undefined8 param_5,
          longlong param_6)

{
  longlong lVar1;
  int iVar2;
  char cVar3;
  char cVar4;
  uint uVar5;
  longlong lVar6;
  ulonglong *puVar7;
  
  *(undefined4 *)(*(longlong *)(param_1 + 0x50) + 0x278) = 0x13;
  FUN_fffff80000222464
            (*(undefined8 *)(param_1 + 0x102),param_1,param_2,param_3,param_4,param_5,param_6);
  lVar6 = 0;
  if ((DAT_fffff800000785e0 != '\0') && ((char)DAT_fffff800000785c4 < '\0')) {
    FUN_fffff80000243c78
              (0x1d27,*(undefined8 *)
                       (**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x578),param_2,
               param_3,*(undefined8 *)
                        (*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x2538) + 8 +
                        (longlong)*(int *)(*(longlong *)(param_1 + 0x50) + 0x278) * 8));
  }
  if (*(char *)(param_1 + 0x58) != '\0') {
    return 0;
  }
  cVar3 = FUN_fffff8000023e6e8(param_1,param_2,param_3,param_6);
  if (param_2 + 0xbffffff3U < 0xffffff3) {
    uVar5 = 1 << (*(byte *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x14) & 0x1f);
    uVar5 = ~(uVar5 - 1 | uVar5) & *(uint *)(*(longlong *)(param_1 + 0x102) + 0x6654);
    iVar2 = 0;
    if (uVar5 != 0) {
      for (; (uVar5 >> iVar2 & 1) == 0; iVar2 = iVar2 + 1) {
      }
    }
    if ((uVar5 != 0) && (cVar4 = (char)iVar2, (char)iVar2 != -1)) goto LAB_fffff80000223c75;
  }
  cVar4 = '\0';
  if (cVar3 == '\0') {
    return 0;
  }
LAB_fffff80000223c75:
  *param_1 = 0x1e;
  *(char *)(param_1 + 4) = cVar4;
  puVar7 = (ulonglong *)(param_1 + 6);
  do {
    lVar1 = lVar6 * 4;
    lVar6 = lVar6 + 1;
    *puVar7 = (ulonglong)*(uint *)(param_6 + lVar1);
    puVar7 = puVar7 + 1;
  } while (lVar6 < 4);
  return 0x1018;
}

