// ===== ExecutePendingPPI @ 18000f538 (ExecutePendingPPI) =====

/* private: long __cdecl VTpmDevice::ExecutePendingPPI(void) __ptr64 */

long __thiscall VTpmDevice::ExecutePendingPPI(VTpmDevice *this)

{
  uchar uVar1;
  uint uVar2;
  int iVar3;
  undefined7 extraout_var;
  uint uVar4;
  uint *in_R9;
  uint local_res8 [2];
  
  iVar3 = *(int *)(this + 0x1a4);
  uVar2 = 0;
  local_res8[0] = 0;
  if ((((iVar3 == 5) || (iVar3 == 0xe)) || (iVar3 == 0x15)) || (iVar3 == 0x16)) {
    uVar2 = Tpm2ClearControl(this,'\0');
    if (-1 < (int)uVar2) {
      uVar2 = Tpm2Clear(this,local_res8);
      goto LAB_18000f59b;
    }
  }
  else {
    if (iVar3 == 0x17) {
      in_R9 = local_res8;
      uVar2 = Tpm2SetPcrBanks(this,*(uint *)(this + 0x1bc),*(uint *)(this + 0x1b8),in_R9);
LAB_18000f59b:
      if ((int)uVar2 < 0) goto LAB_18000f5c6;
    }
    uVar4 = *(uint *)(this + 0x1a4);
    iVar3 = IsSupportedPPIOperation((VTpmDevice *)(ulonglong)uVar4,uVar4);
    if (iVar3 != 0) {
      *(uint *)(this + 0x1b4) = local_res8[0];
      *(uint *)(this + 0x1b0) = uVar4;
    }
    if (-1 < (int)uVar2) goto LAB_18000f5e8;
  }
LAB_18000f5c6:
  uVar1 = VmlIsDebugTraceEnabled(0x4163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0x4163,L"VTpmDevice::ExecutePendingPPI failed (0x%x).",(ulonglong)uVar2,in_R9);
  }
LAB_18000f5e8:
  *(undefined4 *)(this + 0x1a4) = 0;
  return uVar2;
}

