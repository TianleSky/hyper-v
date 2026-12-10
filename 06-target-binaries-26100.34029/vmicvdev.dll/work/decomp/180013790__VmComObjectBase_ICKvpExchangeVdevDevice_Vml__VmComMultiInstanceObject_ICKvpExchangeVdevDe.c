
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual __cdecl Vml::VmComObjectBase<class ICKvpExchangeVdevDevice,class
   Vml::VmComMultiInstanceObject<class ICKvpExchangeVdevDevice>,0>::~VmComObjectBase<class
   ICKvpExchangeVdevDevice,class Vml::VmComMultiInstanceObject<class
   ICKvpExchangeVdevDevice>,0>(void) __ptr64 */

void __thiscall
Vml::
VmComObjectBase<ICKvpExchangeVdevDevice,Vml::VmComMultiInstanceObject<ICKvpExchangeVdevDevice>,0>::
~VmComObjectBase<ICKvpExchangeVdevDevice,Vml::VmComMultiInstanceObject<ICKvpExchangeVdevDevice>,0>
          (VmComObjectBase<ICKvpExchangeVdevDevice,Vml::VmComMultiInstanceObject<ICKvpExchangeVdevDevice>,0>
           *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  if (VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)VmModuleBase::gm_ModuleBase + 8))(VmModuleBase::gm_ModuleBase,0);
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

