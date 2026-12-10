// ===== LogEkPubHash @ 1800111ac (LogEkPubHash) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: void __cdecl VTpmDevice::LogEkPubHash(void) __ptr64 */

void __thiscall VTpmDevice::LogEkPubHash(VTpmDevice *this)

{
  uchar uVar1;
  BOOL BVar2;
  DWORD DVar3;
  uint uVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  byte *pbEncoded;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  undefined7 extraout_var_04;
  VTpmDevice *pVVar5;
  wchar_t *pwVar6;
  uint uVar7;
  void *pvStructInfo;
  ulonglong uVar8;
  undefined8 in_R9;
  undefined8 uVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined1 auStackY_118 [32];
  DWORD local_e8 [2];
  byte *local_e0;
  byte local_d8 [32];
  ushort local_b8 [72];
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStackY_118;
  pvStructInfo = *(void **)(this + 0x298);
  uVar7 = 0;
  if (pvStructInfo == (void *)0x0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var,uVar1) == 0) {
      return;
    }
    VmlDebugTrace(0x4163,L"VTpmDevice::LogEkPubHash m_UserData is null.",pvStructInfo,in_R9);
    return;
  }
  local_e8[0] = 0;
  local_e0 = (byte *)0x0;
  uVar9 = 0;
  BVar2 = CryptEncodeObject(1,(LPCSTR)0x48,pvStructInfo,(BYTE *)0x0,local_e8);
  if (BVar2 == 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar1) == 0) {
      return;
    }
    DVar3 = GetLastError();
    VmlDebugTrace(0x4163,
                  L"VTpmDevice::LogEkPubHash calls CryptEncodeObject first failed with error code(0x%x)."
                  ,(ulonglong)DVar3,uVar9);
    return;
  }
  pbEncoded = operator_new__((ulonglong)local_e8[0]);
  pVVar5 = (VTpmDevice *)0x1;
  pbVar10 = pbEncoded;
  local_e0 = pbEncoded;
  BVar2 = CryptEncodeObject(1,(LPCSTR)0x48,*(void **)(this + 0x298),pbEncoded,local_e8);
  if (BVar2 == 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_01,uVar1) == 0) goto LAB_1800112df;
    DVar3 = GetLastError();
    uVar8 = (ulonglong)DVar3;
    pwVar6 = 
    L"VTpmDevice::LogEkPubHash calls CryptEncodeObject second failed with error code(0x%x).";
  }
  else {
    pbVar10 = local_d8;
    uVar4 = Sha256Hash(pVVar5,pbEncoded,local_e8[0],pbVar10);
    if (-1 < (int)uVar4) {
      local_b8[0] = 0;
      pbVar11 = local_d8;
      do {
        pbVar10 = (byte *)(ulonglong)*pbVar11;
        uVar4 = StringCchPrintfW(local_b8 + uVar7 * 2,3,(ushort *)L"%02x");
        if ((int)uVar4 < 0) {
          uVar1 = VmlIsDebugTraceEnabled(0x4163);
          if ((int)CONCAT71(extraout_var_04,uVar1) == 0) goto LAB_1800112df;
          uVar8 = (ulonglong)uVar4;
          pwVar6 = 
          L"VTpmDevice::ByteArrayToString calls StringCchPrintf failed with error code(0x%x).";
          goto LAB_1800112d7;
        }
        uVar7 = uVar7 + 1;
        pbVar11 = pbVar11 + 1;
      } while (uVar7 < 0x20);
      uVar1 = VmlIsDebugTraceEnabled(0xc163);
      if ((int)CONCAT71(extraout_var_03,uVar1) != 0) {
        pVVar5 = this + 0x20;
        if (7 < *(ulonglong *)(this + 0x38)) {
          pVVar5 = *(VTpmDevice **)pVVar5;
        }
        VmlDebugTrace(0xc163,L"Starting VM {%ws} with vTPM public key %ws hash %ws.",pVVar5,
                      L"SHA256");
      }
      goto LAB_1800112df;
    }
    uVar1 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_02,uVar1) == 0) goto LAB_1800112df;
    uVar8 = (ulonglong)uVar4;
    pwVar6 = L"VTpmDevice::LogEkPubHash calls Sha256Hash failed with error code(0x%x).";
  }
LAB_1800112d7:
  VmlDebugTrace(0x4163,pwVar6,uVar8,pbVar10);
LAB_1800112df:
  operator_delete__(pbEncoded);
  return;
}

