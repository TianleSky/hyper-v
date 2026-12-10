// ===== Tpm2SetPcrBanks @ 18000d104 (Tpm2SetPcrBanks) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x00018000d2e0) */
/* private: long __cdecl VTpmDevice::Tpm2SetPcrBanks(unsigned int,unsigned int,unsigned int *
   __ptr64) __ptr64 */

long __thiscall
VTpmDevice::Tpm2SetPcrBanks(VTpmDevice *this,uint param_1,uint param_2,uint *param_3)

{
  char cVar1;
  uchar uVar2;
  uint uVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  VTpmDevice *this_00;
  ulonglong uVar4;
  wchar_t *pwVar5;
  uint uVar6;
  ushort *puVar7;
  undefined2 *puVar8;
  longlong lVar9;
  undefined1 auStackY_e8 [32];
  uint uVar10;
  uint local_90;
  undefined2 local_88;
  uint local_86;
  undefined4 uStack_82;
  undefined8 uStack_7e;
  undefined4 local_76;
  undefined2 uStack_72;
  undefined1 uStack_70;
  undefined1 uStack_6f;
  undefined1 uStack_6e;
  uint uStack_6d;
  ushort uStack_69;
  char acStack_67 [31];
  undefined2 local_48;
  undefined8 local_46;
  undefined8 uStack_3e;
  undefined8 local_36;
  undefined4 local_2e;
  undefined2 local_2a;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStackY_e8;
  _uStack_69 = 0;
  acStack_67[1] = '\0';
  acStack_67[2] = '\0';
  acStack_67[3] = '\0';
  acStack_67[4] = '\0';
  acStack_67[5] = '\0';
  acStack_67[6] = '\0';
  acStack_67[7] = '\0';
  acStack_67[8] = '\0';
  acStack_67[9] = '\0';
  acStack_67[10] = '\0';
  acStack_67[0xb] = '\0';
  acStack_67[0xc] = '\0';
  acStack_67[0xd] = '\0';
  acStack_67[0xe] = '\0';
  acStack_67[0xf] = '\0';
  acStack_67[0x10] = '\0';
  acStack_67[0x11] = '\0';
  acStack_67[0x12] = '\0';
  acStack_67[0x13] = '\0';
  acStack_67[0x14] = '\0';
  acStack_67[0x15] = '\0';
  acStack_67[0x16] = '\0';
  acStack_67[0x17] = '\0';
  acStack_67[0x18] = '\0';
  acStack_67[0x19] = '\0';
  acStack_67[0x1a] = '\0';
  acStack_67[0x1b] = 0;
  local_48 = 0;
  local_46 = 0;
  uStack_3e = 0;
  local_36 = 0;
  local_2e = 0;
  local_2a = 0;
  local_90 = 0;
  if (param_2 == 0) {
    uVar3 = 0x80070057;
  }
  else {
    local_88 = 0x280;
    uStack_7e = 0x90000000c000040;
    local_76 = 0x9000040;
    uStack_72 = 0;
    uStack_70 = 0;
    uStack_6f = 0;
    uStack_6e = 0;
    uVar4 = 0;
    puVar7 = (ushort *)((longlong)&g_HashAlgToId + 4);
    lVar9 = 5;
    do {
      uVar3 = *(uint *)(puVar7 + -2);
      if ((param_1 & uVar3) != 0) {
        (&uStack_69)[uVar4 * 3] = *puVar7 >> 8 | *puVar7 << 8;
        acStack_67[uVar4 * 6] = '\x03';
        cVar1 = -((uVar3 & param_2) != 0);
        acStack_67[uVar4 * 6 + 1] = cVar1;
        acStack_67[uVar4 * 6 + 2] = cVar1;
        acStack_67[uVar4 * 6 + 3] = cVar1;
        uVar4 = (ulonglong)((int)uVar4 + 1);
      }
      puVar7 = puVar7 + 3;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
    uVar3 = (uint)uVar4;
    uStack_6d = uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18;
    uVar3 = uVar3 * 6 + 0x1f;
    _local_86 = CONCAT44(0x2b010000,
                         uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8 |
                         uVar3 * 0x1000000);
    uVar10 = 0x20;
    puVar8 = &local_88;
    uVar6 = 0x3d;
    uVar3 = RpcVTpmExecuteCommand(*(undefined8 *)(this + 0x268));
    if ((int)uVar3 < 0) {
      uVar2 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var,uVar2) == 0) {
        return uVar3;
      }
      uVar4 = (ulonglong)uVar3;
      pwVar5 = L"RpcVTpmExecuteCommand failed (0x%x).";
    }
    else {
      this_00 = (VTpmDevice *)0x4163;
      uVar2 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
        this_00 = (VTpmDevice *)0x4163;
        uVar6 = local_90;
        VmlDebugTrace(0x4163,L"TPM2_CC_PCR_Allocate replySize (%d), HeaderSize (%d).",0,
                      (ulonglong)
                      ((uint)local_46 >> 0x18 | ((uint)local_46 & 0xff0000) >> 8 |
                       ((uint)local_46 & 0xff00) << 8 | (uint)local_46 << 0x18));
      }
      puVar8 = &local_48;
      Tpm2LogResponse(this_00,&local_88,uVar6,puVar8,uVar10);
      uVar3 = local_46._4_4_ >> 0x18 | (local_46._4_4_ & 0xff0000) >> 8 |
              (local_46._4_4_ & 0xff00) << 8 | local_46._4_4_ << 0x18;
      *param_3 = uVar3;
      if (uVar3 == 0) {
        uVar3 = Tpm2ResetDevice(this);
        if (-1 < (int)uVar3) {
          return uVar3;
        }
        uVar2 = VmlIsDebugTraceEnabled(0x4163);
        if ((int)CONCAT71(extraout_var_01,uVar2) == 0) {
          return uVar3;
        }
        uVar4 = (ulonglong)uVar3;
        pwVar5 = L"Tpm2ResetDevice failed (0x%x).";
      }
      else {
        uVar3 = 0x80004005;
        uVar2 = VmlIsDebugTraceEnabled(0x4163);
        if ((int)CONCAT71(extraout_var_02,uVar2) == 0) {
          return -0x7fffbffb;
        }
        uVar4 = (ulonglong)*param_3;
        pwVar5 = L"TPM2_CC_PCR_Allocate failed (0x%x).";
      }
    }
    VmlDebugTrace(0x4163,pwVar5,uVar4,puVar8);
  }
  return uVar3;
}

