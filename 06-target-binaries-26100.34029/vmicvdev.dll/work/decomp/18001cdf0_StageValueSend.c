
/* public: bool __cdecl ICKvpExchangeParent::StageValueSend(enum _IC_KVP_EXCHANGE_POOL) __ptr64 */

bool __thiscall
ICKvpExchangeParent::StageValueSend(ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  bool bVar4;
  uchar uVar5;
  uint uVar6;
  int iVar7;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  ICKvpExchangeParent *this_00;
  ushort *puVar11;
  ulonglong uVar12;
  
  bVar4 = true;
  if (param_1 == 0) {
    this_00 = this + 0x80;
  }
  else {
    if (param_1 != 3) {
      return false;
    }
    this_00 = this + 0x90;
  }
  plVar9 = (longlong *)**(undefined8 **)this_00;
  do {
    if (plVar9 == *(longlong **)this_00) {
      if (bVar4) {
        std::
        _Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
        ::clear((_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,ICKvpExchangePairTableEntry,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,ICKvpExchangePairTableEntry>_>,0>_>
                 *)this_00);
      }
      return bVar4;
    }
    uVar3 = *(uint *)((longlong)plVar9 + 0x6c);
    puVar11 = (ushort *)(plVar9 + 4);
    uVar1 = (int)plVar9[6] * 2 + 2;
    uVar12 = (ulonglong)uVar1;
    if (uVar3 == 1) {
      plVar8 = plVar9 + 9;
      if (7 < (ulonglong)plVar9[0xc]) {
        plVar8 = (longlong *)*plVar8;
      }
      uVar6 = (int)plVar9[0xb] * 2 + 2;
LAB_18001ce7d:
      if ((*(byte *)(plVar9 + 8) & 1) == 0) {
        if (7 < (ulonglong)plVar9[7]) {
          puVar11 = *(ushort **)puVar11;
        }
        iVar7 = Delete(this,param_1,puVar11,uVar1,false);
      }
      else {
        if (7 < (ulonglong)plVar9[7]) {
          puVar11 = *(ushort **)puVar11;
        }
        iVar7 = Set(this,param_1,puVar11,uVar1,uVar3,plVar8,uVar6,false);
      }
      if (iVar7 < 0) {
        uVar5 = VmlIsDebugTraceEnabled(0x4102);
        if ((int)CONCAT71(extraout_var,uVar5) != 0) {
          VmlDebugTrace(0x4102,L"[ICKvpExchangeParent::StageValueSend] Failed to send staged KVP\n",
                        puVar11,uVar12);
        }
        bVar4 = false;
      }
      else {
        uVar5 = VmlIsDebugTraceEnabled(0xc102);
        if ((int)CONCAT71(extraout_var_00,uVar5) != 0) {
          VmlDebugTrace(0xc102,L"[ICKvpExchangeParent::StageValueSend] Staged KVP sent\n",puVar11,
                        uVar12);
        }
      }
    }
    else if (uVar3 == 4) {
      plVar8 = plVar9 + 0xd;
      uVar6 = 4;
      goto LAB_18001ce7d;
    }
    plVar8 = (longlong *)plVar9[2];
    if (*(char *)((longlong)plVar8 + 0x19) == '\0') {
      cVar2 = *(char *)(*plVar8 + 0x19);
      plVar9 = plVar8;
      plVar8 = (longlong *)*plVar8;
      while (cVar2 == '\0') {
        cVar2 = *(char *)(*plVar8 + 0x19);
        plVar9 = plVar8;
        plVar8 = (longlong *)*plVar8;
      }
    }
    else {
      plVar8 = (longlong *)plVar9[1];
      plVar10 = plVar9;
      while ((plVar9 = plVar8, *(char *)((longlong)plVar9 + 0x19) == '\0' &&
             (plVar10 == (longlong *)plVar9[2]))) {
        plVar10 = plVar9;
        plVar8 = (longlong *)plVar9[1];
      }
    }
  } while( true );
}

