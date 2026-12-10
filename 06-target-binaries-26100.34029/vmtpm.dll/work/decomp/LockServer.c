// ===== LockServer @ 180014800 (LockServer) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl Vml::VmComClassObject<class VTpmDevice>::LockServer(int) __ptr64 */

long __thiscall
Vml::VmComClassObject<VTpmDevice>::LockServer(VmComClassObject<VTpmDevice> *this,int param_1)

{
  uchar uVar1;
  undefined7 extraout_var;
  undefined4 in_register_00000014;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  if (VmModuleBase::gm_ModuleBase != (VmModuleBase *)0x0) {
    (**(code **)(*(longlong *)VmModuleBase::gm_ModuleBase + 8))
              (VmModuleBase::gm_ModuleBase,CONCAT44(in_register_00000014,param_1));
    return 0;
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

