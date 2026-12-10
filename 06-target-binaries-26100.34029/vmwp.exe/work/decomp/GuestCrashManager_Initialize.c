////////// Initialize  scope: GuestCrashManager @ 1400b28a8 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */
/* public: long __cdecl GuestCrashManager::Initialize(class VirtualMachine * __ptr64) __ptr64 */

long __thiscall GuestCrashManager::Initialize(GuestCrashManager *this,VirtualMachine *param_1)

{
  VirtualMotherboard *this_00;
  long lVar1;
  undefined8 uVar2;
  uint uVar3;
  undefined1 auStackY_98 [32];
  int local_3c [3];
  ulonglong local_30;
  
  local_30 = __security_cookie ^ (ulonglong)auStackY_98;
  *(VirtualMachine **)(this + 0x38) = param_1;
  uVar2 = 0x8000000000000000;
  if ((0x8ff < *(uint *)(*(longlong *)(param_1 + 0x550) + 0x118)) &&
     (uVar2 = 0xc000000000000000, 0x902 < *(uint *)(*(longlong *)(param_1 + 0x550) + 0x118))) {
    uVar2 = 0xfc00000000000000;
  }
  *(undefined8 *)(this + 0x78) = uVar2;
  local_3c[0] = 0;
  local_3c[1] = 0;
  (**(code **)(**(longlong **)(param_1 + 0x430) + 0x50))
            (*(longlong **)(param_1 + 0x430),local_3c,local_3c + 1);
  if (local_3c[0] == 0) {
    this_00 = *(VirtualMotherboard **)(param_1 + 0x3d8);
    lVar1 = VirtualMotherboard::RegisterMsrHandler
                      (this_00,0x40000105,ReadMsrCallback,WriteMsrCallback,this,
                       (_func_void_void_ptr *)0x0,(void **)(this + 0x30));
    if (lVar1 < 0) {
      *(void **)(this + 0x30) = (void *)0x0;
      Teardown(this);
      return lVar1;
    }
    for (uVar3 = 0; uVar3 < 5; uVar3 = uVar3 + 1) {
      lVar1 = VirtualMotherboard::RegisterMsrHandler
                        (this_00,uVar3 + 0x40000100,ReadMsrCallback,WriteMsrCallback,this,
                         (_func_void_void_ptr *)0x0,(void **)(this + ((ulonglong)uVar3 + 1) * 8));
      if (lVar1 < 0) {
        *(void **)(this + ((ulonglong)uVar3 + 1) * 8) = (void *)0x0;
        Teardown(this);
        return lVar1;
      }
    }
  }
  *(undefined8 *)(this + 0x48) = 0;
  *(undefined8 *)(this + 0x50) = 0;
  *(undefined8 *)(this + 0x58) = 0;
  *(undefined8 *)(this + 0x60) = 0;
  *(undefined8 *)(this + 0x68) = 0;
  this[0x74] = (GuestCrashManager)0x0;
  *(undefined4 *)(this + 0x70) = 0;
  return 0;
}

