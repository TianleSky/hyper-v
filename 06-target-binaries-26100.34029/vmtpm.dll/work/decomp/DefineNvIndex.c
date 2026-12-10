// ===== DefineNvIndex @ 18000c62c (DefineNvIndex) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl VTpmDevice::DefineNvIndex(unsigned int,unsigned short) __ptr64 */

long __thiscall VTpmDevice::DefineNvIndex(VTpmDevice *this,uint param_1,ushort param_2)

{
  uchar uVar1;
  uint uVar2;
  void *pvVar3;
  TPMW8_AUTH_PROVIDER *this_00;
  undefined8 uVar4;
  undefined7 extraout_var;
  undefined8 in_R9;
  undefined1 auStack_2a8 [32];
  TPMW8_AUTH_PROVIDER *local_288;
  undefined **local_278;
  undefined8 local_270;
  undefined8 local_268;
  undefined4 local_260;
  undefined8 local_258;
  undefined8 local_250;
  undefined1 local_248;
  undefined2 local_240;
  void *local_238;
  TPMW8_NV_DefineSpace local_228 [168];
  longlong local_180;
  undefined4 local_164;
  undefined2 local_e0;
  undefined8 *local_d8;
  uint local_98;
  undefined2 local_94;
  undefined4 local_90;
  ushort local_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_2a8;
  memset(local_228,0,0x1f0);
  tpm12class::TPMW8_NV_DefineSpace::TPMW8_NV_DefineSpace(local_228);
  memset(&local_278,0,0x48);
  local_270 = 0;
  local_268 = 0;
  local_260 = 0;
  local_258 = 0;
  local_250 = 0;
  local_248 = 0;
  local_278 = &tpm12class::TPMW82B_BUFFER::_vftable_;
  local_240 = 0;
  local_238 = (void *)0x0;
  local_164 = 0x4000000c;
  if (local_d8 != (void *)0x0) {
    operator_delete__(local_d8);
    local_d8 = (void *)0x0;
  }
  local_d8 = operator_new__(8);
  *local_d8 = 0;
  local_e0 = 8;
  *local_d8 = *(undefined8 *)(this + 0x1c0);
  local_94 = 0xb;
  local_90 = 0x42060004;
  *(undefined2 *)(local_180 + 0x2fa) = 0xb;
  *(undefined4 *)(local_180 + 0x300) = 0x4000000c;
  local_240 = 0;
  local_98 = param_1;
  local_40 = param_2;
  pvVar3 = operator_new__(0);
  local_238 = pvVar3;
  if (*(undefined8 **)(local_180 + 0x308) != (undefined8 *)0x0) {
    (**(code **)**(undefined8 **)(local_180 + 0x308))();
    *(undefined8 *)(local_180 + 0x308) = 0;
  }
  this_00 = operator_new(0x178);
  local_288 = this_00;
  memset(this_00,0,0x178);
  uVar4 = tpm12class::TPMW8_AUTH_PROVIDER::TPMW8_AUTH_PROVIDER(this_00,(TPMW82B_BUFFER *)&local_278)
  ;
  *(undefined8 *)(local_180 + 0x308) = uVar4;
  if (*(longlong *)(local_180 + 0x308) == 0) {
    uVar2 = 0x80070008;
  }
  else {
    operator_delete__(pvVar3);
    local_238 = (void *)0x0;
    uVar2 = tpm12class::TPMW8_COMMAND::Execute((TPMW8_COMMAND *)local_228,(void *)0x0);
    if ((int)uVar2 < 0) {
      uVar1 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var,uVar1) != 0) {
        VmlDebugTrace(0x4163,L"nv_DefineSpace.Execute failed (0x%x)",(ulonglong)uVar2,in_R9);
      }
    }
  }
  tpm12class::TPMW82B_BUFFER::~TPMW82B_BUFFER((TPMW82B_BUFFER *)&local_278);
  tpm12class::TPMW8_NV_DefineSpace::~TPMW8_NV_DefineSpace(local_228);
  return uVar2;
}

