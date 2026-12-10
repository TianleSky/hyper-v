
void FUN_fffff8000032aff0(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  
  *(undefined2 *)((longlong)param_2 + 0xc) = 0;
  cVar1 = FUN_fffff8000032a8b4(param_1,param_2,1,1,8);
  if (cVar1 != '\0') {
    DAT_fffff800000aa0c8 = *param_2 + 0x1084;
    DAT_fffff800000aa0d8 = *param_2 + 0x1004;
  }
  return;
}

