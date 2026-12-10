
/* public: __cdecl wil::ActivityBase<class IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,struct
   _TlgReflectorTag_Param0IsProviderType>::ActivityData<class
   IcCore::Diagnostics::VmIcCoreTraceProvider,struct
   _TlgReflectorTag_Param0IsProviderType>::~ActivityData<class
   IcCore::Diagnostics::VmIcCoreTraceProvider,struct _TlgReflectorTag_Param0IsProviderType>(void)
   __ptr64 */

void __thiscall
wil::
ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
::ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>::
~ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
          (ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
           *this)

{
  LPVOID lpMem;
  HANDLE hHeap;
  _tlgProvider_t *p_Var1;
  
  StoredFailureInfo::~StoredFailureInfo((StoredFailureInfo *)(this + 0x50));
  if (this[0x40] !=
      (ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
       )0x0) {
    lpMem = *(LPVOID *)(this + 0x38);
    hHeap = GetProcessHeap();
    HeapFree(hHeap,0,lpMem);
    this[0x40] = (ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
                  )0x0;
  }
  *(undefined8 *)(this + 0x38) = 0;
  if (*(int *)this == 1) {
    *(undefined4 *)this = 2;
    p_Var1 = IcCore::Diagnostics::VmIcCoreTraceProvider::Provider();
    _tlgWriteActivityAutoStop<1,4>(p_Var1,(_GUID *)(this + 8));
  }
  *(undefined4 *)this = 3;
  return;
}

