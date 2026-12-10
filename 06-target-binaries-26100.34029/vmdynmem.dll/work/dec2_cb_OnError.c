////////// OnError @ 18001ba70 (size=154) //////////

/* private: virtual void __cdecl DynMemDevice::OnError(long) __ptr64 */

void __thiscall DynMemDevice::OnError(DynMemDevice *this,long param_1)

{
  undefined4 in_register_00000014;
  _EVENT_DESCRIPTOR *p_Var1;
  _GUID *in_R8;
  _GUID *in_R9;
  long local_28;
  undefined4 local_24;
  DynMemDevice *local_20;
  char *local_18;
  char *local_10;
  
  p_Var1 = (_EVENT_DESCRIPTOR *)CONCAT44(in_register_00000014,param_1);
  if (2 < DAT_18004e168) {
    local_20 = this + -0xf0;
    local_24 = 0x84e;
    local_18 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
    p_Var1 = (_EVENT_DESCRIPTOR *)&DAT_180045b36;
    local_10 = "DynMemDevice::OnError";
    local_28 = param_1;
    _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
    ::
    Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
              ((_tlgProvider_t *)this,&DAT_180045b36,in_R8,in_R9,(_tlgWrapSz<char> *)&local_10,
               (_tlgWrapSz<char> *)&local_18,(_tlgWrapperByVal<4> *)&local_24,
               (_tlgWrapperByRef<16> *)&local_20,(_tlgWrapperByVal<4> *)&local_28);
  }
  DynMemDeviceKill(this + -0x150,p_Var1,param_1,false);
  return;
}

