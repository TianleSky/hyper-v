
/* protected: void __cdecl ICEndpoint::MsgDispatchStop(void) __ptr64 */

void __thiscall ICEndpoint::MsgDispatchStop(ICEndpoint *this)

{
  char cVar1;
  longlong *plVar2;
  DWORD DVar3;
  HANDLE hHandle;
  longlong *plVar4;
  longlong *plVar5;
  void *unaff_retaddr;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(this + 8));
  plVar4 = (longlong *)**(undefined8 **)(this + 0x30);
  while (plVar4 != *(longlong **)(this + 0x30)) {
    SetEvent(*(HANDLE *)(plVar4[5] + 0x18));
    plVar2 = (longlong *)plVar4[2];
    if (*(char *)((longlong)plVar2 + 0x19) == '\0') {
      cVar1 = *(char *)(*plVar2 + 0x19);
      plVar4 = plVar2;
      plVar2 = (longlong *)*plVar2;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*plVar2 + 0x19);
        plVar4 = plVar2;
        plVar2 = (longlong *)*plVar2;
      }
    }
    else {
      plVar2 = (longlong *)plVar4[1];
      plVar5 = plVar4;
      while ((plVar4 = plVar2, *(char *)((longlong)plVar4 + 0x19) == '\0' &&
             (plVar5 == (longlong *)plVar4[2]))) {
        plVar5 = plVar4;
        plVar2 = (longlong *)plVar4[1];
      }
    }
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(this + 8));
  hHandle = *(HANDLE *)(this + 0x90);
  if ((longlong)hHandle - 1U < 0xfffffffffffffffe) {
    do {
      DVar3 = WaitForSingleObject(hHandle,2000);
      if (DVar3 == 0) {
LAB_1800218fe:
        CloseHandle(*(HANDLE *)(this + 0x90));
        *(undefined8 *)(this + 0x90) = 0;
      }
      else if (DVar3 != 0x102) {
        wil::details::in1diag3::Log_GetLastErrorMsg
                  (unaff_retaddr,0x8c,"onecore\\vm\\ic\\framework\\ICUtilMisc.h","Wait failed");
        goto LAB_1800218fe;
      }
      hHandle = *(HANDLE *)(this + 0x90);
    } while (hHandle != (HANDLE)0x0);
  }
  return;
}

