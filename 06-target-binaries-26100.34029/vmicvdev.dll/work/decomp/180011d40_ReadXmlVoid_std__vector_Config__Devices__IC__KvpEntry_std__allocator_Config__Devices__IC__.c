
/* bool __cdecl Marshal::Details::ReadXmlVoid<class std::vector<struct
   Config::Devices::IC::KvpEntry,class std::allocator<struct Config::Devices::IC::KvpEntry> >,struct
   Marshal::ModifierList<> >(struct Marshal::XmlReader & __ptr64,void * __ptr64,class
   Marshal::UnmarshalContext const & __ptr64) */

bool __cdecl
Marshal::Details::
ReadXmlVoid<std::vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>,Marshal::ModifierList<>_>
          (XmlReader *param_1,void *param_2,UnmarshalContext *param_3)

{
  KvpEntry *pKVar1;
  longlong lVar2;
  bool bVar3;
  
  pKVar1 = *(KvpEntry **)((longlong)param_2 + 8);
  if (pKVar1 == *(KvpEntry **)((longlong)param_2 + 0x10)) {
    std::vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>::
    _Emplace_reallocate<>(param_2,pKVar1);
  }
  else {
    *(undefined8 *)pKVar1 = 0;
    *(undefined8 *)(pKVar1 + 8) = 0;
    *(undefined8 *)(pKVar1 + 0x10) = 0;
    *(undefined8 *)(pKVar1 + 0x18) = 7;
    *(undefined2 *)pKVar1 = 0;
    *(undefined8 *)(pKVar1 + 0x20) = 0;
    *(undefined8 *)(pKVar1 + 0x28) = 0;
    *(undefined8 *)(pKVar1 + 0x30) = 0;
    *(undefined8 *)(pKVar1 + 0x38) = 7;
    *(undefined2 *)(pKVar1 + 0x20) = 0;
    *(longlong *)((longlong)param_2 + 8) = *(longlong *)((longlong)param_2 + 8) + 0x40;
  }
  bVar3 = ReadXml<Config::Devices::IC::KvpEntry>
                    (param_1,(KvpEntry *)(*(longlong *)((longlong)param_2 + 8) + -0x40),param_3);
  if (!bVar3) {
    lVar2 = *(longlong *)((longlong)param_2 + 8);
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(lVar2 + -0x20));
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(lVar2 + -0x40));
    *(longlong *)((longlong)param_2 + 8) = *(longlong *)((longlong)param_2 + 8) + -0x40;
  }
  return bVar3;
}

