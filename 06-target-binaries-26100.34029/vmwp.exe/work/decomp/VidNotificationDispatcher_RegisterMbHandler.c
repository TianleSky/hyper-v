////////// RegisterMbHandler  full-scope: VidNotificationDispatcher @ 14020eec4 //////////

/* public: long __cdecl VidNotificationDispatcher::RegisterMbHandler(unsigned __int64,unsigned
   __int64,void * __ptr64,struct IVndCallback & __ptr64,int,void * __ptr64 & __ptr64) __ptr64 */

long __thiscall
VidNotificationDispatcher::RegisterMbHandler
          (VidNotificationDispatcher *this,__uint64 param_1,__uint64 param_2,void *param_3,
          IVndCallback *param_4,int param_5,void **param_6)

{
  VidNotificationDispatcher *pVVar1;
  DWORD DVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  VND_HANDLER_CONTEXT *pVVar6;
  undefined8 uVar7;
  bool bVar8;
  void *unaff_retaddr;
  pair<unsigned___int64,VND_HANDLER_CONTEXT*___ptr64> local_60 [32];
  
  pVVar1 = this + 0x1790;
  DVar2 = GetCurrentThreadId();
  LOCK();
  uVar3 = *(uint *)pVVar1;
  bVar8 = uVar3 == 0;
  if (bVar8) {
    *(uint *)pVVar1 = 1;
    uVar3 = 0;
  }
  UNLOCK();
  if (!bVar8) {
    if (*(DWORD *)(this + 0x1794) == DVar2) {
      *(int *)(this + 0x1798) = *(int *)(this + 0x1798) + 1;
      goto LAB_14020ef46;
    }
    do {
      while (((uVar3 & 1) != 0 || (3 < uVar3))) {
        iVar5 = RrwpLockWait(pVVar1,0xffffffff,1);
        if (iVar5 == 0) {
                    /* WARNING: Subroutine does not return */
          wil::details::in1diag3::Throw_Win32
                    (unaff_retaddr,0x2fe,"onecore\\vm\\common\\vml\\VmReaderWriterLock.h",0x102);
        }
        uVar3 = *(uint *)pVVar1;
      }
      LOCK();
      uVar4 = *(uint *)pVVar1;
      if (uVar3 == uVar4) {
        *(uint *)pVVar1 = uVar3 + 1;
        uVar4 = uVar3;
      }
      UNLOCK();
      bVar8 = uVar4 != uVar3;
      uVar3 = uVar4;
    } while (bVar8);
  }
  *(DWORD *)(this + 0x1794) = DVar2;
LAB_14020ef46:
  iVar5 = VerifyUnhandledMmioRange(this,param_1,param_2);
  if (iVar5 == 0) {
    DVar2 = 0x8007000d;
    if (g_BreakOnChildAssert == 0) {
      uVar7 = 0x4000;
    }
    else {
      uVar7 = 0;
    }
    iVar5 = VmlIsDebugTraceEnabled(uVar7);
    if (iVar5 != 0) {
      VmlDebugTraceEx(~-(uint)(g_BreakOnChildAssert != 0) & 0x4000,&PTR_u_Unexpected_erro_140274100)
      ;
    }
  }
  else {
    pVVar6 = CreateHandlerContext(this,10,param_3,param_4,param_5);
    if (pVVar6 == (VND_HANDLER_CONTEXT *)0x0) {
      DVar2 = GetLastError();
      if (0 < (int)DVar2) {
        DVar2 = DVar2 & 0xffff | 0x80070000;
      }
      wil::details::in1diag3::Log_Hr
                (unaff_retaddr,0x387,"onecore\\vm\\worker\\vidpartition\\vnd.cpp",-0x7fff0001);
      iVar5 = VmlIsDebugTraceEnabled(0);
      if (iVar5 != 0) {
        VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_140274088);
      }
    }
    else {
      *(__uint64 *)(pVVar6 + 0xb0) = param_1;
      *(__uint64 *)(pVVar6 + 0xb8) = param_2;
      *param_6 = pVVar6;
      *(undefined4 *)(pVVar6 + 0x88) = 1;
      LOCK();
      *(undefined4 *)(this + 0x2cc) = 1;
      UNLOCK();
      std::
      map<unsigned___int64,VND_HANDLER_CONTEXT*___ptr64,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,VND_HANDLER_CONTEXT*___ptr64>_>_>
      ::insert<std::pair<unsigned___int64,VND_HANDLER_CONTEXT*___ptr64>,0>
                ((map<unsigned___int64,VND_HANDLER_CONTEXT*___ptr64,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,VND_HANDLER_CONTEXT*___ptr64>_>_>
                  *)(this + 0x50),local_60);
      DVar2 = 0;
    }
  }
  RrwLockRelease(pVVar1);
  return DVar2;
}

