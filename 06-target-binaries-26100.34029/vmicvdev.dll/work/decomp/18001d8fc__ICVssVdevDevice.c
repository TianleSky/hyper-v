
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual __cdecl ICVssVdevDevice::~ICVssVdevDevice(void) __ptr64 */

void __thiscall ICVssVdevDevice::~ICVssVdevDevice(ICVssVdevDevice *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  code *pcVar3;
  void *unaff_retaddr;
  
  *(undefined ***)this = vftable_for_Vml__VmComObject_;
  *(undefined ***)(this + 0x18) = vftable_for_IVirtualDevice_;
  *(undefined ***)(this + 0x20) = vftable_for_IIcDevice_;
  *(undefined ***)(this + 0x28) = vftable_for_ICEventLogger_;
  *(undefined ***)(this + 0xc0) = vftable_for_IVssSnapshot_;
  *(undefined ***)(this + 200) = vftable_for_IVssAppConsistency_;
  *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
       vftable_for_Vml__VmSharableObject_;
  pcVar3 = Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>;
  uVar2 = 1;
  _eh_vector_destructor_iterator_
            (this + 0xb8,8,1,Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>);
  ICVdevDeviceBase::~ICVdevDeviceBase((ICVdevDeviceBase *)(this + 0x18));
  if (Vml::VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)Vml::VmModuleBase::gm_ModuleBase + 8))
              (Vml::VmModuleBase::gm_ModuleBase,0);
    return;
  }
  uVar1 = VmlIsDebugTraceEnabled(2);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(2,
                  L"A derivative of VmModuleBase has not been constructed!\n   This usually occurs because a portion of the VML has been\n   used in a component that is not built from one of the VML\n   module classes.\n"
                  ,uVar2,pcVar3);
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_FailFast_Unexpected
            (unaff_retaddr,0xa9,"onecore\\vm\\common\\vml\\VmModules.h");
}

