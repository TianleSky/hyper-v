// ===== Save_overload2 @ 180012904 (Save) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::Save(struct IVirtualDeviceRepository *
   __ptr64,enum VDEVStateFlags) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::Save
          (VirtualDeviceBaseLegacy *this,IVirtualDeviceRepository *param_1,VDEVStateFlags param_2)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

