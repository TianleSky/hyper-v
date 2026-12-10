
ulonglong FUN_fffff80000336050(void)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  ushort uVar4;
  ulonglong local_res8;
  
  lVar1 = *(longlong *)((longlong)ExceptionList + 0x2e940);
  plVar2 = *(longlong **)(lVar1 + 0x10);
  local_res8 = *(ulonglong *)(plVar2[0x22] + 0x5f8);
  *(ulonglong *)(lVar1 + 0x40) = local_res8;
  lVar3 = *(longlong *)(plVar2[0x22] + 0x70);
  if (lVar3 == 0x81) {
    if (*(longlong *)(lVar1 + 0x48) != 0x8000) {
      FUN_fffff8000025b33c(lVar1);
      local_res8 = 0x79;
    }
    lVar3 = plVar2[0x22];
    if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
      *(longlong *)(lVar3 + 0x578) = *(longlong *)(lVar3 + 0x578) + 3;
    }
    else {
      *(undefined8 *)(lVar3 + 0x578) = *(undefined8 *)(lVar3 + 200);
    }
    if (*plVar2 != 0) {
      FUN_fffff800003395e0(ExceptionList);
    }
    goto LAB_fffff80000336133;
  }
  if (lVar3 == 0x61) {
LAB_fffff80000336103:
    uVar4 = 0x79;
  }
  else {
    if (lVar3 == 0x52) {
      FUN_fffff8000024d400();
      goto LAB_fffff80000336103;
    }
    if (lVar3 == 0x5e) {
                    /* WARNING: Subroutine does not return */
      FUN_fffff8000024beb8(0);
    }
    *(byte *)(lVar1 + 0x3b) = *(byte *)(lVar1 + 0x3b) | 1;
    uVar4 = 0x1001;
  }
  local_res8 = (ulonglong)uVar4;
LAB_fffff80000336133:
  *(undefined8 *)(plVar2[0x22] + 0x5f8) = *(undefined8 *)(lVar1 + 0x40);
  return local_res8;
}

