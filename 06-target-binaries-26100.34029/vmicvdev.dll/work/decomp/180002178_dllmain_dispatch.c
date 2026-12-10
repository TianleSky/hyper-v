
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x00018000223b) */
/* WARNING: Removing unreachable block (ram,0x0001800021cb) */
/* WARNING: Removing unreachable block (ram,0x00018000227d) */

ulonglong dllmain_dispatch(VmDllModule<ICVdevDeviceModule> *param_1,uint param_2,void *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if ((param_2 == 0) && (DAT_180048f90 < 1)) {
    uVar2 = 0;
  }
  else {
    if (param_2 - 1 < 2) {
      uVar2 = dllmain_crt_dispatch(param_1,param_2,(longlong)param_3);
      if ((int)uVar2 == 0) {
        return uVar2 & 0xffffffff;
      }
    }
    uVar1 = DllMain(param_1,(HINSTANCE__ *)(ulonglong)param_2,param_3);
    uVar2 = (ulonglong)uVar1;
    if ((param_2 == 1) && (uVar1 == 0)) {
      DllMain(param_1,(HINSTANCE__ *)0x0,param_3);
      dllmain_crt_dispatch(param_1,0,(longlong)param_3);
    }
    if ((param_2 == 0) || (param_2 == 3)) {
      uVar3 = dllmain_crt_dispatch(param_1,param_2,(longlong)param_3);
      uVar2 = uVar3 & 0xffffffff;
      if ((int)uVar3 != 0) {
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

