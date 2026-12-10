////////// CreateProtocolHandler @ 180015a98 (size=327) //////////

/* private: long __cdecl DynMemDevice::CreateProtocolHandler(void) __ptr64 */

long __thiscall DynMemDevice::CreateProtocolHandler(DynMemDevice *this)

{
  void *pvVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong *puVar4;
  _tlgProvider_t *p_Var5;
  long lVar6;
  _GUID *in_R9;
  undefined4 local_28;
  undefined4 local_24;
  DynMemDevice *local_20;
  char *local_18;
  char *local_10;
  
  p_Var5 = (_tlgProvider_t *)0x1070;
  puVar4 = operator_new(0x1070,&std::nothrow);
  lVar6 = 0;
  local_20 = this + 0x60;
  if (puVar4 == (ulonglong *)0x0) {
    lVar6 = -0x7ff8fff2;
    if (2 < DAT_18004e168) {
      local_28 = 0x8007000e;
      local_24 = 0x1ec;
      local_18 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
      local_10 = "DynMemDevice::CreateProtocolHandler";
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                (p_Var5,&DAT_180045967,(_GUID *)0x0,in_R9,(_tlgWrapSz<char> *)&local_10,
                 (_tlgWrapSz<char> *)&local_18,(_tlgWrapperByVal<4> *)&local_24,
                 (_tlgWrapperByRef<16> *)&local_20,(_tlgWrapperByVal<4> *)&local_28);
    }
  }
  else {
    uVar2 = *(ulonglong *)local_20;
    uVar3 = *(ulonglong *)(this + 0x68);
    puVar4[10] = 0;
    puVar4[0xb] = 0;
    puVar4[0xc] = 0;
    puVar4[1] = uVar2;
    puVar4[2] = uVar3;
    *(undefined8 *)((longlong)puVar4 + 0x1c) = 0;
    *(undefined4 *)(puVar4 + 3) = 0;
    *puVar4 = -(ulonglong)(this != (DynMemDevice *)0x0) & (ulonglong)(this + 0x160);
    puVar4[9] = 0;
    if (puVar4[0xb] != 0) {
      puVar4[0xb] = 0;
    }
    puVar4[7] = 0xffffffffffffffff;
    *(undefined8 *)((longlong)puVar4 + 0x24) = 2;
    *(undefined4 *)(puVar4 + 8) = 0;
    puVar4[6] = 0;
    pvVar1 = *(void **)(this + 400);
    *(ulonglong **)(this + 400) = puVar4;
    if (pvVar1 != (void *)0x0) {
      std::
      _Hash_vec<std::allocator<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>_>,std::_Iterator_base0>_>_>
      ::
      ~_Hash_vec<std::allocator<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>_>,std::_Iterator_base0>_>_>
                ((_Hash_vec<std::allocator<std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>_>,std::_Iterator_base0>_>_>
                  *)((longlong)pvVar1 + 0x50));
      operator_delete__(pvVar1);
    }
  }
  return lVar6;
}

