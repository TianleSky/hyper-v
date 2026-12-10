// ===== Save_overload1 @ 180012570 (Save) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl VTpmDevice::Save(struct IVirtualDeviceRepository * __ptr64,enum
   VDEVStateFlags) __ptr64 */

long __thiscall
VTpmDevice::Save(VTpmDevice *this,IVirtualDeviceRepository *param_1,VDEVStateFlags param_2)

{
  bool bVar1;
  bool bVar2;
  uchar uVar3;
  uint uVar4;
  undefined7 extraout_var;
  CLIENT_CALL_RETURN CVar5;
  undefined7 extraout_var_00;
  uchar *_Dst;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined **this_00;
  wchar_t *pwVar6;
  undefined4 in_register_00000084;
  undefined8 uVar7;
  undefined8 in_R9;
  uchar *puVar8;
  undefined1 auStack_b8 [32];
  undefined8 local_98;
  uint *local_90;
  uchar *local_88;
  int local_78;
  undefined4 local_74;
  uchar *local_70;
  CLIENT_CALL_RETURN local_68;
  VTpmDevice *local_60;
  IVirtualDeviceRepository *local_58;
  uint local_50 [2];
  uchar local_48 [32];
  ulonglong local_28;
  
  uVar7 = CONCAT44(in_register_00000084,param_2);
  local_28 = __security_cookie ^ (ulonglong)auStack_b8;
  local_50[0] = 0;
  _Dst = (uchar *)0x0;
  local_70 = (uchar *)0x0;
  bVar2 = false;
  local_74 = 0;
  local_48[0] = '\0';
  local_48[1] = '\0';
  local_48[2] = '\0';
  local_48[3] = '\0';
  local_48[4] = '\0';
  local_48[5] = '\0';
  local_48[6] = '\0';
  local_48[7] = '\0';
  local_48[8] = '\0';
  local_48[9] = '\0';
  local_48[10] = '\0';
  local_48[0xb] = '\0';
  local_48[0xc] = '\0';
  local_48[0xd] = '\0';
  local_48[0xe] = '\0';
  local_48[0xf] = '\0';
  local_48[0x10] = '\0';
  local_48[0x11] = '\0';
  local_48[0x12] = '\0';
  local_48[0x13] = '\0';
  local_48[0x14] = '\0';
  local_48[0x15] = '\0';
  local_48[0x16] = '\0';
  local_48[0x17] = '\0';
  local_48[0x18] = '\0';
  local_48[0x19] = '\0';
  local_48[0x1a] = '\0';
  local_48[0x1b] = '\0';
  local_48[0x1c] = '\0';
  local_48[0x1d] = '\0';
  local_48[0x1e] = '\0';
  local_48[0x1f] = '\0';
  local_60 = this;
  local_58 = param_1;
  uVar3 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar3) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::Save",uVar7,in_R9);
  }
  VirtualDeviceBaseLegacy::Save((VirtualDeviceBaseLegacy *)this,param_1,param_2);
  local_98 = *(undefined8 *)(this + 600);
  local_68 = (CLIENT_CALL_RETURN)0x0;
  local_90 = local_50;
  puVar8 = *(uchar **)(this + 0x250);
  CVar5 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,5,(void *)0x0);
  local_78 = (int)CVar5.Simple;
  local_68 = CVar5;
  bVar1 = bVar2;
  if (local_78 < 0) {
    uVar3 = VmlIsDebugTraceEnabled(0x4163);
    bVar1 = false;
    if ((int)CONCAT71(extraout_var_00,uVar3) == 0) goto LAB_18001287e;
    pwVar6 = L"RpcVTpmGetRuntimeSize failed (0x%x).";
  }
  else {
    _Dst = CoTaskMemAlloc((ulonglong)local_50[0]);
    local_70 = _Dst;
    if (_Dst == (uchar *)0x0) {
      CVar5.Pointer = (void *)0x8007000e;
      goto LAB_18001287e;
    }
    memset(_Dst,0,(ulonglong)local_50[0]);
    local_98 = *(undefined8 *)(this + 600);
    local_68 = (CLIENT_CALL_RETURN)0x0;
    local_90 = (uint *)CONCAT44(local_90._4_4_,local_50[0]);
    puVar8 = *(uchar **)(this + 0x250);
    this_00 = &PTR_PTR_18001fa10;
    local_88 = _Dst;
    local_68 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,6,(void *)0x0);
    local_78 = (int)local_68.Simple;
    CVar5.Simple = local_68.Simple & 0xffffffff;
    if (-1 < local_78) {
      puVar8 = local_48;
      uVar4 = Sha256Hash((VTpmDevice *)this_00,_Dst,local_50[0],puVar8);
      CVar5.Simple._4_4_ = 0;
      CVar5.Simple._0_4_ = uVar4;
      if (-1 < (int)uVar4) {
        uVar4 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,1);
        CVar5.Simple._4_4_ = 0;
        CVar5.Simple._0_4_ = uVar4;
        if (-1 < (int)uVar4) {
          bVar1 = true;
          uVar4 = (**(code **)(*(longlong *)param_1 + 0x28))(param_1,*(undefined4 *)(this + 0x270));
          CVar5.Simple._4_4_ = 0;
          CVar5.Simple._0_4_ = uVar4;
          if (-1 < (int)uVar4) {
            puVar8 = (uchar *)(ulonglong)local_50[0];
            uVar4 = (**(code **)(*(longlong *)param_1 + 0xe8))
                              (param_1,L"vtpm_engine_runtime_state",_Dst);
            CVar5.Simple._4_4_ = 0;
            CVar5.Simple._0_4_ = uVar4;
            if (-1 < (int)uVar4) {
              if (0x801 < *(uint *)(this + 0x274)) {
                puVar8 = (uchar *)0x20;
                uVar4 = (**(code **)(*(longlong *)param_1 + 0xe8))
                                  (param_1,L"vtpm_engine_runtime_state_hash",local_48);
                CVar5.Simple._4_4_ = 0;
                CVar5.Simple._0_4_ = uVar4;
                if ((int)uVar4 < 0) goto LAB_18001287e;
              }
              puVar8 = (uchar *)0x48;
              if (*(int *)(this + 0x270) != 0x100) {
                puVar8 = (uchar *)0xd0;
              }
              uVar4 = (**(code **)(*(longlong *)param_1 + 0xe8))
                                (param_1,L"vtpm_device_saved_state",this + 0x158);
              CVar5.Simple._4_4_ = 0;
              CVar5.Simple._0_4_ = uVar4;
              if (-1 < (int)uVar4) {
                uVar4 = (**(code **)(*(longlong *)param_1 + 0x98))(param_1);
                CVar5.Simple._4_4_ = 0;
                CVar5.Simple._0_4_ = uVar4;
              }
            }
          }
        }
      }
      goto LAB_18001287e;
    }
    uVar3 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_01,uVar3) == 0) goto LAB_18001287e;
    pwVar6 = L"RpcVTpmGetRuntimeState failed (0x%x).";
  }
  VmlDebugTrace(0x4163,pwVar6,CVar5.Simple & 0xffffffff,puVar8);
  bVar1 = bVar2;
LAB_18001287e:
  if (_Dst != (uchar *)0x0) {
    CoTaskMemFree(_Dst);
  }
  if (bVar1) {
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
  }
  if ((int)CVar5.Simple < 0) {
    uVar3 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_02,uVar3) != 0) {
      VmlDebugTrace(0x4163,L"VTpmDevice::Save failed (0x%x).",CVar5.Simple & 0xffffffff,puVar8);
    }
  }
  return (int)CVar5.Simple;
}

