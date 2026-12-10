// ===== StartReservingResources @ 180013010 (StartReservingResources) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::StartReservingResources(struct
   IVirtualDeviceRepository * __ptr64,enum VDEVStateFlags) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::StartReservingResources
          (VirtualDeviceBaseLegacy *this,IVirtualDeviceRepository *param_1,VDEVStateFlags param_2)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 3;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

