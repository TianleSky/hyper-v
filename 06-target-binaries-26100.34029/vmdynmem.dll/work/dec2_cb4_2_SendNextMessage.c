////////// SendNextMessage @ 180024100 (size=201) //////////

/* private: virtual void __cdecl DynMemDevice::SendNextMessage(void) __ptr64 */

void __thiscall DynMemDevice::SendNextMessage(DynMemDevice *this)

{
  long lVar1;
  DynMemProtocolHandler *this_00;
  _EVENT_DESCRIPTOR *in_RDX;
  _GUID *in_R8;
  _GUID *in_R9;
  long local_res8 [2];
  undefined4 local_res10 [2];
  DynMemDevice *local_res18;
  char *local_res20;
  char *local_28 [3];
  
  this_00 = *(DynMemProtocolHandler **)(this + 0x40);
  lVar1 = DynMemProtocolHandler::SendNextMessage(this_00);
  if (lVar1 < 0) {
    if (2 < DAT_18004e168) {
      local_res18 = this + -0xf0;
      local_res10[0] = 0x7e4;
      local_res20 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
      in_RDX = (_EVENT_DESCRIPTOR *)&DAT_180045967;
      local_28[0] = "DynMemDevice::SendNextMessage";
      local_res8[0] = lVar1;
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                ((_tlgProvider_t *)this_00,&DAT_180045967,in_R8,in_R9,(_tlgWrapSz<char> *)local_28,
                 (_tlgWrapSz<char> *)&local_res20,(_tlgWrapperByVal<4> *)local_res10,
                 (_tlgWrapperByRef<16> *)&local_res18,(_tlgWrapperByVal<4> *)local_res8);
    }
    DynMemDeviceKill(this + -0x150,in_RDX,lVar1,false);
  }
  return;
}

