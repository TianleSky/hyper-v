
ulonglong ICKvpExchangeVerifySimpleString(short *param_1,uint param_2)

{
  uint uVar1;
  ulonglong uVar2;
  short *psVar3;
  
  uVar2 = (ulonglong)(param_2 - 2);
  if ((param_2 - 2 < 0x7ff) && ((param_2 & 1) == 0)) {
    uVar2 = 0;
    psVar3 = param_1;
    if (param_2 >> 1 != 1) {
      do {
        if (*psVar3 == 0) goto LAB_180027844;
        uVar1 = (int)uVar2 + 1;
        uVar2 = (ulonglong)uVar1;
        psVar3 = psVar3 + 1;
      } while (uVar1 < (param_2 >> 1) - 1);
    }
    return CONCAT71((int7)(uVar2 >> 8),param_1[uVar2] == 0);
  }
LAB_180027844:
  return uVar2 & 0xffffffffffffff00;
}

