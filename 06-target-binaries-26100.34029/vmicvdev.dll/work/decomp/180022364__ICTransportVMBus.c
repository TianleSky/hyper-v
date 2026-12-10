
/* public: virtual __cdecl ICTransportVMBus::~ICTransportVMBus(void) __ptr64 */

void __thiscall ICTransportVMBus::~ICTransportVMBus(ICTransportVMBus *this)

{
  *(undefined ***)this = ICTransport::vftable;
  if (((byte)this[0x38] & 1) != 0) {
    ICTransport::Finalize((ICTransport *)this);
  }
  return;
}

