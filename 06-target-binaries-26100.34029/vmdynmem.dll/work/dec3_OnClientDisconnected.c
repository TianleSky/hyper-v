////////// OnClientDisconnected @ 18001ba40 (size=39) //////////

/* private: virtual void __cdecl DynMemDevice::OnClientDisconnected(void) __ptr64 */

void __thiscall DynMemDevice::OnClientDisconnected(DynMemDevice *this)

{
  this[0x5f0] = (DynMemDevice)0x0;
  if (*(longlong *)(this + 0x5f8) != *(longlong *)(this + 0x600)) {
    *(longlong *)(this + 0x600) = *(longlong *)(this + 0x5f8);
  }
  DynMemProtocolHandler::Disconnect(*(DynMemProtocolHandler **)(this + 0x40));
  return;
}

