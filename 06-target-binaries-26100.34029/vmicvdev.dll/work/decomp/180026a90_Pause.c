
/* public: virtual void __cdecl ICTransportVMBusServer::Pause(void) __ptr64 */

void __thiscall ICTransportVMBusServer::Pause(ICTransportVMBusServer *this)

{
  EnterCriticalSection((LPCRITICAL_SECTION)(this + 0x40));
                    /* WARNING: Could not recover jumptable at 0x000180026ab1. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)(this + 0x40));
  return;
}

