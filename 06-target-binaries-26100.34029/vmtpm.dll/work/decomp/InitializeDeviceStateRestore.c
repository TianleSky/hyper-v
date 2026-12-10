// ===== InitializeDeviceStateRestore @ 180010b88 (InitializeDeviceStateRestore) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl VTpmDevice::InitializeDeviceStateRestore(struct IVirtualDeviceRepository *
   __ptr64) __ptr64 */

long __thiscall
VTpmDevice::InitializeDeviceStateRestore(VTpmDevice *this,IVirtualDeviceRepository *param_1)

{
  longlong *plVar1;
  uint uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  uchar uVar6;
  uint uVar7;
  int iVar8;
  undefined7 extraout_var;
  uchar *_Dst;
  undefined7 extraout_var_00;
  longlong lVar9;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  IVirtualDeviceRepository *pIVar10;
  int iVar11;
  wchar_t *pwVar12;
  uchar *puVar13;
  int *piVar14;
  __uint64 _Var15;
  undefined8 in_R8;
  undefined8 uVar16;
  _EVENT_DESCRIPTOR *in_R9;
  undefined1 auStack_d8 [32];
  uint local_b8;
  uchar *local_b0;
  undefined4 local_a8;
  undefined4 uStack_a4;
  uint local_a0;
  uchar *local_98;
  VTpmDevice *local_90;
  IVirtualDeviceRepository *local_88;
  uint local_80 [2];
  _EVENT_DESCRIPTOR *local_78;
  uint local_70;
  int local_6c;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  _EVENT_DESCRIPTOR local_48;
  undefined8 local_38;
  undefined8 uStack_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStack_d8;
  local_80[0] = 0;
  _Dst = (uchar *)0x0;
  local_6c = 0;
  local_78 = (_EVENT_DESCRIPTOR *)0x0;
  local_70 = 0;
  local_48.Id = 0;
  local_48.Version = '\0';
  local_48.Channel = '\0';
  local_48.Level = '\0';
  local_48.Opcode = '\0';
  local_48.Task = 0;
  local_48.Keyword = 0;
  local_38 = 0;
  uStack_30 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0;
  local_90 = this;
  local_88 = param_1;
  uVar6 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar6) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::InitializeDeviceStateRestore",in_R8,in_R9);
  }
  iVar11 = 0;
  uVar7 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,0,0);
  bVar3 = false;
  if ((int)uVar7 < 0) goto LAB_180010f41;
  bVar5 = true;
  pIVar10 = param_1;
  uVar7 = VirtualDeviceBaseLegacy::VerifyVdevVersion
                    ((VirtualDeviceBaseLegacy *)(this + 0x18),param_1,*(uint *)(this + 0x288),in_R9)
  ;
  iVar11 = (int)pIVar10;
  bVar3 = bVar5;
  if ((int)uVar7 < 0) goto LAB_180010f41;
  iVar11 = -0x7ffdc0c8;
  uVar7 = (**(code **)(*(longlong *)param_1 + 0x120))(param_1,L"vtpm_engine_runtime_state",local_80)
  ;
  if ((int)uVar7 < 0) goto LAB_180010f41;
  _Dst = CoTaskMemAlloc((ulonglong)local_80[0]);
  local_98 = _Dst;
  if (_Dst == (uchar *)0x0) {
    uVar7 = 0x8007000e;
    goto LAB_180010f41;
  }
  memset(_Dst,0,(ulonglong)local_80[0]);
  in_R9 = (_EVENT_DESCRIPTOR *)(ulonglong)local_80[0];
  iVar11 = -0x7ffdc0c8;
  uVar7 = (**(code **)(*(longlong *)param_1 + 0xa8))(param_1,L"vtpm_engine_runtime_state",_Dst);
  if ((int)uVar7 < 0) goto LAB_180010f41;
  iVar11 = -0x7ffdc108;
  iVar8 = (**(code **)(*(longlong *)param_1 + 0x120))
                    (param_1,L"vtpm_engine_runtime_state_hash",&local_70);
  if (iVar8 < 0) {
LAB_180010ddc:
    in_R9 = (_EVENT_DESCRIPTOR *)0x48;
    if (*(int *)(this + 0x288) != 0x100) {
      in_R9 = (_EVENT_DESCRIPTOR *)0xd0;
    }
    iVar11 = -0x7ffdc138;
    uVar7 = (**(code **)(*(longlong *)param_1 + 0xa8))
                      (param_1,L"vtpm_device_saved_state",this + 0x170);
    if ((int)uVar7 < 0) goto LAB_180010f41;
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
    bVar5 = false;
    bVar4 = false;
    local_a8 = 0;
    plVar1 = *(longlong **)(this + 0xf8);
    if (plVar1 != (longlong *)0x0) {
      __castguard_check_failure_fastfail(*plVar1);
    }
    piVar14 = &local_6c;
    uVar7 = (**(code **)(*plVar1 + 0xd8))(plVar1,piVar14,&local_78);
    iVar11 = (int)piVar14;
    bVar3 = bVar5;
    if ((int)uVar7 < 0) goto LAB_180010f41;
    if (local_6c == 0) {
      uVar7 = 0x8000ffff;
      goto LAB_180010f41;
    }
    local_b8 = local_80[0];
    iVar11 = (int)*(undefined8 *)(this + 0x270);
    in_R9 = local_78;
    local_b0 = _Dst;
    uVar7 = RpcVTpmInitialize(*(undefined8 *)(this + 0x268));
    local_a0 = uVar7;
    bVar3 = bVar4;
    if (-1 < (int)uVar7) {
      *(undefined4 *)(this + 0x240) = 1;
      local_a8 = *(undefined4 *)(this + 0x18c);
      uStack_a4 = *(undefined4 *)(this + 400);
      _Var15 = *(__uint64 *)(this + 0x18c);
      if (_Var15 != 0) {
        MapSharedMemory(this,_Var15);
      }
      iVar11 = (int)_Var15;
      uVar7 = StartIo(this);
      if (-1 < (int)uVar7) {
        *(undefined4 *)(this + 0x128) = 0;
      }
      goto LAB_180010f41;
    }
    uVar6 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_02,uVar6) == 0) goto LAB_180010f41;
    pwVar12 = L"RpcVTpmInitialize failed (0x%x).";
    uVar2 = uVar7;
  }
  else {
    if (local_70 == 0x20) {
      in_R9 = (_EVENT_DESCRIPTOR *)0x20;
      iVar11 = -0x7ffdc108;
      pIVar10 = param_1;
      uVar7 = (**(code **)(*(longlong *)param_1 + 0xa8))
                        (param_1,L"vtpm_engine_runtime_state_hash",&local_68);
      if ((int)uVar7 < 0) goto LAB_180010f41;
      in_R9 = &local_48;
      puVar13 = _Dst;
      uVar7 = Sha256Hash((VTpmDevice *)pIVar10,_Dst,local_80[0],(uchar *)in_R9);
      iVar11 = (int)puVar13;
      if ((int)uVar7 < 0) goto LAB_180010f41;
      uVar16 = 0x20;
      iVar11 = (int)&local_68;
      lVar9 = RtlCompareMemory(&local_48);
      if (lVar9 != 0x20) {
        uVar7 = 0x8007000d;
        uVar6 = VmlIsDebugTraceEnabled(0x4163);
        if ((int)CONCAT71(extraout_var_01,uVar6) != 0) {
          iVar11 = -0x7ffdcd20;
          VmlDebugTrace(0x4163,L"Engine runtime state corrupted.",uVar16,in_R9);
        }
        goto LAB_180010f41;
      }
      goto LAB_180010ddc;
    }
    uVar7 = 0x8007000d;
    uVar6 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar6) == 0) goto LAB_180010f41;
    pwVar12 = L"Engine runtime hash size not expected (0x%x).";
    uVar2 = local_70;
    uVar7 = 0x8007000d;
  }
  VmlDebugTrace(0x4163,pwVar12,(ulonglong)uVar2,in_R9);
  iVar11 = (int)pwVar12;
  bVar3 = bVar5;
LAB_180010f41:
  if (_Dst != (uchar *)0x0) {
    CoTaskMemFree(_Dst);
  }
  if (local_78 != (_EVENT_DESCRIPTOR *)0x0) {
    CoTaskMemFree(local_78);
  }
  if (bVar3) {
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
  }
  if ((int)uVar7 < 0) {
    uVar6 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_03,uVar6) != 0) {
      iVar11 = -0x7ffdcce0;
      VmlDebugTrace(0x4163,L"VTpmDevice::InitializeDeviceStateRestore failed (0x%x).",
                    (ulonglong)uVar7,in_R9);
    }
    CleanupDeviceState(this,iVar11);
  }
  return uVar7;
}

