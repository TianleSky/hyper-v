////////// EvtReceivedBalloonResponse @ 18002b7b4 (size=451) //////////

/* private: long __cdecl DynMemProtocolHandler::EvtReceivedBalloonResponse(struct
   _DYNMEM_BALLOON_RESPONSE_MESSAGE * __ptr64) __ptr64 */

long __thiscall
DynMemProtocolHandler::EvtReceivedBalloonResponse
          (DynMemProtocolHandler *this,_DYNMEM_BALLOON_RESPONSE_MESSAGE *param_1)

{
  uint uVar1;
  long lVar2;
  ulonglong uVar3;
  _tlgWrapSz<char> *p_Var4;
  uint uVar5;
  DynMemProtocolHandler *pDVar6;
  _GUID *p_Var7;
  _GUID *in_R9;
  long local_res10 [2];
  undefined4 local_res18 [2];
  undefined8 *local_res20;
  _tlgWrapSz<char> *p_Var8;
  char *local_38;
  char *local_30;
  undefined8 local_28;
  undefined8 uStack_20;
  
  uVar1 = *(uint *)(param_1 + 0xc);
  p_Var7 = (_GUID *)(ulonglong)uVar1;
  pDVar6 = (DynMemProtocolHandler *)0xffffffff;
  uVar3 = (ulonglong)(uVar1 >> 1) * 8;
  if (uVar3 < 0x100000000) {
    uVar5 = (int)uVar3 + 0x10;
    pDVar6 = (DynMemProtocolHandler *)(ulonglong)uVar5;
    if (uVar5 < 0x10) {
      if (DAT_18004e168 < 3) {
        return -0x2fffff6b;
      }
      local_28 = *(undefined8 *)(this + 8);
      uStack_20 = *(undefined8 *)(this + 0x10);
      local_res10[0] = -0x2fffff6b;
      local_res18[0] = 0xa18;
    }
    else {
      if (*(ushort *)(param_1 + 2) < uVar5) {
        if (DAT_18004e168 < 3) {
          return -0x7ff8ff91;
        }
        local_28 = *(undefined8 *)(this + 8);
        uStack_20 = *(undefined8 *)(this + 0x10);
        local_res10[0] = -0x7ff8ff91;
        local_res18[0] = 0xa1f;
        local_38 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
        local_30 = "DynMemProtocolHandler::EvtReceivedBalloonResponse";
        p_Var8 = (_tlgWrapSz<char> *)&local_38;
        p_Var4 = (_tlgWrapSz<char> *)&local_30;
        goto LAB_18002b963;
      }
      in_R9 = (_GUID *)(ulonglong)(uVar1 & 1);
      p_Var7 = (_GUID *)(ulonglong)(uVar1 >> 1);
      pDVar6 = this;
      local_res10[0] =
           HandleRemoveResponse(this,(_DYNMEM_PAGE_RANGE *)(param_1 + 0x10),uVar1 >> 1,uVar1 & 1);
      if (-1 < local_res10[0]) {
        return 0;
      }
      if (DAT_18004e168 < 3) {
        return local_res10[0];
      }
      local_28 = *(undefined8 *)(this + 8);
      uStack_20 = *(undefined8 *)(this + 0x10);
      local_res18[0] = 0xa29;
    }
  }
  else {
    if (DAT_18004e168 < 3) {
      return -0x2fffff6b;
    }
    local_28 = *(undefined8 *)(this + 8);
    uStack_20 = *(undefined8 *)(this + 0x10);
    local_res10[0] = -0x2fffff6b;
    local_res18[0] = 0xa10;
  }
  local_30 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
  local_38 = "DynMemProtocolHandler::EvtReceivedBalloonResponse";
  p_Var8 = (_tlgWrapSz<char> *)&local_30;
  p_Var4 = (_tlgWrapSz<char> *)&local_38;
LAB_18002b963:
  lVar2 = local_res10[0];
  local_res20 = &local_28;
  _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
  ::
  Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
            ((_tlgProvider_t *)pDVar6,&DAT_180045967,p_Var7,in_R9,p_Var4,p_Var8,
             (_tlgWrapperByVal<4> *)local_res18,(_tlgWrapperByRef<16> *)&local_res20,
             (_tlgWrapperByVal<4> *)local_res10);
  return lVar2;
}

