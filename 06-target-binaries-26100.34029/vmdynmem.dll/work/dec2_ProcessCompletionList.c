////////// ProcessCompletionList @ 180032634 (size=898) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: void __cdecl VMBusPipeIO::ProcessCompletionList(void) __ptr64 */

void __thiscall VMBusPipeIO::ProcessCompletionList(VMBusPipeIO *this)

{
  VMBusPipeIO *pVVar1;
  int iVar2;
  uint uVar3;
  ulong uVar4;
  VMBusPipeIO *pVVar5;
  longlong lVar6;
  code *pcVar7;
  uchar uVar8;
  long lVar9;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  uint uVar10;
  State SVar12;
  uint uVar13;
  _GUID *in_R8;
  char *pcVar14;
  undefined8 uVar15;
  void *unaff_retaddr;
  wchar_t *local_res8;
  VMBusPipeIO *local_res10;
  VMBusPipeIO *local_res18 [2];
  _tlgProvider_t *p_Var11;
  
  pVVar1 = this + 0x70;
  uVar13 = 0;
  do {
    pVVar5 = *(VMBusPipeIO **)pVVar1;
    if (pVVar5 == pVVar1) {
LAB_18003299c:
      if (0x7f < uVar13) {
LAB_1800329a4:
        *(longlong *)(this + 0xe8) = *(longlong *)(this + 0xe8) + 1;
      }
      return;
    }
    if (0x7f < uVar13) goto LAB_1800329a4;
    if ((*(VMBusPipeIO **)(pVVar5 + 8) != pVVar1) ||
       (lVar6 = *(longlong *)pVVar5, *(VMBusPipeIO **)(lVar6 + 8) != pVVar5)) {
      pcVar7 = (code *)swi(0x29);
      (*pcVar7)(3);
      goto LAB_18003299c;
    }
    *(longlong *)pVVar1 = lVar6;
    *(VMBusPipeIO **)(lVar6 + 8) = pVVar1;
    if (5 < DAT_18004e1b0) {
      if (*(int *)(pVVar5 + 0x10) == 0) {
        local_res8 = L"ReadJob";
        p_Var11 = (_tlgProvider_t *)0x0;
      }
      else {
        uVar10 = *(int *)(pVVar5 + 0x10) - 1;
        p_Var11 = (_tlgProvider_t *)(ulonglong)uVar10;
        if (uVar10 == 0) {
          local_res8 = L"WriteJob";
        }
        else if (uVar10 == 1) {
          local_res8 = L"ConnectJob";
        }
        else {
          local_res8 = L"Unknown";
        }
      }
      local_res10 = this + 0x150;
      if (7 < *(ulonglong *)(this + 0x168)) {
        local_res10 = *(VMBusPipeIO **)local_res10;
      }
      local_res18[0] = this + 0x140;
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::Write<_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapSz<unsigned_short>_>
                (p_Var11,&DAT_180046239,in_R8,(_GUID *)0x6,(_tlgWrapperByRef<16> *)local_res18,
                 (_tlgWrapSz<unsigned_short> *)&local_res10,
                 (_tlgWrapSz<unsigned_short> *)&local_res8);
    }
    uVar15 = 6;
    *(undefined4 *)(pVVar5 + 0x14) = 0;
    *(undefined4 *)(pVVar5 + 0x18) = 0;
    pVVar5[0x1c] = (VMBusPipeIO)0x0;
    uVar10 = *(uint *)(this + 0x2c8);
    in_R8 = (_GUID *)(ulonglong)uVar10;
    if (uVar10 != 9) {
      iVar2 = *(int *)(pVVar5 + 0x10);
      if (iVar2 == 0) {
        in_R8 = (_GUID *)(ulonglong)*(uint *)(pVVar5 + 0x20);
        OnReadCompletion(this,*(ulong *)(pVVar5 + 0x24),*(uint *)(pVVar5 + 0x20));
        uVar13 = uVar13 + 1;
      }
      else if (iVar2 == 1) {
        uVar4 = *(ulong *)(pVVar5 + 0x24);
        if (uVar4 == 0) {
          pcVar14 = (char *)(ulonglong)*(uint *)(pVVar5 + 0x20);
          lVar9 = (**(code **)(**(longlong **)(this + 0x2e0) + 0x20))();
          if (lVar9 < 0) {
            wil::details::in1diag3::_Log_Hr(unaff_retaddr,0x54d,pcVar14,lVar9);
          }
          if (((*(int *)(this + 0x2c8) == 3) && (-1 < lVar9)) &&
             (*(int *)(*(longlong *)(this + 0x90) + 0x34) == 0)) {
            (**(code **)(**(longlong **)(this + 0x2e0) + 0x10))();
          }
        }
        else if (uVar4 == 0xe8) {
          if (uVar10 == 3) {
            SVar12 = 2;
          }
          else {
            if (uVar10 != 6) goto LAB_18003294a;
            SVar12 = 5;
          }
          SetState(this,SVar12);
        }
        else if ((uVar4 != 0x3e3) || (uVar10 - 2 < 2)) {
          uVar8 = VmlIsDebugTraceEnabled(0x40de);
          if ((int)CONCAT71(extraout_var_00,uVar8) != 0) {
            VmlDebugTrace(0x40de,L"Unsuccessful send attempt detected.\n",in_R8,uVar15);
          }
          wil::details::in1diag3::Log_Win32(unaff_retaddr,0x578,(char *)in_R8,uVar4);
          (**(code **)(**(longlong **)(this + 0x2e0) + 0x28))();
        }
LAB_18003294a:
        uVar10 = *(uint *)(this + 0x88);
        in_R8 = (_GUID *)(ulonglong)uVar10;
        if ((uVar10 != 0) && (*(undefined4 *)(this + 0x88) = 0, 1 < *(int *)(this + 0x2c8) - 9U)) {
          OnReadCompletion(this,0,uVar10);
        }
      }
      else if (iVar2 == 2) {
        uVar3 = *(uint *)(pVVar5 + 0x24);
        if ((uVar3 == 0) || (uVar3 == 0x217)) {
          SVar12 = 3;
          if (uVar10 != 1) {
            SVar12 = 6;
          }
          SetState(this,SVar12);
          (**(code **)**(undefined8 **)(this + 0x2e0))();
          if ((*(int *)(this + 0x2c8) == 3) &&
             (QueueReceiveJob(this), *(int *)(*(longlong *)(this + 0x90) + 0x34) == 0)) {
            (**(code **)(**(longlong **)(this + 0x2e0) + 0x10))();
          }
        }
        else if ((uVar3 != 0x3e3) || (uVar10 == 1)) {
          uVar10 = uVar3;
          if (0 < (int)uVar3) {
            uVar10 = uVar3 & 0xffff | 0x80070000;
          }
          uVar8 = VmlIsDebugTraceEnabled(0x40de);
          if ((int)CONCAT71(extraout_var,uVar8) != 0) {
            in_R8 = (_GUID *)(ulonglong)uVar10;
            VmlDebugTrace(0x40de,L"Unexpected error during connection attempt: 0x%x\n",in_R8,uVar15)
            ;
          }
          wil::details::in1diag3::Log_Win32(unaff_retaddr,0x664,(char *)in_R8,uVar3);
          (**(code **)(**(longlong **)(this + 0x2e0) + 0x28))();
        }
      }
    }
    RetireIo(this);
  } while( true );
}

