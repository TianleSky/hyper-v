
/* public: __cdecl ICKvpIPAddressInformation::ICKvpIPAddressInformation(struct
   _IC_KVP_EXCHANGE_IP_ADDRESS_VALUE * __ptr64) __ptr64 */

ICKvpIPAddressInformation * __thiscall
ICKvpIPAddressInformation::ICKvpIPAddressInformation
          (ICKvpIPAddressInformation *this,_IC_KVP_EXCHANGE_IP_ADDRESS_VALUE *param_1)

{
  bool bVar1;
  long lVar2;
  ICKvpIPAddressInformation *this_00;
  __uint64 _Var3;
  void *unaff_retaddr;
  
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  _Var3 = 0xffffffffffffffff;
  do {
    _Var3 = _Var3 + 1;
  } while (*(short *)(param_1 + _Var3 * 2) != 0);
  this_00 = this;
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::_Construct<1,unsigned_short_const*___ptr64>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)this,(ushort *)param_1,_Var3);
  this[0x20] = *(ICKvpIPAddressInformation *)(param_1 + 0x100);
  *(uint *)(this + 0x24) = (uint)(byte)param_1[0x101];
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
  bVar1 = VerifyStringLength(this_00,(ushort *)param_1,0x100);
  if (!bVar1) {
    lVar2 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xa2,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar2
              );
  }
  bVar1 = VerifyStringLength(this_00,(ushort *)(param_1 + 0x102),0x800);
  if (!bVar1) {
    lVar2 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xa8,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar2
              );
  }
  bVar1 = VerifyStringLength(this_00,(ushort *)(param_1 + 0x902),0x800);
  if (bVar1) {
    bVar1 = VerifyStringLength(this_00,(ushort *)(param_1 + 0x1102),0x400);
    if (!bVar1) {
      lVar2 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0xb4,
                 "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",
                 lVar2);
    }
    bVar1 = VerifyStringLength(this_00,(ushort *)(param_1 + 0x1502),0x800);
    if (bVar1) {
      ParseIPAddressString
                (this_00,(ushort *)(param_1 + 0x102),(ushort *)(param_1 + 0x902),
                 (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x28),
                 (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x40));
      ParseIPAddressString
                (this_00,(ushort *)(param_1 + 0x1102),(ushort *)0x0,
                 (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x58),
                 (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x70));
      ParseIPAddressString
                (this_00,(ushort *)(param_1 + 0x1502),(ushort *)0x0,
                 (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x88),
                 (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0xa0));
      return this;
    }
    lVar2 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xba,
               "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar2
              );
  }
  lVar2 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0xae,
             "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar2);
}

