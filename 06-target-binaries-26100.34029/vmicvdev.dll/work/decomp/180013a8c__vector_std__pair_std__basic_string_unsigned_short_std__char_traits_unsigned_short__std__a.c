
/* public: __cdecl std::vector<struct std::pair<class std::basic_string<unsigned short,struct
   std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError>,class std::allocator<struct std::pair<class std::basic_string<unsigned
   short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError> > >::~vector<struct std::pair<class std::basic_string<unsigned
   short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError>,class std::allocator<struct std::pair<class std::basic_string<unsigned
   short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError> > >(void) __ptr64 */

void __thiscall
std::
vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
::
~vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
          (vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
           *this)

{
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar1;
  void *pvVar2;
  code *pcVar3;
  void *pvVar4;
  ulonglong uVar5;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *this_00;
  
  this_00 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              **)this;
  if (this_00 !=
      (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
       *)0x0) {
    pbVar1 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
               **)(this + 8);
    for (; this_00 != pbVar1; this_00 = this_00 + 0x28) {
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::
      ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                (this_00);
    }
    pvVar2 = *(void **)this;
    uVar5 = (*(longlong *)(this + 0x10) - (longlong)pvVar2 >> 3) * 8;
    pvVar4 = pvVar2;
    if (0xfff < uVar5) {
      pvVar4 = *(void **)((longlong)pvVar2 + -8);
      if (0x1f < ((longlong)pvVar2 - (longlong)pvVar4) - 8U) {
        _o__invalid_parameter_noinfo_noreturn((longlong)pvVar2 - (longlong)pvVar4,uVar5 + 0x27);
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
    }
    operator_delete__(pvVar4);
    *(undefined8 *)this = 0;
    *(undefined8 *)(this + 8) = 0;
    *(undefined8 *)(this + 0x10) = 0;
  }
  return;
}

