// ===== PowerOnCold @ 180011c20 (PowerOnCold) =====

/* public: virtual long __cdecl VTpmDevice::PowerOnCold(enum VDEVStateFlags) __ptr64 */

long __thiscall VTpmDevice::PowerOnCold(VTpmDevice *this,VDEVStateFlags param_1)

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
    VmlDebugTrace(0xc163,L"VTpmDevice::PowerOnCold",in_R8,in_R9);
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
  uVar2 = PowerOn(this + -0x18,(IVirtualDeviceRepository *)0x0,0);
  if ((int)uVar2 < 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"VTpmDevice::PowerOnCold failed (0x%x).",(ulonglong)uVar2,in_R9);
    }
    PowerOff(this,param_1);
  }
  else {
    LogEkPubHash(this + -0x18);
  }
  return uVar2;
}

