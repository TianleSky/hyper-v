////////// TryProcessMessage<_DYNMEM_CAPABILITIES_REPORT_MESSAGE> @ 18002a674 (size=297) //////////

/* private: long __cdecl DynMemProtocolHandler::TryProcessMessage<struct
   _DYNMEM_CAPABILITIES_REPORT_MESSAGE>(struct _DYNMEM_MESSAGE * __ptr64,long (__cdecl
   DynMemProtocolHandler::*)(struct _DYNMEM_CAPABILITIES_REPORT_MESSAGE * __ptr64) __ptr64) __ptr64
    */

long __thiscall
DynMemProtocolHandler::TryProcessMessage<_DYNMEM_CAPABILITIES_REPORT_MESSAGE>
          (DynMemProtocolHandler *this,_DYNMEM_MESSAGE *param_1,
          _func_long__DYNMEM_CAPABILITIES_REPORT_MESSAGE_ptr *param_2)

{
  long lVar1;
  _GUID *in_R9;
  undefined4 local_res10 [2];
  undefined8 local_res18;
  undefined8 *local_res20;
  char *local_28;
  char *local_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_res18._4_4_ = (undefined4)((ulonglong)param_2 >> 0x20);
  if (*(short *)param_1 != 3) {
    if (2 < DAT_18004e168) {
      local_18 = *(undefined8 *)(this + 8);
      uStack_10 = *(undefined8 *)(this + 0x10);
      local_res20 = &local_18;
      local_res18 = (_func_long__DYNMEM_CAPABILITIES_REPORT_MESSAGE_ptr *)
                    CONCAT44(local_res18._4_4_,0x8007139f);
      local_res10[0] = 0x1ac;
      local_28 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
      local_20 = "DynMemProtocolHandler::TryProcessMessage";
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                ((_tlgProvider_t *)this,&DAT_180045967,(_GUID *)param_2,in_R9,
                 (_tlgWrapSz<char> *)&local_20,(_tlgWrapSz<char> *)&local_28,
                 (_tlgWrapperByVal<4> *)local_res10,(_tlgWrapperByRef<16> *)&local_res20,
                 (_tlgWrapperByVal<4> *)&local_res18);
    }
    return -0x7ff8ec61;
  }
  if (*(ushort *)(param_1 + 2) < 0x20) {
    if (2 < DAT_18004e168) {
      local_18 = *(undefined8 *)(this + 8);
      uStack_10 = *(undefined8 *)(this + 0x10);
      local_res20 = &local_18;
      local_res18 = (_func_long__DYNMEM_CAPABILITIES_REPORT_MESSAGE_ptr *)
                    CONCAT44(local_res18._4_4_,0x8007045d);
      local_res10[0] = 0x1b2;
      local_20 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
      local_28 = "DynMemProtocolHandler::TryProcessMessage";
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                ((_tlgProvider_t *)this,&DAT_180045967,(_GUID *)param_2,in_R9,
                 (_tlgWrapSz<char> *)&local_28,(_tlgWrapSz<char> *)&local_20,
                 (_tlgWrapperByVal<4> *)local_res10,(_tlgWrapperByRef<16> *)&local_res20,
                 (_tlgWrapperByVal<4> *)&local_res18);
    }
    return -0x7ff8fba3;
  }
  local_res18 = param_2;
  lVar1 = EvtReceivedCapabilitiesReport(this,(_DYNMEM_CAPABILITIES_REPORT_MESSAGE *)param_1);
  return lVar1;
}

