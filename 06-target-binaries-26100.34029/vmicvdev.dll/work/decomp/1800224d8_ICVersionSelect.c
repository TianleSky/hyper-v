
/* bool __cdecl ICVersionSelect(unsigned short,struct _IC_VERSION const * __ptr64,unsigned
   short,struct _IC_VERSION const * __ptr64,struct _IC_VERSION & __ptr64,bool * __ptr64) */

bool __cdecl
ICVersionSelect(ushort param_1,_IC_VERSION *param_2,ushort param_3,_IC_VERSION *param_4,
               _IC_VERSION *param_5,bool *param_6)

{
  undefined4 uVar1;
  short sVar2;
  _IC_VERSION *p_Var3;
  ulonglong uVar4;
  bool bVar5;
  ushort uVar6;
  bool bVar7;
  
  bVar5 = false;
  sVar2 = 0;
  uVar6 = 0;
  *(undefined4 *)param_5 = 0;
  if (param_1 != 0) {
    do {
      if (param_3 != 0) {
        p_Var3 = param_4;
        uVar4 = (ulonglong)param_3;
        do {
          uVar1 = *(undefined4 *)(param_2 + (ulonglong)uVar6 * 4);
          if (((short)uVar1 == (short)*(undefined4 *)p_Var3) &&
             ((short)((uint)uVar1 >> 0x10) == (short)((uint)*(undefined4 *)p_Var3 >> 0x10))) {
            *(undefined4 *)param_5 = uVar1;
          }
          p_Var3 = p_Var3 + 4;
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < param_1);
    sVar2 = (short)*(undefined4 *)param_5;
  }
  bVar7 = true;
  if (param_6 != (bool *)0x0) {
    if ((param_1 == 0) || (*(short *)(param_2 + (ulonglong)param_1 * 4 + -4) != sVar2)) {
      bVar7 = false;
    }
    *param_6 = bVar7;
  }
  if (((short)*(undefined4 *)param_5 != 0) || ((short)((uint)*(undefined4 *)param_5 >> 0x10) != 0))
  {
    bVar5 = true;
  }
  return bVar5;
}

