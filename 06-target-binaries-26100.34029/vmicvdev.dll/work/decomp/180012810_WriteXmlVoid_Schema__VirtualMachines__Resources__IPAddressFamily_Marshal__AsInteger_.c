
/* void __cdecl Marshal::Details::WriteXmlVoid<enum
   Schema::VirtualMachines::Resources::IPAddressFamily,struct Marshal::AsInteger>(struct
   Marshal::XmlWriter & __ptr64,unsigned short const * __ptr64,bool,void const * __ptr64,class
   Marshal::MarshalContext const & __ptr64) */

void __cdecl
Marshal::Details::
WriteXmlVoid<Schema::VirtualMachines::Resources::IPAddressFamily,Marshal::AsInteger>
          (XmlWriter *param_1,ushort *param_2,bool param_3,void *param_4,MarshalContext *param_5)

{
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar1;
  wchar_t *pwVar2;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_28 [32];
  
  pwVar2 = (wchar_t *)0x0;
  if ((!param_3) && (pwVar2 = L"integer", ((byte)*param_5 & 1) == 0)) {
    pwVar2 = (wchar_t *)0x0;
  }
  if (3 < *(byte *)param_4) {
                    /* WARNING: Subroutine does not return */
    FailFast();
  }
  pbVar1 = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            *)SimpleValueToXmlString((__uint64)local_28);
  WriteTextNode(param_1,param_2,param_3,(ushort *)pwVar2,pbVar1);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            (local_28);
  return;
}

