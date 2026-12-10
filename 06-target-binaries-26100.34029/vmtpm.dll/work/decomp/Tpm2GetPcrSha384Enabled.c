// ===== Tpm2GetPcrSha384Enabled @ 18000cb8c (Tpm2GetPcrSha384Enabled) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00018000cca6) */
/* WARNING: Removing unreachable block (ram,0x00018000ccb1) */
/* WARNING: Removing unreachable block (ram,0x00018000cccf) */
/* WARNING: Removing unreachable block (ram,0x00018000ccd4) */
/* WARNING: Removing unreachable block (ram,0x00018000ccf1) */
/* WARNING: Removing unreachable block (ram,0x00018000ccfd) */
/* WARNING: Removing unreachable block (ram,0x00018000cd03) */
/* WARNING: Removing unreachable block (ram,0x00018000cd0c) */
/* WARNING: Removing unreachable block (ram,0x00018000cd11) */
/* WARNING: Removing unreachable block (ram,0x00018000cce1) */
/* WARNING: Removing unreachable block (ram,0x00018000ccec) */
/* private: int __cdecl VTpmDevice::Tpm2GetPcrSha384Enabled(void) __ptr64 */

int __thiscall VTpmDevice::Tpm2GetPcrSha384Enabled(VTpmDevice *this)

{
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined2 *puVar3;
  undefined1 auStackY_b8 [32];
  undefined2 local_68;
  undefined8 local_66;
  undefined4 uStack_5e;
  undefined4 uStack_5a;
  undefined4 uStack_56;
  undefined2 local_50;
  undefined8 local_4e;
  undefined5 uStack_46;
  undefined4 uStack_41;
  undefined7 uStack_3d;
  undefined8 uStack_36;
  undefined8 local_2e;
  undefined4 local_26;
  undefined2 local_22;
  undefined1 local_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_b8;
  uStack_5a = 0;
  local_50 = 0;
  local_4e = 0;
  uStack_46 = 0;
  uStack_41 = 0;
  uStack_3d = 0;
  uStack_36 = 0;
  local_2e = 0;
  local_26 = 0;
  local_22 = 0;
  local_20 = 0;
  local_68 = 0x180;
  local_66 = 0x7a01000016000000;
  uStack_5e = 0x5000000;
  uStack_56 = 0x1000000;
  puVar3 = &local_68;
  uVar2 = RpcVTpmExecuteCommand(*(undefined8 *)(this + 0x268));
  if ((int)uVar2 < 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"RpcVTpmExecuteCommand failed (0x%x).",(ulonglong)uVar2,puVar3);
    }
  }
  else {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"TPM2_CC_GetCapability replySize (%d), HeaderSize (%d).",0,
                    (ulonglong)
                    ((uint)local_4e >> 0x18 | ((uint)local_4e & 0xff0000) >> 8 |
                     ((uint)local_4e & 0xff00) << 8 | (uint)local_4e << 0x18));
    }
  }
  return 1;
}

