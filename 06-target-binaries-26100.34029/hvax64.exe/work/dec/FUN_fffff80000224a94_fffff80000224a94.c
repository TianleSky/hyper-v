
void FUN_fffff80000224a94(undefined4 *param_1)

{
  ulonglong *puVar1;
  longlong lVar2;
  char cVar3;
  short sVar4;
  ulonglong uVar5;
  ulonglong local_18;
  ulonglong uStack_10;
  
  local_18 = 0;
  uStack_10 = 0;
  sVar4 = FUN_fffff80000223b48
                    (param_1,*(undefined8 *)
                              (**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x5f8),
                     *(undefined8 *)(*(longlong *)(param_1 + 0x3b0) + 8),
                     *(undefined8 *)(param_1 + 0x70),
                     *(undefined8 *)(*(longlong *)(param_1 + 0xf0) + 0x1250),&local_18);
  if (sVar4 == 0) {
    *(ulonglong *)(**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x5f8) =
         local_18 & 0xffffffff;
    **(ulonglong **)(param_1 + 0x3b0) = local_18 & 0xffffffff;
    *(ulonglong *)(*(longlong *)(param_1 + 0x3b0) + 0x18) = local_18 >> 0x20;
    *(byte *)(param_1 + 0x3b6) = *(byte *)(param_1 + 0x3b6) | 0x80;
    *(ulonglong *)(*(longlong *)(param_1 + 0x3b0) + 8) = uStack_10 & 0xffffffff;
    *(ulonglong *)(*(longlong *)(param_1 + 0x3b0) + 0x10) = uStack_10 >> 0x20;
    if ((ulonglong)(*(uint *)(*(longlong *)(param_1 + 0x102) + 0x1a8) & 0xf) - 2 < 2) {
      *param_1 = 0x21;
    }
    else {
      lVar2 = **(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0);
      uVar5 = (ulonglong)*(byte *)(param_1 + 2) + *(longlong *)(lVar2 + 0x578);
      cVar3 = FUN_fffff8000021d1c0(param_1);
      if (cVar3 == '\0') {
        uVar5 = uVar5 & 0xffffffff;
      }
      *(ulonglong *)(lVar2 + 0x578) = uVar5;
      *param_1 = 0x21;
      puVar1 = (ulonglong *)(**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x68);
      *puVar1 = *puVar1 & 0xfffffffffffffffe;
    }
  }
  return;
}

