
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: __cdecl ICVssVdevDevice::ICVssVdevDevice(void) __ptr64 */

ICVssVdevDevice * __thiscall ICVssVdevDevice::ICVssVdevDevice(ICVssVdevDevice *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  uint uVar2;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  *(undefined **)(this + 8) = &_vbtable_;
  Vml::VmSharableObject::VmSharableObject((VmSharableObject *)(this + 0xd0));
  *(undefined8 *)(this + 0x10) = 0;
  if (Vml::VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    uVar2 = 1;
    (**(code **)(*(longlong *)Vml::VmModuleBase::gm_ModuleBase + 8))();
    ICVdevDeviceBase::ICVdevDeviceBase((ICVdevDeviceBase *)(this + 0x18),uVar2,0x200);
    *(undefined4 *)(this + 0xa8) = 0;
    *(undefined4 *)(this + 0xac) = 0;
    this[0xb0] = (ICVssVdevDevice)0x0;
    _eh_vector_constructor_iterator_
              (this + 0xb8,8,1,Microsoft::WRL::ComPtr<IUnknown>::ComPtr<IUnknown>,
               Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>);
    *(undefined ***)this = vftable_for_Vml__VmComObject_;
    *(undefined ***)(this + 0x18) = vftable_for_IVirtualDevice_;
    *(undefined ***)(this + 0x20) = vftable_for_IIcDevice_;
    *(undefined ***)(this + 0x28) = vftable_for_ICEventLogger_;
    *(undefined ***)(this + 0xc0) = vftable_for_IVssSnapshot_;
    *(undefined ***)(this + 200) = vftable_for_IVssAppConsistency_;
    *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
         vftable_for_Vml__VmSharableObject_;
    return this;
  }
  uVar1 = VmlIsDebugTraceEnabled(2);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(2,
                  L"A derivative of VmModuleBase has not been constructed!\n   This usually occurs because a portion of the VML has been\n   used in a component that is not built from one of the VML\n   module classes.\n"
                  ,in_R8,in_R9);
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_FailFast_Unexpected
            (unaff_retaddr,0xa9,"onecore\\vm\\common\\vml\\VmModules.h");
}

