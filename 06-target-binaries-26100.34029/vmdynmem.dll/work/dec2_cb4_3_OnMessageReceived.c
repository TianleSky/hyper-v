////////// OnMessageReceived @ 18001bd80 (size=191) //////////

/* private: virtual long __cdecl DynMemDevice::OnMessageReceived(unsigned char * __ptr64,unsigned
   __int64,unsigned int * __ptr64) __ptr64 */

long __thiscall
DynMemDevice::OnMessageReceived(DynMemDevice *this,uchar *param_1,__uint64 param_2,uint *param_3)

{
  long lVar1;
  long local_res8 [2];
  undefined4 local_28 [2];
  _tlgProvider_t *local_20;
  char *local_18;
  char *local_10;
  
  lVar1 = DynMemProtocolHandler::OnMessageReceived
                    (*(DynMemProtocolHandler **)(this + 0x40),param_1,param_2);
  if (lVar1 < 0) {
    if (2 < DAT_18004e168) {
      local_20 = (_tlgProvider_t *)(this + -0xf0);
      local_28[0] = 0x80d;
      local_18 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
      param_1 = &DAT_180045967;
      local_10 = "DynMemDevice::OnMessageReceived";
      local_res8[0] = lVar1;
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                (local_20,&DAT_180045967,(_GUID *)param_2,(_GUID *)param_3,
                 (_tlgWrapSz<char> *)&local_10,(_tlgWrapSz<char> *)&local_18,
                 (_tlgWrapperByVal<4> *)local_28,(_tlgWrapperByRef<16> *)&local_20,
                 (_tlgWrapperByVal<4> *)local_res8);
    }
    DynMemDeviceKill(this + -0x150,(_EVENT_DESCRIPTOR *)param_1,lVar1,false);
  }
  return lVar1;
}

