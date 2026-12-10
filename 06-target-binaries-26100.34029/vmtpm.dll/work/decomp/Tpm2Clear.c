// ===== Tpm2Clear @ 18000c864 (Tpm2Clear) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00018000c977) */
/* private: long __cdecl VTpmDevice::Tpm2Clear(unsigned int * __ptr64) __ptr64 */

long __thiscall VTpmDevice::Tpm2Clear(VTpmDevice *this,uint *param_1)

{
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  VTpmDevice *this_00;
  uint uVar3;
  undefined2 *puVar4;
  undefined1 auStackY_a8 [32];
  uint uVar5;
  undefined2 local_50;
  undefined8 local_4e;
  undefined8 uStack_46;
  undefined4 local_3e;
  undefined2 uStack_3a;
  undefined1 uStack_38;
  undefined1 uStack_37;
  undefined1 uStack_36;
  undefined2 local_30;
  undefined8 local_2e;
  undefined8 uStack_26;
  undefined1 local_1e;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_a8;
  local_30 = 0;
  local_2e = 0;
  uStack_26 = 0;
  local_1e = 0;
  *param_1 = 0;
  local_50 = 0x280;
  local_4e = 0x260100001b000000;
  uStack_46 = 0x90000000c000040;
  local_3e = 0x9000040;
  uStack_3a = 0;
  uStack_38 = 0;
  uStack_37 = 0;
  uStack_36 = 0;
  uVar5 = 0x13;
  puVar4 = &local_50;
  uVar3 = 0x1b;
  this_00 = *(VTpmDevice **)(this + 0x268);
  uVar2 = RpcVTpmExecuteCommand(this_00);
  if ((int)uVar2 < 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"RpcVTpmExecuteCommand failed (0x%x).",(ulonglong)uVar2,puVar4);
    }
  }
  else {
    uVar2 = 0x80004005;
    puVar4 = &local_30;
    Tpm2LogResponse(this_00,&local_50,uVar3,puVar4,uVar5);
    *param_1 = local_2e._4_4_ >> 0x18 | (local_2e._4_4_ & 0xff0000) >> 8 |
               (local_2e._4_4_ & 0xff00) << 8 | local_2e._4_4_ << 0x18;
  }
  if (((int)uVar2 < 0) &&
     (uVar1 = VmlIsDebugTraceEnabled(0x4163), (int)CONCAT71(extraout_var_00,uVar1) != 0)) {
    VmlDebugTrace(0x4163,L"Tpm2Clear failed (0x%x).",(ulonglong)uVar2,puVar4);
  }
  return uVar2;
}

