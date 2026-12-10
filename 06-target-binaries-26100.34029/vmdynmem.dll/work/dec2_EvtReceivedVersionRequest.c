////////// EvtReceivedVersionRequest @ 18002bec8 (size=205) //////////

/* private: long __cdecl DynMemProtocolHandler::EvtReceivedVersionRequest(struct
   _DYNMEM_VERSION_REQUEST_MESSAGE * __ptr64) __ptr64 */

long __thiscall
DynMemProtocolHandler::EvtReceivedVersionRequest
          (DynMemProtocolHandler *this,_DYNMEM_VERSION_REQUEST_MESSAGE *param_1)

{
  int iVar1;
  long lVar2;
  DynMemProtocolHandler *pDVar3;
  DynMemProtocolState DVar4;
  _GUID *p_Var5;
  _GUID *in_R9;
  long local_res10 [2];
  undefined4 local_res18 [2];
  undefined8 *local_res20;
  char *local_38;
  char *local_30;
  undefined8 local_28;
  undefined8 uStack_20;
  
  p_Var5 = (_GUID *)(ulonglong)(*(uint *)(param_1 + 0xc) & 1);
  iVar1 = TryToSetVersion(this,*(undefined4 *)(param_1 + 8));
  if (iVar1 == 0) {
    DVar4 = (byte)param_1[0xc] & 1 | 4;
  }
  else {
    DVar4 = 3;
  }
  ChangeState(this,DVar4);
  pDVar3 = this;
  lVar2 = SendNextMessage(this);
  if (lVar2 < 0) {
    if (2 < DAT_18004e168) {
      local_28 = *(undefined8 *)(this + 8);
      uStack_20 = *(undefined8 *)(this + 0x10);
      local_res20 = &local_28;
      local_res18[0] = 0x723;
      local_38 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
      local_30 = "DynMemProtocolHandler::EvtReceivedVersionRequest";
      local_res10[0] = lVar2;
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                ((_tlgProvider_t *)pDVar3,&DAT_180045967,p_Var5,in_R9,(_tlgWrapSz<char> *)&local_30,
                 (_tlgWrapSz<char> *)&local_38,(_tlgWrapperByVal<4> *)local_res18,
                 (_tlgWrapperByRef<16> *)&local_res20,(_tlgWrapperByVal<4> *)local_res10);
    }
  }
  else {
    lVar2 = 0;
  }
  return lVar2;
}

