
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICVssVdevDevice::QueryGuestClusterInformation(struct
   _IC_VSS_GUEST_CLUSTER_INFO * __ptr64) __ptr64 */

long __thiscall
ICVssVdevDevice::QueryGuestClusterInformation
          (ICVssVdevDevice *this,_IC_VSS_GUEST_CLUSTER_INFO *param_1)

{
  ICVssParent *pIVar1;
  bool bVar2;
  uchar uVar3;
  uint uVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined8 uVar5;
  undefined8 in_R9;
  
  uVar4 = 0x80004005;
  if ((this[-0x50] == (ICVssVdevDevice)0x0) || (this[-0x4f] == (ICVssVdevDevice)0x0)) {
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
    bVar2 = wil::details::FeatureImpl<__WilFeatureTraits_Feature_2245409080>::__private_IsEnabled
                      ((FeatureImpl<__WilFeatureTraits_Feature_2245409080> *)
                       &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_2245409080>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_2245409080>::GetImpl(void)'
                        ::__l2::impl);
    if (bVar2) {
      EnterCriticalSection((LPCRITICAL_SECTION)(this + -0x78));
      pIVar1 = *(ICVssParent **)(this + -0x88);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar5 = 0;
        __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
        if (pIVar1 != (ICVssParent *)0x0) {
          uVar3 = VmlIsDebugTraceEnabled(0xc105);
          if ((int)CONCAT71(extraout_var,uVar3) != 0) {
            VmlDebugTrace(0xc105,
                          L"[ICVssVdevDevice::QueryGuestClusterInformation] Querying the guest for cluster information\n"
                          ,uVar5,in_R9);
          }
          uVar4 = ICVssParent::SendRqstQueryGuestClusterInformation(pIVar1,param_1);
          if ((int)uVar4 < 0) {
            uVar3 = VmlIsDebugTraceEnabled(0x4105);
            if ((int)CONCAT71(extraout_var_00,uVar3) != 0) {
              VmlDebugTrace(0x4105,
                            L"[ICVssVdevDevice::QueryGuestClusterInformation] SendRqstQueryGuestClusterInformation call failed, (HRESULT = 0x%08lX)\n\n"
                            ,(ulonglong)uVar4,in_R9);
            }
          }
        }
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)(this + -0x78));
    }
    else {
      pIVar1 = *(ICVssParent **)(this + -0x88);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar5 = 0;
        __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
        if (pIVar1 != (ICVssParent *)0x0) {
          uVar3 = VmlIsDebugTraceEnabled(0xc105);
          if ((int)CONCAT71(extraout_var_01,uVar3) != 0) {
            VmlDebugTrace(0xc105,
                          L"[ICVssVdevDevice::QueryGuestClusterInformation] Querying the guest for cluster information\n"
                          ,uVar5,in_R9);
          }
          uVar4 = ICVssParent::SendRqstQueryGuestClusterInformation(pIVar1,param_1);
          if ((int)uVar4 < 0) {
            uVar3 = VmlIsDebugTraceEnabled(0x4105);
            if ((int)CONCAT71(extraout_var_02,uVar3) != 0) {
              VmlDebugTrace(0x4105,
                            L"[ICVssVdevDevice::QueryGuestClusterInformation] SendRqstQueryGuestClusterInformation call failed, (HRESULT = 0x%08lX)\n\n"
                            ,(ulonglong)uVar4,in_R9);
            }
          }
        }
      }
    }
  }
  return uVar4;
}

