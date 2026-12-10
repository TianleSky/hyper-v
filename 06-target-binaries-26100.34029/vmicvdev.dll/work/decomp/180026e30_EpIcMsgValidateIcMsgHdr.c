
ulonglong EpIcMsgValidateIcMsgHdr
                    (undefined4 *param_1,char *param_2,undefined8 param_3,longlong param_4,
                    ulonglong param_5)

{
  ushort uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  char *pcVar4;
  char *pcVar5;
  ulonglong uVar6;
  ulonglong unaff_RBX;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  
  uVar2 = ValidateIcVersion(param_2,param_2,param_3,param_5,0);
  if (0xfffffffffffffff < uVar2) {
    uVar7 = uVar2 >> 0x3c;
    pcVar4 = EverParseErrorReasonOfResult(uVar2);
    DefaultErrorHandler("_IC_MSG_HDR","ICVerFramework",pcVar4,uVar7,param_2,param_4,0);
    return unaff_RBX;
  }
  if (param_5 - uVar2 < 2) {
    uVar7 = uVar2 | 0x2000000000000000;
  }
  else {
    uVar7 = uVar2 + 2;
  }
  uVar3 = uVar7;
  if (0xfffffffffffffff < uVar7) goto LAB_180027294;
  if (8 < *(ushort *)((uVar2 & 0xffffffff) + param_4)) {
    uVar3 = uVar7 | 0x6000000000000000;
    goto LAB_180027294;
  }
  uVar3 = ValidateIcVersion(param_2,"none",param_3,param_5,uVar7);
  if (uVar3 < 0x1000000000000000) {
    if (param_5 - uVar3 < 2) {
      uVar7 = uVar3 | 0x2000000000000000;
    }
    else {
      uVar7 = uVar3 + 2;
    }
    if (uVar7 < 0x1000000000000000) {
      uVar1 = *(ushort *)((uVar3 & 0xffffffff) + param_4);
      if (param_5 - uVar7 < 4) {
        uVar3 = uVar7 | 0x2000000000000000;
      }
      else {
        uVar3 = uVar7 + 4;
      }
      if (0xfffffffffffffff < uVar3) {
        uVar9 = uVar3 >> 0x3c;
        pcVar4 = EverParseErrorReasonOfResult(uVar3);
        pcVar5 = "Status";
        goto LAB_180026f71;
      }
      if (param_5 == uVar3) {
        uVar7 = uVar3 | 0x2000000000000000;
      }
      else {
        uVar7 = uVar3 + 1;
      }
      if (uVar7 < 0x1000000000000000) {
        if (param_5 == uVar7) {
          uVar9 = uVar7 | 0x2000000000000000;
        }
        else {
          uVar9 = uVar7 + 1;
        }
        if (uVar9 < 0x1000000000000000) {
          if ((byte)(*(char *)((uVar7 & 0xffffffff) + param_4) - 1U) < 5) {
            uVar3 = uVar9;
            if (param_5 - uVar9 < 2) {
              uVar3 = uVar9 | 0x2000000000000000;
            }
            else {
              do {
                uVar6 = uVar3;
                uVar3 = uVar6;
                if (uVar9 + 2 == uVar6) goto LAB_1800270a9;
                uVar3 = uVar6 + 1;
              } while (uVar3 < 0x1000000000000000);
              uVar10 = uVar3 >> 0x3c;
              pcVar4 = EverParseErrorReasonOfResult(uVar3);
              DefaultErrorHandler("_IC_MSG_HDR","RESERVED.element",pcVar4,uVar10,param_2,param_4,
                                  uVar6);
            }
LAB_1800270a9:
            uVar6 = 0xfffffffffffffff;
            if (uVar3 < 0x1000000000000000) {
              uVar10 = (ulonglong)uVar1;
              if (param_5 - uVar3 < uVar10) {
                uVar9 = uVar3 | 0x2000000000000000;
              }
              else {
                uVar8 = uVar3;
                do {
                  uVar9 = uVar8;
                  if (uVar3 + uVar10 == uVar8) break;
                  uVar9 = uVar8 + 1;
                  if ((0xfffffffffffffff < uVar9) && (*param_2 == '\0')) {
                    pcVar4 = EverParseErrorReasonOfResult(uVar9);
                    param_2[0] = '\x01';
                    param_2[1] = '\0';
                    param_2[2] = '\0';
                    param_2[3] = '\0';
                    param_2[4] = '\0';
                    param_2[5] = '\0';
                    param_2[6] = '\0';
                    param_2[7] = '\0';
                    *(ulonglong *)(param_2 + 8) = uVar8;
                    *(char **)(param_2 + 0x10) = "_IC_MSG_HDR";
                    *(char **)(param_2 + 0x18) = "ICMsgPayload.element";
                    *(char **)(param_2 + 0x20) = pcVar4;
                    *(ulonglong *)(param_2 + 0x28) = uVar9 >> 0x3c;
                    break;
                  }
                  uVar8 = uVar9;
                } while (uVar9 < 0x1000000000000000);
              }
              if (uVar9 <= uVar6) {
                *param_1 = (int)uVar9;
                return unaff_RBX;
              }
              if (*param_2 == '\0') {
                pcVar4 = EverParseErrorReasonOfResult(uVar9);
                param_2[0] = '\x01';
                param_2[1] = '\0';
                param_2[2] = '\0';
                param_2[3] = '\0';
                param_2[4] = '\0';
                param_2[5] = '\0';
                param_2[6] = '\0';
                param_2[7] = '\0';
                *(ulonglong *)(param_2 + 8) = uVar3;
                *(char **)(param_2 + 0x10) = "_IC_MSG_HDR";
                *(char **)(param_2 + 0x18) = "ICMsgPayload";
                *(char **)(param_2 + 0x20) = pcVar4;
                *(ulonglong *)(param_2 + 0x28) = uVar9 >> 0x3c;
              }
            }
            else {
              if (*param_2 != '\0') goto LAB_180027294;
              pcVar4 = EverParseErrorReasonOfResult(uVar3);
              param_2[0] = '\x01';
              param_2[1] = '\0';
              param_2[2] = '\0';
              param_2[3] = '\0';
              param_2[4] = '\0';
              param_2[5] = '\0';
              param_2[6] = '\0';
              param_2[7] = '\0';
              *(ulonglong *)(param_2 + 8) = uVar9;
              *(char **)(param_2 + 0x10) = "_IC_MSG_HDR";
              *(char **)(param_2 + 0x18) = "RESERVED";
              *(char **)(param_2 + 0x20) = pcVar4;
              *(ulonglong *)(param_2 + 0x28) = uVar3 >> 0x3c;
              uVar9 = uVar3;
            }
          }
          else {
            uVar9 = uVar9 | 0x6000000000000000;
          }
        }
        uVar3 = uVar9;
        if (*param_2 == '\0') {
          pcVar4 = EverParseErrorReasonOfResult(uVar9);
          param_2[0] = '\x01';
          param_2[1] = '\0';
          param_2[2] = '\0';
          param_2[3] = '\0';
          param_2[4] = '\0';
          param_2[5] = '\0';
          param_2[6] = '\0';
          param_2[7] = '\0';
          *(ulonglong *)(param_2 + 8) = uVar7;
          *(char **)(param_2 + 0x10) = "_IC_MSG_HDR";
          *(char **)(param_2 + 0x18) = "none";
          *(char **)(param_2 + 0x20) = pcVar4;
          *(ulonglong *)(param_2 + 0x28) = uVar9 >> 0x3c;
          uVar3 = uVar9;
        }
        goto LAB_180027294;
      }
      uVar9 = uVar7 >> 0x3c;
      pcVar4 = EverParseErrorReasonOfResult(uVar7);
      pcVar5 = "ICTransactionId";
    }
    else {
      uVar9 = uVar7 >> 0x3c;
      pcVar4 = EverParseErrorReasonOfResult(uVar7);
      pcVar5 = "ICMsgSize";
    }
    DefaultErrorHandler("_IC_MSG_HDR",pcVar5,pcVar4,uVar9,param_2,param_4,uVar3);
    uVar3 = uVar7;
  }
  else {
    uVar9 = uVar3 >> 0x3c;
    pcVar4 = EverParseErrorReasonOfResult(uVar3);
    pcVar5 = "ICVerMessage";
LAB_180026f71:
    DefaultErrorHandler("_IC_MSG_HDR",pcVar5,pcVar4,uVar9,param_2,param_4,uVar7);
  }
LAB_180027294:
  if (*param_2 == '\0') {
    pcVar4 = EverParseErrorReasonOfResult(uVar3);
    param_2[0] = '\x01';
    param_2[1] = '\0';
    param_2[2] = '\0';
    param_2[3] = '\0';
    param_2[4] = '\0';
    param_2[5] = '\0';
    param_2[6] = '\0';
    param_2[7] = '\0';
    *(ulonglong *)(param_2 + 8) = uVar2;
    *(char **)(param_2 + 0x10) = "_IC_MSG_HDR";
    *(char **)(param_2 + 0x18) = "none";
    *(char **)(param_2 + 0x20) = pcVar4;
    *(ulonglong *)(param_2 + 0x28) = uVar3 >> 0x3c;
  }
  return unaff_RBX;
}

