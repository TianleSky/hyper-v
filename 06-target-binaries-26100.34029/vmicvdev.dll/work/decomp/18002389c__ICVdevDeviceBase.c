
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: __cdecl ICVdevDeviceBase::~ICVdevDeviceBase(void) __ptr64 */

void __thiscall ICVdevDeviceBase::~ICVdevDeviceBase(ICVdevDeviceBase *this)

{
  *(undefined ***)this = vftable_for_IVirtualDevice_;
  *(undefined ***)(this + 8) = vftable_for_IIcDevice_;
  *(undefined ***)(this + 0x10) = vftable_for_ICEventLogger_;
  if (this[0x59] != (ICVdevDeviceBase)0x0) {
    Finalize(this);
  }
  if (*(longlong **)(this + 0x78) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0x78) + 0x10))();
  }
  if (*(BSTR *)(this + 0x60) != (BSTR)0x0) {
    SysFreeString(*(BSTR *)(this + 0x60));
  }
  DeleteCriticalSection((LPCRITICAL_SECTION)(this + 0x30));
  if (*(longlong **)(this + 0x18) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0x18) + 0x10))();
  }
  return;
}

