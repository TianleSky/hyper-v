
/* public: void __cdecl std::_Tree_val<struct std::_Tree_simple_types<struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > const ,struct ICKvpExchangePairTableEntry> >
   >::_Erase_tree<class std::allocator<struct std::_Tree_node<struct std::pair<class
   std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > const ,struct ICKvpExchangePairTableEntry>,void * __ptr64> >
   >(class std::allocator<struct std::_Tree_node<struct std::pair<class std::basic_string<unsigned
   short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> > const
   ,struct ICKvpExchangePairTableEntry>,void * __ptr64> > & __ptr64,struct std::_Tree_node<struct
   std::pair<class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class
   std::allocator<unsigned short> > const ,struct ICKvpExchangePairTableEntry>,void * __ptr64> *
   __ptr64) __ptr64 */

void __thiscall
std::
_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>_>
::
_Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>_>
          (_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>_>
           *this,allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>
                 *param_1,
          _Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
          *param_2)

{
  _Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
  _Var1;
  _Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
  *p_Var2;
  
  _Var1 = param_2[0x19];
  while (_Var1 == (_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
                   )0x0) {
    _Erase_tree<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>_>_>
              (this,param_1,
               *(_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
                 **)(param_2 + 0x10));
    p_Var2 = *(_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>,void*___ptr64>
               **)param_2;
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(param_2 + 0x48));
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(param_2 + 0x20));
    operator_delete__(param_2);
    param_2 = p_Var2;
    _Var1 = p_Var2[0x19];
  }
  return;
}

