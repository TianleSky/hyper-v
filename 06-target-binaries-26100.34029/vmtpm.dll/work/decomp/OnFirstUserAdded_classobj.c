// ===== OnFirstUserAdded_classobj @ 180014888 (OnFirstUserAdded) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: void __cdecl Vml::VmSharableObject::OnFirstUserAdded(void) __ptr64 */

void __thiscall Vml::VmSharableObject::OnFirstUserAdded(VmSharableObject *this)

{
  VmSharableObject *pVVar1;
  ulonglong uVar2;
  VmSharableObject *this_00;
  ulonglong uVar3;
  bool bVar4;
  ulonglong local_res10;
  
  this_00 = *(VmSharableObject **)(this + 0x18);
  if (this_00 != (VmSharableObject *)0x0) {
    *(undefined8 *)(this + 0x18) = 0;
    do {
      IncrementUserCount(this_00);
      pVVar1 = *(VmSharableObject **)(this_00 + 0x20);
      *(undefined8 *)(this_00 + 0x20) = *(undefined8 *)(this + 0x18);
      *(VmSharableObject **)(this + 0x18) = this_00;
      this_00 = pVVar1;
    } while (pVVar1 != (VmSharableObject *)0x0);
  }
  uVar3 = *(ulonglong *)(this + 0x10);
  (**(code **)(*(longlong *)this + 8))(this);
  do {
    local_res10 = uVar3 | 0x7000000;
    LOCK();
    uVar2 = *(ulonglong *)(this + 0x10);
    bVar4 = uVar3 == uVar2;
    if (bVar4) {
      *(ulonglong *)(this + 0x10) = local_res10;
      uVar2 = uVar3;
    }
    UNLOCK();
    uVar3 = uVar2;
  } while (!bVar4);
  return;
}

