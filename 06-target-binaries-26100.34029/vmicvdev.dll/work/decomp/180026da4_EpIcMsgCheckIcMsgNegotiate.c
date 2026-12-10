
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong EpIcMsgCheckIcMsgNegotiate
                    (undefined8 param_1,undefined8 param_2,ushort *param_3,ulonglong param_4)

{
  ulonglong uVar1;
  undefined1 auStackY_88 [32];
  char local_48 [16];
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined1 local_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_88;
  local_28 = 0;
  local_20 = 0;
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
  local_38 = 0;
  uStack_30 = 0;
  uVar1 = EpIcMsgValidateIcMsgNegotiate
                    (param_1,param_2,local_48,param_4,param_3,param_4 & 0xffffffff);
  if (uVar1 < 0x1000000000000000) {
    uVar1 = CONCAT71((int7)(uVar1 >> 8),1);
  }
  else {
    if (local_48[0] != '\0') {
      uVar1 = EpIcMsgEverParseError(local_38,uStack_30,local_28);
    }
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  return uVar1;
}

