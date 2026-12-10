////////// RunSelf  full-scope: VndCompletionThread @ 14002c800 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* protected: virtual unsigned int __cdecl VndCompletionThread::RunSelf(void) __ptr64 */

uint __thiscall VndCompletionThread::RunSelf(VndCompletionThread *this)

{
  uint uVar1;
  VndCompletionHandler *this_00;
  void *pvVar2;
  int iVar3;
  int iVar4;
  DWORD DVar5;
  HANDLE hThread;
  uint uVar6;
  _VID_MSG_RETURN_DATA **pp_Var7;
  void *unaff_retaddr;
  undefined1 auStackY_68 [32];
  _VID_MSG_RETURN_DATA *local_38;
  _VID_MSG_DATA *local_30;
  GROUP_AFFINITY local_28;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_68;
  this_00 = *(VndCompletionHandler **)(*(longlong *)(this + 0x78) + 0x78);
  local_30 = (_VID_MSG_DATA *)0x0;
  local_38 = (_VID_MSG_RETURN_DATA *)0x0;
  if (-1 < *(int *)(this + 0x90)) {
    local_30 = *(_VID_MSG_DATA **)(this + 0x80);
    local_38 = (_VID_MSG_RETURN_DATA *)(local_30 + 0x140);
    (**(code **)(**(longlong **)(*(longlong *)this_00 + 0x38) + 0x40))();
    if (local_28.Mask != 0) {
      hThread = GetCurrentThread();
      SetThreadGroupAffinity(hThread,&local_28,(PGROUP_AFFINITY)0x0);
    }
  }
  iVar4 = 0;
  pvVar2 = *(void **)(*(longlong *)this_00 + 0x28);
  iVar3 = *(int *)(this + 0x70);
  while (iVar3 != 0) {
    uVar1 = *(uint *)(this + 0x90);
    uVar6 = (-(uint)(iVar4 != 0) & 2) + 1;
    if ((int)uVar1 < 0) {
      pp_Var7 = &local_38;
      iVar3 = VidHandleMessageAndGetNextMessage(pvVar2,uVar6,pp_Var7,&local_30);
    }
    else {
      pp_Var7 = (_VID_MSG_RETURN_DATA **)(ulonglong)uVar6;
      uVar6 = uVar1;
      iVar3 = VidMessageSlotHandleAndGetNext(pvVar2,uVar1,pp_Var7,*(undefined8 *)(this + 0x98));
    }
    if (iVar3 == 0) {
      DVar5 = GetLastError();
      iVar4 = 0;
      if (((*(int *)(this + 0x70) != 0) && (DVar5 != 0x102)) && (iVar4 = 0, DVar5 != 0x3e3)) {
        wil::details::in1diag3::Log_Win32(unaff_retaddr,uVar6,(char *)pp_Var7,DVar5);
      }
    }
    else {
      iVar4 = VndCompletionHandler::HandleVndCallback
                        (this_00,pvVar2,local_30,local_38,*(void **)(this + 0x98));
    }
    iVar3 = *(int *)(this + 0x70);
  }
  return 0;
}

