////////// OnReadCompletion @ 180031d94 (size=419) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: void __cdecl VMBusPipeIO::OnReadCompletion(unsigned long,unsigned long) __ptr64 */

void __thiscall VMBusPipeIO::OnReadCompletion(VMBusPipeIO *this,ulong param_1,ulong param_2)

{
  uchar uVar1;
  long lVar2;
  undefined7 extraout_var;
  uint uVar3;
  State SVar4;
  undefined4 in_register_00000084;
  char *pcVar5;
  char *pcVar6;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  pcVar5 = (char *)CONCAT44(in_register_00000084,param_2);
  pcVar6 = (char *)(ulonglong)param_2;
  if (param_1 != 0) {
    if (param_1 == 0x6d) {
      if (*(int *)(this + 0x2c8) == 3) {
        SVar4 = 2;
      }
      else {
        if (*(int *)(this + 0x2c8) != 6) {
          return;
        }
        SVar4 = 5;
      }
      SetState(this,SVar4);
      return;
    }
    if ((param_1 == 0x3e3) && (1 < *(int *)(this + 0x2c8) - 2U)) {
      return;
    }
    uVar1 = VmlIsDebugTraceEnabled(0x40de);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      VmlDebugTrace(0x40de,L"Unsuccessful send attempt detected.\n",pcVar5,in_R9);
    }
    wil::details::in1diag3::Log_Win32(unaff_retaddr,0x60c,pcVar5,param_1);
    if (0 < (int)param_1) {
      param_1 = param_1 & 0xffff | 0x80070000;
    }
    (**(code **)(**(longlong **)(this + 0x2e0) + 0x28))(*(longlong **)(this + 0x2e0),param_1);
    return;
  }
  *(undefined4 *)(*(longlong *)(this + 0x98) + 0x38) = *(undefined4 *)(this + 0x120);
  pcVar5 = pcVar6;
  lVar2 = (**(code **)(**(longlong **)(this + 0x2e0) + 0x18))
                    (*(longlong **)(this + 0x2e0),*(longlong *)(this + 0x98) + 0x48,pcVar6,
                     *(longlong *)(this + 0x98) + 0x38);
  if (lVar2 < 0) {
    uVar3 = 0x5bc;
    pcVar6 = pcVar5;
  }
  else {
    if ((lVar2 != 1) || (((byte)this[0x2cc] & 2) == 0)) goto LAB_180031e5f;
    if (*(int *)(*(longlong *)(this + 0x90) + 0x34) != 0) {
      *(ulong *)(this + 0x88) = param_2;
      lVar2 = -0x7ff8ffeb;
      goto LAB_180031e5f;
    }
    lVar2 = (**(code **)(**(longlong **)(this + 0x2e0) + 0x18))
                      (*(longlong **)(this + 0x2e0),*(longlong *)(this + 0x98) + 0x48,pcVar6,
                       *(longlong *)(this + 0x98) + 0x38);
    if (-1 < lVar2) goto LAB_180031e5f;
    uVar3 = 0x5d4;
  }
  wil::details::in1diag3::_Log_Hr(unaff_retaddr,uVar3,pcVar6,lVar2);
LAB_180031e5f:
  if ((*(int *)(this + 0x2c8) == 3) && (-1 < lVar2)) {
    if (*(longlong *)(this + 0xb8) == 0) {
      *(undefined4 *)(*(longlong *)(this + 0x98) + 0x38) = 0;
    }
    QueueReceiveJob(this);
  }
  return;
}

