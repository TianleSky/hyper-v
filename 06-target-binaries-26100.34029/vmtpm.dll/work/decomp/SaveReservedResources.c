// ===== SaveReservedResources @ 180012b30 (SaveReservedResources) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::SaveReservedResources(struct
   IVirtualDeviceRepository * __ptr64) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::SaveReservedResources
          (VirtualDeviceBaseLegacy *this,IVirtualDeviceRepository *param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
    LeaveCriticalSection(lpCriticalSection);
  }
  return -0x7fffbfff;
}

