// ===== UndefineNvIndex @ 18000d490 (UndefineNvIndex) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl VTpmDevice::UndefineNvIndex(unsigned int) __ptr64 */

long __thiscall VTpmDevice::UndefineNvIndex(VTpmDevice *this,uint param_1)

{
  uchar uVar1;
  uint uVar2;
  uint uVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  void *pvVar4;
  TPMW8_AUTH_PROVIDER *this_00;
  undefined8 uVar5;
  undefined7 extraout_var_01;
  wchar_t *pwVar6;
  undefined8 in_R9;
  undefined1 auStack_318 [32];
  TPMW8_AUTH_PROVIDER *local_2f8;
  undefined **local_2e8;
  undefined8 local_2e0;
  undefined8 local_2d8;
  undefined4 local_2d0;
  undefined8 local_2c8;
  undefined8 local_2c0;
  undefined1 local_2b8;
  undefined2 local_2b0;
  void *local_2a8;
  TPMW8_NV_UndefineSpace local_298 [168];
  longlong local_1f0;
  undefined4 local_1d8;
  uint local_188;
  TPMW82B_BUFFER local_180 [72];
  TPMW8_NV_ReadPublic local_138 [164];
  int local_94;
  uint local_74;
  ushort local_30;
  uchar *local_28;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_318;
  memset(local_138,0,0x118);
  tpm12class::TPMW8_NV_ReadPublic::TPMW8_NV_ReadPublic(local_138);
  memset(local_298,0,0x160);
  tpm12class::TPMW8_NV_UndefineSpace::TPMW8_NV_UndefineSpace(local_298);
  memset(&local_2e8,0,0x48);
  local_2e0 = 0;
  local_2d8 = 0;
  uVar3 = 0;
  local_2d0 = 0;
  local_2c8 = 0;
  local_2c0 = 0;
  local_2b8 = 0;
  local_2e8 = &tpm12class::TPMW82B_BUFFER::_vftable_;
  local_2b0 = 0;
  local_2a8 = (void *)0x0;
  local_74 = param_1;
  uVar2 = tpm12class::TPMW8_COMMAND::Execute((TPMW8_COMMAND *)local_138,(void *)0x0);
  if ((int)uVar2 < 0) {
    if (local_94 == 0x18b) {
      uVar1 = VmlIsDebugTraceEnabled(0xc163);
      if ((int)CONCAT71(extraout_var,uVar1) != 0) {
        VmlDebugTrace(0xc163,L"NV index handle not found (0x%x).",(ulonglong)uVar2,in_R9);
      }
      goto LAB_18000d6ab;
    }
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    uVar3 = uVar2;
    if ((int)CONCAT71(extraout_var_00,uVar1) == 0) goto LAB_18000d6ab;
    pwVar6 = L"nv_ReadPublic.Execute failed (0x%x).";
  }
  else {
    local_1d8 = 0x4000000c;
    local_188 = param_1;
    tpm12class::TPMW82B_BUFFER::CopyFrom(local_180,local_28,(ulonglong)local_30);
    local_2b0 = 0;
    pvVar4 = operator_new__(0);
    local_2a8 = pvVar4;
    if (*(undefined8 **)(local_1f0 + 0x308) != (undefined8 *)0x0) {
      (**(code **)**(undefined8 **)(local_1f0 + 0x308))();
      *(undefined8 *)(local_1f0 + 0x308) = 0;
    }
    this_00 = operator_new(0x178);
    local_2f8 = this_00;
    memset(this_00,0,0x178);
    uVar5 = tpm12class::TPMW8_AUTH_PROVIDER::TPMW8_AUTH_PROVIDER
                      (this_00,(TPMW82B_BUFFER *)&local_2e8);
    *(undefined8 *)(local_1f0 + 0x308) = uVar5;
    if (*(longlong *)(local_1f0 + 0x308) == 0) {
      uVar3 = 0x80070008;
      goto LAB_18000d6ab;
    }
    operator_delete__(pvVar4);
    local_2a8 = (void *)0x0;
    uVar3 = tpm12class::TPMW8_COMMAND::Execute((TPMW8_COMMAND *)local_298,(void *)0x0);
    if ((-1 < (int)uVar3) ||
       (uVar1 = VmlIsDebugTraceEnabled(0x4163), (int)CONCAT71(extraout_var_01,uVar1) == 0))
    goto LAB_18000d6ab;
    pwVar6 = L"nv_UndefineSpace.Execute failed (0x%x).";
  }
  VmlDebugTrace(0x4163,pwVar6,(ulonglong)uVar3,in_R9);
LAB_18000d6ab:
  tpm12class::TPMW82B_BUFFER::~TPMW82B_BUFFER((TPMW82B_BUFFER *)&local_2e8);
  tpm12class::TPMW8_NV_UndefineSpace::~TPMW8_NV_UndefineSpace(local_298);
  tpm12class::TPMW8_NV_ReadPublic::~TPMW8_NV_ReadPublic(local_138);
  return uVar3;
}

