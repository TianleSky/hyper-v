
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICVssVdevDevice::CheckHotBackupSupport(int * __ptr64,int * __ptr64)
   __ptr64 */

long __thiscall
ICVssVdevDevice::CheckHotBackupSupport(ICVssVdevDevice *this,int *param_1,int *param_2)

{
  LPCRITICAL_SECTION lpCriticalSection;
  ICVssParent *pIVar1;
  bool bVar2;
  uchar uVar3;
  VM_HOT_BACKUP_STATUS VVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  undefined7 extraout_var_04;
  _EVENT_DESCRIPTOR *p_Var5;
  wchar_t *pwVar6;
  VM_HOT_BACKUP_STATUS VVar7;
  undefined8 uVar8;
  undefined8 in_R9;
  undefined1 auStackY_98 [32];
  VM_HOT_BACKUP_STATUS local_58 [2];
  LPCRITICAL_SECTION local_50;
  undefined1 local_48;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStackY_98;
  VVar7 = 7;
  local_58[0] = 7;
  *param_1 = 0;
  *param_2 = 0;
  VVar4 = 0x80004005;
  if ((this[-0x50] == (ICVssVdevDevice)0x0) || (this[-0x4f] == (ICVssVdevDevice)0x0)) {
    if (this[-0x50] == (ICVssVdevDevice)0x0) {
      ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NOT_ENABLED_ERROR,false,
                 *(IVirtualDeviceRepository **)(this + -0x30),(ushort *)0x0,(ushort *)0x0,
                 (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
      return -0x7ff8fbde;
    }
    ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NOT_INITIALIZED_ERROR,false,
               *(IVirtualDeviceRepository **)(this + -0x30),(ushort *)0x0,(ushort *)0x0,
               (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
    return -0x7ff8ffeb;
  }
  bVar2 = wil::details::FeatureImpl<__WilFeatureTraits_Feature_2245409080>::__private_IsEnabled
                    ((FeatureImpl<__WilFeatureTraits_Feature_2245409080> *)
                     &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_2245409080>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_2245409080>::GetImpl(void)'
                      ::__l2::impl);
  if (bVar2) {
    lpCriticalSection = (LPCRITICAL_SECTION)(this + -0x78);
    local_50 = lpCriticalSection;
    EnterCriticalSection(lpCriticalSection);
    local_48 = 1;
    pIVar1 = *(ICVssParent **)(this + -0x88);
    if (pIVar1 != (ICVssParent *)0x0) {
      uVar8 = 0;
      __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar3 = VmlIsDebugTraceEnabled(0xc105);
        if ((int)CONCAT71(extraout_var,uVar3) != 0) {
          VmlDebugTrace(0xc105,
                        L"[ICVssVdevDevice::CheckHotBackupSupport] Requesting check for hot backup support\n"
                        ,uVar8,in_R9);
        }
        VVar4 = ICVssParent::SendRqstCheckHotBackupSupport(pIVar1,local_58);
        VVar7 = local_58[0];
        if ((int)VVar4 < 0) {
          uVar3 = VmlIsDebugTraceEnabled(0x4105);
          if ((int)CONCAT71(extraout_var_00,uVar3) != 0) {
            VmlDebugTrace(0x4105,
                          L"[ICVssVdevDevice::CheckHotBackupSupport] SendRqstCheckHotBackupSupport call failed, (HRESULT = 0x%08lX)\n\n"
                          ,(ulonglong)VVar4,in_R9);
          }
          LeaveCriticalSection(lpCriticalSection);
          return VVar4;
        }
      }
    }
    LeaveCriticalSection(lpCriticalSection);
LAB_18001de38:
    uVar3 = VmlIsDebugTraceEnabled(0xc105);
    if ((int)CONCAT71(extraout_var_03,uVar3) != 0) {
      VmlDebugTrace(0xc105,
                    L"[ICVssVdevDevice::CheckHotBackupSupport] Hot backup support for this VM is %d\n\n"
                    ,(ulonglong)VVar7,in_R9);
    }
    if (VVar7 == 0) {
      *param_1 = 1;
      *param_2 = 1;
      return VVar4;
    }
    if (VVar7 == 1) {
      p_Var5 = (_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_DYNAMIC_DISKS_ERROR;
    }
    else if (VVar7 == 2) {
      p_Var5 = (_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NON_SNAPSHOTTABLE_VOLUMES_ERROR;
    }
    else if (VVar7 == 3) {
      p_Var5 = (_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_DIFF_AREA_DIFFERENT_VOLUME_ERROR;
    }
    else if (VVar7 == 4) {
      p_Var5 = (_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_STORAGE_SPACE_DISKS_ERROR;
    }
    else {
      if (VVar7 == 5) {
        *param_1 = 1;
        *param_2 = 0;
        return VVar4;
      }
      if (VVar7 != 6) {
        uVar3 = VmlIsDebugTraceEnabled(0x4105);
        if ((int)CONCAT71(extraout_var_04,uVar3) == 0) {
          return VVar4;
        }
        pwVar6 = L"[ICVssVdevDevice::CheckHotBackupSupport] Invalid value for hotbackup: 0x%X\n";
        goto LAB_18001de28;
      }
      p_Var5 = (_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_UNSUPPORTED_IC_VERSION_ERROR;
    }
    ICLogError(p_Var5,false,*(IVirtualDeviceRepository **)(this + -0x30),(ushort *)0x0,(ushort *)0x0
               ,(ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
  }
  else {
    pIVar1 = *(ICVssParent **)(this + -0x88);
    if (pIVar1 == (ICVssParent *)0x0) goto LAB_18001de38;
    uVar8 = 0;
    __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
    if (pIVar1 == (ICVssParent *)0x0) goto LAB_18001de38;
    uVar3 = VmlIsDebugTraceEnabled(0xc105);
    if ((int)CONCAT71(extraout_var_01,uVar3) != 0) {
      VmlDebugTrace(0xc105,
                    L"[ICVssVdevDevice::CheckHotBackupSupport] Requesting check for hot backup support\n"
                    ,uVar8,in_R9);
    }
    VVar4 = ICVssParent::SendRqstCheckHotBackupSupport(pIVar1,local_58);
    VVar7 = local_58[0];
    if (-1 < (int)VVar4) goto LAB_18001de38;
    uVar3 = VmlIsDebugTraceEnabled(0x4105);
    if ((int)CONCAT71(extraout_var_02,uVar3) == 0) {
      return VVar4;
    }
    pwVar6 = 
    L"[ICVssVdevDevice::CheckHotBackupSupport] SendRqstCheckHotBackupSupport call failed, (HRESULT = 0x%08lX)\n\n"
    ;
    VVar7 = VVar4;
LAB_18001de28:
    VmlDebugTrace(0x4105,pwVar6,(ulonglong)VVar7,in_R9);
  }
  return VVar4;
}

