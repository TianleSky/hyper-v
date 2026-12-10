// ===== TrustletExecuteCommand @ 18000d3bc (TrustletExecuteCommand) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VTpmDevice::TrustletExecuteCommand(unsigned int,unsigned char const *
   __ptr64,unsigned int * __ptr64,unsigned char * __ptr64) __ptr64 */

long __thiscall
VTpmDevice::TrustletExecuteCommand
          (VTpmDevice *this,uint param_1,uchar *param_2,uint *param_3,uchar *param_4)

{
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined1 auStack_68 [32];
  uint local_48;
  uint *local_40;
  uchar *local_38;
  uint local_28;
  uint *local_20;
  uint local_18 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_68;
  local_18[0] = 0;
  local_38 = param_4;
  local_40 = local_18;
  local_48 = *param_3;
  local_20 = param_3;
  uVar2 = RpcVTpmExecuteCommand(*(undefined8 *)(g_VTpmDevice + 0x268));
  if ((int)uVar2 < 0) {
    local_28 = uVar2;
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"RpcVTpmExecuteCommand failed (0x%x).",(ulonglong)uVar2,param_2);
    }
  }
  else {
    *param_3 = local_18[0];
  }
  return uVar2;
}

