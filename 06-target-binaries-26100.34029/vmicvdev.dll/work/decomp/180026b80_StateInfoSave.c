
/* public: virtual long __cdecl ICTransportVMBusServer::StateInfoSave(void) __ptr64 */

long __thiscall ICTransportVMBusServer::StateInfoSave(ICTransportVMBusServer *this)

{
  void *pvVar1;
  long lVar2;
  void *unaff_retaddr;
  
  lVar2 = 0;
  if ((*(longlong *)(this + 8) == 0) && (*(longlong *)(this + 0x10) == 0)) {
    pvVar1 = operator_new__(1,&std::nothrow);
    *(void **)(this + 8) = pvVar1;
    if (pvVar1 == (void *)0x0) {
      wil::details::in1diag3::Log_IfNullAllocMsg<ICTransportVMBus*___ptr64,0>
                (unaff_retaddr,0x105,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
                 (ICTransportVMBus *)0x0,"Failed to save VMBus state info");
      lVar2 = -0x7ff8fff2;
    }
    else {
      *(undefined8 *)(this + 0x10) = 1;
    }
  }
  else {
    lVar2 = -0x7fffbffb;
  }
  return lVar2;
}

