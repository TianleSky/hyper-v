
/* void __cdecl Marshal::Details::WriteXmlVoid<class std::vector<struct
   Config::Devices::IC::KvpEntry,class std::allocator<struct Config::Devices::IC::KvpEntry> >,struct
   Marshal::ModifierList<> >(struct Marshal::XmlWriter & __ptr64,unsigned short const *
   __ptr64,bool,void const * __ptr64,class Marshal::MarshalContext const & __ptr64) */

void __cdecl
Marshal::Details::
WriteXmlVoid<std::vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>,Marshal::ModifierList<>_>
          (XmlWriter *param_1,ushort *param_2,bool param_3,void *param_4,MarshalContext *param_5)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  void *unaff_retaddr;
  
  lVar1 = *(longlong *)param_4;
  uVar3 = 0;
  if (param_3) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_FailFast_Unexpected
              (unaff_retaddr,0x701,"OneCore\\Internal\\VM\\inc\\MarshalXml.h");
  }
  uVar2 = *(longlong *)((longlong)param_4 + 8) - lVar1 & 0xffffffffffffffc0;
  if (uVar2 != 0) {
    do {
      WriteXmlVoid<Config::Devices::IC::KvpEntry>
                (param_1,param_2,false,(void *)(lVar1 + uVar3),param_5);
      uVar3 = uVar3 + 0x40;
    } while (uVar3 < uVar2);
  }
  return;
}

