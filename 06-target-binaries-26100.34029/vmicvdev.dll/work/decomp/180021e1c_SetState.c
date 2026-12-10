
/* protected: bool __cdecl ICEndpoint::SetState(enum ICEndpointState,enum ICEndpointState * __ptr64)
   __ptr64 */

bool __thiscall
ICEndpoint::SetState(ICEndpoint *this,ICEndpointState param_1,ICEndpointState *param_2)

{
  ICEndpoint *pIVar1;
  bool bVar2;
  
  bVar2 = false;
  EnterCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
  pIVar1 = this + 0x98;
  if (param_2 != (ICEndpointState *)0x0) {
    *param_2 = *(ICEndpointState *)pIVar1;
  }
  if (param_1 == 0) {
    bVar2 = true;
    *(uint *)pIVar1 = 0;
  }
  else {
    if (param_1 == 1) {
      if ((*(uint *)pIVar1 & 0xfffffffb) == 0) {
        bVar2 = true;
        *(uint *)pIVar1 = 1;
      }
      goto LAB_180021ee8;
    }
    if (param_1 == 2) {
      bVar2 = *(uint *)pIVar1 == 1;
    }
    else if (param_1 == 3) {
      bVar2 = *(uint *)pIVar1 != 0;
    }
    else {
      if (param_1 != 4) goto LAB_180021ee8;
      bVar2 = *(uint *)pIVar1 == 3;
    }
    if (bVar2 == false) goto LAB_180021ee8;
    *(ICEndpointState *)pIVar1 = param_1;
    if (param_1 == 2) {
      ResetEvent(*(HANDLE *)(this + 0xa0));
      goto LAB_180021ee8;
    }
    if (param_1 != 0) goto LAB_180021ee8;
  }
  SetEvent(*(HANDLE *)(this + 0xa0));
LAB_180021ee8:
  LeaveCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
  return bVar2;
}

