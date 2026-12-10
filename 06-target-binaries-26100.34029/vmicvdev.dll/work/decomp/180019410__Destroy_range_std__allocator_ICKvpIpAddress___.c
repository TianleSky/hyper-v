
/* void __cdecl std::_Destroy_range<class std::allocator<struct ICKvpIpAddress> >(struct
   ICKvpIpAddress * __ptr64,struct ICKvpIpAddress * __ptr64 const,class std::allocator<struct
   ICKvpIpAddress> & __ptr64) */

void __cdecl
std::_Destroy_range<std::allocator<ICKvpIpAddress>_>
          (ICKvpIpAddress *param_1,ICKvpIpAddress *param_2,allocator<ICKvpIpAddress> *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 0xc0) {
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(param_1 + 0xa0));
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)param_1);
  }
  return;
}

