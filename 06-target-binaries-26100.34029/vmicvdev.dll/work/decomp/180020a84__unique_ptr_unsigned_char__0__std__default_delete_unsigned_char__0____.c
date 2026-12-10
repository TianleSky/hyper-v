
/* public: __cdecl std::unique_ptr<unsigned char [0],struct std::default_delete<unsigned char [0]>
   >::~unique_ptr<unsigned char [0],struct std::default_delete<unsigned char [0]> >(void) __ptr64 */

void __thiscall
std::unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_>::
~unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_>
          (unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_> *this)

{
  if (*(void **)this != (void *)0x0) {
    operator_delete__(*(void **)this);
  }
  return;
}

