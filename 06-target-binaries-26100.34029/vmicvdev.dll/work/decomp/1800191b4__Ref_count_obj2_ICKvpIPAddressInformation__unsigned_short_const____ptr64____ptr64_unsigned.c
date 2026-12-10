
/* public: __cdecl std::_Ref_count_obj2<class ICKvpIPAddressInformation>::_Ref_count_obj2<class
   ICKvpIPAddressInformation><unsigned short const * __ptr64 & __ptr64,unsigned char & __ptr64,int &
   __ptr64,unsigned short const * __ptr64 & __ptr64,unsigned short const * __ptr64 &
   __ptr64,unsigned short const * __ptr64 & __ptr64,unsigned short const * __ptr64 &
   __ptr64>(unsigned short const * __ptr64 & __ptr64,unsigned char & __ptr64,int & __ptr64,unsigned
   short const * __ptr64 & __ptr64,unsigned short const * __ptr64 & __ptr64,unsigned short const *
   __ptr64 & __ptr64,unsigned short const * __ptr64 & __ptr64) __ptr64 */

_Ref_count_obj2<ICKvpIPAddressInformation> * __thiscall
std::_Ref_count_obj2<ICKvpIPAddressInformation>::
_Ref_count_obj2<ICKvpIPAddressInformation><unsigned_short_const*___ptr64&___ptr64,unsigned_char&___ptr64,int&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64>
          (_Ref_count_obj2<ICKvpIPAddressInformation> *this,ushort **param_1,uchar *param_2,
          int *param_3,ushort **param_4,ushort **param_5,ushort **param_6,ushort **param_7)

{
  _Ref_count_obj2<ICKvpIPAddressInformation> _Var1;
  int iVar2;
  ushort *puVar3;
  ushort *puVar4;
  ushort *puVar5;
  ushort *puVar6;
  ushort *puVar7;
  bool bVar8;
  long lVar9;
  ICKvpIPAddressInformation *this_00;
  __uint64 _Var10;
  void *unaff_retaddr;
  
  *(undefined4 *)(this + 8) = 1;
  *(undefined4 *)(this + 0xc) = 1;
  *(undefined ***)this = vftable;
  puVar3 = *param_7;
  puVar4 = *param_6;
  puVar5 = *param_5;
  puVar6 = *param_4;
  iVar2 = *param_3;
  _Var1 = (_Ref_count_obj2<ICKvpIPAddressInformation>)*param_2;
  puVar7 = *param_1;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  *(undefined8 *)(this + 0x20) = 0;
  *(undefined8 *)(this + 0x28) = 0;
  _Var10 = 0xffffffffffffffff;
  do {
    _Var10 = _Var10 + 1;
  } while (puVar7[_Var10] != 0);
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
  _Construct<1,unsigned_short_const*___ptr64>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)(this + 0x10),puVar7,_Var10);
  this[0x30] = _Var1;
  *(int *)(this + 0x34) = iVar2;
  this_00 = (ICKvpIPAddressInformation *)0x0;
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
  *(undefined8 *)(this + 0xc0) = 0;
  *(undefined8 *)(this + 200) = 0;
  bVar8 = ICKvpIPAddressInformation::VerifyStringLength
                    ((ICKvpIPAddressInformation *)0x0,puVar7,0x100);
  if (bVar8) {
    ICKvpIPAddressInformation::ParseIPAddressString
              (this_00,puVar6,puVar5,
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x38),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x50));
    ICKvpIPAddressInformation::ParseIPAddressString
              (this_00,puVar4,(ushort *)0x0,
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x68),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x80));
    ICKvpIPAddressInformation::ParseIPAddressString
              (this_00,puVar3,(ushort *)0x0,
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0x98),
               (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *)(this + 0xb0));
    return this;
  }
  lVar9 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0x7d,
             "onecore\\vm\\ic\\features\\kvpexchange\\common\\ickvpipaddressinformation.cpp",lVar9);
}

