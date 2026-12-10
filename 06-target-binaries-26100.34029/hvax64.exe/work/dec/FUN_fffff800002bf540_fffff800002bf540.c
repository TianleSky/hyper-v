
void FUN_fffff800002bf540(longlong param_1,undefined8 param_2,uint *param_3)

{
  ushort uVar1;
  undefined1 auStack_b8 [32];
  undefined4 local_98;
  undefined1 *local_90;
  ushort local_88 [4];
  undefined8 local_80;
  undefined8 local_78;
  undefined1 local_68 [32];
  undefined8 *local_48;
  undefined4 local_40;
  undefined4 local_3c;
  ushort *local_38;
  undefined4 local_30;
  undefined4 local_2c;
  ulonglong local_28;
  
  local_28 = DAT_fffff800000235e0 ^ (ulonglong)auStack_b8;
  local_78 = FUN_fffff80000338bcc
                       (param_2,*(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x30));
  uVar1 = (ushort)local_78;
  if (((uVar1 != 0x75) &&
      (((0x1d < uVar1 || ((0x20000801U >> ((uint)local_78 & 0x1f) & 1) == 0)) && (uVar1 != 0x78))))
     && (5 < DAT_fffff800000232e8)) {
    local_3c = 0;
    local_48 = &local_80;
    local_2c = 0;
    local_38 = local_88;
    local_90 = local_68;
    local_98 = 4;
    local_40 = 8;
    local_30 = 2;
    local_88[0] = uVar1;
    local_80 = param_2;
    FUN_fffff80000200008(&DAT_fffff800000232e8,&DAT_fffff800000123b3);
  }
  if (param_3 != (uint *)0x0) {
    *param_3 = local_78._4_4_ & 0xfff;
  }
  FUN_fffff80000392900(local_28 ^ (ulonglong)auStack_b8);
  return;
}

