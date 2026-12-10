
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: __cdecl ICKvpExchangeParent::ICKvpExchangeParent(struct IVmPartitionServices *
   __ptr64,struct IVmManagementAccess * __ptr64,struct _GUID) __ptr64 */

ICKvpExchangeParent * __thiscall
ICKvpExchangeParent::ICKvpExchangeParent
          (ICKvpExchangeParent *this,IVmPartitionServices *param_1,IVmManagementAccess *param_2,
          _GUID *param_3)

{
  _Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
  *p_Var1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  void *pvVar5;
  
  *(undefined4 *)(this + 8) = 2;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  this[0x20] = (ICKvpExchangeParent)0x0;
  *(undefined8 *)(this + 0x28) = 0;
  uVar2 = *(undefined4 *)&param_3->Data2;
  uVar3 = *(undefined4 *)param_3->Data4;
  uVar4 = *(undefined4 *)(param_3->Data4 + 4);
  *(ulong *)(this + 0x40) = param_3->Data1;
  *(undefined4 *)(this + 0x44) = uVar2;
  *(undefined4 *)(this + 0x48) = uVar3;
  *(undefined4 *)(this + 0x4c) = uVar4;
  *(undefined2 *)(this + 0x58) = 0;
  *(undefined4 *)(this + 0x5c) = 0;
  *(undefined8 *)(this + 0x60) = 0;
  *(undefined8 *)(this + 0x68) = 0;
  *(undefined8 *)(this + 0x50) = 0;
  *(undefined ***)this = vftable;
  *(IVmPartitionServices **)(this + 0x70) = param_1;
  if (param_1 != (IVmPartitionServices *)0x0) {
    (**(code **)(*(longlong *)param_1 + 8))(param_1);
  }
  *(IVmManagementAccess **)(this + 0x78) = param_2;
  if (param_2 != (IVmManagementAccess *)0x0) {
    (**(code **)(*(longlong *)param_2 + 8))(param_2);
  }
  p_Var1 = (_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
            *)(this + 0x80);
  *(undefined8 *)p_Var1 = 0;
  *(undefined8 *)(this + 0x88) = 0;
  pvVar5 = operator_new(0x70);
  *(void **)pvVar5 = pvVar5;
  *(void **)((longlong)pvVar5 + 8) = pvVar5;
  *(void **)((longlong)pvVar5 + 0x10) = pvVar5;
  *(undefined2 *)((longlong)pvVar5 + 0x18) = 0x101;
  *(void **)p_Var1 = pvVar5;
  std::
  _Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
  ::clear(p_Var1);
  p_Var1 = (_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
            *)(this + 0x90);
  *(undefined8 *)p_Var1 = 0;
  *(undefined8 *)(this + 0x98) = 0;
  pvVar5 = operator_new(0x70);
  *(void **)pvVar5 = pvVar5;
  *(void **)((longlong)pvVar5 + 8) = pvVar5;
  *(void **)((longlong)pvVar5 + 0x10) = pvVar5;
  *(undefined2 *)((longlong)pvVar5 + 0x18) = 0x101;
  *(void **)p_Var1 = pvVar5;
  std::
  _Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
  ::clear(p_Var1);
  *(undefined8 *)(this + 0xa0) = 0;
  *(undefined8 *)(this + 0xa8) = 0;
  *(undefined8 *)(this + 0xb0) = 0;
  *(undefined **)(this + 0x38) = &DAT_180040bf0;
  *(undefined2 *)(this + 0x30) = 3;
  return this;
}

