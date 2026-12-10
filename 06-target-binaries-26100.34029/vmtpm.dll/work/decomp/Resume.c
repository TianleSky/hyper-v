// ===== Resume @ 18000f730 (Resume) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::Resume(enum VDEVStateFlags) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::Resume(VirtualDeviceBaseLegacy *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 6;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

