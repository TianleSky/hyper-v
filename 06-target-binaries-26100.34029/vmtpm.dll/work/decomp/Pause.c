// ===== Pause @ 180011760 (Pause) =====

/* public: virtual long __cdecl VTpmDevice::Pause(enum VDEVStateFlags) __ptr64 */

long __thiscall VTpmDevice::Pause(VTpmDevice *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uchar uVar1;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::Pause",in_R8,in_R9);
  }
  WaitForSingleObject(*(HANDLE *)(this + 0x248),0xffffffff);
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 5;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

