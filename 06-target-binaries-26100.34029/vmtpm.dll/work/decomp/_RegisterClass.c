// ===== _RegisterClass @ 180014c60 (_RegisterClass) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: static struct HKEY__ * __ptr64 __cdecl Vml::VmComObjectBase<class VTpmDevice,class
   Vml::VmComMultiInstanceObject<class VTpmDevice>,0>::_RegisterClass(void) */

HKEY__ * __cdecl
Vml::VmComObjectBase<VTpmDevice,Vml::VmComMultiInstanceObject<VTpmDevice>,0>::_RegisterClass(void)

{
  HKEY pHVar1;
  ulong uVar2;
  HRESULT HVar3;
  int iVar4;
  DWORD cbData;
  longlong lVar5;
  char *pcVar6;
  ulong uVar7;
  void *unaff_retaddr;
  undefined1 auStackY_98 [32];
  ulong uVar8;
  LPOLESTR pOVar9;
  undefined4 in_stack_ffffffffffffff90;
  undefined4 uVar10;
  undefined4 in_stack_ffffffffffffff94;
  LPOLESTR local_68;
  HKEY local_60;
  HKEY local_58;
  HKEY local_50;
  HKEY local_48;
  HKEY local_40;
  HKEY local_38;
  HKEY local_30;
  HKEY local_28;
  HKEY local_20;
  ulonglong local_18;
  PHKEY phkResult;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_98;
  local_48 = (HKEY)0x0;
  pcVar6 = (char *)0x0;
  uVar2 = RegOpenKeyExW((HKEY)0xffffffff80000002,L"SOFTWARE\\Classes",0,0xf003f,&local_48);
  if (uVar2 != 0) {
    if (uVar2 != 2) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar6,uVar2);
    }
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x129,pcVar6,2);
  }
  local_28 = (HKEY__ *)0x0;
  phkResult = &local_28;
  uVar7 = 0xf003f;
  pcVar6 = (char *)0x0;
  uVar2 = RegOpenKeyExW(local_48,L"CLSID",0,0xf003f,phkResult);
  uVar8 = (ulong)phkResult;
  if (uVar2 != 0) {
    if (uVar2 != 2) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x1f9,pcVar6,uVar2);
    }
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x129,pcVar6,2);
  }
  local_60 = (HKEY)0x0;
  local_68 = (LPOLESTR)0x0;
  HVar3 = StringFromCLSID((IID *)&VTPM_DEVICE_ID,&local_68);
  if (HVar3 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr(unaff_retaddr,0x62f,"onecore\\vm\\common/vml/VmCom.h",HVar3);
  }
  VmRegistryKey::Create
            ((VmRegistryKey *)&local_60,local_28,(ushort *)local_68,uVar7,uVar8,
             (_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,in_stack_ffffffffffffff90));
  uVar10 = 0x12;
  uVar8 = 0x80024160;
  uVar7 = 1;
  pcVar6 = (char *)0x0;
  uVar2 = RegSetValueExW(local_60,(LPCWSTR)0x0,0,1,(BYTE *)L"VTpmVdev",0x12);
  if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
  }
  local_20 = (HKEY)0x0;
  iVar4 = VmRegistryKey::Create
                    ((VmRegistryKey *)&local_20,local_60,(ushort *)L"ProgID",uVar7,uVar8,
                     (_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,uVar10));
  if (iVar4 != 0) {
    uVar10 = 0x16;
    uVar8 = 0x80024148;
    uVar7 = 1;
    pcVar6 = (char *)0x0;
    uVar2 = RegSetValueExW(local_20,(LPCWSTR)0x0,0,1,(BYTE *)L"VTpmVdev.1",0x16);
    if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
    }
  }
  local_30 = (HKEY)0x0;
  iVar4 = VmRegistryKey::Create
                    ((VmRegistryKey *)&local_30,local_60,(ushort *)L"VersionIndependentProgID",uVar7
                     ,uVar8,(_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,uVar10));
  if (iVar4 != 0) {
    uVar10 = 0x12;
    uVar8 = 0x80024160;
    uVar7 = 1;
    pcVar6 = (char *)0x0;
    uVar2 = RegSetValueExW(local_30,(LPCWSTR)0x0,0,1,(BYTE *)L"VTpmVdev",0x12);
    if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
    }
  }
  local_50 = (HKEY)0x0;
  VmRegistryKey::Create
            ((VmRegistryKey *)&local_50,local_48,(ushort *)L"VTpmVdev.1",uVar7,uVar8,
             (_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,uVar10));
  uVar10 = 0x16;
  uVar8 = 0x80024148;
  uVar7 = 1;
  pcVar6 = (char *)0x0;
  uVar2 = RegSetValueExW(local_50,(LPCWSTR)0x0,0,1,(BYTE *)L"VTpmVdev.1",0x16);
  if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
  }
  local_38 = (HKEY)0x0;
  VmRegistryKey::Create
            ((VmRegistryKey *)&local_38,local_50,(ushort *)L"CLSID",uVar7,uVar8,
             (_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,uVar10));
  lVar5 = -1;
  do {
    lVar5 = lVar5 + 1;
  } while (local_68[lVar5] != L'\0');
  cbData = (int)lVar5 * 2 + 2;
  uVar7 = 1;
  pcVar6 = (char *)0x0;
  pOVar9 = local_68;
  uVar2 = RegSetValueExW(local_38,(LPCWSTR)0x0,0,1,(BYTE *)local_68,cbData);
  if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
  }
  local_58 = (HKEY)0x0;
  VmRegistryKey::Create
            ((VmRegistryKey *)&local_58,local_48,(ushort *)L"VTpmVdev",uVar7,(ulong)pOVar9,
             (_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,cbData));
  uVar10 = 0x12;
  uVar8 = 0x80024160;
  uVar7 = 1;
  pcVar6 = (char *)0x0;
  uVar2 = RegSetValueExW(local_58,(LPCWSTR)0x0,0,1,(BYTE *)L"VTpmVdev",0x12);
  if (uVar2 != 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
  }
  local_40 = (HKEY)0x0;
  VmRegistryKey::Create
            ((VmRegistryKey *)&local_40,local_58,(ushort *)L"CurVer",uVar7,uVar8,
             (_SECURITY_ATTRIBUTES *)CONCAT44(in_stack_ffffffffffffff94,uVar10));
  pcVar6 = (char *)0x0;
  uVar2 = RegSetValueExW(local_40,(LPCWSTR)0x0,0,1,(BYTE *)L"VTpmVdev.1",0x16);
  if (uVar2 == 0) {
    if (local_40 != (HKEY)0x0) {
      RegCloseKey(local_40);
      local_40 = (HKEY)0x0;
    }
    if (local_58 != (HKEY)0x0) {
      RegCloseKey(local_58);
      local_58 = (HKEY)0x0;
    }
    if (local_38 != (HKEY)0x0) {
      RegCloseKey(local_38);
      local_38 = (HKEY)0x0;
    }
    if (local_50 != (HKEY)0x0) {
      RegCloseKey(local_50);
      local_50 = (HKEY)0x0;
    }
    if (local_30 != (HKEY)0x0) {
      RegCloseKey(local_30);
      local_30 = (HKEY)0x0;
    }
    if (local_20 != (HKEY)0x0) {
      RegCloseKey(local_20);
    }
    pHVar1 = local_60;
    local_60 = (HKEY)0x0;
    if (local_28 != (HKEY)0x0) {
      RegCloseKey(local_28);
      local_28 = (HKEY)0x0;
    }
    if (local_48 != (HKEY)0x0) {
      RegCloseKey(local_48);
    }
    return pHVar1;
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Win32(unaff_retaddr,0x353,pcVar6,uVar2);
}

