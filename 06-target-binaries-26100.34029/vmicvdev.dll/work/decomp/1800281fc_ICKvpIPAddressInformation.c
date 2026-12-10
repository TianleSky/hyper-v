
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: __cdecl ICKvpIPAddressInformation::ICKvpIPAddressInformation(struct
   _IC_KVP_EXCHANGE_IP_ADDRESS_VALUE_BINARY * __ptr64) __ptr64 */

ICKvpIPAddressInformation * __thiscall
ICKvpIPAddressInformation::ICKvpIPAddressInformation
          (ICKvpIPAddressInformation *this,_IC_KVP_EXCHANGE_IP_ADDRESS_VALUE_BINARY *param_1)

{
  SAFEARRAY *psa;
  bool bVar1;
  DWORD dwErrCode;
  HRESULT HVar2;
  int iVar3;
  UINT UVar4;
  long lVar5;
  SAFEARRAY *psa_00;
  ICKvpIPAddressInformation *this_00;
  __uint64 _Var6;
  uint cElements;
  void *unaff_retaddr;
  undefined1 auStackY_88 [32];
  void *local_50;
  LONG local_48;
  LONG local_44;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStackY_88;
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  _Var6 = 0xffffffffffffffff;
  do {
    _Var6 = _Var6 + 1;
  } while (*(short *)(param_1 + _Var6 * 2 + 0x18) != 0);
  this_00 = this;
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::_Construct<1,unsigned_short_const*___ptr64>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)this,(ushort *)(param_1 + 0x18),_Var6);
  this[0x20] = *(ICKvpIPAddressInformation *)(param_1 + 0x118);
  *(uint *)(this + 0x24) = (uint)(byte)param_1[0x119];
  *(undefined8 *)(this + 0x28) = 0;
  *(undefined8 *)(this + 0x30) = 0;
  *(undefined8 *)(this + 0x38) = 0;
  *(undefined8 *)(this + 0x40) = 0;
  *(undefined8 *)(this + 0x48) = 0;
  *(undefined8 *)(this + 0x50) = 0;
  *(undefined8 *)(this + 0x58) = 0;
  *(undefined8 *)(this + 0x60) = 0;
  *(undefined8 *)(this + 0x68) = 0;
  *(undefined8 *)(this + 0x70) = 0;
  *(undefined8 *)(this + 0x78) = 0;
  *(undefined8 *)(this + 0x80) = 0;
  *(undefined8 *)(this + 0x88) = 0;
  *(undefined8 *)(this + 0x90) = 0;
  *(undefined8 *)(this + 0x98) = 0;
  *(undefined8 *)(this + 0xa0) = 0;
  *(undefined8 *)(this + 0xa8) = 0;
  *(undefined8 *)(this + 0xb0) = 0;
  *(undefined8 *)(this + 0xb8) = 0;
  cElements = *(int *)(param_1 + 4) + *(int *)param_1;
  bVar1 = VerifyStringLength(this_00,(ushort *)(param_1 + 0x18),0x100);
  if (!bVar1) {
    lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xe2,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5
              );
  }
  if (0x40 < *(uint *)param_1) {
    lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xe8,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5
              );
  }
  if (0x40 < *(uint *)(param_1 + 4)) {
    lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xee,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5
              );
  }
  if (5 < *(uint *)(param_1 + 8)) {
    lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x100,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5
              );
  }
  if (5 < *(uint *)(param_1 + 0xc)) {
    lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x106,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5
              );
  }
  if (0x40 < *(uint *)(param_1 + 0x10)) {
    lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x10c,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5
              );
  }
  if (*(uint *)(param_1 + 0x14) < 0x41) {
    if (0x80 < cElements) {
      lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x118,
                 "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",
                 lVar5);
    }
    ParseIPv4AddressBytes
              (this_00,(in_addr *)(param_1 + 0x11c),(in_addr *)(param_1 + 0x61c),*(uint *)param_1,
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x28));
    ParseIPv6AddressBytes
              (this_00,(in6_addr *)(param_1 + 0x21c),(uint *)(param_1 + 0x71c),
               *(uint *)(param_1 + 4),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x40));
    ParseIPv4AddressBytes
              (this_00,(in_addr *)(param_1 + 0x81c),(in_addr *)0x0,*(uint *)(param_1 + 8),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x58));
    ParseIPv6AddressBytes
              (this_00,(in6_addr *)(param_1 + 0x830),(uint *)0x0,*(uint *)(param_1 + 0xc),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x70));
    ParseIPv4AddressBytes
              (this_00,(in_addr *)(param_1 + 0x880),(in_addr *)0x0,*(uint *)(param_1 + 0x10),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x88));
    ParseIPv6AddressBytes
              (this_00,(in6_addr *)(param_1 + 0x980),(uint *)0x0,*(uint *)(param_1 + 0x14),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0xa0));
    psa_00 = SafeArrayCreateVectorEx(0x12,0,cElements,(PVOID)0x0);
    psa = *(SAFEARRAY **)(this + 0xb8);
    if (psa != (SAFEARRAY *)0x0) {
      dwErrCode = GetLastError();
      SafeArrayDestroy(psa);
      SetLastError(dwErrCode);
    }
    *(SAFEARRAY **)(this + 0xb8) = psa_00;
    if (psa_00 == (SAFEARRAY *)0x0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_NullAlloc
                (unaff_retaddr,299,
                 "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp");
    }
    if (cElements != 0) {
      local_48 = 0;
      local_44 = 0;
      local_50 = (void *)0x0;
      HVar2 = SafeArrayGetUBound(psa_00,1,&local_48);
      if (HVar2 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x132,
                   "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",
                   HVar2);
      }
      HVar2 = SafeArrayGetLBound(*(SAFEARRAY **)(this + 0xb8),1,&local_44);
      if (HVar2 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x133,
                   "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",
                   HVar2);
      }
      iVar3 = local_48 - local_44;
      UVar4 = SafeArrayGetElemsize(*(SAFEARRAY **)(this + 0xb8));
      HVar2 = SafeArrayAccessData(*(SAFEARRAY **)(this + 0xb8),&local_50);
      if (HVar2 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x137,
                   "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",
                   HVar2);
      }
      memcpy(local_50,param_1 + 0xd80,(longlong)(iVar3 + 1) * (ulonglong)UVar4);
      HVar2 = SafeArrayUnaccessData(*(SAFEARRAY **)(this + 0xb8));
      if (HVar2 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x139,
                   "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",
                   HVar2);
      }
    }
    return this;
  }
  lVar5 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0x112,
             "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar5);
}

