
/* bool __cdecl Marshal::Details::ReadXmlVoid<enum
   Schema::VirtualMachines::Resources::IPAddressFamily,struct Marshal::AsInteger>(struct
   Marshal::XmlReader & __ptr64,void * __ptr64,class Marshal::UnmarshalContext const & __ptr64) */

bool __cdecl
Marshal::Details::
ReadXmlVoid<Schema::VirtualMachines::Resources::IPAddressFamily,Marshal::AsInteger>
          (XmlReader *param_1,void *param_2,UnmarshalContext *param_3)

{
  bool bVar1;
  
  bVar1 = ReadXmlGeneric<Schema::VirtualMachines::Resources::IPAddressFamily,Marshal::AsInteger>();
  return bVar1;
}

