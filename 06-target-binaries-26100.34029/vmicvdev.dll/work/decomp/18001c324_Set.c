
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl ICKvpExchangeParent::Set(enum _IC_KVP_EXCHANGE_POOL,unsigned short const *
   __ptr64,unsigned int,unsigned int,void const * __ptr64,unsigned int,bool) __ptr64 */

long __thiscall
ICKvpExchangeParent::Set
          (ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1,ushort *param_2,uint param_3,
          uint param_4,void *param_5,uint param_6,bool param_7)

{
  char cVar1;
  bool bVar2;
  uchar uVar3;
  long lVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  wchar_t *pwVar6;
  ushort *puVar7;
  undefined4 in_register_0000008c;
  undefined8 uVar8;
  undefined1 auStackY_ac8 [32];
  uint local_a88 [2];
  ICKvpExchangeParent *local_a80;
  undefined1 local_a78;
  undefined1 local_a77;
  uint local_a74;
  uint local_a70;
  uint local_a6c;
  undefined1 local_a68 [512];
  undefined1 local_868 [2064];
  ulonglong local_58;
  ulonglong uVar5;
  
  uVar8 = CONCAT44(in_register_0000008c,param_3);
  local_58 = __security_cookie ^ (ulonglong)auStackY_ac8;
  local_a80 = this;
  if (((int)param_1 < 5) &&
     ((param_1 == 0 || (((param_1 != 1 && (param_1 != 2)) && (param_1 == 3)))))) {
    puVar7 = param_2;
    if (3 < param_3) {
      cVar1 = param_3 < 0x201;
      if (param_3 < 0x201) {
        uVar5 = ICKvpExchangeVerifySimpleString((short *)param_2,param_3);
        cVar1 = (char)uVar5;
      }
      if (cVar1 != '\0') {
        puVar7 = (ushort *)(ulonglong)param_6;
        bVar2 = ICKvpExchangeVerifyValue(param_4,param_5,param_6);
        if (bVar2) {
          memset(&local_a78,0,0xa14);
          local_a77 = (undefined1)param_1;
          local_a78 = 1;
          local_a70 = param_3;
          memcpy(local_a68,param_2,(ulonglong)param_3);
          local_a74 = param_4;
          local_a6c = param_6;
          memcpy(local_868,param_5,(size_t)(ulonglong)param_6);
          local_a88[0] = 0;
          lVar4 = ICEndpoint::MsgTransactRequest
                            (*(ICEndpoint **)(local_a80 + 0x18),2,&local_a78,0xa14,(void *)0x0,
                             local_a88,(uint)param_7,2000);
          if (lVar4 < 0) {
            return lVar4;
          }
          return 0;
        }
        uVar3 = VmlIsDebugTraceEnabled(0x8102);
        if ((int)CONCAT71(extraout_var,uVar3) == 0) {
          return -0x7ff8ffa9;
        }
        pwVar6 = L"[ICKvpExchangeParent::Set] Invalid value data\n";
        param_2 = puVar7;
        goto LAB_18001c4be;
      }
    }
    param_2 = puVar7;
    uVar3 = VmlIsDebugTraceEnabled(0x8102);
    if ((int)CONCAT71(extraout_var_00,uVar3) == 0) {
      return -0x7ff8ffa9;
    }
    pwVar6 = L"[ICKvpExchangeParent::Set] Invalid key\n";
  }
  else {
    uVar3 = VmlIsDebugTraceEnabled(0x8102);
    if ((int)CONCAT71(extraout_var_01,uVar3) == 0) {
      return -0x7ff8ffa9;
    }
    pwVar6 = L"[ICKvpExchangeParent::Set] Invalid pool and/or operation, or invalid combination\n";
  }
LAB_18001c4be:
  VmlDebugTrace(0x8102,pwVar6,param_2,uVar8);
  return -0x7ff8ffa9;
}

