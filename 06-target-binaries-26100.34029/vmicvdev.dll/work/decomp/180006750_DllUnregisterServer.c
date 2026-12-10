
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: long __cdecl Vml::VmComDllModule<class ICVdevDeviceModule,class Vml::VmDllModule<class
   ICVdevDeviceModule> >::DllUnregisterServer(void) __ptr64 */

long __thiscall
Vml::VmComDllModule<ICVdevDeviceModule,Vml::VmDllModule<ICVdevDeviceModule>_>::DllUnregisterServer
          (VmComDllModule<ICVdevDeviceModule,Vml::VmDllModule<ICVdevDeviceModule>_> *this)

{
  undefined **ppuVar1;
  
  for (ppuVar1 = &g_ObjectMap; *ppuVar1 != (undefined *)0x0; ppuVar1 = ppuVar1 + 6) {
    if ((code *)ppuVar1[5] != (code *)0x0) {
      (*(code *)ppuVar1[5])();
    }
  }
  return 0;
}

