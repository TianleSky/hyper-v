// ===== SaveCompatibilityInfo @ 180012950 (SaveCompatibilityInfo) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl VTpmDevice::SaveCompatibilityInfo(struct IVirtualDeviceRepository *
   __ptr64) __ptr64 */

long __thiscall
VTpmDevice::SaveCompatibilityInfo(VTpmDevice *this,IVirtualDeviceRepository *param_1)

{
  IVirtualDeviceRepository *pIVar1;
  uchar uVar2;
  uint uVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  wchar_t *pwVar4;
  IVirtualDeviceRepository *pIVar5;
  ulonglong uVar6;
  ulonglong in_R9;
  IVirtualDeviceRepository *pIVar7;
  undefined1 auStack_68 [48];
  LPVOID local_38;
  uint local_30 [2];
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStack_68;
  pIVar7 = (IVirtualDeviceRepository *)0x0;
  local_30[0] = 0;
  local_38 = (LPVOID)0x0;
  if (*(int *)(this + 0x158) == 0) {
    uVar3 = 0x8000ffff;
    param_1 = pIVar7;
    goto LAB_180012ae2;
  }
  pIVar1 = *(IVirtualDeviceRepository **)(this + -0x28);
  pIVar5 = pIVar7;
  if (pIVar1 != (IVirtualDeviceRepository *)0x0) {
    __castguard_check_failure_fastfail(*(longlong *)pIVar1);
    pIVar5 = pIVar1;
  }
  uVar3 = (**(code **)(*(longlong *)pIVar5 + 0x28))(pIVar5,local_30,&local_38);
  uVar6 = (ulonglong)uVar3;
  if ((int)uVar3 < 0) {
    uVar2 = VmlIsDebugTraceEnabled(0x4163);
    param_1 = pIVar7;
    if ((int)CONCAT71(extraout_var,uVar2) != 0) {
      pwVar4 = L"GetEgress FAILED (0x%x)";
LAB_1800129e9:
      uVar3 = (uint)uVar6;
      VmlDebugTrace(0x4163,pwVar4,uVar6,in_R9);
    }
  }
  else {
    uVar3 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,1);
    uVar6 = (ulonglong)uVar3;
    if ((int)uVar3 < 0) {
      uVar2 = VmlIsDebugTraceEnabled(0x4163);
      param_1 = pIVar7;
      if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
        pwVar4 = L"Open LM repository failed (0x%x).";
        goto LAB_1800129e9;
      }
    }
    else {
      uVar3 = (**(code **)(*(longlong *)param_1 + 0x28))(param_1,*(undefined4 *)(this + 0x168));
      uVar6 = (ulonglong)uVar3;
      if ((int)uVar3 < 0) {
        uVar2 = VmlIsDebugTraceEnabled(0x4163);
        if ((int)CONCAT71(extraout_var_01,uVar2) != 0) {
          pwVar4 = L"Write version LM repository failed (0x%x).";
          goto LAB_1800129e9;
        }
      }
      else {
        in_R9 = (ulonglong)local_30[0];
        uVar3 = (**(code **)(*(longlong *)param_1 + 0xe8))
                          (param_1,L"vtpm_protection_descriptor",local_38);
        uVar6 = (ulonglong)uVar3;
        if ((int)uVar3 < 0) {
          uVar2 = VmlIsDebugTraceEnabled(0x4163);
          if ((int)CONCAT71(extraout_var_02,uVar2) != 0) {
            pwVar4 = L"Write KP LM repository failed (0x%x).";
            goto LAB_1800129e9;
          }
        }
        else {
          uVar3 = (**(code **)(*(longlong *)param_1 + 0x98))(param_1);
        }
      }
    }
  }
  if (local_38 != (LPVOID)0x0) {
    CoTaskMemFree(local_38);
  }
LAB_180012ae2:
  if (param_1 != (IVirtualDeviceRepository *)0x0) {
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
  }
  return uVar3;
}

