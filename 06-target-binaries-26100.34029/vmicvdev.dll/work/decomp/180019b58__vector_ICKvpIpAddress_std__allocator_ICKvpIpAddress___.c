
/* public: __cdecl std::vector<struct ICKvpIpAddress,class std::allocator<struct ICKvpIpAddress>
   >::~vector<struct ICKvpIpAddress,class std::allocator<struct ICKvpIpAddress> >(void) __ptr64 */

void __thiscall
std::vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_>::
~vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_>
          (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *this)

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
    for (; this_00 != pbVar1; this_00 = this_00 + 0xc0) {
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::
      ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                (this_00 + 0xa0);
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::
      ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                (this_00);
    }
    pvVar2 = *(void **)this;
    uVar5 = (*(longlong *)(this + 0x10) - (longlong)pvVar2 >> 6) * 0x40;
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

