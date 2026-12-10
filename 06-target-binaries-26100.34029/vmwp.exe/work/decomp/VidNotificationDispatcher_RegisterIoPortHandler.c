////////// RegisterIoPortHandler  full-scope: VidNotificationDispatcher @ 14020ec1c //////////

/* public: long __cdecl VidNotificationDispatcher::RegisterIoPortHandler(unsigned short,unsigned
   short,unsigned int,void * __ptr64,struct IVndCallback & __ptr64,int,void * __ptr64 & __ptr64)
   __ptr64 */

long __thiscall
VidNotificationDispatcher::RegisterIoPortHandler
          (VidNotificationDispatcher *this,ushort param_1,ushort param_2,uint param_3,void *param_4,
          IVndCallback *param_5,int param_6,void **param_7)

{
  VidNotificationDispatcher *pVVar1;
  bool bVar2;
  DWORD DVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  VND_HANDLER_CONTEXT *pVVar7;
  bool bVar8;
  bool bVar9;
  void *unaff_retaddr;
  
  pVVar1 = this + 0x1790;
  DVar3 = GetCurrentThreadId();
  LOCK();
  uVar4 = *(uint *)pVVar1;
  bVar8 = uVar4 == 0;
  if (bVar8) {
    *(uint *)pVVar1 = 1;
    uVar4 = 0;
  }
  UNLOCK();
  if (bVar8) {
LAB_14020ec94:
    *(DWORD *)(this + 0x1794) = DVar3;
  }
  else {
    if (*(DWORD *)(this + 0x1794) != DVar3) {
      do {
        while (((uVar4 & 1) != 0 || (3 < uVar4))) {
          iVar6 = RrwpLockWait(pVVar1,0xffffffff,1);
          if (iVar6 == 0) {
                    /* WARNING: Subroutine does not return */
            wil::details::in1diag3::Throw_Win32
                      (unaff_retaddr,0x2fe,"onecore\\vm\\common\\vml\\VmReaderWriterLock.h",0x102);
          }
          uVar4 = *(uint *)pVVar1;
        }
        LOCK();
        uVar5 = *(uint *)pVVar1;
        if (uVar4 == uVar5) {
          *(uint *)pVVar1 = uVar4 + 1;
          uVar5 = uVar4;
        }
        UNLOCK();
        bVar8 = uVar5 != uVar4;
        uVar4 = uVar5;
      } while (bVar8);
      goto LAB_14020ec94;
    }
    *(int *)(this + 0x1798) = *(int *)(this + 0x1798) + 1;
  }
  bVar2 = false;
  pVVar7 = CreateHandlerContext(this,8,param_4,param_5,param_6);
  bVar8 = bVar2;
  if (pVVar7 == (VND_HANDLER_CONTEXT *)0x0) {
    DVar3 = GetLastError();
    if (0 < (int)DVar3) {
      DVar3 = DVar3 & 0xffff | 0x80070000;
    }
    wil::details::in1diag3::Log_Hr
              (unaff_retaddr,0x3dd,"onecore\\vm\\worker\\vidpartition\\vnd.cpp",-0x7fff0001);
    iVar6 = VmlIsDebugTraceEnabled(0);
    bVar8 = false;
    if (iVar6 != 0) {
      VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_140274058);
      bVar8 = bVar2;
    }
LAB_14020ee3d:
    bVar9 = (int)DVar3 < 0;
    bVar2 = bVar8;
  }
  else {
    *(ushort *)(pVVar7 + 0xb0) = param_1;
    *(ushort *)(pVVar7 + 0xb2) = param_2;
    *(uint *)(pVVar7 + 0xb4) = param_3;
    iVar6 = RegisterIoPortHandlerForEmulator(this,pVVar7);
    if (iVar6 == 0) {
      DVar3 = GetLastError();
      if ((DVar3 & 0x1fff0000) == 0) {
        if (0 < (int)DVar3) {
          DVar3 = DVar3 & 0xffff | 0x80070000;
        }
      }
      else if (0 < (int)DVar3) {
        DVar3 = DVar3 & 0xfffffff | 0x80000000;
      }
      iVar6 = VmlIsDebugTraceEnabled(0x4000);
      if (iVar6 != 0) {
        VmlDebugTraceEx(0x4000,&PTR_u__s__1402740d0,L"Emulator::RegisterIoPortHandler failed");
      }
      goto LAB_14020ee3d;
    }
    bVar8 = true;
    iVar6 = VidRegisterIoPortHandler
                      (*(undefined8 *)(this + 0x28),param_1,param_2,param_3,pVVar7,pVVar7 + 0x70);
    if (iVar6 != 0) {
      *param_7 = pVVar7;
      *(undefined4 *)(pVVar7 + 0x88) = 1;
      DVar3 = 0;
      goto LAB_14020ee76;
    }
    DVar3 = GetLastError();
    if ((DVar3 & 0x1fff0000) == 0) {
      bVar9 = (int)DVar3 < 0;
      bVar2 = true;
      if (0 < (int)DVar3) {
        DVar3 = DVar3 & 0xffff | 0x80070000;
        goto LAB_14020ee3d;
      }
    }
    else {
      bVar9 = (int)DVar3 < 0;
      bVar2 = bVar8;
      if (0 < (int)DVar3) {
        DVar3 = DVar3 & 0xfffffff | 0x80000000;
        goto LAB_14020ee3d;
      }
    }
  }
  if (bVar9) {
    if (bVar2) {
      UnregisterIoPortHandlerForEmulator(this,pVVar7);
    }
    if (pVVar7 != (VND_HANDLER_CONTEXT *)0x0) {
      DeleteHandlerContext(this,pVVar7);
    }
  }
LAB_14020ee76:
  RrwLockRelease(pVVar1);
  return DVar3;
}

