// ===== WriteNvIndex @ 18000d700 (WriteNvIndex) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl VTpmDevice::WriteNvIndex(unsigned int,unsigned char * __ptr64,unsigned
   short) __ptr64 */

long __thiscall
VTpmDevice::WriteNvIndex(VTpmDevice *this,uint param_1,uchar *param_2,ushort param_3)

{
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined8 *puVar3;
  TPMW8_AUTH_PROVIDER *this_00;
  undefined8 uVar4;
  undefined7 extraout_var_01;
  wchar_t *pwVar5;
  ulonglong uVar6;
  undefined6 in_register_0000008a;
  undefined8 uVar7;
  undefined1 auStack_398 [32];
  TPMW8_AUTH_PROVIDER *local_378;
  undefined **local_368;
  undefined8 local_360;
  undefined8 local_358;
  undefined4 local_350;
  undefined8 local_348;
  undefined8 local_340;
  undefined1 local_338;
  undefined2 local_330;
  undefined8 *local_328;
  undefined **local_318 [21];
  longlong local_270;
  uint local_258;
  undefined **local_250;
  undefined8 local_248;
  undefined8 local_240;
  undefined4 local_238;
  undefined8 local_230;
  undefined8 local_228;
  undefined1 local_220;
  undefined2 local_218;
  undefined8 local_210;
  uint local_208;
  undefined **local_200;
  undefined8 local_1f8;
  undefined8 local_1f0;
  undefined4 local_1e8;
  undefined8 local_1e0;
  undefined8 local_1d8;
  undefined1 local_1d0;
  undefined2 local_1c8;
  undefined8 local_1c0;
  undefined **local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined4 local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined1 local_188;
  ushort local_180;
  void *local_178;
  undefined2 local_170;
  TPMW8_NV_ReadPublic local_168 [196];
  uint local_a4;
  longlong local_a0;
  ushort local_60;
  uchar *local_58;
  ulonglong local_48;
  
  uVar7 = CONCAT62(in_register_0000008a,param_3);
  local_48 = __security_cookie ^ (ulonglong)auStack_398;
  uVar6 = (ulonglong)param_3;
  memset(local_168,0,0x118);
  tpm12class::TPMW8_NV_ReadPublic::TPMW8_NV_ReadPublic(local_168);
  memset(local_318,0,0x1b0);
  tpm12class::TPMW8_COMMAND::TPMW8_COMMAND((TPMW8_COMMAND *)local_318);
  local_318[0] = &tpm12class::TPMW8_NV_Write::_vftable_;
  local_248 = 0;
  local_240 = 0;
  local_238 = 0;
  local_230 = 0;
  local_228 = 0;
  local_220 = 0;
  local_250 = &tpm12class::TPMW82B_BUFFER::_vftable_;
  local_218 = 0;
  local_210 = 0;
  local_1f8 = 0;
  local_1f0 = 0;
  local_1e8 = 0;
  local_1e0 = 0;
  local_1d8 = 0;
  local_1d0 = 0;
  local_200 = &tpm12class::TPMW82B_BUFFER::_vftable_;
  local_1c8 = 0;
  local_1c0 = 0;
  local_1b0 = 0;
  local_1a8 = 0;
  local_1a0 = 0;
  local_198 = 0;
  local_190 = 0;
  local_188 = 0;
  local_1b8 = &tpm12class::TPMW82B_BUFFER::_vftable_;
  local_180 = 0;
  local_178 = (void *)0x0;
  tpm12class::TPMW8_NV_Write::Clear((TPMW8_NV_Write *)local_318,'\x01');
  memset(&local_368,0,0x48);
  local_360 = 0;
  local_358 = 0;
  local_350 = 0;
  local_348 = 0;
  local_340 = 0;
  local_338 = 0;
  local_368 = &tpm12class::TPMW82B_BUFFER::_vftable_;
  local_330 = 0;
  local_328 = (undefined8 *)0x0;
  if ((param_2 == (uchar *)0x0) || (param_3 == 0)) {
    tpm12class::TPMW82B_BUFFER::~TPMW82B_BUFFER((TPMW82B_BUFFER *)&local_368);
    tpm12class::TPMW8_NV_Write::~TPMW8_NV_Write((TPMW8_NV_Write *)local_318);
    tpm12class::TPMW8_NV_ReadPublic::~TPMW8_NV_ReadPublic(local_168);
    return -0x7ff8ffa9;
  }
  local_a4 = param_1;
  uVar2 = tpm12class::TPMW8_COMMAND::Execute((TPMW8_COMMAND *)local_168,(void *)0x0);
  if ((int)uVar2 < 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) == 0) goto LAB_18000da99;
    pwVar5 = L"nv_ReadPublic.Execute failed (0x%x)";
  }
  else {
    if (*(ushort *)(local_a0 + 0x90) < param_3) {
      uVar1 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
        VmlDebugTrace(0x4163,
                      L"Size of Defined NV space is too small. Existing size:(0x%04x). Size to be written:(0x%04x)"
                      ,(ulonglong)*(ushort *)(local_a0 + 0x90),uVar6);
      }
      uVar2 = 0x8007007a;
      goto LAB_18000da99;
    }
    puVar3 = operator_new__(8);
    *puVar3 = 0;
    *puVar3 = *(undefined8 *)(this + 0x1c0);
    local_330 = 8;
    local_328 = puVar3;
    if (*(undefined8 **)(local_270 + 0x308) != (undefined8 *)0x0) {
      (**(code **)**(undefined8 **)(local_270 + 0x308))();
      *(undefined8 *)(local_270 + 0x308) = 0;
    }
    this_00 = operator_new(0x178);
    local_378 = this_00;
    memset(this_00,0,0x178);
    uVar4 = tpm12class::TPMW8_AUTH_PROVIDER::TPMW8_AUTH_PROVIDER
                      (this_00,(TPMW82B_BUFFER *)&local_368);
    *(undefined8 *)(local_270 + 0x308) = uVar4;
    if (*(longlong *)(local_270 + 0x308) == 0) {
      uVar2 = 0x80070008;
      goto LAB_18000da99;
    }
    operator_delete__(puVar3);
    local_328 = (undefined8 *)0x0;
    *(undefined1 *)(local_270 + 0x2f8) = 1;
    local_258 = param_1;
    local_208 = param_1;
    tpm12class::TPMW82B_BUFFER::CopyFrom((TPMW82B_BUFFER *)&local_200,local_58,(ulonglong)local_60);
    local_180 = param_3;
    if (local_178 != (void *)0x0) {
      operator_delete__(local_178);
      local_178 = (void *)0x0;
      uVar6 = (ulonglong)local_180;
    }
    local_178 = operator_new__(uVar6);
    memset(local_178,0,(ulonglong)local_180);
    memcpy(local_178,param_2,(ulonglong)local_180);
    local_170 = 0;
    uVar2 = tpm12class::TPMW8_COMMAND::Execute((TPMW8_COMMAND *)local_318,(void *)0x0);
    if ((-1 < (int)uVar2) ||
       (uVar1 = VmlIsDebugTraceEnabled(0x4163), (int)CONCAT71(extraout_var_01,uVar1) == 0))
    goto LAB_18000da99;
    pwVar5 = L"nv_Write.Execute failed (0x%x)";
  }
  VmlDebugTrace(0x4163,pwVar5,(ulonglong)uVar2,uVar7);
LAB_18000da99:
  tpm12class::TPMW82B_BUFFER::~TPMW82B_BUFFER((TPMW82B_BUFFER *)&local_368);
  tpm12class::TPMW8_NV_Write::~TPMW8_NV_Write((TPMW8_NV_Write *)local_318);
  tpm12class::TPMW8_NV_ReadPublic::~TPMW8_NV_ReadPublic(local_168);
  return uVar2;
}

