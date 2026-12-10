
/* void __cdecl std::_Destroy_range<class std::allocator<struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> >,enum Marshal::UnmarshalError> > >(struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> >,enum Marshal::UnmarshalError> * __ptr64,struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> >,enum Marshal::UnmarshalError> * __ptr64 const,class
   std::allocator<struct std::pair<class std::basic_string<unsigned short,struct
   std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError> > & __ptr64) */

void __cdecl
std::
_Destroy_range<std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
          (pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>
           *param_1,
          pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
          *param_2,allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>
                   *param_3)

{
  for (; param_1 !=
         (pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>
          *)param_2; param_1 = param_1 + 0x28) {
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)param_1);
  }
  return;
}

