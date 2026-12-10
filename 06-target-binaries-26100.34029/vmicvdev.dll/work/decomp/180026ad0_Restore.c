
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual bool __cdecl ICTransportVMBusServer::Restore(void) __ptr64 */

bool __thiscall ICTransportVMBusServer::Restore(ICTransportVMBusServer *this)

{
  char cVar1;
  byte extraout_var;
  void *unaff_retaddr;
  
  if ((((byte)this[0x38] & 1) == 0) &&
     (cVar1 = (**(code **)(*(longlong *)this + 0x10))(), cVar1 == '\0')) {
    wil::details::in1diag3::Log_GetLastErrorMsg
              (unaff_retaddr,0x1de,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
               "Initialization failed");
    return false;
  }
  (**(code **)(*(longlong *)this + 0x70))(this);
  (**(code **)(*(longlong *)this + 0x58))(this);
  return (bool)(extraout_var >> 7 ^ 1);
}

