
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICVssVdevDevice::GetDirectMappedDevicesInfo(unsigned int * __ptr64)
   __ptr64 */

long __thiscall ICVssVdevDevice::GetDirectMappedDevicesInfo(ICVssVdevDevice *this,uint *param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  ICVssParent *pIVar1;
  uchar uVar2;
  bool bVar3;
  uint uVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  undefined8 in_R8;
  undefined8 uVar5;
  undefined8 in_R9;
  undefined1 auStackY_78 [32];
  uint local_38 [2];
  LPCRITICAL_SECTION local_30;
  undefined1 local_28;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStackY_78;
  uVar4 = 0x80004005;
  if (param_1 == (uint *)0x0) {
    uVar4 = 0x80070057;
    uVar2 = VmlIsDebugTraceEnabled(0x4105);
    if ((int)CONCAT71(extraout_var,uVar2) != 0) {
      VmlDebugTrace(0x4105,
                    L"[ICVssVdevDevice::GetDirectMappedDevicesInfo] ICVssVdevDevice::GetDirectMappedDevicesInfo: Invalid Parameter DirectMapInfo\n"
                    ,in_R8,in_R9);
    }
  }
  else if ((this[-0x50] == (ICVssVdevDevice)0x0) || (this[-0x4f] == (ICVssVdevDevice)0x0)) {
    if (this[-0x50] == (ICVssVdevDevice)0x0) {
      ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NOT_ENABLED_ERROR,false,
                 *(IVirtualDeviceRepository **)(this + -0x30),(ushort *)0x0,(ushort *)0x0,
                 (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
      uVar4 = 0x80070422;
    }
    else {
      ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NOT_INITIALIZED_ERROR,false,
                 *(IVirtualDeviceRepository **)(this + -0x30),(ushort *)0x0,(ushort *)0x0,
                 (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
      uVar4 = 0x80070015;
    }
  }
  else {
    bVar3 = wil::details::FeatureImpl<__WilFeatureTraits_Feature_2245409080>::__private_IsEnabled
                      ((FeatureImpl<__WilFeatureTraits_Feature_2245409080> *)
                       &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_2245409080>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_2245409080>::GetImpl(void)'
                        ::__l2::impl);
    if (bVar3) {
      lpCriticalSection = (LPCRITICAL_SECTION)(this + -0x78);
      local_30 = lpCriticalSection;
      EnterCriticalSection(lpCriticalSection);
      local_28 = 1;
      pIVar1 = *(ICVssParent **)(this + -0x88);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar5 = 0;
        __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
        if (pIVar1 != (ICVssParent *)0x0) {
          uVar2 = VmlIsDebugTraceEnabled(0xc105);
          if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
            VmlDebugTrace(0xc105,
                          L"[ICVssVdevDevice::GetDirectMappedDevicesInfo] Requesting Direct Mapped Devices Info\n"
                          ,uVar5,in_R9);
          }
          local_38[0] = *param_1;
          uVar4 = ICVssParent::SendRqstGetDirectMappedDevicesInfo(pIVar1,local_38);
          *param_1 = local_38[0];
          if ((int)uVar4 < 0) {
            uVar2 = VmlIsDebugTraceEnabled(0x4105);
            if ((int)CONCAT71(extraout_var_01,uVar2) != 0) {
              VmlDebugTrace(0x4105,
                            L"[ICVssVdevDevice::GetDirectMappedDevicesInfo] SendRqstGetDirectMappedDevicesInfo call failed, (HRESULT = 0x%08lX)\n\n"
                            ,(ulonglong)uVar4,in_R9);
            }
          }
        }
      }
      LeaveCriticalSection(lpCriticalSection);
    }
    else {
      pIVar1 = *(ICVssParent **)(this + -0x88);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar5 = 0;
        __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
        if (pIVar1 != (ICVssParent *)0x0) {
          uVar2 = VmlIsDebugTraceEnabled(0xc105);
          if ((int)CONCAT71(extraout_var_02,uVar2) != 0) {
            VmlDebugTrace(0xc105,
                          L"[ICVssVdevDevice::GetDirectMappedDevicesInfo] Requesting Direct Mapped Devices Info\n"
                          ,uVar5,in_R9);
          }
          local_38[0] = *param_1;
          uVar4 = ICVssParent::SendRqstGetDirectMappedDevicesInfo(pIVar1,local_38);
          *param_1 = local_38[0];
          if ((int)uVar4 < 0) {
            uVar2 = VmlIsDebugTraceEnabled(0x4105);
            if ((int)CONCAT71(extraout_var_03,uVar2) != 0) {
              VmlDebugTrace(0x4105,
                            L"[ICVssVdevDevice::GetDirectMappedDevicesInfo] SendRqstGetDirectMappedDevicesInfo call failed, (HRESULT = 0x%08lX)\n\n"
                            ,(ulonglong)uVar4,in_R9);
            }
          }
        }
      }
    }
  }
  return uVar4;
}

