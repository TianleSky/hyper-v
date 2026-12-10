////////// CompletionDispatcher @ 180030d30 (size=141) //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: void __cdecl VMBusPipeIO::CompletionDispatcher(void) __ptr64 */

void __thiscall VMBusPipeIO::CompletionDispatcher(VMBusPipeIO *this)

{
  LPCRITICAL_SECTION lpCriticalSection;
  undefined1 auStack_48 [32];
  undefined **local_28;
  LPCRITICAL_SECTION p_Stack_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_48;
  lpCriticalSection = *(LPCRITICAL_SECTION *)(this + 0x58);
  local_28 = Vml::VmAutoLock::vftable;
  p_Stack_20 = lpCriticalSection;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0x29c) = 0;
  HandleCompletions(this);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return;
}

