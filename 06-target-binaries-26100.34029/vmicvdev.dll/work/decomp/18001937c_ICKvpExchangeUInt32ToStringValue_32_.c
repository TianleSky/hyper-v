
void `anonymous_namespace'::ICKvpExchangeUInt32ToStringValue<32>
               (short *param_1,int *param_2,undefined4 *param_3,undefined4 param_4)

{
  uint uVar1;
  longlong lVar2;
  
  _o__ultow_s(param_4,param_1,0x20,10);
  uVar1 = 0;
  if (param_1 != (short *)0x0) {
    lVar2 = 0x20;
    do {
      if (*param_1 == 0) break;
      param_1 = param_1 + 1;
      lVar2 = lVar2 + -1;
    } while (lVar2 != 0);
    if (lVar2 != 0) {
      uVar1 = -(uint)(lVar2 != 0) & (0x20 - (int)lVar2) * 2;
    }
  }
  *param_3 = 1;
  *param_2 = uVar1 + 2;
  return;
}

