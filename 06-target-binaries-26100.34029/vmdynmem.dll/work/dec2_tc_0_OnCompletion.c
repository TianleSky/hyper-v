////////// OnCompletion @ 180031c10 (size=380) //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual void __cdecl VMBusPipeIO::OnCompletion(int,unsigned long,unsigned __int64,struct
   _OVERLAPPED * __ptr64) __ptr64 */

void __thiscall
VMBusPipeIO::OnCompletion
          (VMBusPipeIO *this,int param_1,ulong param_2,__uint64 param_3,_OVERLAPPED *param_4)

{
  LPCRITICAL_SECTION lpCriticalSection;
  code *pcVar1;
  ulong uVar2;
  _OVERLAPPED *p_Var3;
  wchar_t *pwVar4;
  uint uVar5;
  VMBusPipeIO *pVVar6;
  longlong *plVar8;
  undefined1 *puVar9;
  ulong uVar10;
  undefined4 in_register_00000084;
  _GUID *p_Var11;
  undefined1 auStack_88 [8];
  undefined1 auStack_80 [80];
  undefined **local_30;
  LPCRITICAL_SECTION p_Stack_28;
  ulonglong local_20;
  _tlgProvider_t *p_Var7;
  
  puVar9 = auStack_88;
  local_20 = __security_cookie ^ (ulonglong)auStack_88;
  lpCriticalSection = *(LPCRITICAL_SECTION *)(this + 0x58);
  local_30 = Vml::VmAutoLock::vftable;
  uVar10 = param_2;
  p_Var11 = (_GUID *)param_3;
  p_Stack_28 = lpCriticalSection;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  uVar2 = 0;
  if (param_1 == 0) {
    uVar2 = param_2;
  }
  *(ulong *)(param_4 + 0x44) = uVar2;
  *(int *)(param_4 + 0x40) = (int)param_3;
  *(undefined4 *)(param_4 + 0x34) = 2;
  p_Var3 = param_4 + 0x20;
  pVVar6 = this + 0x70;
  plVar8 = *(longlong **)(this + 0x78);
  if ((VMBusPipeIO *)*plVar8 != pVVar6) {
    pVVar6 = (VMBusPipeIO *)0x3;
    pcVar1 = (code *)swi(0x29);
    p_Var3 = (_OVERLAPPED *)(*pcVar1)();
    puVar9 = auStack_80;
  }
  *(VMBusPipeIO **)p_Var3 = pVVar6;
  *(longlong **)(p_Var3 + 8) = plVar8;
  *plVar8 = (longlong)p_Var3;
  *(_OVERLAPPED **)(pVVar6 + 8) = p_Var3;
  if (5 < DAT_18004e1b0) {
    if (*(int *)(param_4 + 0x30) == 0) {
      pwVar4 = L"ReadJob";
      p_Var7 = (_tlgProvider_t *)0x0;
    }
    else {
      uVar5 = *(int *)(param_4 + 0x30) - 1;
      p_Var7 = (_tlgProvider_t *)(ulonglong)uVar5;
      if (uVar5 == 0) {
        pwVar4 = L"WriteJob";
      }
      else if (uVar5 == 1) {
        pwVar4 = L"ConnectJob";
      }
      else {
        pwVar4 = L"Unknown";
      }
    }
    *(wchar_t **)(puVar9 + 0x40) = pwVar4;
    pVVar6 = this + 0x150;
    if (7 < *(ulonglong *)(this + 0x168)) {
      pVVar6 = *(VMBusPipeIO **)pVVar6;
    }
    *(VMBusPipeIO **)(puVar9 + 0x48) = pVVar6;
    *(VMBusPipeIO **)(puVar9 + 0x50) = this + 0x140;
    *(undefined1 **)(puVar9 + 0x30) = puVar9 + 0x40;
    *(undefined1 **)(puVar9 + 0x28) = puVar9 + 0x48;
    *(undefined1 **)(puVar9 + 0x20) = puVar9 + 0x50;
    *(undefined8 *)(puVar9 + -8) = 0x180031d48;
    _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
    ::Write<_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapSz<unsigned_short>_>
              (p_Var7,&DAT_180046454,(_GUID *)CONCAT44(in_register_00000084,uVar10),p_Var11,
               *(_tlgWrapperByRef<16> **)(puVar9 + 0x20),
               *(_tlgWrapSz<unsigned_short> **)(puVar9 + 0x28),
               *(_tlgWrapSz<unsigned_short> **)(puVar9 + 0x30));
  }
  *(undefined8 *)(puVar9 + -8) = 0x180031d50;
  HandleCompletions(this);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    *(undefined8 *)(puVar9 + -8) = 0x180031d60;
    LeaveCriticalSection(lpCriticalSection);
  }
  *(undefined8 *)(puVar9 + -8) = 0x180031d72;
  return;
}

