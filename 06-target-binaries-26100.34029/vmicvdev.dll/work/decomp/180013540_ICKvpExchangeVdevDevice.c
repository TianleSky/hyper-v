
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: __cdecl ICKvpExchangeVdevDevice::ICKvpExchangeVdevDevice(void) __ptr64 */

ICKvpExchangeVdevDevice * __thiscall
ICKvpExchangeVdevDevice::ICKvpExchangeVdevDevice(ICKvpExchangeVdevDevice *this)

{
  uchar uVar1;
  void *pvVar2;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  uint uVar3;
  void *unaff_retaddr;
  
  *(undefined **)(this + 8) = &_vbtable_;
  Vml::VmSharableObject::VmSharableObject((VmSharableObject *)(this + 0x128));
  uVar3 = 1;
  *(undefined8 *)(this + 0x10) = 0;
  if (Vml::VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)Vml::VmModuleBase::gm_ModuleBase + 8))();
    ICVdevDeviceBase::ICVdevDeviceBase((ICVdevDeviceBase *)(this + 0x18),uVar3,0x100);
    *(undefined8 *)(this + 0xa8) = 0;
    this[0xb0] = (ICKvpExchangeVdevDevice)0x0;
    this[0xb4] = (ICKvpExchangeVdevDevice)0x0;
    *(undefined8 *)(this + 0xb8) = 0;
    *(undefined8 *)(this + 0xc0) = 0;
    *(undefined8 *)(this + 200) = 0;
    *(undefined8 *)(this + 0xd0) = 0;
    *(undefined8 *)(this + 0xd8) = 0;
    pvVar2 = operator_new(0xd0);
    *(void **)pvVar2 = pvVar2;
    *(void **)((longlong)pvVar2 + 8) = pvVar2;
    *(void **)((longlong)pvVar2 + 0x10) = pvVar2;
    *(undefined2 *)((longlong)pvVar2 + 0x18) = 0x101;
    *(void **)(this + 0xd0) = pvVar2;
    _eh_vector_constructor_iterator_
              (this + 0xe0,8,5,Microsoft::WRL::ComPtr<IUnknown>::ComPtr<IUnknown>,
               Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>);
    *(undefined ***)this = vftable_for_Vml__VmComObject_;
    *(undefined ***)(this + 0x18) = vftable_for_IVirtualDevice_;
    *(undefined ***)(this + 0x20) = vftable_for_IIcDevice_;
    *(undefined ***)(this + 0x28) = vftable_for_ICEventLogger_;
    *(undefined ***)(this + 0x108) = vftable;
    *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
         vftable_for_Vml__VmSharableObject_;
    *(undefined4 *)(this + 0x110) = 0;
    *(undefined4 *)(this + 0x114) = 0x10000;
    *(undefined8 *)(this + 0x118) = 0;
    *(undefined8 *)(this + 0x120) = 0;
    pvVar2 = operator_new(0x60);
    *(void **)pvVar2 = pvVar2;
    *(void **)((longlong)pvVar2 + 8) = pvVar2;
    *(void **)((longlong)pvVar2 + 0x10) = pvVar2;
    *(undefined2 *)((longlong)pvVar2 + 0x18) = 0x101;
    *(void **)(this + 0x118) = pvVar2;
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

