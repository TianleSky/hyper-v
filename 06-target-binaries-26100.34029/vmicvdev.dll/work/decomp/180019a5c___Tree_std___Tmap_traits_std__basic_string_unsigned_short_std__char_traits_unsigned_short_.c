
/* public: __cdecl std::_Tree<class std::_Tmap_traits<class std::basic_string<unsigned short,struct
   std::char_traits<unsigned short>,class std::allocator<unsigned short> >,struct
   ICKvpExchangePairTableEntry,struct std::less<class std::basic_string<unsigned short,struct
   std::char_traits<unsigned short>,class std::allocator<unsigned short> > >,class
   std::allocator<struct std::pair<class std::basic_string<unsigned short,struct
   std::char_traits<unsigned short>,class std::allocator<unsigned short> > const ,struct
   ICKvpExchangePairTableEntry> >,0> >::~_Tree<class std::_Tmap_traits<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> >,struct ICKvpExchangePairTableEntry,struct std::less<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > >,class std::allocator<struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > const ,struct ICKvpExchangePairTableEntry> >,0> >(void) __ptr64
    */

void __thiscall
std::
_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
::
~_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
          (_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
           *this)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar2 = *(undefined8 **)(*(longlong *)this + 8);
  while (*(char *)((longlong)puVar2 + 0x19) == '\0') {
    _Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>_>
    ::
    _Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>_>
              ((_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>_>
                *)this,(allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>
                        *)this,
               (_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
                *)puVar2[2]);
    puVar1 = (undefined8 *)*puVar2;
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(puVar2 + 9));
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(puVar2 + 4));
    operator_delete__(puVar2);
    puVar2 = puVar1;
  }
  operator_delete__(*(void **)this);
  return;
}

