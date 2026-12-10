
ulonglong FUN_fffff8000032a970(undefined8 param_1,longlong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = *param_2;
  if (lVar1 == 1) {
    *param_2 = 0x3f8;
  }
  else if (lVar1 == 2) {
    *param_2 = 0x2f8;
  }
  else {
    uVar2 = lVar1 - 3;
    if (uVar2 == 0) {
      *param_2 = 1000;
    }
    else {
      if (uVar2 != 1) {
        return uVar2 & 0xffffffffffffff00;
      }
      *param_2 = 0x2e8;
    }
  }
  *(undefined2 *)((longlong)param_2 + 0xc) = 0;
  uVar2 = FUN_fffff8000032a8b4(param_1,param_2,0,1,8);
  return uVar2;
}

