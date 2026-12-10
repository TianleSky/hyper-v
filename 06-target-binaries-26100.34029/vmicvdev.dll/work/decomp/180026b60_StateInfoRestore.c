
/* public: virtual long __cdecl ICTransportVMBusServer::StateInfoRestore(void) __ptr64 */

long __thiscall ICTransportVMBusServer::StateInfoRestore(ICTransportVMBusServer *this)

{
  long lVar1;
  
  lVar1 = 0;
  if ((*(longlong *)(this + 8) == 0) || (*(longlong *)(this + 0x10) == 0)) {
    lVar1 = -0x7fffbffb;
  }
  return lVar1;
}

