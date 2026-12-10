
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* protected: bool __cdecl ICTransport::PerformIoOperation(void * __ptr64,void const *
   __ptr64,unsigned int,unsigned int & __ptr64,unsigned long,unsigned int) __ptr64 */

bool __thiscall
ICTransport::PerformIoOperation
          (ICTransport *this,void *param_1,void *param_2,uint param_3,uint *param_4,ulong param_5,
          uint param_6)

{
  LPCRITICAL_SECTION lpCriticalSection;
  ICTransport *pIVar1;
  bool bVar2;
  DWORD DVar3;
  int iVar4;
  BOOL BVar5;
  uint uVar6;
  char *pcVar7;
  void *unaff_retaddr;
  undefined1 auStackY_a8 [32];
  void *local_78;
  _OVERLAPPED local_70;
  ulonglong local_50;
  
  local_50 = __security_cookie ^ (ulonglong)auStackY_a8;
  local_78 = (void *)0x0;
  local_70.Internal = 0;
  local_70.InternalHigh = 0;
  local_70.u.Pointer = (PVOID)0x0;
  local_70.hEvent = (HANDLE)0x0;
  bVar2 = ICAsyncCtrl::Initialize((ICAsyncCtrl *)&local_78);
  if (bVar2) {
LAB_180022feb:
    do {
      bVar2 = IoStart(this,param_5);
      if (bVar2) {
        lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x40);
        EnterCriticalSection(lpCriticalSection);
        if (((byte)this[0x38] & 0xc) == 4) {
          if (param_2 == (void *)0x0) {
            iVar4 = ReadFile(*(HANDLE *)(this + 0x18),param_1,param_3,param_4,&local_70);
          }
          else {
            iVar4 = WriteFile(*(HANDLE *)(this + 0x18),param_2,param_3,param_4,&local_70);
          }
          if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
            LeaveCriticalSection(lpCriticalSection);
          }
          if (iVar4 != 0) {
LAB_1800231f0:
            LOCK();
            pIVar1 = this + 0x28;
            iVar4 = *(int *)pIVar1;
            *(int *)pIVar1 = *(int *)pIVar1 + -1;
            UNLOCK();
            if (iVar4 == -0x7fffffff) {
              SetEvent(*(HANDLE *)(this + 0x30));
            }
            SetLastError(0);
            ICAsyncCtrl::~ICAsyncCtrl((ICAsyncCtrl *)&local_78);
            return true;
          }
          DVar3 = GetLastError();
          if (DVar3 == 0x3e5) {
            bVar2 = ICEventMonitor::WaitForEvent
                              (*(ICEventMonitor **)(this + 0x20),local_78,(bool)(~(byte)param_5 & 1)
                               ,param_6);
            if (!bVar2) {
              EnterCriticalSection(lpCriticalSection);
              if (((byte)this[0x38] & 4) != 0) {
                CancelIoSynchronous(this,(ICAsyncCtrl *)&local_78);
              }
              goto LAB_18002323e;
            }
            BVar5 = GetOverlappedResult(local_78,&local_70,param_4,0);
            if ((BVar5 != 0) && ((param_2 == (void *)0x0 || (*param_4 == param_3))))
            goto LAB_1800231f0;
            DVar3 = GetLastError();
            if (DVar3 == 0x3e3) {
              LOCK();
              pIVar1 = this + 0x28;
              iVar4 = *(int *)pIVar1;
              *(int *)pIVar1 = *(int *)pIVar1 + -1;
              UNLOCK();
              if (iVar4 == -0x7fffffff) {
                SetEvent(*(HANDLE *)(this + 0x30));
              }
              goto LAB_180022feb;
            }
            DVar3 = GetLastError();
            if (DVar3 != 0x6d) {
              pcVar7 = "Getting the overlapped result from IO failed. IOOperation: %ws";
              uVar6 = 0x2fd;
              goto LAB_180023190;
            }
          }
          else {
            pcVar7 = "The IO operation failed. IOOperation: %ws";
            uVar6 = 0x2df;
LAB_180023190:
            wil::details::in1diag3::Log_GetLastErrorMsg
                      (unaff_retaddr,uVar6,"onecore\\vm\\ic\\framework\\ictransport.cpp",pcVar7);
          }
        }
        else {
          SetLastError(0x45d);
LAB_18002323e:
          if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
            LeaveCriticalSection(lpCriticalSection);
          }
        }
        LOCK();
        pIVar1 = this + 0x28;
        iVar4 = *(int *)pIVar1;
        *(int *)pIVar1 = *(int *)pIVar1 + -1;
        UNLOCK();
        if (iVar4 == -0x7fffffff) {
          SetEvent(*(HANDLE *)(this + 0x30));
        }
        goto LAB_180023273;
      }
      DVar3 = GetLastError();
    } while (DVar3 == 0x3e3);
    DVar3 = GetLastError();
    if ((DVar3 == 0x45d) || (DVar3 = GetLastError(), DVar3 == 0x50b)) goto LAB_180023273;
    pcVar7 = "Failed to start the IO operation. IOOperation: %ws";
    uVar6 = 0x2a4;
  }
  else {
    pcVar7 = "Failed to initialize async control. IOOperation: %ws";
    uVar6 = 0x289;
  }
  wil::details::in1diag3::Log_GetLastErrorMsg
            (unaff_retaddr,uVar6,"onecore\\vm\\ic\\framework\\ictransport.cpp",pcVar7);
LAB_180023273:
  ICAsyncCtrl::~ICAsyncCtrl((ICAsyncCtrl *)&local_78);
  return false;
}

