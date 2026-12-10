// ===== StartIo @ 180012d68 (StartIo) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl VTpmDevice::StartIo(void) __ptr64 */

long __thiscall VTpmDevice::StartIo(VTpmDevice *this)

{
  uchar uVar1;
  int iVar2;
  DWORD DVar3;
  CLIENT_CALL_RETURN CVar4;
  undefined7 extraout_var;
  HANDLE pvVar5;
  undefined7 extraout_var_00;
  undefined8 in_R9;
  undefined8 uVar6;
  bool bVar7;
  undefined1 auStackY_b8 [32];
  LARGE_INTEGER local_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStackY_b8;
  iVar2 = 0;
  local_30.QuadPart = 0;
  bVar7 = 0x801 < *(uint *)(this + 0x28c);
  if ((*(longlong *)(this + 0x2c0) == 0) && (*(longlong *)(this + 0x248) == 0)) {
    if ((*(longlong *)(this + 0x298) == 0) && (0x801 < *(uint *)(this + 0x28c))) {
      uVar6 = *(undefined8 *)(this + 0x268);
      CVar4 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,9,(void *)0x0);
      iVar2 = (int)CVar4.Simple;
      if (iVar2 < 0) {
        uVar1 = VmlIsDebugTraceEnabled(0x4163);
        if ((int)CONCAT71(extraout_var,uVar1) != 0) {
          VmlDebugTrace(0x4163,L"RpcVTpmCreateReport failed (0x%x).",CVar4.Simple & 0xffffffff,uVar6
                       );
        }
        bVar7 = false;
        iVar2 = 0;
      }
    }
    pvVar5 = CreateWaitableTimerW((LPSECURITY_ATTRIBUTES)0x0,1,(LPCWSTR)0x0);
    *(HANDLE *)(this + 0x2c0) = pvVar5;
    if (pvVar5 != (HANDLE)0x0) {
      if (bVar7) {
        local_30.QuadPart = -10000;
        SetWaitableTimer(pvVar5,&local_30,0,(PTIMERAPCROUTINE)0x0,(LPVOID)0x0,0);
      }
      ResetEvent(*(HANDLE *)(this + 600));
      pvVar5 = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0,s_ExecuteTpmCommand,this,0,(LPDWORD)0x0);
      *(HANDLE *)(this + 0x248) = pvVar5;
      if (pvVar5 != (HANDLE)0x0) {
        return iVar2;
      }
    }
    DVar3 = GetLastError();
    if (0 < (int)DVar3) {
      DVar3 = DVar3 & 0xffff | 0x80070000;
    }
  }
  else {
    DVar3 = 0x8000ffff;
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"Timer or worker thread exists, not expected (0x%x).",0x8000ffff,in_R9);
    }
  }
  return DVar3;
}

