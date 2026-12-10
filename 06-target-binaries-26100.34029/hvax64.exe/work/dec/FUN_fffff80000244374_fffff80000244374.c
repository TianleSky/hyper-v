
void FUN_fffff80000244374(undefined4 *param_1)

{
  if ((*(byte *)(*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0xf0) + 0x14b8) + 8) + 0x10) &
      2) == 0) {
    *(undefined8 *)(param_1 + 5) = 6;
    *(undefined1 *)(param_1 + 4) = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *param_1 = 7;
  }
  else {
    *(undefined4 *)(*(longlong *)(param_1 + 0x50) + 0x278) = 0x54;
    FUN_fffff800002443d8(param_1,0x81,0,0);
  }
  return;
}

