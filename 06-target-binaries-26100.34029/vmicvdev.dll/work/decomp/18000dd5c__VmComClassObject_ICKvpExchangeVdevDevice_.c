
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual __cdecl Vml::VmComClassObject<class
   ICKvpExchangeVdevDevice>::~VmComClassObject<class ICKvpExchangeVdevDevice>(void) __ptr64 */

void __thiscall
Vml::VmComClassObject<ICKvpExchangeVdevDevice>::~VmComClassObject<ICKvpExchangeVdevDevice>
          (VmComClassObject<ICKvpExchangeVdevDevice> *this)

{
  uchar uVar1;
  undefined7 extraout_var;
  uint uVar2;
  undefined8 in_R9;
  void *unaff_retaddr;
  ulonglong uVar3;
  
  *(undefined ***)this = vftable_for_Vml__VmComObject_;
  *(undefined ***)(this + 0x10) = vftable;
  *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 8) =
       vftable_for_Vml__VmSingletonObject<Vml::VmComClassObject<ICKvpExchangeVdevDevice>,Vml::VmComClassObject<class_ICKvpExchangeVdevDevice>_>_
  ;
  uVar2 = *(int *)(*(longlong *)(this + 8) + 4) - 0x18;
  uVar3 = (ulonglong)uVar2;
  *(uint *)(this + (longlong)*(int *)(*(longlong *)(this + 8) + 4) + 4) = uVar2;
  if (VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)VmModuleBase::gm_ModuleBase + 0x10))(VmModuleBase::gm_ModuleBase,0);
    return;
  }
  uVar1 = VmlIsDebugTraceEnabled(2);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(2,
                  L"A derivative of VmModuleBase has not been constructed!\n   This usually occurs because a portion of the VML has been\n   used in a component that is not built from one of the VML\n   module classes.\n"
                  ,uVar3,in_R9);
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_FailFast_Unexpected
            (unaff_retaddr,0xa9,"onecore\\vm\\common\\vml\\VmModules.h");
}

