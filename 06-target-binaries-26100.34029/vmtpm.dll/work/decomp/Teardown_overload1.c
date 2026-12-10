// ===== Teardown_overload1 @ 180013078 (Teardown) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl ServiceDependencies<struct ISecurityManager,struct
   IVmAmd64EmulationServices,struct IVmGuestMemoryAccess>::Mixin<class
   VirtualDeviceBaseLegacy>::Teardown(void) __ptr64 */

long __thiscall
ServiceDependencies<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>::
Mixin<VirtualDeviceBaseLegacy>::Teardown(Mixin<VirtualDeviceBaseLegacy> *this)

{
  longlong *plVar1;
  Mixin<VirtualDeviceBaseLegacy> *pMVar2;
  
  for (pMVar2 = this + 0xe0; pMVar2 != this + 0xf8; pMVar2 = pMVar2 + 8) {
    plVar1 = *(longlong **)pMVar2;
    if (plVar1 != (longlong *)0x0) {
      *(longlong *)pMVar2 = 0;
      (**(code **)(*plVar1 + 0x10))();
    }
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 1;
  return 0;
}

