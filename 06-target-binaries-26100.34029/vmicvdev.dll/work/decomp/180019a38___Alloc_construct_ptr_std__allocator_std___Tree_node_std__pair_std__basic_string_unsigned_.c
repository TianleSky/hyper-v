
/* public: __cdecl std::_Alloc_construct_ptr<class std::allocator<struct std::_Tree_node<struct
   std::pair<class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > const ,struct ICKvpExchangePairTableEntry>,void * __ptr64> >
   >::~_Alloc_construct_ptr<class std::allocator<struct std::_Tree_node<struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > const ,struct ICKvpExchangePairTableEntry>,void * __ptr64> >
   >(void) __ptr64 */

void __thiscall
std::
_Alloc_construct_ptr<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>_>
::
~_Alloc_construct_ptr<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>_>
          (_Alloc_construct_ptr<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>_>
           *this)

{
  if (*(void **)(this + 8) != (void *)0x0) {
    operator_delete__(*(void **)(this + 8));
  }
  return;
}

