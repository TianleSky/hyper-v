// ===== Tpm2ResetDevice @ 18000cf88 (Tpm2ResetDevice) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl VTpmDevice::Tpm2ResetDevice(void) __ptr64 */

long __thiscall VTpmDevice::Tpm2ResetDevice(VTpmDevice *this)

{
  longlong *plVar1;
  uchar uVar2;
  uint uVar3;
  CLIENT_CALL_RETURN CVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  wchar_t *pwVar5;
  LPVOID pvVar6;
  undefined1 auStack_68 [32];
  ulonglong local_48;
  undefined8 local_40;
  uint local_38;
  CLIENT_CALL_RETURN local_30;
  VTpmDevice *local_28;
  LPVOID local_20;
  undefined4 local_18 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_68;
  local_18[0] = 0;
  local_20 = (LPVOID)0x0;
  local_48 = *(ulonglong *)(this + 0x270);
  local_30 = (CLIENT_CALL_RETURN)0x0;
  pvVar6 = *(LPVOID *)(this + 0x268);
  local_28 = this;
  CVar4 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,3,(void *)0x0);
  local_38 = (uint)CVar4.Simple;
  local_30 = CVar4;
  if ((int)local_38 < 0) {
    uVar2 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar2) == 0) goto LAB_18000d0cc;
    pwVar5 = L"RpcVTpmShutdown in Tpm2ResetDevice FAILED (0x%x)";
  }
  else {
    plVar1 = *(longlong **)(this + 0xf8);
    if (plVar1 != (longlong *)0x0) {
      __castguard_check_failure_fastfail(*plVar1);
    }
    uVar3 = (**(code **)(*plVar1 + 0xd8))(plVar1,local_18,&local_20);
    CVar4.Simple._4_4_ = 0;
    CVar4.Simple._0_4_ = uVar3;
    if ((int)uVar3 < 0) goto LAB_18000d0cc;
    local_40 = 0;
    local_48 = local_48 & 0xffffffff00000000;
    pvVar6 = local_20;
    local_38 = RpcVTpmInitialize(*(undefined8 *)(this + 0x268));
    CVar4.Simple._4_4_ = 0;
    CVar4.Simple._0_4_ = local_38;
    if (-1 < (int)local_38) goto LAB_18000d0cc;
    uVar2 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar2) == 0) goto LAB_18000d0cc;
    pwVar5 = L"RpcVTpmInitialize in Tpm2ResetDevice failed (0x%x).";
  }
  VmlDebugTrace(0x4163,pwVar5,CVar4.Simple & 0xffffffff,pvVar6);
LAB_18000d0cc:
  if (local_20 != (LPVOID)0x0) {
    CoTaskMemFree(local_20);
  }
  return (long)CVar4.Simple;
}

