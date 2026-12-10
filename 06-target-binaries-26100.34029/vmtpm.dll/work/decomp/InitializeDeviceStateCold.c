// ===== InitializeDeviceStateCold @ 180010964 (InitializeDeviceStateCold) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl VTpmDevice::InitializeDeviceStateCold(void) __ptr64 */

long __thiscall VTpmDevice::InitializeDeviceStateCold(VTpmDevice *this)

{
  longlong *plVar1;
  uchar uVar2;
  uint uVar3;
  int iVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  ushort uVar5;
  int iVar6;
  undefined4 *puVar7;
  wchar_t *pwVar8;
  undefined8 in_R8;
  VTpmDevice **in_R9;
  undefined1 auStack_68 [32];
  undefined4 local_48;
  undefined8 local_40;
  uint local_38;
  VTpmDevice *local_30;
  VTpmDevice **local_28;
  undefined4 local_20 [2];
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_68;
  local_20[0] = 0;
  local_28 = (VTpmDevice **)0x0;
  local_30 = this;
  uVar2 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::InitializeDeviceStateCold",in_R8,in_R9);
  }
  plVar1 = *(longlong **)(this + 0xf8);
  if (plVar1 != (longlong *)0x0) {
    __castguard_check_failure_fastfail(*plVar1);
  }
  puVar7 = local_20;
  uVar3 = (**(code **)(*plVar1 + 0xd8))(plVar1,puVar7,&local_28);
  iVar6 = (int)puVar7;
  if ((int)uVar3 < 0) goto LAB_180010b1a;
  local_40 = 0;
  local_48 = 0;
  iVar6 = (int)*(undefined8 *)(this + 0x270);
  in_R9 = local_28;
  uVar3 = RpcVTpmInitialize(*(undefined8 *)(this + 0x268));
  local_38 = uVar3;
  if ((int)uVar3 < 0) {
    uVar2 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar2) == 0) goto LAB_180010b1a;
    pwVar8 = L"RpcVTpmInitialize failed (0x%x).";
    uVar5 = 0x4163;
  }
  else {
    *(undefined4 *)(this + 0x240) = 1;
    *(undefined4 *)(this + 0x128) = 0;
    uVar3 = ExecutePendingPPI(this);
    if ((int)uVar3 < 0) goto LAB_180010b1a;
    uVar3 = DefineNvRamForEkCert(this);
    if ((int)uVar3 < 0) {
      uVar2 = VmlIsDebugTraceEnabled(0x8163);
      if ((int)CONCAT71(extraout_var_01,uVar2) == 0) goto LAB_180010b1a;
      pwVar8 = L"DefineNvRamForEkCert failed (0x%x).";
    }
    else {
      if (*(uint *)(this + 0x28c) < 0x903) {
        iVar4 = Tpm2GetPcrSha384Enabled(this);
        if (iVar4 != 0) {
          local_30 = (VTpmDevice *)((ulonglong)local_30 & 0xffffffff00000000);
          in_R9 = &local_30;
          iVar6 = 7;
          uVar3 = Tpm2SetPcrBanks(this,7,3,(uint *)in_R9);
          if ((int)uVar3 < 0) goto LAB_180010b1a;
        }
      }
      uVar3 = Tpm2HierarchyControl(this,(uchar)iVar6);
      if ((int)uVar3 < 0) goto LAB_180010b1a;
      uVar3 = StartIo(this);
      if (-1 < (int)uVar3) goto LAB_180010b1a;
      uVar2 = VmlIsDebugTraceEnabled(0x8163);
      if ((int)CONCAT71(extraout_var_02,uVar2) == 0) goto LAB_180010b1a;
      pwVar8 = L"StartIo failed (0x%x).";
    }
    uVar5 = 0x8163;
  }
  VmlDebugTrace(uVar5,pwVar8,(ulonglong)uVar3,in_R9);
  iVar6 = (int)pwVar8;
LAB_180010b1a:
  if (local_28 != (VTpmDevice **)0x0) {
    CoTaskMemFree(local_28);
    local_28 = (VTpmDevice **)0x0;
  }
  if ((int)uVar3 < 0) {
    uVar2 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_03,uVar2) != 0) {
      iVar6 = -0x7ffdd240;
      VmlDebugTrace(0x4163,L"VTpmDevice::InitializeDeviceStateCold failed (0x%x).",(ulonglong)uVar3,
                    in_R9);
    }
    CleanupDeviceState(this,iVar6);
  }
  return uVar3;
}

