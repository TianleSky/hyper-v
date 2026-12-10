
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* protected: long __cdecl ICVdevDeviceBase::InitializeParent(struct IVmbusServices * __ptr64)
   __ptr64 */

long __thiscall ICVdevDeviceBase::InitializeParent(ICVdevDeviceBase *this,IVmbusServices *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  char cVar3;
  
  lVar1 = *(longlong *)(this + 0x20);
  if (lVar1 != 0) {
    if (param_1 != (IVmbusServices *)0x0) {
      (**(code **)(*(longlong *)param_1 + 8))(param_1);
    }
    plVar2 = *(longlong **)(lVar1 + 0x60);
    *(IVmbusServices **)(lVar1 + 0x60) = param_1;
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x10))();
    }
    cVar3 = (**(code **)(**(longlong **)(this + 0x20) + 0x10))();
    if (cVar3 == '\0') {
      Finalize(this);
      return -0x7fffbffb;
    }
    *(ulonglong *)(*(longlong *)(this + 0x20) + 0x68) =
         -(ulonglong)(this != (ICVdevDeviceBase *)0x0) & (ulonglong)(this + 0x10);
  }
  this[0x59] = (ICVdevDeviceBase)0x1;
  return 0;
}

