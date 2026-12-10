////////// OnMessageSent @ 18001be50 (size=25) //////////

/* private: virtual long __cdecl DynMemDevice::OnMessageSent(unsigned char * __ptr64,unsigned
   __int64) __ptr64 */

long __thiscall DynMemDevice::OnMessageSent(DynMemDevice *this,uchar *param_1,__uint64 param_2)

{
  DynMemProtocolHandler::OnMessageSent(*(DynMemProtocolHandler **)(this + 0x40),1);
  return 0;
}

