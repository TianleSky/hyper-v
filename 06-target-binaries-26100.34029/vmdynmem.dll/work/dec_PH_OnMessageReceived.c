////////// OnMessageReceived @ 18002c5a4 (size=838) //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */
/* public: long __cdecl DynMemProtocolHandler::OnMessageReceived(unsigned char * __ptr64,unsigned
   __int64) __ptr64 */

long __thiscall
DynMemProtocolHandler::OnMessageReceived
          (DynMemProtocolHandler *this,uchar *param_1,__uint64 param_2)

{
  int iVar1;
  undefined8 uVar2;
  ulong uVar3;
  uint uVar4;
  DynMemProtocolHandler *pDVar5;
  _GUID *p_Var6;
  _GUID *p_Var7;
  undefined1 auStackY_158 [32];
  ulong local_108 [2];
  _GUID local_100;
  char *local_f0;
  wchar_t *local_e8;
  char *local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  _EVENT_DATA_DESCRIPTOR local_b8 [2];
  char *local_98;
  undefined4 local_90;
  undefined4 local_8c;
  char *local_88;
  undefined4 local_80;
  undefined4 local_7c;
  _DYNMEM_MESSAGE **local_78;
  undefined4 local_70;
  undefined4 local_6c;
  char **local_68;
  undefined4 local_60;
  undefined4 local_5c;
  wchar_t *local_58;
  undefined4 local_50;
  undefined4 local_4c;
  _DYNMEM_MESSAGE **local_48;
  undefined4 local_40;
  undefined4 local_3c;
  ulong *local_38;
  undefined4 local_30;
  undefined4 local_2c;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStackY_158;
  local_100._0_8_ = (_DYNMEM_MESSAGE *)0x0;
  p_Var7 = &local_100;
  p_Var6 = (_GUID *)param_2;
  uVar3 = ProtocolVerifyMessage(this,param_1,param_2,(_DYNMEM_MESSAGE **)p_Var7);
  uVar2 = local_100._0_8_;
  if ((int)uVar3 < 0) {
    if (DAT_18004e168 < 3) {
      return uVar3;
    }
    local_e0 = *(char **)(this + 8);
    uStack_d8 = *(undefined8 *)(this + 0x10);
    local_2c = 0;
    local_38 = local_108;
    local_3c = 0;
    local_4c = 0;
    pDVar5 = (DynMemProtocolHandler *)&DAT_18004e168;
    local_5c = 0;
    p_Var7 = (_GUID *)0x0;
    local_6c = 0;
    p_Var6 = (_GUID *)0x0;
    local_7c = 0;
    local_8c = 0;
    local_48 = (_DYNMEM_MESSAGE **)local_100.Data4;
    local_58 = L"DynMem: Invalid message received - size.\n";
    local_68 = &local_e0;
    local_60 = 0x10;
    local_78 = (_DYNMEM_MESSAGE **)&local_100;
    local_100.Data1 = 0x3f8;
    local_30 = 4;
    local_40 = 8;
    local_50 = 0x54;
    local_70 = 4;
    local_88 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
    local_80 = 0x34;
    local_98 = "DynMemProtocolHandler::OnMessageReceived";
    local_90 = 0x29;
    local_108[0] = uVar3;
    local_100.Data4 = (uchar  [8])param_2;
    _tlgWriteTransfer_EventWriteTransfer
              (0x18004e168,&DAT_180046028,(LPCGUID)0x0,(LPCGUID)0x0,9,local_b8);
    goto LAB_18002c85d;
  }
  if ((*(int *)(this + 0x1c) != 0) && (*(int *)(this + 0x20) != 0)) {
    *(undefined4 *)(this + 0x20) = 0;
    return 1;
  }
  if (((*(int *)(this + 0x24) != 2) && (*(short *)local_100._0_8_ == 1)) &&
     (*(short *)(local_100._0_8_ + 2) == 0x10)) {
    Disconnect(this);
  }
  iVar1 = *(int *)(this + 0x24);
  pDVar5 = this;
  if (*(short *)uVar2 == 5) {
    if (5 < iVar1 - 9U) {
      return 0;
    }
    uVar3 = TryProcessMessage<_DYNMEM_STATUS_REPORT_MESSAGE>
                      (this,(_DYNMEM_MESSAGE *)uVar2,
                       (_func_long__DYNMEM_STATUS_REPORT_MESSAGE_ptr *)p_Var6);
    if (-1 < (int)uVar3) {
      return 0;
    }
    goto LAB_18002c85d;
  }
  if (iVar1 == 2) {
    uVar3 = TryProcessMessage<_DYNMEM_VERSION_REQUEST_MESSAGE>
                      (this,(_DYNMEM_MESSAGE *)uVar2,
                       (_func_long__DYNMEM_VERSION_REQUEST_MESSAGE_ptr *)p_Var6);
LAB_18002c7da:
    if (-1 < (int)uVar3) {
      return 0;
    }
  }
  else {
    if (iVar1 == 6) {
      uVar3 = TryProcessMessage<_DYNMEM_CAPABILITIES_REPORT_MESSAGE>
                        (this,(_DYNMEM_MESSAGE *)uVar2,
                         (_func_long__DYNMEM_CAPABILITIES_REPORT_MESSAGE_ptr *)p_Var6);
      goto LAB_18002c7da;
    }
    if (iVar1 == 0xb) {
      if (((byte)this[0x30] & 0x40) == 0) {
        uVar3 = TryProcessMessage<_DYNMEM_BALLOON_RESPONSE_MESSAGE>
                          (this,(_DYNMEM_MESSAGE *)uVar2,
                           (_func_long__DYNMEM_BALLOON_RESPONSE_MESSAGE_ptr *)p_Var6);
      }
      else {
        uVar3 = TryProcessMessage<_DYNMEM_REMOVE_RESPONSE_MESSAGE>
                          (this,(_DYNMEM_MESSAGE *)uVar2,
                           (_func_long__DYNMEM_REMOVE_RESPONSE_MESSAGE_ptr *)p_Var6);
      }
      goto LAB_18002c7da;
    }
    uVar4 = iVar1 - 0xd;
    pDVar5 = (DynMemProtocolHandler *)(ulonglong)uVar4;
    if (uVar4 == 0) {
      pDVar5 = this;
      uVar3 = TryProcessMessage<_DYNMEM_UNBALLOON_RESPONSE_MESSAGE>
                        (this,(_DYNMEM_MESSAGE *)uVar2,
                         (_func_long__DYNMEM_UNBALLOON_RESPONSE_MESSAGE_ptr *)p_Var6);
      goto LAB_18002c7da;
    }
    if (uVar4 == 1) {
      pDVar5 = this;
      uVar3 = TryProcessMessage<_DYNMEM_HOT_ADD_RESPONSE_MESSAGE>
                        (this,(_DYNMEM_MESSAGE *)uVar2,
                         (_func_long__DYNMEM_HOT_ADD_RESPONSE_MESSAGE_ptr *)p_Var6);
      goto LAB_18002c7da;
    }
    uVar3 = 0x8007139f;
  }
  if (2 < DAT_18004e168) {
    local_e0 = *(char **)(this + 8);
    uStack_d8 = *(undefined8 *)(this + 0x10);
    local_100.Data4 = (uchar  [8])&local_e0;
    local_100.Data1 = uVar3;
    local_108[0] = 0x469;
    local_f0 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
    local_e8 = L"DynMemProtocolHandler::OnMessageReceived";
    _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
    ::
    Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
              ((_tlgProvider_t *)pDVar5,&DAT_180045967,p_Var6,p_Var7,(_tlgWrapSz<char> *)&local_e8,
               (_tlgWrapSz<char> *)&local_f0,(_tlgWrapperByVal<4> *)local_108,
               (_tlgWrapperByRef<16> *)local_100.Data4,(_tlgWrapperByVal<4> *)&local_100);
  }
  if (-1 < (int)uVar3) {
    return uVar3;
  }
LAB_18002c85d:
  if (2 < DAT_18004e168) {
    local_d0 = *(undefined8 *)(this + 8);
    uStack_c8 = *(undefined8 *)(this + 0x10);
    local_100.Data1 = uVar3;
    local_e8 = L"DynMem: Failed during dispatch of incoming message.\n";
    local_f0 = (char *)&local_d0;
    local_108[0] = 0x475;
    local_100.Data4 = (uchar  [8])0x180040368;
    local_e0 = "DynMemProtocolHandler::OnMessageReceived";
    _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
    ::
    Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapperByVal<4>_>
              ((_tlgProvider_t *)pDVar5,&DAT_180045a3f,p_Var6,p_Var7,(_tlgWrapSz<char> *)&local_e0,
               (_tlgWrapSz<char> *)local_100.Data4,(_tlgWrapperByVal<4> *)local_108,
               (_tlgWrapperByRef<16> *)&local_f0,(_tlgWrapSz<unsigned_short> *)&local_e8,
               (_tlgWrapperByVal<4> *)&local_100);
  }
  return uVar3;
}

