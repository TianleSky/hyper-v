
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual __cdecl ICTransportVMBusServer::~ICTransportVMBusServer(void) __ptr64 */

void __thiscall ICTransportVMBusServer::~ICTransportVMBusServer(ICTransportVMBusServer *this)

{
  *(undefined ***)this = ICTransport::vftable;
  if (((byte)this[0x38] & 1) != 0) {
    ICTransport::Finalize((ICTransport *)this);
  }
  if (*(longlong **)(this + 0xa0) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0xa0) + 0x10))();
    *(undefined8 *)(this + 0xa0) = 0;
  }
  *(undefined ***)this = ICTransport::vftable;
  if (((byte)this[0x38] & 1) != 0) {
    ICTransport::Finalize((ICTransport *)this);
  }
  return;
}

