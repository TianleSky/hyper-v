// ===== VTpmDevice_ctor @ 18000deb4 (VTpmDevice) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: __cdecl VTpmDevice::VTpmDevice(void) __ptr64 */

VTpmDevice * __thiscall VTpmDevice::VTpmDevice(VTpmDevice *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  *(undefined **)(this + 8) = &_vbtable_;
  Vml::VmSharableObject::VmSharableObject((VmSharableObject *)(this + 0x2c8));
  *(undefined8 *)(this + 0x10) = 0;
  if (Vml::VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)Vml::VmModuleBase::gm_ModuleBase + 8))
              (Vml::VmModuleBase::gm_ModuleBase,1);
    *(undefined8 *)(this + 0x20) = 0;
    *(undefined8 *)(this + 0x28) = 0;
    *(undefined8 *)(this + 0x30) = 0;
    *(undefined8 *)(this + 0x38) = 7;
    *(undefined2 *)(this + 0x20) = 0;
    *(undefined8 *)(this + 0x40) = 0;
    *(undefined8 *)(this + 0x48) = 0;
    *(undefined8 *)(this + 0x50) = 0;
    *(undefined8 *)(this + 0x58) = 7;
    *(undefined2 *)(this + 0x40) = 0;
    *(undefined8 *)(this + 0x60) = 0;
    *(undefined8 *)(this + 0x68) = 0;
    *(undefined8 *)(this + 0x70) = 0;
    *(undefined8 *)(this + 0x78) = 0;
    *(undefined8 *)(this + 0x80) = 0;
    *(undefined8 *)(this + 0x88) = 0;
    *(undefined8 *)(this + 0x90) = 0;
    *(undefined8 *)(this + 0x98) = 7;
    *(undefined2 *)(this + 0x80) = 0;
    InitializeCriticalSection((LPCRITICAL_SECTION)(this + 0xa0));
    *(undefined4 *)(this + 200) = 1;
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(this + 0xd0),(ushort *)L"Microsoft Virtual TPM Device");
    *(undefined4 *)(this + 0xf0) = 1;
    _eh_vector_constructor_iterator_
              (this + 0xf8,8,3,Microsoft::WRL::ComPtr<IUnknown>::ComPtr<IUnknown>,
               Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>);
    *(undefined ***)this = vftable_for_Vml__VmComObject_;
    *(undefined ***)(this + 0x18) =
         vftable_for_VirtualDevice<ServiceDependencies<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>_>_
    ;
    *(undefined ***)(this + 0x110) = vftable_for_IVndIoPortHandler_;
    *(undefined ***)(this + 0x118) = vftable_for_IVndMmioHandler_;
    *(undefined ***)(this + 0x120) = vftable_for_IOnlineCompatibilityInfo_;
    *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
         vftable_for_Vml__VmSharableObject_;
    *(undefined8 *)(this + 0x128) = 0;
    *(undefined8 *)(this + 0x130) = 0;
    *(undefined8 *)(this + 0x138) = 0;
    *(undefined4 *)(this + 0x140) = 0;
    *(undefined8 *)(this + 0x148) = 0;
    *(undefined8 *)(this + 0x150) = 0;
    *(undefined8 *)(this + 0x158) = 0;
    *(undefined8 *)(this + 0x160) = 0;
    *(undefined8 *)(this + 0x168) = 0;
    memset(this + 0x170,0,0xd0);
    *(undefined4 *)(this + 0x240) = 0;
    *(undefined8 *)(this + 0x248) = 0;
    *(undefined8 *)(this + 0x250) = 0;
    *(undefined8 *)(this + 600) = 0;
    *(undefined8 *)(this + 0x260) = 0;
    *(undefined8 *)(this + 0x268) = 0;
    *(undefined8 *)(this + 0x270) = 0;
    *(undefined4 *)(this + 0x278) = 0;
    *(undefined8 *)(this + 0x280) = 0;
    *(undefined8 *)(this + 0x288) = 0;
    *(undefined4 *)(this + 0x290) = 0;
    *(undefined8 *)(this + 0x298) = 0;
    *(undefined4 *)(this + 0x2a0) = 0;
    *(undefined8 *)(this + 0x2a8) = 0;
    *(undefined4 *)(this + 0x2b0) = 0;
    *(undefined8 *)(this + 0x2b8) = 0;
    *(undefined8 *)(this + 0x2c0) = 0;
    g_VTpmDevice = this;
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

