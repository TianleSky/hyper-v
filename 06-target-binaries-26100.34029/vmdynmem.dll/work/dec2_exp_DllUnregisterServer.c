////////// DllUnregisterServer @ 18000dad0 (size=5) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */

long __thiscall
Vml::VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_>::DllUnregisterServer
          (VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_> *this)

{
  undefined **ppuVar1;
  
  for (ppuVar1 = &g_ObjectMap; *ppuVar1 != (undefined *)0x0; ppuVar1 = ppuVar1 + 6) {
    if ((code *)ppuVar1[5] != (code *)0x0) {
      (*(code *)ppuVar1[5])();
    }
  }
  return 0;
}

