
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICVssVdevDevice::FreezeApplications(unsigned int,unsigned
   int,unsigned int,struct _IC_VSS_LUN_INFO * __ptr64) __ptr64 */

long __thiscall
ICVssVdevDevice::FreezeApplications
          (ICVssVdevDevice *this,uint param_1,uint param_2,uint param_3,_IC_VSS_LUN_INFO *param_4)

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
  undefined4 in_register_0000008c;
  undefined8 uVar6;
  ulonglong uVar7;
  
  uVar6 = CONCAT44(in_register_0000008c,param_3);
  uVar4 = 0x80004005;
  if ((this[-0x58] == (ICVssVdevDevice)0x0) || (this[-0x57] == (ICVssVdevDevice)0x0)) {
    if (this[-0x58] == (ICVssVdevDevice)0x0) {
      ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NOT_ENABLED_ERROR,false,
                 *(IVirtualDeviceRepository **)(this + -0x38),(ushort *)0x0,(ushort *)0x0,
                 (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
      uVar4 = 0x80070422;
    }
    else {
      ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_VSS_NOT_INITIALIZED_ERROR,false,
                 *(IVirtualDeviceRepository **)(this + -0x38),(ushort *)0x0,(ushort *)0x0,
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
      EnterCriticalSection((LPCRITICAL_SECTION)(this + -0x80));
      pIVar1 = *(ICVssParent **)(this + -0x90);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar5 = 0;
        __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
        if (pIVar1 != (ICVssParent *)0x0) {
          uVar3 = VmlIsDebugTraceEnabled(0xc105);
          if ((int)CONCAT71(extraout_var,uVar3) != 0) {
            VmlDebugTrace(0xc105,
                          L"[ICVssVdevDevice::FreezeApplications] Requesting the guest to freeze applications\n"
                          ,uVar5,uVar6);
          }
          uVar7 = (ulonglong)param_3;
          uVar4 = ICVssParent::SendRqstFreezeApplications(pIVar1,param_1,param_2,param_3,param_4);
          if ((int)uVar4 < 0) {
            uVar3 = VmlIsDebugTraceEnabled(0x4105);
            if ((int)CONCAT71(extraout_var_00,uVar3) != 0) {
              VmlDebugTrace(0x4105,
                            L"[ICVssVdevDevice::FreezeApplications] SendRqstFreezeApplications call failed, (HRESULT = 0x%08lX)\n\n"
                            ,(ulonglong)uVar4,uVar7);
            }
          }
        }
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)(this + -0x80));
    }
    else {
      pIVar1 = *(ICVssParent **)(this + -0x90);
      if (pIVar1 != (ICVssParent *)0x0) {
        uVar5 = 0;
        __castguard_slow_path_check_fastfail(*(longlong *)pIVar1,0x58,0);
        if (pIVar1 != (ICVssParent *)0x0) {
          uVar3 = VmlIsDebugTraceEnabled(0xc105);
          if ((int)CONCAT71(extraout_var_01,uVar3) != 0) {
            VmlDebugTrace(0xc105,
                          L"[ICVssVdevDevice::FreezeApplications] Requesting the guest to freeze applications\n"
                          ,uVar5,uVar6);
          }
          uVar7 = (ulonglong)param_3;
          uVar4 = ICVssParent::SendRqstFreezeApplications(pIVar1,param_1,param_2,param_3,param_4);
          if ((int)uVar4 < 0) {
            uVar3 = VmlIsDebugTraceEnabled(0x4105);
            if ((int)CONCAT71(extraout_var_02,uVar3) != 0) {
              VmlDebugTrace(0x4105,
                            L"[ICVssVdevDevice::FreezeApplications] SendRqstFreezeApplications call failed, (HRESULT = 0x%08lX)\n\n"
                            ,(ulonglong)uVar4,uVar7);
            }
          }
        }
      }
    }
  }
  return uVar4;
}

