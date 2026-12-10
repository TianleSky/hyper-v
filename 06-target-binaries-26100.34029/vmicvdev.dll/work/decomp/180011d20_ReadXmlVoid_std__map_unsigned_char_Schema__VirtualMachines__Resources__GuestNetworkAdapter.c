
/* bool __cdecl Marshal::Details::ReadXmlVoid<class std::map<unsigned char,struct
   Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting,struct std::less<void>,class
   std::allocator<struct std::pair<unsigned char const ,struct
   Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting> > >,struct
   Marshal::PrefixMap,struct Marshal::ModifierList<>,struct Marshal::ModifierList<> >(struct
   Marshal::XmlReader & __ptr64,void * __ptr64,class Marshal::UnmarshalContext const & __ptr64) */

bool __cdecl
Marshal::Details::
ReadXmlVoid<std::map<unsigned_char,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting,std::less<void>,std::allocator<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>,Marshal::PrefixMap,Marshal::ModifierList<>,Marshal::ModifierList<>_>
          (XmlReader *param_1,void *param_2,UnmarshalContext *param_3)

{
  bool bVar1;
  
  bVar1 = ReadXml<unsigned_char,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting,std::less<void>_>
                    ();
  return bVar1;
}

