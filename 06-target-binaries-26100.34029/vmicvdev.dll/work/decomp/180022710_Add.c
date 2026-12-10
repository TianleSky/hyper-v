
/* public: bool __cdecl ICMsgTransactionTbl::Add(void * __ptr64,unsigned int,unsigned char &
   __ptr64,void * __ptr64 & __ptr64) __ptr64 */

bool __thiscall
ICMsgTransactionTbl::Add
          (ICMsgTransactionTbl *this,void *param_1,uint param_2,uchar *param_3,void **param_4)

{
  _Tree_val<std::_Tree_simple_types<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>
  *p_Var1;
  undefined4 uVar2;
  ICMsgTransaction *pIVar3;
  ICMsgTransaction IVar4;
  ICMsgTransaction *this_00;
  HANDLE pvVar5;
  ICMsgTransaction *pIVar6;
  longlong *plVar7;
  ICMsgTransaction *pIVar8;
  ICMsgTransaction *pIVar9;
  void *unaff_retaddr;
  ICMsgTransaction *local_68;
  ulonglong uStack_60;
  ICMsgTransaction *local_58;
  ulonglong uStack_50;
  
  this_00 = operator_new(0x20,&std::nothrow);
  pIVar9 = (ICMsgTransaction *)0x0;
  local_68 = this_00;
  if (this_00 != (ICMsgTransaction *)0x0) {
    *this_00 = (ICMsgTransaction)0x0;
    *(void **)(this_00 + 8) = param_1;
    *(uint *)(this_00 + 0x10) = param_2;
    *(undefined4 *)(this_00 + 0x14) = 0;
    *(undefined8 *)(this_00 + 0x18) = 0;
    pIVar9 = this_00;
    if (this_00 != (ICMsgTransaction *)0x0) {
      pvVar5 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
      *(HANDLE *)(this_00 + 0x18) = pvVar5;
      if (pvVar5 == (HANDLE)0x0) {
        ICMsgTransaction::~ICMsgTransaction(this_00);
        operator_delete__(this_00);
        pIVar9 = (ICMsgTransaction *)0x0;
      }
      else {
        LOCK();
        uVar2 = *(undefined4 *)this;
        *(int *)this = *(int *)this + 1;
        UNLOCK();
        IVar4 = (ICMsgTransaction)((char)uVar2 + '\x01');
        *this_00 = IVar4;
        *(undefined4 *)(this_00 + 0x14) = 0x800703e5;
        *param_3 = (uchar)IVar4;
        *param_4 = *(void **)(this_00 + 0x18);
        EnterCriticalSection((LPCRITICAL_SECTION)(this + 8));
        p_Var1 = (_Tree_val<std::_Tree_simple_types<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>
                  *)(this + 0x30);
        pIVar3 = *(ICMsgTransaction **)p_Var1;
        local_58 = *(ICMsgTransaction **)(pIVar3 + 8);
        uStack_50 = 0;
        pIVar8 = pIVar3;
        if (local_58[0x19] == (ICMsgTransaction)0x0) {
          pIVar6 = local_58;
          do {
            local_58 = pIVar6;
            if ((byte)*this_00 <= (byte)local_58[0x20]) {
              pIVar6 = *(ICMsgTransaction **)local_58;
              pIVar8 = local_58;
            }
            else {
              pIVar6 = *(ICMsgTransaction **)(local_58 + 0x10);
            }
            uStack_50 = (ulonglong)((byte)*this_00 <= (byte)local_58[0x20]);
          } while (pIVar6[0x19] == (ICMsgTransaction)0x0);
        }
        if ((pIVar8[0x19] != (ICMsgTransaction)0x0) || ((byte)*this_00 < (byte)pIVar8[0x20])) {
          if (*(longlong *)(this + 0x38) == 0x555555555555555) {
                    /* WARNING: Subroutine does not return */
            std::_Throw_tree_length_error();
          }
          uStack_60 = 0;
          local_68 = (ICMsgTransaction *)p_Var1;
          plVar7 = operator_new(0x30);
          *(ICMsgTransaction *)(plVar7 + 4) = *this_00;
          plVar7[5] = 0;
          *plVar7 = (longlong)pIVar3;
          plVar7[1] = (longlong)pIVar3;
          plVar7[2] = (longlong)pIVar3;
          *(undefined2 *)(plVar7 + 3) = 0;
          local_68 = local_58;
          uStack_60 = uStack_50;
          pIVar8 = (ICMsgTransaction *)
                   std::
                   _Tree_val<std::_Tree_simple_types<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>
                   ::_Insert_node(p_Var1,&local_68);
        }
        *(ICMsgTransaction **)(pIVar8 + 0x28) = this_00;
        LeaveCriticalSection((LPCRITICAL_SECTION)(this + 8));
      }
      goto LAB_1800228cd;
    }
  }
  wil::details::in1diag3::Log_IfNullAllocMsg<ICTransportVMBus*___ptr64,0>
            (unaff_retaddr,0x6d,"onecore\\vm\\ic\\framework\\icmsgtransactiontbl.cpp",
             (ICTransportVMBus *)0x0,"Out of memory while allocating message transaction");
LAB_1800228cd:
  return pIVar9 != (ICMsgTransaction *)0x0;
}

