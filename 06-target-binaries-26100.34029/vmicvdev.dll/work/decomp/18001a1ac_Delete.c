
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl ICKvpExchangeParent::Delete(enum _IC_KVP_EXCHANGE_POOL,unsigned short const
   * __ptr64,unsigned int,bool) __ptr64 */

long __thiscall
ICKvpExchangeParent::Delete
          (ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1,ushort *param_2,uint param_3,
          bool param_4)

{
  short sVar1;
  uchar uVar2;
  long lVar3;
  ulonglong uVar4;
  short *psVar5;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  short *psVar6;
  wchar_t *pwVar7;
  ushort *puVar8;
  undefined4 in_register_0000008c;
  undefined8 uVar9;
  longlong lVar10;
  undefined1 auStackY_aa8 [32];
  uint local_a68 [4];
  undefined1 local_a58;
  undefined1 local_a57;
  uint local_a54;
  short local_a50 [1292];
  ulonglong local_38;
  
  uVar9 = CONCAT44(in_register_0000008c,param_3);
  local_38 = __security_cookie ^ (ulonglong)auStackY_aa8;
  if (((int)param_1 < 5) &&
     ((param_1 == 0 || (((param_1 != 1 && (param_1 != 2)) && (param_1 == 3)))))) {
    puVar8 = param_2;
    if ((param_3 - 4 < 0x1fd) &&
       (uVar4 = ICKvpExchangeVerifySimpleString((short *)param_2,param_3), (char)uVar4 != '\0')) {
      memset(&local_a58,0,0xa14);
      local_a57 = (undefined1)param_1;
      lVar10 = (longlong)param_2 - (longlong)local_a50;
      local_a58 = 2;
      psVar6 = local_a50;
      param_2 = (ushort *)0x100;
      do {
        if ((param_2 == (ushort *)0xffffffff80000102) ||
           (sVar1 = *(short *)(lVar10 + (longlong)psVar6), sVar1 == 0)) break;
        *psVar6 = sVar1;
        psVar6 = psVar6 + 1;
        param_2 = (ushort *)((longlong)param_2 + -1);
      } while (param_2 != (ushort *)0x0);
      psVar5 = psVar6 + -1;
      if (param_2 != (ushort *)0x0) {
        psVar5 = psVar6;
      }
      *psVar5 = 0;
      local_a54 = param_3;
      if (param_2 != (ushort *)0x0) {
        local_a68[0] = 0;
        lVar3 = ICEndpoint::MsgTransactRequest
                          (*(ICEndpoint **)(this + 0x18),2,&local_a58,0xa14,(void *)0x0,local_a68,
                           (uint)param_4,2000);
        if (lVar3 < 0) {
          return lVar3;
        }
        return 0;
      }
      uVar2 = VmlIsDebugTraceEnabled(0x8102);
      if ((int)CONCAT71(extraout_var,uVar2) == 0) {
        return -0x7ff8ffa9;
      }
      pwVar7 = L"[ICKvpExchangeParent::Delete] Potential buffer overflow thwarted\n";
    }
    else {
      param_2 = puVar8;
      uVar2 = VmlIsDebugTraceEnabled(0x8102);
      if ((int)CONCAT71(extraout_var_00,uVar2) == 0) {
        return -0x7ff8ffa9;
      }
      pwVar7 = L"[ICKvpExchangeParent::Delete] Invalid key\n";
    }
  }
  else {
    uVar2 = VmlIsDebugTraceEnabled(0x8102);
    if ((int)CONCAT71(extraout_var_01,uVar2) == 0) {
      return -0x7ff8ffa9;
    }
    pwVar7 = 
    L"[ICKvpExchangeParent::Delete] Invalid pool and/or operation, or invalid combination\n";
  }
  VmlDebugTrace(0x8102,pwVar7,param_2,uVar9);
  return -0x7ff8ffa9;
}

