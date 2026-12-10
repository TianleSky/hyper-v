// ===== FinishReservingResources @ 18000f7a0 (FinishReservingResources) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::FinishReservingResources(int) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::FinishReservingResources(VirtualDeviceBaseLegacy *this,int param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 4;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

