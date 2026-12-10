// ===== StartDisableOptimizations @ 180012d00 (StartDisableOptimizations) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::StartDisableOptimizations(enum
   VDEVStateFlags) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::StartDisableOptimizations
          (VirtualDeviceBaseLegacy *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 8;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

