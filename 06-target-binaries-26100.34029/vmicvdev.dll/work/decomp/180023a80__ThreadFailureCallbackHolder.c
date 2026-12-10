
/* public: __cdecl wil::details::ThreadFailureCallbackHolder::~ThreadFailureCallbackHolder(void)
   __ptr64 */

void __thiscall
wil::details::ThreadFailureCallbackHolder::~ThreadFailureCallbackHolder
          (ThreadFailureCallbackHolder *this)

{
  ThreadFailureCallbackHolder *pTVar1;
  DWORD DVar2;
  ThreadFailureCallbackHolder *pTVar3;
  void *unaff_retaddr;
  
  if (*(int *)(this + 0x18) != 0) {
    DVar2 = GetCurrentThreadId();
    if (*(DWORD *)(this + 0x18) != DVar2) {
      in1diag3::Log_Hr(unaff_retaddr,0x3be,
                       "onecore\\internal\\sdk\\inc\\wil\\opensource\\wil\\result.h",-0x7ff8fd64);
    }
    *(undefined4 *)(this + 0x18) = 0;
    pTVar3 = *(ThreadFailureCallbackHolder **)this;
    while (pTVar1 = *(ThreadFailureCallbackHolder **)pTVar3,
          pTVar1 != (ThreadFailureCallbackHolder *)0x0) {
      if (pTVar1 == this) {
        *(longlong *)pTVar3 = *(longlong *)(this + 0x10);
        break;
      }
      pTVar3 = pTVar1 + 0x10;
      *(ThreadFailureCallbackHolder **)this = pTVar3;
    }
    *(undefined8 *)this = 0;
  }
  return;
}

