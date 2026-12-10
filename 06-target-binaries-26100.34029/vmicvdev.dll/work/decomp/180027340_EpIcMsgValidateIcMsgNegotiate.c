
ulonglong EpIcMsgValidateIcMsgNegotiate
                    (undefined8 param_1,undefined8 param_2,char *param_3,undefined8 param_4,
                    ushort *param_5,ulonglong param_6)

{
  ulonglong uVar1;
  ulonglong uVar2;
  char *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  char *pcVar8;
  
  pcVar8 = "_IC_MSG_NEGOTIATE";
  if (param_6 < 2) {
    uVar4 = 0x2000000000000000;
    goto LAB_1800275db;
  }
  uVar6 = (ulonglong)*param_5;
  if (1 < *param_5) {
    uVar4 = 0x6000000000000002;
    goto LAB_1800275db;
  }
  uVar7 = 0xfffffffffffffff;
  if (param_6 - 2 < 2) {
    uVar4 = 0x2000000000000002;
  }
  else {
    if (param_5[1] < 2) {
      if (3 < param_6 - 4) {
        uVar4 = (uVar6 + param_5[1]) * 4;
        uVar7 = 0xfffffffffffffff;
        if (param_6 - 8 < uVar4) {
          uVar4 = 0x2000000000000008;
        }
        else {
          uVar1 = uVar4 + 8;
          uVar2 = 8;
          do {
            uVar5 = uVar2;
            uVar7 = 0xfffffffffffffff;
            if (uVar1 == uVar5) {
              pcVar8 = "_IC_MSG_NEGOTIATE";
              uVar4 = uVar5;
              goto LAB_18002748f;
            }
            uVar4 = ValidateIcVersion(param_3,uVar4,uVar6,uVar1,uVar5);
            uVar7 = 0xfffffffffffffff;
            uVar2 = uVar4;
          } while (uVar4 < 0x1000000000000000);
          pcVar8 = "_IC_MSG_NEGOTIATE";
          if (*param_3 == '\0') {
            pcVar3 = EverParseErrorReasonOfResult(uVar4);
            param_3[0] = '\x01';
            param_3[1] = '\0';
            param_3[2] = '\0';
            param_3[3] = '\0';
            param_3[4] = '\0';
            param_3[5] = '\0';
            param_3[6] = '\0';
            param_3[7] = '\0';
            *(ulonglong *)(param_3 + 8) = uVar5;
            *(char **)(param_3 + 0x10) = "_IC_MSG_NEGOTIATE";
            *(char **)(param_3 + 0x18) = "ICVersionData.element";
            *(char **)(param_3 + 0x20) = pcVar3;
            *(ulonglong *)(param_3 + 0x28) = uVar4 >> 0x3c;
          }
LAB_18002748f:
          if (uVar4 <= uVar7) {
            return uVar4;
          }
        }
        if (*param_3 == '\0') {
          pcVar3 = EverParseErrorReasonOfResult(uVar4);
          param_3[0] = '\x01';
          param_3[1] = '\0';
          param_3[2] = '\0';
          param_3[3] = '\0';
          param_3[4] = '\0';
          param_3[5] = '\0';
          param_3[6] = '\0';
          param_3[7] = '\0';
          param_3[8] = '\b';
          param_3[9] = '\0';
          param_3[10] = '\0';
          param_3[0xb] = '\0';
          param_3[0xc] = '\0';
          param_3[0xd] = '\0';
          param_3[0xe] = '\0';
          param_3[0xf] = '\0';
          *(char **)(param_3 + 0x10) = pcVar8;
          *(char **)(param_3 + 0x18) = "ICVersionData";
          *(char **)(param_3 + 0x20) = pcVar3;
          *(ulonglong *)(param_3 + 0x28) = uVar4 >> 0x3c;
        }
        goto LAB_180027564;
      }
      uVar4 = 0x2000000000000004;
      pcVar3 = EverParseErrorReasonOfResult(0x2000000000000004);
      DefaultErrorHandler(pcVar8,"Reserved",pcVar3,2,param_3,param_5,4);
    }
    else {
      uVar4 = 0x6000000000000004;
    }
    uVar7 = 0xfffffffffffffff;
  }
LAB_180027564:
  pcVar8 = "_IC_MSG_NEGOTIATE";
  if (*param_3 == '\0') {
    pcVar3 = EverParseErrorReasonOfResult(uVar4);
    param_3[0] = '\x01';
    param_3[1] = '\0';
    param_3[2] = '\0';
    param_3[3] = '\0';
    param_3[4] = '\0';
    param_3[5] = '\0';
    param_3[6] = '\0';
    param_3[7] = '\0';
    param_3[8] = '\x02';
    param_3[9] = '\0';
    param_3[10] = '\0';
    param_3[0xb] = '\0';
    param_3[0xc] = '\0';
    param_3[0xd] = '\0';
    param_3[0xe] = '\0';
    param_3[0xf] = '\0';
    *(char **)(param_3 + 0x10) = "_IC_MSG_NEGOTIATE";
    *(char **)(param_3 + 0x18) = "none";
    *(char **)(param_3 + 0x20) = pcVar3;
    *(ulonglong *)(param_3 + 0x28) = uVar4 >> 0x3c;
  }
  if (uVar4 <= uVar7) {
    return uVar4;
  }
LAB_1800275db:
  if (*param_3 == '\0') {
    pcVar3 = EverParseErrorReasonOfResult(uVar4);
    param_3[0] = '\x01';
    param_3[1] = '\0';
    param_3[2] = '\0';
    param_3[3] = '\0';
    param_3[4] = '\0';
    param_3[5] = '\0';
    param_3[6] = '\0';
    param_3[7] = '\0';
    param_3[8] = '\0';
    param_3[9] = '\0';
    param_3[10] = '\0';
    param_3[0xb] = '\0';
    param_3[0xc] = '\0';
    param_3[0xd] = '\0';
    param_3[0xe] = '\0';
    param_3[0xf] = '\0';
    *(char **)(param_3 + 0x10) = pcVar8;
    *(char **)(param_3 + 0x18) = "none";
    *(char **)(param_3 + 0x20) = pcVar3;
    *(ulonglong *)(param_3 + 0x28) = uVar4 >> 0x3c;
  }
  return uVar4;
}

