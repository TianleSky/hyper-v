// ===== RenewEkCert @ 180011fe4 (RenewEkCert) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x0001800121a0) */
/* WARNING: Removing unreachable block (ram,0x0001800121cc) */
/* WARNING: Removing unreachable block (ram,0x0001800121e3) */
/* WARNING: Removing unreachable block (ram,0x0001800121fc) */
/* WARNING: Removing unreachable block (ram,0x000180012202) */
/* WARNING: Removing unreachable block (ram,0x00018001220f) */
/* WARNING: Removing unreachable block (ram,0x000180012226) */
/* WARNING: Removing unreachable block (ram,0x00018001223f) */
/* WARNING: Removing unreachable block (ram,0x000180012244) */
/* private: long __cdecl VTpmDevice::RenewEkCert(void) __ptr64 */

long __thiscall VTpmDevice::RenewEkCert(VTpmDevice *this)

{
  code *pcVar1;
  uchar *puVar2;
  uchar uVar3;
  int iVar4;
  uint uVar5;
  long lVar6;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  ushort *puVar7;
  undefined8 uVar8;
  uchar *puVar9;
  ulonglong uVar10;
  uchar *puVar11;
  void *unaff_retaddr;
  undefined1 auStackY_1e8 [32];
  HgsException local_170 [240];
  uint local_80;
  uint local_7c;
  HLOCAL local_78;
  uchar *local_70;
  longlong lStack_68;
  longlong local_60;
  uchar *local_58;
  uchar *local_50;
  LARGE_INTEGER local_48;
  uchar *local_40;
  longlong lStack_38;
  longlong local_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStackY_1e8;
  local_40 = (uchar *)0x0;
  lStack_38 = 0;
  local_30 = 0;
  local_70 = (uchar *)0x0;
  lStack_68 = 0;
  local_60 = 0;
  local_7c = 0;
  local_80 = 0;
  local_78 = (HLOCAL)0x0;
  local_58 = (uchar *)0x0;
  local_50 = (uchar *)0x0;
  iVar4 = HgsIssueCertificate(2,*(undefined8 *)(this + 0x298),*(undefined4 *)(this + 0x290),
                              *(undefined8 *)(this + 0x2a8));
  if (iVar4 < 0) {
    if (local_78 == (HLOCAL)0x0) goto LAB_1800124aa;
  }
  else {
    std::vector<unsigned_char,std::allocator<unsigned_char>_>::assign<unsigned_char*___ptr64,0>
              ((vector<unsigned_char,std::allocator<unsigned_char>_> *)&local_40,local_50,
               local_50 + local_7c);
    std::vector<unsigned_char,std::allocator<unsigned_char>_>::assign<unsigned_char*___ptr64,0>
              ((vector<unsigned_char,std::allocator<unsigned_char>_> *)&local_70,local_58,
               local_58 + local_80);
    if (local_58 != (uchar *)0x0) {
      LocalFree(local_58);
    }
    if (local_50 != (uchar *)0x0) {
      LocalFree(local_50);
    }
    if (local_78 != (HLOCAL)0x0) {
      LocalFree(local_78);
    }
    local_48.QuadPart = -33000000000;
    SetWaitableTimer(*(HANDLE *)(this + 0x2c0),&local_48,0,(PTIMERAPCROUTINE)0x0,(LPVOID)0x0,0);
    puVar2 = local_40;
    uVar10 = lStack_38 - (longlong)local_40;
    uVar5 = WriteNvIndex(this,0x1c00002,local_40,(ushort)uVar10);
    puVar9 = local_70;
    if ((int)uVar5 < 0) {
      uVar3 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var,uVar3) != 0) {
        VmlDebugTrace(0x4163,L"WriteNvIndex[EKCert 0x%x] failed (0x%x).",uVar10 & 0xffffffff,
                      (ulonglong)uVar5);
      }
      if (local_70 != (uchar *)0x0) {
        puVar9 = local_70;
        if ((0xfff < (ulonglong)(local_60 - (longlong)local_70)) &&
           (puVar9 = *(uchar **)(local_70 + -8), (uchar *)0x1f < local_70 + (-8 - (longlong)puVar9))
           ) {
LAB_1800123d2:
          _o__invalid_parameter_noinfo_noreturn();
          pcVar1 = (code *)swi(3);
          lVar6 = (*pcVar1)();
          return lVar6;
        }
        operator_delete__(puVar9);
      }
      if (puVar2 == (uchar *)0x0) {
        return uVar5;
      }
      uVar10 = local_30 - (longlong)puVar2;
      puVar9 = puVar2;
      if ((uVar10 < 0x1000) ||
         (puVar9 = *(uchar **)(puVar2 + -8), puVar2 + (-8 - (longlong)puVar9) < (uchar *)0x20)) {
        operator_delete__(puVar9);
        return uVar5;
      }
    }
    else {
      uVar10 = lStack_68 - (longlong)local_70;
      uVar5 = WriteNvIndex(this,0x1c08001,local_70,(ushort)uVar10);
      if (((int)uVar5 < 0) &&
         (uVar3 = VmlIsDebugTraceEnabled(0x4163), (int)CONCAT71(extraout_var_00,uVar3) != 0)) {
        VmlDebugTrace(0x4163,L"WriteNvIndex[CA Cert] size (0x%x) failed (0x%x).",uVar10 & 0xffffffff
                      ,(ulonglong)uVar5);
      }
      if (puVar9 != (uchar *)0x0) {
        puVar11 = puVar9;
        if ((0xfff < (ulonglong)(local_60 - (longlong)puVar9)) &&
           (puVar11 = *(uchar **)(puVar9 + -8), (uchar *)0x1f < puVar9 + (-8 - (longlong)puVar11)))
        goto LAB_1800123d2;
        operator_delete__(puVar11);
      }
      if (puVar2 == (uchar *)0x0) {
        return uVar5;
      }
      uVar10 = local_30 - (longlong)puVar2;
      puVar9 = puVar2;
      if ((uVar10 < 0x1000) ||
         (puVar9 = *(uchar **)(puVar2 + -8), puVar2 + (-8 - (longlong)puVar9) < (uchar *)0x20)) {
        operator_delete__(puVar9);
        return uVar5;
      }
    }
    iVar4 = (int)uVar10 + 0x27;
    _o__invalid_parameter_noinfo_noreturn();
  }
  puVar7 = wil::
           unique_any_t<wil::details::unique_storage<wil::details::resource_policy<unsigned_short*___ptr64,void*___ptr64_(__cdecl*)(void*___ptr64),&void*___ptr64___cdecl_LocalFree(void*___ptr64),wistd::integral_constant<unsigned___int64,0>,unsigned_short*___ptr64,unsigned_short*___ptr64,0,std::nullptr_t>_>_>
           ::get((unique_any_t<wil::details::unique_storage<wil::details::resource_policy<unsigned_short*___ptr64,void*___ptr64_(__cdecl*)(void*___ptr64),&void*___ptr64___cdecl_LocalFree(void*___ptr64),wistd::integral_constant<unsigned___int64,0>,unsigned_short*___ptr64,unsigned_short*___ptr64,0,std::nullptr_t>_>_>
                  *)&local_78);
  uVar8 = VmHostGuardianService::HgsException::HgsException(local_170,iVar4,puVar7);
  iVar4 = 0xcb;
  wil::details::ReportFailure_CustomExceptionMsg<VmHostGuardianService::HgsException>
            (unaff_retaddr,0xcb,
             "onecore\\vm\\common\\hgs\\lib\\hostguardianserviceextensionwrapper.cpp",uVar8);
LAB_1800124aa:
  lVar6 = wil::verify_hresult<long>(iVar4);
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0xcb,
             "onecore\\vm\\common\\hgs\\lib\\hostguardianserviceextensionwrapper.cpp",lVar6);
}

