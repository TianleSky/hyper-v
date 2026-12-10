// ===== _UnregisterClass @ 180015170 (_UnregisterClass) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: static void __cdecl Vml::VmComObjectBase<class VTpmDevice,class
   Vml::VmComMultiInstanceObject<class VTpmDevice>,0>::_UnregisterClass(void) */

void __cdecl
Vml::VmComObjectBase<VTpmDevice,Vml::VmComMultiInstanceObject<VTpmDevice>,0>::_UnregisterClass(void)

{
  ulong uVar1;
  HRESULT HVar2;
  char *pcVar3;
  void *unaff_retaddr;
  undefined1 auStackY_78 [32];
  LPOLESTR local_48;
  HKEY local_40;
  HKEY local_38;
  HKEY local_30;
  HKEY local_28;
  HKEY local_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_78;
  local_38 = (HKEY)0x0;
  pcVar3 = (char *)0x0;
  uVar1 = RegOpenKeyExW((HKEY)0xffffffff80000002,L"SOFTWARE\\Classes",0,0xf003f,&local_38);
  if (uVar1 != 0) {
    if (uVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x129,pcVar3,2);
    }
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar3,uVar1);
  }
  local_30 = (HKEY)0x0;
  pcVar3 = (char *)0x0;
  uVar1 = RegOpenKeyExW(local_38,L"CLSID",0,0xf003f,&local_30);
  if (uVar1 != 0) {
    if (uVar1 == 2) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x129,pcVar3,2);
    }
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar3,uVar1);
  }
  local_48 = (LPCWSTR)0x0;
  HVar2 = StringFromCLSID((IID *)&VTPM_DEVICE_ID,&local_48);
  if (HVar2 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr(unaff_retaddr,0x69d,"onecore\\vm\\common/vml/VmCom.h",HVar2);
  }
  local_40 = (HKEY)0x0;
  pcVar3 = (char *)0x0;
  uVar1 = RegOpenKeyExW(local_30,local_48,0,0xf003f,&local_40);
  if (uVar1 == 0) {
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_40,L"InprocServer32",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_40,L"LocalServer32",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_40,L"ProgID",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_40,L"VersionIndependentProgID",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    local_20 = (HKEY)0x0;
    pcVar3 = (char *)0x0;
    uVar1 = RegOpenKeyExW(local_38,L"VTpmVdev.1",0,0xf003f,&local_20);
    if (uVar1 != 0) {
      if (uVar1 == 2) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x129,pcVar3,2);
      }
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_20,L"CLSID",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_38,L"VTpmVdev.1",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    local_28 = (HKEY)0x0;
    pcVar3 = (char *)0x0;
    uVar1 = RegOpenKeyExW(local_38,L"VTpmVdev",0,0xf003f,&local_28);
    if (uVar1 != 0) {
      if (uVar1 == 2) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x129,pcVar3,2);
      }
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_28,L"CurVer",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_38,L"VTpmVdev",0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    if (local_40 != (HKEY)0x0) {
      RegCloseKey(local_40);
      local_40 = (HKEY)0x0;
    }
    pcVar3 = (char *)0x0;
    uVar1 = RegDeleteKeyExW(local_30,local_48,0,0);
    if ((uVar1 != 2) && (uVar1 != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x2cb,pcVar3,uVar1);
    }
    if (local_28 != (HKEY)0x0) {
      RegCloseKey(local_28);
      local_28 = (HKEY)0x0;
    }
    if (local_20 != (HKEY)0x0) {
      RegCloseKey(local_20);
    }
  }
  else if (uVar1 != 2) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar3,uVar1);
  }
  if (local_40 != (HKEY)0x0) {
    RegCloseKey(local_40);
    local_40 = (HKEY)0x0;
  }
  if (local_30 != (HKEY)0x0) {
    RegCloseKey(local_30);
    local_30 = (HKEY)0x0;
  }
  if (local_38 != (HKEY)0x0) {
    RegCloseKey(local_38);
  }
  return;
}

