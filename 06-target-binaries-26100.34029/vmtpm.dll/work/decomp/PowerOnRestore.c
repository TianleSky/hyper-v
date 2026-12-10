// ===== PowerOnRestore @ 180011d10 (PowerOnRestore) =====

/* public: virtual long __cdecl VTpmDevice::PowerOnRestore(struct IVirtualDeviceRepository *
   __ptr64,enum VDEVStateFlags) __ptr64 */

long __thiscall
VTpmDevice::PowerOnRestore
          (VTpmDevice *this,IVirtualDeviceRepository *param_1,VDEVStateFlags param_2)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined4 in_register_00000084;
  undefined8 uVar3;
  undefined8 in_R9;
  
  uVar3 = CONCAT44(in_register_00000084,param_2);
  uVar1 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::PowerOnRestore",uVar3,in_R9);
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
  uVar2 = PowerOn(this + -0x18,param_1,1);
  if ((int)uVar2 < 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"VTpmDevice::PowerOnRestore failed (0x%x).",(ulonglong)uVar2,in_R9);
    }
    PowerOff(this,param_2);
  }
  return uVar2;
}

