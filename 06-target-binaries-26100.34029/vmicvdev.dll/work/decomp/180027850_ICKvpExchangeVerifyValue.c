
/* bool __cdecl ICKvpExchangeVerifyValue(unsigned int,void const * __ptr64,unsigned int) */

bool __cdecl ICKvpExchangeVerifyValue(uint param_1,void *param_2,uint param_3)

{
  ulonglong uVar1;
  bool bVar2;
  
  if (0x800 < param_3) {
    return false;
  }
  if ((param_1 != 1) && (param_1 != 2)) {
    if (param_1 == 4) {
      bVar2 = param_3 == 4;
    }
    else {
      if (param_1 != 0xb) {
        return false;
      }
      bVar2 = param_3 == 8;
    }
    return bVar2;
  }
  uVar1 = ICKvpExchangeVerifySimpleString(param_2,param_3);
  return SUB81(uVar1,0);
}

