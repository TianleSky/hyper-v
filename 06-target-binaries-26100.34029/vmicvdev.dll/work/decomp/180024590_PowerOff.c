
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICVdevDeviceBase::PowerOff(enum VDEVStateFlags) __ptr64 */

long __thiscall ICVdevDeviceBase::PowerOff(ICVdevDeviceBase *this,VDEVStateFlags param_1)

{
  ICVdevDeviceBase *pIVar1;
  longlong *plVar2;
  DWORD DVar3;
  HANDLE hHandle;
  long lVar4;
  ICVdevDeviceBase *pIVar5;
  void *unaff_retaddr;
  undefined1 auStack_2e8 [32];
  undefined4 local_2c8 [4];
  VmGuid local_2b8 [336];
  VmGuid local_168 [336];
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_2e8;
  local_2c8[0] = 0xffffffff;
  pIVar1 = this + 0x68;
  this[0x5c] = (ICVdevDeviceBase)0x0;
  if (*(longlong *)(this + 0x20) != 0) {
    local_2c8[0] = *(undefined4 *)(*(longlong *)(this + 0x20) + 8);
    memset(local_2b8,0,0x148);
    pIVar5 = pIVar1;
    IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::
    Start<Vml::VmGuid&___ptr64,unsigned_int&___ptr64,unsigned_short_const_(&___ptr64)[5]>
              (local_2b8,(uint *)pIVar1,(ushort *)local_2c8);
    lVar4 = (long)pIVar5;
    (**(code **)(**(longlong **)(this + 0x20) + 0x28))();
    wil::
    ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
    ::Stop((ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
            *)local_2b8,lVar4);
    IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::~PowerOff((PowerOff *)local_2b8);
  }
  memset(local_168,0,0x148);
  pIVar5 = pIVar1;
  IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::
  Start<Vml::VmGuid&___ptr64,unsigned_int&___ptr64,unsigned_short_const_(&___ptr64)[5]>
            (local_168,(uint *)pIVar1,(ushort *)local_2c8);
  lVar4 = (long)pIVar5;
  hHandle = *(HANDLE *)(this + 0x28);
  if ((longlong)hHandle - 1U < 0xfffffffffffffffe) {
    do {
      lVar4 = 2000;
      DVar3 = WaitForSingleObject(hHandle,2000);
      if (DVar3 == 0) {
LAB_1800246a5:
        CloseHandle(*(HANDLE *)(this + 0x28));
        *(undefined8 *)(this + 0x28) = 0;
      }
      else if (DVar3 != 0x102) {
        lVar4 = 0x8c;
        wil::details::in1diag3::Log_GetLastErrorMsg
                  (unaff_retaddr,0x8c,"onecore\\vm\\ic\\framework\\ICUtilMisc.h","Wait failed");
        goto LAB_1800246a5;
      }
      hHandle = *(HANDLE *)(this + 0x28);
    } while (hHandle != (HANDLE)0x0);
  }
  wil::
  ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
  ::Stop((ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
          *)local_168,lVar4);
  if ((*(longlong *)(this + 0x20) != 0) &&
     (plVar2 = *(longlong **)(*(longlong *)(this + 0x20) + 0x10), plVar2 != (longlong *)0x0)) {
    memset(local_2b8,0,0x148);
    IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::
    Start<Vml::VmGuid&___ptr64,unsigned_int&___ptr64,unsigned_short_const_(&___ptr64)[6]>
              (local_2b8,(uint *)pIVar1,(ushort *)local_2c8);
    lVar4 = 0;
    (**(code **)(*plVar2 + 8))(plVar2);
    wil::
    ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
    ::Stop((ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
            *)local_2b8,lVar4);
    IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::~PowerOff((PowerOff *)local_2b8);
  }
  IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::~PowerOff((PowerOff *)local_168);
  return 0;
}

