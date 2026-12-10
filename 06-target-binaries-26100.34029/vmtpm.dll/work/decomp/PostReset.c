// ===== PostReset @ 180011880 (PostReset) =====

/* public: virtual long __cdecl VTpmDevice::PostReset(enum VDEVStateFlags) __ptr64 */

long __thiscall VTpmDevice::PostReset(VTpmDevice *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined8 in_R8;
  undefined8 in_R9;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::PostReset",in_R8,in_R9);
  }
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 5;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  if (*(int *)(this + 0x260) == 0) {
    uVar2 = 0x8000ffff;
  }
  else {
    uVar2 = InitializeDeviceStateCold(this + -0x18);
    if (-1 < (int)uVar2) {
      return uVar2;
    }
  }
  uVar1 = VmlIsDebugTraceEnabled(0x4163);
  if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
    VmlDebugTrace(0x4163,L"VTpmDevice::PostReset failed (0x%x).",(ulonglong)uVar2,in_R9);
  }
  Reset(this,param_1);
  return uVar2;
}

