// ===== FreeReservedResources @ 18000f810 (FreeReservedResources) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::FreeReservedResources(void) __ptr64 */

long __thiscall VirtualDeviceBaseLegacy::FreeReservedResources(VirtualDeviceBaseLegacy *this)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 2;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

