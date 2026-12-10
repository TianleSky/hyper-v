////////// RegisterMemoryBlockNotificationHandler  full-scope: VidNotificationDispatcher @ 140017580 //////////

/* public: long __cdecl VidNotificationDispatcher::RegisterMemoryBlockNotificationHandler(void *
   __ptr64,int,void * __ptr64,struct IVndCallback & __ptr64,void * __ptr64 & __ptr64) __ptr64 */

long __thiscall
VidNotificationDispatcher::RegisterMemoryBlockNotificationHandler
          (VidNotificationDispatcher *this,void *param_1,int param_2,void *param_3,
          IVndCallback *param_4,void **param_5)

{
  VidNotificationDispatcher *pVVar1;
  DWORD DVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  VND_HANDLER_CONTEXT *pVVar6;
  bool bVar7;
  void *unaff_retaddr;
  
  pVVar1 = this + 0x1790;
  DVar2 = GetCurrentThreadId();
  LOCK();
  uVar3 = *(uint *)pVVar1;
  bVar7 = uVar3 == 0;
  if (bVar7) {
    *(uint *)pVVar1 = 1;
    uVar3 = 0;
  }
  UNLOCK();
  if (bVar7) {
LAB_1400175c8:
    *(DWORD *)(this + 0x1794) = DVar2;
  }
  else {
    if (*(DWORD *)(this + 0x1794) != DVar2) {
      do {
        while (((uVar3 & 1) != 0 || (3 < uVar3))) {
          iVar4 = RrwpLockWait(pVVar1,0xffffffff,1);
          if (iVar4 == 0) {
                    /* WARNING: Subroutine does not return */
            wil::details::in1diag3::Throw_Win32
                      (unaff_retaddr,0x2fe,"onecore\\vm\\common\\vml\\VmReaderWriterLock.h",0x102);
          }
          uVar3 = *(uint *)pVVar1;
        }
        LOCK();
        uVar5 = *(uint *)pVVar1;
        if (uVar3 == uVar5) {
          *(uint *)pVVar1 = uVar3 + 1;
          uVar5 = uVar3;
        }
        UNLOCK();
        bVar7 = uVar5 != uVar3;
        uVar3 = uVar5;
      } while (bVar7);
      goto LAB_1400175c8;
    }
    *(int *)(this + 0x1798) = *(int *)(this + 0x1798) + 1;
  }
  pVVar6 = CreateHandlerContext(this,1,param_3,param_4,0);
  if (pVVar6 == (VND_HANDLER_CONTEXT *)0x0) {
    DVar2 = GetLastError();
    if (0 < (int)DVar2) {
      DVar2 = DVar2 & 0xffff | 0x80070000;
    }
    wil::details::in1diag3::Log_Hr
              (unaff_retaddr,0x5ea,"onecore\\vm\\worker\\vidpartition\\vnd.cpp",-0x7fff0001);
    iVar4 = VmlIsDebugTraceEnabled(0);
    if (iVar4 != 0) {
      VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_140274118);
    }
    goto LAB_14001773b;
  }
  *(void **)(pVVar6 + 0x98) = param_1;
  *(int *)(pVVar6 + 0xa0) = param_2;
  iVar4 = VidSetMemoryBlockNotificationQueue(*(undefined8 *)(this + 0x28),param_1,pVVar6);
  if (iVar4 != 0) {
    *param_5 = pVVar6;
    DVar2 = 0;
    goto LAB_140017630;
  }
  DVar2 = GetLastError();
  if ((DVar2 & 0x1fff0000) == 0) {
    bVar7 = (int)DVar2 < 0;
    if (0 < (int)DVar2) {
      DVar2 = DVar2 & 0xffff | 0x80070000;
LAB_14001773b:
      bVar7 = (int)DVar2 < 0;
    }
  }
  else {
    bVar7 = (int)DVar2 < 0;
    if (0 < (int)DVar2) {
      DVar2 = DVar2 & 0xfffffff | 0x80000000;
      goto LAB_14001773b;
    }
  }
  if ((bVar7) && (pVVar6 != (VND_HANDLER_CONTEXT *)0x0)) {
    DeleteHandlerContext(this,pVVar6);
  }
LAB_140017630:
  RrwLockRelease(pVVar1);
  return DVar2;
}

