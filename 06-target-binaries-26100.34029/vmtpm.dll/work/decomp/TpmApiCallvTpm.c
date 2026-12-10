// ===== TpmApiCallvTpm @ 1800156d0 (TpmApiCallvTpm) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* long __cdecl TpmApiCallvTpm(struct HTPMCONTEXT__ * __ptr64,unsigned int,unsigned char const *
   __ptr64,unsigned int * __ptr64,unsigned char * __ptr64) */

long __cdecl
TpmApiCallvTpm(HTPMCONTEXT__ *param_1,uint param_2,uchar *param_3,uint *param_4,uchar *param_5)

{
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined1 auStack_68 [32];
  uint uStack_48;
  uint *puStack_40;
  uchar *puStack_38;
  uint uStack_28;
  uint *puStack_20;
  uint auStack_18 [2];
  ulonglong uStack_10;
  
  uStack_10 = __security_cookie ^ (ulonglong)auStack_68;
  auStack_18[0] = 0;
  puStack_38 = param_5;
  puStack_40 = auStack_18;
  uStack_48 = *param_4;
  puStack_20 = param_4;
  uVar2 = RpcVTpmExecuteCommand(*(undefined8 *)(g_VTpmDevice + 0x268));
  if ((int)uVar2 < 0) {
    uStack_28 = uVar2;
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      VmlDebugTrace(0x4163,L"RpcVTpmExecuteCommand failed (0x%x).",(ulonglong)uVar2,param_3);
    }
  }
  else {
    *param_4 = auStack_18[0];
  }
  return uVar2;
}

