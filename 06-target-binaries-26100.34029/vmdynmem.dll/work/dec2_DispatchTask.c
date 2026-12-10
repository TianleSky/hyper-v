////////// DispatchTask @ 180016450 (size=818) //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl DynMemDevice::DispatchTask(void) __ptr64 */

long __thiscall DynMemDevice::DispatchTask(DynMemDevice *this)

{
  int *piVar1;
  DynMemDevice *pDVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  wchar_t *pwVar6;
  uint uVar7;
  wchar_t *pwVar9;
  long lVar10;
  _GUID *in_R8;
  _GUID *in_R9;
  undefined1 auStackY_b8 [32];
  undefined4 local_68 [2];
  DynMemDevice *local_60;
  char *local_58;
  DynMemDevice *local_50;
  wchar_t *local_48;
  char *local_40;
  DynMemDevice local_38 [16];
  undefined8 *local_28;
  undefined8 uStack_20;
  ulonglong local_18;
  _tlgProvider_t *p_Var8;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_b8;
  if (*(int *)(this + 200) - 6U < 3) {
    local_28 = (undefined8 *)0x0;
    uStack_20 = 0;
    local_60 = this;
    Vml::VmDelegateInterface<void>::DispatchEx<>((VmDelegateInterface<void> *)(this + 0x198));
    puVar5 = local_28;
    local_28 = (undefined8 *)0x0;
    pDVar2 = this + 0x218;
    if (pDVar2 == local_38) {
      if (puVar5 != (undefined8 *)0x0) {
        LOCK();
        piVar1 = (int *)(puVar5 + 1);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          puVar4 = (undefined8 *)puVar5[0x13];
          if (puVar4 == (undefined8 *)0x0) {
            (**(code **)*puVar5)(puVar5,1);
          }
          else {
            (**(code **)*puVar4)(puVar4,puVar5);
          }
        }
      }
    }
    else {
      puVar4 = *(undefined8 **)pDVar2;
      if (puVar4 != (undefined8 *)0x0) {
        LOCK();
        piVar1 = (int *)(puVar4 + 1);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          in_R8 = (_GUID *)puVar4[0x13];
          if (in_R8 == (_GUID *)0x0) {
            (**(code **)*puVar4)(puVar4,1);
          }
          else {
            (*(code *)**(undefined8 **)in_R8)(in_R8,puVar4);
          }
        }
      }
      *(undefined8 **)pDVar2 = puVar5;
      this[0x220] = (DynMemDevice)0x0;
    }
    if (local_28 != (undefined8 *)0x0) {
      LOCK();
      piVar1 = (int *)(local_28 + 1);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        in_R8 = (_GUID *)local_28[0x13];
        if (in_R8 == (_GUID *)0x0) {
          (**(code **)*local_28)(local_28,1);
        }
        else {
          (*(code *)**(undefined8 **)in_R8)(in_R8,local_28);
        }
      }
    }
    lVar10 = 0;
    if (5 < DAT_18004e168) {
      iVar3 = *(int *)(this + 0x658);
      pwVar9 = L"Unknown";
      if (iVar3 == 0) {
        pwVar6 = L"DmTaskNone";
      }
      else if (iVar3 == 1) {
        pwVar6 = L"DmTaskAdd";
      }
      else if (iVar3 == 2) {
        pwVar6 = L"DmTaskBallooning";
      }
      else if (iVar3 == 3) {
        pwVar6 = L"DmTaskGreedyBallooning";
      }
      else {
        pwVar6 = L"Unknown";
      }
      iVar3 = *(int *)(this + 0x654);
      if (iVar3 == 0) {
        pwVar9 = L"TaskStateNoTask";
        p_Var8 = (_tlgProvider_t *)0x0;
      }
      else if (iVar3 == 1) {
        pwVar9 = L"TaskStateWaitingForReserve";
        p_Var8 = (_tlgProvider_t *)0x0;
      }
      else if (iVar3 == 2) {
        pwVar9 = L"TaskStateWaitingForVSC";
        p_Var8 = (_tlgProvider_t *)0x0;
      }
      else if (iVar3 == 3) {
        pwVar9 = L"TaskStateWaitingForOptimizations";
        p_Var8 = (_tlgProvider_t *)0x0;
      }
      else if (iVar3 == 4) {
        pwVar9 = L"TaskStateWaitingForStaleOperation";
        p_Var8 = (_tlgProvider_t *)0x0;
      }
      else {
        uVar7 = iVar3 - 5;
        p_Var8 = (_tlgProvider_t *)(ulonglong)uVar7;
        if (uVar7 == 0) {
          pwVar9 = L"TaskStateWaitingForBalloon";
        }
        else if (uVar7 == 1) {
          pwVar9 = L"TaskStateReadyForNextAction";
        }
      }
      local_50 = this + 0x60;
      local_68[0] = 0xd72;
      local_58 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
      local_40 = "DynMemDevice::DispatchTask";
      local_60 = (DynMemDevice *)pwVar6;
      local_48 = pwVar9;
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapSz<unsigned_short>_>
                (p_Var8,&DAT_180045cca,in_R8,in_R9,(_tlgWrapSz<char> *)&local_40,
                 (_tlgWrapSz<char> *)&local_58,(_tlgWrapperByVal<4> *)local_68,
                 (_tlgWrapperByRef<16> *)&local_50,(_tlgWrapSz<unsigned_short> *)&local_48,
                 (_tlgWrapSz<unsigned_short> *)&local_60);
      lVar10 = 0;
    }
  }
  else {
    lVar10 = -0x7ff8ffeb;
    if (2 < DAT_18004e168) {
      local_58 = (char *)CONCAT44(local_58._4_4_,0x80070015);
      local_50 = this + 0x60;
      local_68[0] = 0xd34;
      local_48 = L"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
      local_60 = (DynMemDevice *)0x18003f0a0;
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                ((_tlgProvider_t *)this,&DAT_180045967,in_R8,in_R9,(_tlgWrapSz<char> *)&local_60,
                 (_tlgWrapSz<char> *)&local_48,(_tlgWrapperByVal<4> *)local_68,
                 (_tlgWrapperByRef<16> *)&local_50,(_tlgWrapperByVal<4> *)&local_58);
    }
  }
  return lVar10;
}

