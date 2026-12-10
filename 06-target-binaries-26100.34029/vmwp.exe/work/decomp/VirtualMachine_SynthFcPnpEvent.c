////////// SynthFcPnpEvent  full-scope: VirtualMachine @ 1400ae4e8 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VirtualMachine::SynthFcPnpEvent(struct _GUID const & __ptr64,unsigned short
   * __ptr64,enum __MIDL___MIDL_itf_synthfc_0000_0000_0001) __ptr64 */

long __thiscall
VirtualMachine::SynthFcPnpEvent
          (VirtualMachine *this,_GUID *param_1,ushort *param_2,
          __MIDL___MIDL_itf_synthfc_0000_0000_0001 param_3)

{
  long lVar1;
  undefined1 auStack_58 [32];
  longlong *local_38;
  IUnknown *local_30;
  undefined8 local_28;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStack_58;
  local_30 = (IUnknown *)0x0;
  local_38 = (longlong *)0x0;
  local_28 = 0;
  VirtualMachineUnconditionalStateLocker::VirtualMachineUnconditionalStateLocker
            ((VirtualMachineUnconditionalStateLocker *)&local_28,(IVirtualMachine *)this,2);
  lVar1 = VirtualMotherboard::FindVirtualDevice
                    (*(VirtualMotherboard **)(this + 0x3d8),param_1,(_GUID *)&IID_IUnknown,&local_30
                    );
  VirtualMachineStateLocker::~VirtualMachineStateLocker((VirtualMachineStateLocker *)&local_28);
  if (-1 < lVar1) {
    lVar1 = (*local_30->lpVtbl->QueryInterface)(local_30,(IID *)&IID_ISynthFcPnpCallback,&local_38);
    if (-1 < lVar1) {
      lVar1 = (**(code **)(*local_38 + 0x18))(local_38,param_2,param_3);
    }
  }
  Vml::VmComPtr<IVmTimeSource>::~VmComPtr<IVmTimeSource>((VmComPtr<IVmTimeSource> *)&local_38);
  Vml::VmComPtr<IVmTimeSource>::~VmComPtr<IVmTimeSource>((VmComPtr<IVmTimeSource> *)&local_30);
  return lVar1;
}

