// ===== ExecuteTpmCommandFromGuest @ 18000f604 (ExecuteTpmCommandFromGuest) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl VTpmDevice::ExecuteTpmCommandFromGuest(void) __ptr64 */

long __thiscall VTpmDevice::ExecuteTpmCommandFromGuest(VTpmDevice *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  uint uVar2;
  longlong lVar4;
  undefined1 auStack_68 [32];
  undefined4 local_48;
  undefined4 *local_40;
  undefined8 local_38;
  uint local_28;
  VTpmDevice *local_20;
  undefined4 local_18 [2];
  ulonglong local_10;
  ulonglong uVar3;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_68;
  local_20 = this;
  ResetEvent(*(HANDLE *)(this + 0x250));
  lVar4 = *(longlong *)(this + 0x158);
  uVar2 = *(uint *)(lVar4 + 2);
  uVar2 = uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8 | uVar2 << 0x18;
  uVar3 = (ulonglong)uVar2;
  if (uVar2 < 0x1001) {
    local_18[0] = 0;
    local_38 = *(undefined8 *)(this + 0x168);
    local_40 = local_18;
    local_48 = 0x1000;
    uVar2 = RpcVTpmExecuteCommand(*(undefined8 *)(this + 0x268));
    if (-1 < (int)uVar2) goto LAB_18000f6fc;
    local_28 = uVar2;
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      uVar3 = (ulonglong)uVar2;
      VmlDebugTrace(0x4163,L"RpcVTpmExecuteCommand failed (0x%x).",uVar3,lVar4);
    }
  }
  else {
    uVar2 = 0x8000ffff;
    local_28 = 0x8000ffff;
  }
  uVar1 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::TerminateService",uVar3,lVar4);
  }
  *(undefined4 *)(this + 0x174) = 1;
LAB_18000f6fc:
  *(undefined4 *)(this + 0x17c) = 0;
  return uVar2;
}

