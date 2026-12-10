
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual bool __cdecl ICTransportVMBusServer::OfferChannel(void) __ptr64 */

bool __thiscall ICTransportVMBusServer::OfferChannel(ICTransportVMBusServer *this)

{
  longlong *plVar1;
  code *pcVar2;
  HANDLE hObject;
  bool bVar3;
  DWORD dwErrCode;
  int iVar4;
  longlong lVar5;
  void *unaff_retaddr;
  undefined1 auStack_108 [32];
  HANDLE local_e8 [2];
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 local_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  HANDLE local_38;
  ulonglong local_30;
  
  local_30 = __security_cookie ^ (ulonglong)auStack_108;
  local_38 = (HANDLE)0xffffffffffffffff;
  if (*(longlong *)(this + 0x20) != 0) {
    ResetEvent(*(HANDLE *)(*(longlong *)(this + 0x20) + 8));
  }
  hObject = local_38;
  plVar1 = *(longlong **)(this + 0xa0);
  pcVar2 = *(code **)(*plVar1 + 0x18);
  if ((longlong)local_38 - 1U < 0xfffffffffffffffe) {
    dwErrCode = GetLastError();
    CloseHandle(hObject);
    SetLastError(dwErrCode);
  }
  local_38 = (HANDLE)0xffffffffffffffff;
  iVar4 = (*pcVar2)(plVar1);
  if (iVar4 < 0) {
    wil::details::in1diag3::Log_GetLastErrorMsg
              (unaff_retaddr,0x192,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
               "GetVmbusHandle failed");
    if ((longlong)local_38 - 1U < 0xfffffffffffffffe) {
      CloseHandle(local_38);
    }
    bVar3 = false;
  }
  else {
    memset(local_e8,0,0xb0);
    local_e8[0] = local_38;
    local_d8 = 0;
    local_d4 = *(undefined4 *)(this + 0x68);
    uStack_d0 = *(undefined4 *)(this + 0x6c);
    uStack_cc = *(undefined4 *)(this + 0x70);
    uStack_c8 = *(undefined4 *)(this + 0x74);
    local_c4 = *(undefined4 *)(this + 0x78);
    uStack_c0 = *(undefined4 *)(this + 0x7c);
    uStack_bc = *(undefined4 *)(this + 0x80);
    uStack_b8 = *(undefined4 *)(this + 0x84);
    local_b4 = 0;
    local_b0 = 0x20110000;
    if (this[0x98] != (ICTransportVMBusServer)0x0) {
      local_b0 = 0x21110000;
    }
    lVar5 = VmbusPipeServerOfferChannel(local_e8,0x40000000,4);
    bVar3 = 0xfffffffffffffffd < lVar5 - 1U;
    if (bVar3) {
      wil::details::in1diag3::Log_GetLastErrorMsg
                (unaff_retaddr,0x1b4,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
                 "VmbusPipeServerOfferChannel failed");
    }
    else {
      *(longlong *)(this + 0x18) = lVar5;
    }
    bVar3 = !bVar3;
    if ((longlong)local_38 - 1U < 0xfffffffffffffffe) {
      CloseHandle(local_38);
    }
  }
  return bVar3;
}

