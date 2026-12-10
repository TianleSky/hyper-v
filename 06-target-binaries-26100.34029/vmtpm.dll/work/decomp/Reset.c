// ===== Reset @ 1800124e0 (Reset) =====

/* public: virtual long __cdecl VTpmDevice::Reset(enum VDEVStateFlags) __ptr64 */

long __thiscall VTpmDevice::Reset(VTpmDevice *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uchar uVar1;
  long lVar2;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    param_1 = 0x80022a38;
    VmlDebugTrace(0xc163,L"VTpmDevice::Reset",in_R8,in_R9);
  }
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 9;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  lVar2 = CleanupDeviceState(this + -0x18,param_1);
  return lVar2;
}

