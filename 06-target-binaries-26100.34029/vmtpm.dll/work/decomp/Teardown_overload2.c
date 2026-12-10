// ===== Teardown_overload2 @ 1800130f0 (Teardown) =====

/* WARNING: Restarted to delay deadcode elimination for space: register */
/* public: virtual long __cdecl VTpmDevice::Teardown(void) __ptr64 */

long __thiscall VTpmDevice::Teardown(VTpmDevice *this)

{
  VTpmDevice *Binding;
  uchar uVar1;
  long lVar2;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::Teardown",in_R8,in_R9);
  }
  if (*(HANDLE *)(this + 0x240) != (HANDLE)0x0) {
    SetEvent(*(HANDLE *)(this + 0x240));
  }
  if (*(HANDLE *)(this + 0x230) != (HANDLE)0x0) {
    WaitForSingleObject(*(HANDLE *)(this + 0x230),0xffffffff);
    CloseHandle(*(HANDLE *)(this + 0x230));
    *(undefined8 *)(this + 0x230) = 0;
  }
  if (*(HANDLE *)(this + 0x248) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(this + 0x248));
    *(undefined8 *)(this + 0x248) = 0;
  }
  if (*(HANDLE *)(this + 0x238) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(this + 0x238));
    *(undefined8 *)(this + 0x238) = 0;
  }
  if (*(HANDLE *)(this + 0x240) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(this + 0x240));
    *(undefined8 *)(this + 0x240) = 0;
  }
  if (*(longlong *)(this + 600) != 0) {
    NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,1,(void *)0x0,
                   *(undefined8 *)(this + 0x250));
    *(longlong *)(this + 600) = 0;
  }
  Binding = this + 0x250;
  if (*(RPC_BINDING_HANDLE *)Binding != (RPC_BINDING_HANDLE)0x0) {
    RpcBindingFree((RPC_BINDING_HANDLE *)Binding);
    *(RPC_BINDING_HANDLE *)Binding = (RPC_BINDING_HANDLE)0x0;
  }
  if (*(LPVOID *)(this + 0x280) != (LPVOID)0x0) {
    CoTaskMemFree(*(LPVOID *)(this + 0x280));
    *(undefined8 *)(this + 0x280) = 0;
  }
  if (*(LPVOID *)(this + 0x290) != (LPVOID)0x0) {
    CoTaskMemFree(*(LPVOID *)(this + 0x290));
    *(undefined8 *)(this + 0x290) = 0;
  }
  if (*(LPVOID *)(this + 0x2a0) != (LPVOID)0x0) {
    CoTaskMemFree(*(LPVOID *)(this + 0x2a0));
    *(undefined8 *)(this + 0x2a0) = 0;
  }
  if (*(HANDLE *)(this + 0x2a8) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(this + 0x2a8));
    *(undefined8 *)(this + 0x2a8) = 0;
  }
  lVar2 = ServiceDependencies<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>::
          Mixin<VirtualDeviceBaseLegacy>::Teardown((Mixin<VirtualDeviceBaseLegacy> *)this);
  return lVar2;
}

