
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual __cdecl ICKvpExchangeVdevDevice::~ICKvpExchangeVdevDevice(void) __ptr64 */

void __thiscall ICKvpExchangeVdevDevice::~ICKvpExchangeVdevDevice(ICKvpExchangeVdevDevice *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  *(undefined ***)this = vftable_for_Vml__VmComObject_;
  *(undefined ***)(this + 0x18) = vftable_for_IVirtualDevice_;
  *(undefined ***)(this + 0x20) = vftable_for_IIcDevice_;
  *(undefined ***)(this + 0x28) = vftable_for_ICEventLogger_;
  *(undefined ***)(this + 0x108) = vftable;
  *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
       vftable_for_Vml__VmSharableObject_;
  std::
  _Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>,0>_>
  ::
  ~_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>,0>_>
            ((_Tree<std::_Tmap_traits<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>,0>_>
              *)(this + 0x118));
  ServiceDependencies<ISecurityManager,IVmbusServices,IVmManagementAccess,IVmMemoryManagement,IVmPartitionServices>
  ::
  Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
  ::
  ~Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
            ((Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
              *)(this + 0x18));
  if (Vml::VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)Vml::VmModuleBase::gm_ModuleBase + 8))
              (Vml::VmModuleBase::gm_ModuleBase,0);
    return;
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

