////////// RegisterMmioHandler  full-scope: VidNotificationDispatcher @ 140015a78 //////////

/* public: long __cdecl VidNotificationDispatcher::RegisterMmioHandler(unsigned __int64,unsigned
   __int64,void * __ptr64,struct IVndCallback & __ptr64,int,void * __ptr64 & __ptr64) __ptr64 */

long __thiscall
VidNotificationDispatcher::RegisterMmioHandler
          (VidNotificationDispatcher *this,__uint64 param_1,__uint64 param_2,void *param_3,
          IVndCallback *param_4,int param_5,void **param_6)

{
  VidNotificationDispatcher *pVVar1;
  DWORD DVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  VND_HANDLER_CONTEXT *pVVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  bool bVar10;
  void *unaff_retaddr;
  pair<unsigned___int64,void*___ptr64> local_60 [32];
  
  pVVar1 = this + 0x1790;
  DVar2 = GetCurrentThreadId();
  LOCK();
  uVar3 = *(uint *)pVVar1;
  bVar10 = uVar3 == 0;
  if (bVar10) {
    *(uint *)pVVar1 = 1;
    uVar3 = 0;
  }
  UNLOCK();
  if (bVar10) {
LAB_140015af7:
    *(DWORD *)(this + 0x1794) = DVar2;
  }
  else {
    if (*(DWORD *)(this + 0x1794) != DVar2) {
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
        bVar10 = uVar4 != uVar3;
        uVar3 = uVar4;
      } while (bVar10);
      goto LAB_140015af7;
    }
    *(int *)(this + 0x1798) = *(int *)(this + 0x1798) + 1;
  }
  iVar5 = VerifyUnhandledMmioRange(this,param_1,param_2);
  if (iVar5 == 0) {
    DVar2 = 0x8007000d;
    if (g_BreakOnChildAssert == 0) {
      uVar9 = 0x4000;
    }
    else {
      uVar9 = 0;
    }
    iVar5 = VmlIsDebugTraceEnabled(uVar9);
    if (iVar5 != 0) {
      VmlDebugTraceEx(~-(uint)(g_BreakOnChildAssert != 0) & 0x4000,&PTR_u_Unexpected_erro_1402740a0)
      ;
    }
    goto LAB_140015d19;
  }
  pVVar6 = CreateHandlerContext(this,0,param_3,param_4,param_5);
  if (pVVar6 == (VND_HANDLER_CONTEXT *)0x0) {
    DVar2 = GetLastError();
    if (0 < (int)DVar2) {
      DVar2 = DVar2 & 0xffff | 0x80070000;
    }
    wil::details::in1diag3::Log_Hr
              (unaff_retaddr,0x289,"onecore\\vm\\worker\\vidpartition\\vnd.cpp",-0x7fff0001);
    iVar5 = VmlIsDebugTraceEnabled(0);
    if (iVar5 != 0) {
      VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_140274070);
    }
    goto LAB_140015cd0;
  }
  puVar7 = operator_new(0x20,&std::nothrow);
  if (puVar7 != (undefined8 *)0x0) {
    *puVar7 = 0;
    puVar7[1] = 0;
    puVar7[2] = 0;
    puVar7[3] = 0;
  }
  *(undefined8 **)(pVVar6 + 0xc0) = puVar7;
  if (puVar7 == (undefined8 *)0x0) {
    DVar2 = 0x8007000e;
    wil::details::in1diag3::Log_Hr
              (unaff_retaddr,0x291,"onecore\\vm\\worker\\vidpartition\\vnd.cpp",-0x7fff0001);
    iVar5 = VmlIsDebugTraceEnabled(0);
    if (iVar5 != 0) {
      VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_140274148);
    }
  }
  else {
    *(__uint64 *)(pVVar6 + 0xb0) = param_1;
    *(__uint64 *)(pVVar6 + 0xb8) = param_2;
    puVar8 = puVar7 + 2;
    puVar7[3] = puVar8;
    *puVar8 = puVar8;
    iVar5 = VidCreateMmioGpaRange(*(undefined8 *)(this + 0x28),param_1,param_2,pVVar6,pVVar6 + 0x70)
    ;
    if (iVar5 != 0) {
      *param_6 = pVVar6;
      *(undefined4 *)(pVVar6 + 0x88) = 1;
      LOCK();
      *(undefined4 *)(this + 0x2cc) = 1;
      UNLOCK();
      std::
      _Tree<std::_Tmap_traits<unsigned___int64,void*___ptr64,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,void*___ptr64>_>,0>_>
      ::_Emplace<std::pair<unsigned___int64,void*___ptr64>_>
                ((_Tree<std::_Tmap_traits<unsigned___int64,void*___ptr64,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,void*___ptr64>_>,0>_>
                  *)(this + 0x50),local_60);
      DVar2 = 0;
      goto LAB_140015d19;
    }
    DVar2 = GetLastError();
    if ((DVar2 & 0x1fff0000) == 0) {
      bVar10 = (int)DVar2 < 0;
      if (0 < (int)DVar2) {
        DVar2 = DVar2 & 0xffff | 0x80070000;
LAB_140015cd0:
        bVar10 = (int)DVar2 < 0;
      }
    }
    else {
      bVar10 = (int)DVar2 < 0;
      if (0 < (int)DVar2) {
        DVar2 = DVar2 & 0xfffffff | 0x80000000;
        goto LAB_140015cd0;
      }
    }
    if ((!bVar10) || (pVVar6 == (VND_HANDLER_CONTEXT *)0x0)) goto LAB_140015d19;
  }
  DeleteHandlerContext(this,pVVar6);
LAB_140015d19:
  RrwLockRelease(pVVar1);
  return DVar2;
}

