// ===== DefineNvRamForEkCert @ 18000f3c4 (DefineNvRamForEkCert) =====

/* private: long __cdecl VTpmDevice::DefineNvRamForEkCert(void) __ptr64 */

long __thiscall VTpmDevice::DefineNvRamForEkCert(VTpmDevice *this)

{
  uchar uVar1;
  uint uVar2;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  VTpmDevice *this_00;
  wchar_t *pwVar3;
  undefined8 in_R9;
  
  if (*(uint *)(this + 0x28c) < 0x802) {
    uVar2 = 0;
  }
  else {
    this_00 = this;
    uVar2 = UndefineNvIndex(this,0x1c00002);
    if ((int)uVar2 < 0) {
      uVar1 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var,uVar1) == 0) {
        return uVar2;
      }
      pwVar3 = L"UndefineNvIndex[EkCert] failed (0x%x)";
    }
    else {
      uVar2 = UndefineNvIndex(this_00,0x1c08001);
      if (-1 < (int)uVar2) {
        uVar2 = DefineNvIndex(this,0x1c00002,0x600);
        if ((int)uVar2 < 0) {
          uVar1 = VmlIsDebugTraceEnabled(0x4163);
          if ((int)CONCAT71(extraout_var_01,uVar1) == 0) {
            return uVar2;
          }
          pwVar3 = L"DefineNvIndex[EkCert 0x%x] failed (0x%x)";
        }
        else {
          uVar2 = DefineNvIndex(this,0x1c08001,0x800);
          if (-1 < (int)uVar2) {
            return uVar2;
          }
          uVar1 = VmlIsDebugTraceEnabled(0x4163);
          if ((int)CONCAT71(extraout_var_02,uVar1) == 0) {
            return uVar2;
          }
          pwVar3 = L"DefineNvIndex[CaCert 0x%x] failed (0x%x)";
        }
        VmlDebugTrace(0x4163,pwVar3,0,(ulonglong)uVar2);
        return uVar2;
      }
      uVar1 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var_00,uVar1) == 0) {
        return uVar2;
      }
      pwVar3 = L"UndefineNvIndex[CaCert] failed (0x%x)";
    }
    VmlDebugTrace(0x4163,pwVar3,(ulonglong)uVar2,in_R9);
  }
  return uVar2;
}

