
void FUN_fffff800002208cc(undefined4 *param_1)

{
  longlong *plVar1;
  bool bVar2;
  uint uVar3;
  char cVar4;
  undefined4 *local_28;
  undefined8 local_20;
  undefined8 uStack_18;
  undefined4 local_10;
  undefined4 local_c;
  
  *(undefined4 *)(*(longlong *)(param_1 + 0x50) + 0x278) = 7;
  if ((*(byte *)(*(longlong *)(param_1 + 0x102) + 0x1a8) & 0xf) == 3) {
    *(undefined1 *)(param_1 + 6) = 0;
LAB_fffff80000220958:
    local_10 = FUN_fffff8000023cee8(param_1);
    local_c = 0;
    local_20 = 0;
    uStack_18 = 0;
    local_28 = param_1;
    FUN_fffff80000220a20(param_1,0,local_10,&local_28);
  }
  else {
    uVar3 = *(uint *)(*(longlong *)(param_1 + 0x102) + 0x1a0) & 0x80;
    if (*(int *)(*(longlong *)(param_1 + 0xf0) + 0x1498) == 2) {
      *(undefined1 *)(param_1 + 6) = 1;
      if ((uVar3 == 0) &&
         (*(undefined8 *)(param_1 + 4) =
               *(undefined8 *)(*(longlong *)(*(longlong *)(param_1 + 0xf0) + 0x38) + 0x20),
         (param_1[4] & 1) != 0)) {
        bVar2 = true;
        goto LAB_fffff80000220926;
      }
    }
    else {
      bVar2 = false;
      *(undefined1 *)(param_1 + 6) = 0;
LAB_fffff80000220926:
      plVar1 = *(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0);
      if ((*(byte *)(plVar1 + 0x27) & 1) == 0) {
        cVar4 = '\0';
      }
      else {
        cVar4 = *(char *)(*plVar1 + 0x4cb);
      }
      if ((~(byte)plVar1[0x2a] & 1) == 0 && cVar4 == '\0') goto LAB_fffff80000220958;
      if (!bVar2) {
        if ((uVar3 != 0) && (*(char *)(*(longlong *)(param_1 + 0x102) + 0x6646) != '\0')) {
          FUN_fffff800002d4e18(param_1,0,0);
          return;
        }
        param_1[6] = 0;
        *(undefined8 *)(param_1 + 8) = 0;
        param_1[5] = 6;
        *(undefined1 *)(param_1 + 4) = 0;
        *param_1 = 7;
        return;
      }
    }
    FUN_fffff80000244374(param_1);
  }
  return;
}

