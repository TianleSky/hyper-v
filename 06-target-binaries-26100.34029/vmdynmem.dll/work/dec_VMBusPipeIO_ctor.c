////////// VMBusPipeIO @ 18003068c (size=964) //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: __cdecl VMBusPipeIO::VMBusPipeIO(void) __ptr64 */

VMBusPipeIO * __thiscall VMBusPipeIO::VMBusPipeIO(VMBusPipeIO *this)

{
  VmSharableObject *pVVar1;
  VMBusPipeIO *pVVar2;
  VmSharableObject *this_00;
  PTP_WORK pwk;
  bool bVar3;
  DWORD dwErrCode;
  VMBusPipeIOTracer *pVVar4;
  PTP_WORK p_Var5;
  VMBusPipeIOTracer *pVVar6;
  void *unaff_retaddr;
  undefined1 auStack_68 [32];
  code *local_48;
  undefined4 uStack_40;
  uint uStack_3c;
  VMBusPipeIO *local_38;
  LARGE_INTEGER local_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStack_68;
  *(undefined ***)this = IVMBusTransportClient::vftable;
  pVVar1 = (VmSharableObject *)(this + 8);
  local_38 = this;
  Vml::VmSharableObject::VmSharableObject(pVVar1);
  *(undefined ***)this = vftable_for_IVMBusTransportClient_;
  *(undefined ***)pVVar1 = vftable_for_Vml__VmSharableObject_;
  pVVar6 = (VMBusPipeIOTracer *)0x0;
  *(undefined8 *)(this + 0x58) = 0;
  InitializeConditionVariable((PCONDITION_VARIABLE)(this + 0x60));
  this[0x68] = (VMBusPipeIO)0x0;
  pVVar2 = this + 0x70;
  *(undefined8 *)pVVar2 = 0;
  *(undefined8 *)(this + 0x78) = 0;
  *(undefined8 *)(this + 0x80) = 0;
  *(undefined4 *)(this + 0x88) = 0;
  *(undefined8 *)(this + 0x90) = 0;
  *(undefined8 *)(this + 0x98) = 0;
  *(undefined8 *)(this + 0xa0) = 0;
  *(undefined8 *)(this + 0xa8) = 0;
  *(undefined8 *)(this + 0xb0) = 0;
  *(undefined8 *)(this + 0xb8) = 0;
  memset(this + 0xc0,0,0x40);
  *(undefined8 *)(this + 0x100) = 0;
  *(undefined8 *)(this + 0x108) = 0;
  *(undefined8 *)(this + 0x110) = 0;
  *(undefined8 *)(this + 0x118) = 0;
  *(undefined8 *)(this + 0x120) = 0;
  *(undefined8 *)(this + 0x128) = 0;
  *(undefined4 *)(this + 0x130) = 0;
  InitializeConditionVariable((PCONDITION_VARIABLE)(this + 0x138));
  *(undefined8 *)(this + 0x140) = 0;
  *(undefined8 *)(this + 0x148) = 0;
  *(undefined8 *)(this + 0x150) = 0;
  *(undefined8 *)(this + 0x158) = 0;
  *(undefined8 *)(this + 0x160) = 0;
  *(undefined8 *)(this + 0x168) = 7;
  *(undefined2 *)(this + 0x150) = 0;
  memset(this + 0x170,0,200);
  *(undefined8 *)(this + 0x238) = 0;
  *(undefined8 *)(this + 0x240) = 0;
  this_00 = (VmSharableObject *)(this + 0x248);
  Vml::VmSharableObject::VmSharableObject(this_00);
  *(undefined4 *)(this + 0x298) = 0;
  *(undefined4 *)(this + 0x29c) = 0;
  *(undefined8 *)(this + 0x2a0) = 0;
  *(undefined ***)this_00 = Vml::VmMethodDelegate<VMBusPipeIO,void>::vftable;
  *(undefined8 *)(this + 0x2b0) = 0;
  local_48 = (code *)0x0;
  uStack_40 = 0;
  *(undefined8 *)(this + 0x2b8) = 0;
  *(ulonglong *)(this + 0x2c0) = (ulonglong)uStack_3c << 0x20;
  *(undefined8 *)(this + 0x2c8) = 0;
  *(undefined8 *)(this + 0x2d0) = 0;
  *(undefined8 *)(this + 0x2d8) = 0;
  *(undefined8 *)(this + 0x2e0) = 0;
  if ((this_00 < this) ||
     (local_30.s.LowPart = 0x20000000, (VmSharableObject *)(this + 0x2e8) < this_00)) {
    local_30.s.LowPart = 0;
  }
  if (((*(longlong *)(this + 0x250) != 0) || ((*(uint *)(this + 600) & 0x7000000) != 0)) ||
     (bVar3 = true, (*(uint *)(this + 0x18) & 0x7000000) != 0)) {
    bVar3 = false;
  }
  if (bVar3) {
    *(VmSharableObject **)(this + 0x250) = pVVar1;
    *(undefined8 *)(this + 0x268) = *(undefined8 *)(this + 0x20);
    *(VmSharableObject **)(this + 0x20) = this_00;
    local_30.s.HighPart = 0;
    LOCK();
    *(ulonglong *)(this + 600) = *(ulonglong *)(this + 600) | local_30.QuadPart;
    UNLOCK();
    local_48 = CompletionDispatcher;
    uStack_40 = 0;
    *(VMBusPipeIO **)(this + 0x2b0) = this;
    *(undefined4 *)(this + 0x2b8) = 0x80030d30;
    *(undefined4 *)(this + 700) = 1;
    *(undefined4 *)(this + 0x2c0) = 0;
    *(uint *)(this + 0x2c4) = uStack_3c;
    *(undefined4 *)(this + 0x298) = 1;
    *(VMBusPipeIO **)(this + 0x78) = pVVar2;
    *(VMBusPipeIO **)pVVar2 = pVVar2;
    local_30.QuadPart = 0;
    QueryPerformanceFrequency(&local_30);
    ((LARGE_INTEGER *)(this + 0xa8))->QuadPart = (LONGLONG)local_30;
    EnterCriticalSection
              ((LPCRITICAL_SECTION)
               &Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::gm_SingletonLock);
    if (((VMBusPipeIOTracer *)0xfffffffffffffffd <
         Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::gm_SingletonInstance + -1) ||
       (bVar3 = Vml::VmSharableObject::TryAddUser
                          ((VmSharableObject *)
                           (Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::
                            gm_SingletonInstance +
                           *(int *)(*(longlong *)
                                     Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::
                                     gm_SingletonInstance + 4)),
                           (ulong *)Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::
                                    gm_SingletonInstance),
       pVVar4 = Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::gm_SingletonInstance,
       !bVar3)) {
      pVVar4 = Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::OpenSharedInternal();
    }
    LeaveCriticalSection
              ((LPCRITICAL_SECTION)
               &Vml::VmSingletonObject<VMBusPipeIOTracer,VMBusPipeIOTracer>::gm_SingletonLock);
    if (pVVar4 != (VMBusPipeIOTracer *)0x0) {
      pVVar6 = pVVar4 + *(int *)(*(longlong *)pVVar4 + 4);
    }
    pVVar1 = *(VmSharableObject **)(this + 0x238);
    *(undefined8 *)(this + 0x238) = 0;
    if (pVVar1 != (VmSharableObject *)0x0) {
      Vml::VmSharableObject::DecrementUserCount(pVVar1);
    }
    *(VMBusPipeIOTracer **)(this + 0x238) = pVVar6;
    p_Var5 = CreateThreadpoolWork(TerminateWorkCallback,this,(PTP_CALLBACK_ENVIRON)0x0);
    pwk = *(PTP_WORK *)(this + 0x2d0);
    if (pwk != (PTP_WORK)0x0) {
      dwErrCode = GetLastError();
      WaitForThreadpoolWorkCallbacks(pwk,1);
      CloseThreadpoolWork(pwk);
      SetLastError(dwErrCode);
    }
    *(PTP_WORK *)(this + 0x2d0) = p_Var5;
    if (p_Var5 == (PTP_WORK)0x0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::Throw_GetLastError
                (unaff_retaddr,0x19a,"onecore\\vm\\common\\vmbuspipeio\\vmbuspipeio.cpp");
    }
    return this;
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_FailFast_Unexpected
            (unaff_retaddr,0x13a8,"onecore\\vm\\common\\vml\\VmSharableObject.h");
}

