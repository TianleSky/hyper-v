
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: bool __cdecl ICEndpoint::Disconnect(bool) __ptr64 */

bool __thiscall ICEndpoint::Disconnect(ICEndpoint *this,bool param_1)

{
  bool bVar1;
  DWORD DVar2;
  void *unaff_retaddr;
  ICEndpointState local_res8 [2];
  
  local_res8[0] = 0;
  EnterCriticalSection((LPCRITICAL_SECTION)(this + 0xd0));
  bVar1 = SetState(this,3,local_res8);
  if (!bVar1) goto LAB_180020e74;
  if ((local_res8[0] != 1) && (local_res8[0] != 2)) {
    if (local_res8[0] == 3) {
      DVar2 = WaitForSingleObject(*(HANDLE *)(this + 0xa0),0xffffffff);
      if (DVar2 != 0) {
        wil::details::in1diag3::Log_GetLastErrorMsg
                  (unaff_retaddr,699,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
                   "Wait for thread failed");
      }
      goto LAB_180020e74;
    }
    if (local_res8[0] != 4) goto LAB_180020e74;
  }
  SetState(this,(uint)param_1 << 2,(ICEndpointState *)0x0);
  (**(code **)(**(longlong **)(this + 0x88) + 8))(*(longlong **)(this + 0x88),param_1);
  MsgDispatchStop(this);
LAB_180020e74:
  LeaveCriticalSection((LPCRITICAL_SECTION)(this + 0xd0));
  return true;
}

