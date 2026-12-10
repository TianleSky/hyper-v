////////// Resume @ 180023810 (size=245) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl DynMemDevice::Resume(enum VDEVStateFlags) __ptr64 */

long __thiscall DynMemDevice::Resume(DynMemDevice *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int iVar1;
  undefined1 auStack_38 [32];
  _FILETIME local_18;
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_38;
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 6;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  iVar1 = (**(code **)(**(longlong **)(this + 0x128) + 0x58))();
  if (iVar1 == 0) {
    TimerStart(this + -0x18);
  }
  VMBusPipeIO::PipeResume((VMBusPipeIO *)(this + 0x280));
  local_18.dwHighDateTime = 0xffffffff;
  local_18.dwLowDateTime = 0xffb3b4c0;
  SetThreadpoolTimer(*(PTP_TIMER *)(this + 0x748),&local_18,0,0);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

