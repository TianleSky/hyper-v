
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: bool __cdecl ICEndpoint::Connect(unsigned int) __ptr64 */

bool __thiscall ICEndpoint::Connect(ICEndpoint *this,uint param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  bool bVar1;
  char cVar2;
  longlong lVar3;
  void *unaff_retaddr;
  undefined1 auStack_48 [32];
  undefined4 local_28;
  undefined4 *local_20;
  undefined4 local_18 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_48;
  bVar1 = SetState(this,1,(ICEndpointState *)0x0);
  if (!bVar1) {
    return bVar1;
  }
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0xa8);
  EnterCriticalSection(lpCriticalSection);
  *(undefined4 *)(this + 0x108) = 0;
  *(undefined4 *)(this + 0x10c) = 0;
  LeaveCriticalSection(lpCriticalSection);
  cVar2 = (**(code **)(**(longlong **)(this + 0x88) + 0x40))(*(longlong **)(this + 0x88),0xffffffff)
  ;
  EnterCriticalSection(lpCriticalSection);
  bVar1 = false;
  if (cVar2 != '\0') {
    if (*(int *)(this + 0x98) == 1) {
      local_20 = local_18;
      local_18[0] = 0;
      local_28 = 0;
      lVar3 = _o__beginthreadex(0,0,DispatchThreadFunc,this);
      if (lVar3 != 0) {
        *(longlong *)(this + 0x90) = lVar3;
        bVar1 = true;
        goto LAB_180020d9a;
      }
      wil::details::in1diag3::Log_GetLastErrorMsg
                (unaff_retaddr,0x27d,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
                 "Failed to create thread");
    }
    (**(code **)(**(longlong **)(this + 0x88) + 8))(*(longlong **)(this + 0x88),0);
    bVar1 = false;
  }
LAB_180020d9a:
  SetState(this,(uint)bVar1 * 2,(ICEndpointState *)0x0);
  LeaveCriticalSection(lpCriticalSection);
  return bVar1;
}

