////////// DllRegisterServer @ 180006f84 (size=398) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl Vml::VmComDllModule<class VmDynMemModule,class Vml::VmDllModule<class
   VmDynMemModule> >::DllRegisterServer(void) __ptr64 */

long __thiscall
Vml::VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_>::DllRegisterServer
          (VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_> *this)

{
  int iVar1;
  ulong uVar2;
  HKEY__ *hKey;
  longlong lVar3;
  undefined **ppuVar4;
  wchar_t *pwVar5;
  char *pcVar6;
  undefined8 in_R9;
  void *unaff_retaddr;
  undefined1 auStackY_58 [32];
  wchar_t *in_stack_ffffffffffffffc8;
  undefined4 in_stack_ffffffffffffffd0;
  undefined4 in_stack_ffffffffffffffd4;
  HKEY local_28;
  HKEY__ *local_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_58;
  Details::CacheModulePath();
  ppuVar4 = &g_ObjectMap;
  do {
    if (*ppuVar4 == (undefined *)0x0) {
      return 0;
    }
    if ((code *)ppuVar4[4] != (code *)0x0) {
      local_20 = (HKEY__ *)0x0;
      hKey = (HKEY__ *)(*(code *)ppuVar4[4])();
      local_28 = (HKEY)0x0;
      pwVar5 = L"InprocHandler32";
      if (*(int *)((longlong)ppuVar4 + 0xc) == 0) {
        pwVar5 = L"InprocServer32";
      }
      local_20 = hKey;
      iVar1 = VmRegistryKey::Create
                        ((VmRegistryKey *)&local_28,hKey,(ushort *)pwVar5,(ulong)in_R9,
                         (ulong)in_stack_ffffffffffffffc8,
                         (_SECURITY_ATTRIBUTES *)
                         CONCAT44(in_stack_ffffffffffffffd4,in_stack_ffffffffffffffd0));
      if (iVar1 != 0) {
        lVar3 = -1;
        do {
          lVar3 = lVar3 + 1;
        } while (*(short *)((longlong)&Details::g_ModulePath + lVar3 * 2) != 0);
        pcVar6 = (char *)0x0;
        uVar2 = RegSetValueExW(local_28,(LPCWSTR)0x0,0,1,(BYTE *)&Details::g_ModulePath,
                               (int)lVar3 * 2 + 2);
        if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
          wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
        }
        in_stack_ffffffffffffffd0 = 10;
        in_stack_ffffffffffffffc8 = L"Free";
        in_R9 = 1;
        pcVar6 = (char *)0x0;
        uVar2 = RegSetValueExW(local_28,L"ThreadingModel",0,1,(BYTE *)L"Free",10);
        if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
          wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
        }
      }
      if (local_28 != (HKEY)0x0) {
        RegCloseKey(local_28);
        local_28 = (HKEY)0x0;
      }
      if (hKey != (HKEY__ *)0x0) {
        RegCloseKey(hKey);
      }
    }
    ppuVar4 = ppuVar4 + 6;
  } while( true );
}

