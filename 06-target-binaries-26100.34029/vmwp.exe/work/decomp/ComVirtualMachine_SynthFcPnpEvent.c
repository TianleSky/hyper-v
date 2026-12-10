////////// SynthFcPnpEvent  full-scope: ComVirtualMachine @ 14007e9d0 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ComVirtualMachine::SynthFcPnpEvent(struct _GUID const &
   __ptr64,unsigned short * __ptr64,enum __MIDL___MIDL_itf_synthfc_0000_0000_0001) __ptr64 */

long __thiscall
ComVirtualMachine::SynthFcPnpEvent
          (ComVirtualMachine *this,_GUID *param_1,ushort *param_2,
          __MIDL___MIDL_itf_synthfc_0000_0000_0001 param_3)

{
  long lVar1;
  void *unaff_retaddr;
  undefined1 auStack_38 [32];
  VirtualMachine *local_18;
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_38;
  local_18 = (VirtualMachine *)0x0;
  GetInitializedWorkerProcess(this);
  if (local_18 == (VirtualMachine *)0x0) {
    Vml::VmReferencePtr<SavedStateFileManager,Vml::VmUserReferenceTraits>::
    ~VmReferencePtr<SavedStateFileManager,Vml::VmUserReferenceTraits>
              ((VmReferencePtr<SavedStateFileManager,Vml::VmUserReferenceTraits> *)&local_18);
    lVar1 = -0x7ffbefff;
  }
  else {
    lVar1 = VirtualMachine::SynthFcPnpEvent(local_18,param_1,param_2,param_3);
    if (lVar1 < 0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x105f,"onecore\\vm\\worker\\com\\comvirtualmachine.cpp",lVar1);
    }
    Vml::VmReferencePtr<SavedStateFileManager,Vml::VmUserReferenceTraits>::
    ~VmReferencePtr<SavedStateFileManager,Vml::VmUserReferenceTraits>
              ((VmReferencePtr<SavedStateFileManager,Vml::VmUserReferenceTraits> *)&local_18);
    lVar1 = 0;
  }
  return lVar1;
}

