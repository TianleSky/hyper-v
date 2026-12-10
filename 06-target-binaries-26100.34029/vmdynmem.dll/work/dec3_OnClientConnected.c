////////// OnClientConnected @ 18001b9c0 (size=116) //////////

/* private: virtual void __cdecl DynMemDevice::OnClientConnected(void) __ptr64 */

void __thiscall DynMemDevice::OnClientConnected(DynMemDevice *this)

{
  void *pvVar1;
  long lVar2;
  
  this[0x5f0] = (DynMemDevice)0x1;
  pvVar1 = *(void **)(this + 0x5f8);
  if (pvVar1 != *(void **)(this + 0x600)) {
    lVar2 = SendProtocolMessage(this + 0x10,pvVar1,*(int *)(this + 0x600) - (int)pvVar1);
    if (lVar2 < 0) {
      DynMemProtocolHandler::OnMessageSent(*(DynMemProtocolHandler **)(this + 0x40),0);
    }
    if (*(longlong *)(this + 0x5f8) != *(longlong *)(this + 0x600)) {
      *(longlong *)(this + 0x600) = *(longlong *)(this + 0x5f8);
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00018001ba2d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetThreadpoolTimer(*(PTP_TIMER *)(this + 0x610),(PFILETIME)0x0,0,0);
  return;
}

