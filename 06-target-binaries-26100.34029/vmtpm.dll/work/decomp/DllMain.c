// ===== DllMain @ 18000b144 (DllMain) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: int __cdecl Vml::VmDllModule<class VmTpmModule>::DllMain(struct HINSTANCE__ *
   __ptr64,unsigned long,void * __ptr64) __ptr64 */

int __thiscall
Vml::VmDllModule<VmTpmModule>::DllMain
          (VmDllModule<VmTpmModule> *this,HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  undefined *puVar1;
  undefined **ppuVar2;
  
  if (param_2 == 0) {
    if (param_3 == (void *)0x0) {
      ppuVar2 = &g_ObjectMap;
      puVar1 = g_ObjectMap;
      while (puVar1 != (undefined *)0x0) {
        if ((code *)ppuVar2[3] != (code *)0x0) {
          (*(code *)ppuVar2[3])();
        }
        ppuVar2 = ppuVar2 + 6;
        puVar1 = *ppuVar2;
      }
      VmModule<VmTpmModule>::Finalize((VmModule<VmTpmModule> *)this);
    }
  }
  else if (param_2 == 1) {
    AttachToProcess(this,param_1);
  }
  return 1;
}

