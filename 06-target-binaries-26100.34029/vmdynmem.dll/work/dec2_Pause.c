////////// Pause @ 18001d3b0 (size=174) //////////

/* public: virtual long __cdecl DynMemDevice::Pause(enum VDEVStateFlags) __ptr64 */

long __thiscall DynMemDevice::Pause(DynMemDevice *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  VMBusPipeIO::PipePause((VMBusPipeIO *)(this + 0x280));
  TimerStop(this + -0x18);
  PipeConnectionTimerStop(this + -0x18);
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  DynMemProtocolHandler::OnMessageSent(*(DynMemProtocolHandler **)(this + 0x178),0);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 5;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

