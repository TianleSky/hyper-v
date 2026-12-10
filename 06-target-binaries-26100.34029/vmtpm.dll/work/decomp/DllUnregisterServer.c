// ===== DllUnregisterServer @ 18000b344 (DllUnregisterServer) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: long __cdecl Vml::VmComDllModule<class VmTpmModule,class Vml::VmDllModule<class
   VmTpmModule> >::DllUnregisterServer(void) __ptr64 */

long __thiscall
Vml::VmComDllModule<VmTpmModule,Vml::VmDllModule<VmTpmModule>_>::DllUnregisterServer
          (VmComDllModule<VmTpmModule,Vml::VmDllModule<VmTpmModule>_> *this)

{
  undefined **ppuVar1;
  
  for (ppuVar1 = &g_ObjectMap; *ppuVar1 != (undefined *)0x0; ppuVar1 = ppuVar1 + 6) {
    if ((code *)ppuVar1[5] != (code *)0x0) {
      (*(code *)ppuVar1[5])();
    }
  }
  return 0;
}

