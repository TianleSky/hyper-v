////////// DynMemDevice @ 180012a28 (size=981) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: __cdecl DynMemDevice::DynMemDevice(void) __ptr64 */

DynMemDevice * __thiscall DynMemDevice::DynMemDevice(DynMemDevice *this)

{
  VmSharableObject *this_00;
  DynMemDevice *pDVar1;
  VmSharableObject *this_01;
  uchar uVar2;
  undefined8 *puVar3;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  *(undefined **)(this + 8) = &_vbtable_;
  Vml::VmSharableObject::VmSharableObject((VmSharableObject *)(this + 0x768));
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
    *(undefined8 *)(this + 0xd0) = 0;
    *(undefined8 *)(this + 0xd8) = 0;
    *(undefined8 *)(this + 0xe0) = 0;
    *(undefined8 *)(this + 0xe8) = 0;
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    _Construct<1,unsigned_short_const*___ptr64>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)(this + 0xd0),(ushort *)L"Microsoft Dynamic Memory Controller",0x23);
    *(undefined4 *)(this + 0xf0) = 1;
    *(undefined8 *)(this + 0xf8) = 0;
    this[0x100] = (DynMemDevice)0x0;
    *(undefined8 *)(this + 0x108) = 0;
    *(undefined8 *)(this + 0x110) = 0;
    *(undefined8 *)(this + 0x118) = 0;
    _eh_vector_constructor_iterator_
              (this + 0x120,8,6,Microsoft::WRL::ComPtr<IUnknown>::ComPtr<IUnknown>,
               Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>);
    *(undefined ***)this = vftable_for_Vml__VmComObject_;
    *(undefined ***)(this + 0x18) =
         vftable_for_VirtualDevice<ConfigurationSchema<Config::Devices::DynamicMemory::DynamicMemoryDevice,256,512,256>,ServiceDependencies<IVmbusServices,IVmBios,IVmMemoryTopology,IVmMemoryManagement,IVmVidMemoryManagement,IVmGuestMemoryAccess>_>_
    ;
    *(undefined ***)(this + 0x150) = vftable_for_IVMBusPipeIOCallbacks_;
    *(undefined ***)(this + 0x158) = vftable_for_IMemoryOperations_;
    *(undefined ***)(this + 0x160) = vftable_for_IDynMemDevice_;
    *(undefined ***)(this + 0x168) = vftable_for_IVirtualDeviceMemoryInfo_;
    *(undefined ***)(this + 0x170) = vftable_for_IModifiableResourceDevice_;
    *(undefined ***)(this + 0x178) = vftable_for_IQueryableResourceDevice_;
    *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
         vftable_for_Vml__VmSharableObject_;
    *(undefined8 *)(this + 400) = 0;
    this_00 = (VmSharableObject *)(this + 0x198);
    Vml::VmSharableObject::VmSharableObject(this_00);
    *(undefined4 *)(this + 0x1e8) = 0;
    *(undefined4 *)(this + 0x1ec) = 0;
    *(undefined8 *)(this + 0x1f0) = 0;
    *(undefined ***)this_00 = Vml::VmMethodDelegate<DynMemDevice,void>::vftable;
    *(undefined8 *)(this + 0x200) = 0;
    *(undefined8 *)(this + 0x208) = 0;
    *(undefined8 *)(this + 0x210) = 0;
    *(undefined8 *)(this + 0x218) = 0;
    this[0x220] = (DynMemDevice)0x0;
    *(undefined4 *)(this + 0x230) = 0;
    InitializeSRWLock((PSRWLOCK)(this + 0x228));
    *(undefined8 *)(this + 0x280) = 0;
    *(undefined8 *)(this + 0x288) = 0;
    *(undefined4 *)(this + 0x290) = 0;
    VMBusPipeIO::VMBusPipeIO((VMBusPipeIO *)(this + 0x298));
    *(undefined8 *)(this + 0x580) = 0;
    this[0x5a8] = (DynMemDevice)0x0;
    *(undefined4 *)(this + 0x5ac) = 0;
    InitializeCriticalSection((LPCRITICAL_SECTION)(this + 0x5c8));
    pDVar1 = this + 0x5f0;
    *(undefined8 *)pDVar1 = 0;
    *(undefined8 *)(this + 0x5f8) = 0;
    *(undefined8 *)(this + 0x600) = 0;
    *(undefined8 *)(this + 0x608) = 0;
    *(undefined8 *)(this + 0x610) = 0;
    puVar3 = operator_new(0x10);
    puVar3[1] = 0;
    *(undefined8 **)pDVar1 = puVar3;
    *puVar3 = pDVar1;
    pDVar1 = this + 0x618;
    *(undefined8 *)pDVar1 = 0;
    *(undefined8 *)(this + 0x620) = 0;
    *(undefined8 *)(this + 0x628) = 0;
    *(undefined8 *)(this + 0x630) = 0;
    *(undefined8 *)(this + 0x638) = 0;
    puVar3 = operator_new(0x10);
    puVar3[1] = 0;
    *(undefined8 **)pDVar1 = puVar3;
    *puVar3 = pDVar1;
    *(undefined8 *)(this + 0x640) = 0;
    *(undefined8 *)(this + 0x648) = 0;
    this[0x650] = (DynMemDevice)0xff;
    *(undefined8 *)(this + 0x690) = 0;
    *(undefined8 *)(this + 0x698) = 0;
    *(undefined4 *)(this + 0x6a4) = 0;
    *(undefined8 *)(this + 0x6b8) = 0;
    *(undefined8 *)(this + 0x6c0) = 0;
    this_01 = (VmSharableObject *)(this + 0x6c8);
    Vml::VmSharableObject::VmSharableObject(this_01);
    *(undefined ***)this_01 = SharedRegionManager::vftable;
    *(undefined8 *)(this + 0x718) = 0;
    *(undefined8 *)(this + 0x720) = 0;
    *(undefined8 *)(this + 0x728) = 0;
    *(undefined8 *)(this + 0x730) = 0;
    *(undefined8 *)(this + 0x738) = 0;
    this[0x740] = (DynMemDevice)0x0;
    *(undefined8 *)(this + 0x748) = 0;
    *(undefined8 *)(this + 0x750) = 0;
    *(undefined8 *)(this + 0x758) = 0;
    ResetState(this);
    _DAT_180058e80 = this;
    Vml::VmSharableObject::ComposeWith<DynMemDevice>(this_00,this);
    *(DynMemDevice **)(this + 0x200) = this;
    *(code **)(this + 0x208) = PerformTask;
    *(undefined8 *)(this + 0x210) = 0;
    Vml::VmSharableObject::ComposeWith<DynMemDevice>((VmSharableObject *)(this + 0x2a0),this);
    Vml::VmSharableObject::ComposeWith<DynMemDevice>(this_01,this);
    return this;
  }
  uVar2 = VmlIsDebugTraceEnabled(2);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    VmlDebugTrace(2,
                  L"A derivative of VmModuleBase has not been constructed!\n   This usually occurs because a portion of the VML has been\n   used in a component that is not built from one of the VML\n   module classes.\n"
                  ,in_R8,in_R9);
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_FailFast_Unexpected
            (unaff_retaddr,0xa9,"onecore\\vm\\common\\vml\\VmModules.h");
}

