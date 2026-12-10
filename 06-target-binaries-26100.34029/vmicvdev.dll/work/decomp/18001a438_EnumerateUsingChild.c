
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl ICKvpExchangeParent::EnumerateUsingChild(enum
   _IC_KVP_EXCHANGE_POOL,unsigned int,bool,unsigned short * __ptr64,unsigned int & __ptr64,unsigned
   int & __ptr64,void * __ptr64,unsigned int & __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeParent::EnumerateUsingChild
          (ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1,uint param_2,bool param_3,
          ushort *param_4,uint *param_5,uint *param_6,void *param_7,uint *param_8)

{
  uchar uVar1;
  bool bVar2;
  uint uVar3;
  undefined7 extraout_var;
  ulonglong uVar4;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  wchar_t *pwVar5;
  undefined8 uVar6;
  undefined1 *puVar7;
  undefined7 in_register_00000089;
  undefined8 uVar8;
  ulonglong uVar9;
  undefined1 auStackY_14d8 [32];
  uint local_1498 [4];
  undefined1 local_1488;
  undefined1 local_1487;
  uint local_1484;
  undefined1 local_a68 [8];
  uint local_a60;
  uint local_a5c;
  uint uStack_a58;
  short local_a54 [256];
  undefined1 local_854 [2060];
  ulonglong local_48;
  undefined8 uStack_40;
  
  uVar8 = CONCAT71(in_register_00000089,param_3);
  uStack_40 = 0x18001a45a;
  local_48 = __security_cookie ^ (ulonglong)auStackY_14d8;
  uVar6 = 0xa14;
  local_1498[0] = param_2;
  memset(local_a68,0,0xa14);
  if ((4 < (int)param_1) ||
     ((((param_1 != 0 && (param_1 != 1)) && (param_1 != 2)) && (param_1 != 3)))) {
    uVar1 = VmlIsDebugTraceEnabled(0x8102);
    if ((int)CONCAT71(extraout_var_02,uVar1) != 0) {
      VmlDebugTrace(0x8102,
                    L"[ICKvpExchangeParent::EnumerateUsingChild] Invalid pool and/or operation, or invalid combination\n"
                    ,uVar6,uVar8);
    }
    return -0x7ff8ffa9;
  }
  memset(&local_1488,0,0xa14);
  memset(local_a68,0,0xa14);
  puVar7 = &local_1488;
  local_1484 = local_1498[0];
  uVar6 = 0xa14;
  local_1487 = (undefined1)param_1;
  local_1488 = 3;
  local_1498[0] = 0xa14;
  uVar3 = ICEndpoint::MsgTransactRequest
                    (*(ICEndpoint **)(this + 0x18),2,puVar7,0xa14,local_a68,local_1498,1,0x2ee);
  if (-1 < (int)uVar3) {
    uVar9 = CONCAT44(uStack_a58,local_a5c);
    if ((local_a5c - 4 < 0x1fd) &&
       (uVar4 = ICKvpExchangeVerifySimpleString(local_a54,local_a5c), (char)uVar4 != '\0')) {
      puVar7 = (undefined1 *)(ulonglong)uStack_a58;
      bVar2 = ICKvpExchangeVerifyValue(local_a60,local_854,uStack_a58);
      if (bVar2) {
        *param_5 = (uint)uVar9;
        memcpy(param_4,local_a54,uVar9 & 0xffffffff);
        *param_6 = local_a60;
        *param_8 = uStack_a58;
        memcpy(param_7,local_854,(ulonglong)uStack_a58);
        return 0;
      }
      uVar1 = VmlIsDebugTraceEnabled(0x8102);
      if ((int)CONCAT71(extraout_var_00,uVar1) == 0) {
        return -0x7ff8fff3;
      }
      pwVar5 = 
      L"[ICKvpExchangeParent::EnumerateUsingChild] Invalid response data: invalid type or value\n";
    }
    else {
      uVar1 = VmlIsDebugTraceEnabled(0x8102);
      if ((int)CONCAT71(extraout_var_01,uVar1) == 0) {
        return -0x7ff8fff3;
      }
      pwVar5 = L"[ICKvpExchangeParent::EnumerateUsingChild] Invalid response data: invalid key\n";
    }
    VmlDebugTrace(0x8102,pwVar5,puVar7,uVar6);
    return -0x7ff8fff3;
  }
  if (uVar3 == 0x80070103) {
    return -0x7ff8fefd;
  }
  uVar1 = VmlIsDebugTraceEnabled(0x8102);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0x8102,
                  L"[ICKvpExchangeParent::EnumerateUsingChild] KVP transaction failed: 0x%X\n",
                  (ulonglong)uVar3,uVar6);
    return uVar3;
  }
  return uVar3;
}

