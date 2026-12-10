
/* public: __cdecl wil::ActivityBase<class IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,struct
   _TlgReflectorTag_Param0IsProviderType>::~ActivityBase<class
   IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,struct
   _TlgReflectorTag_Param0IsProviderType>(void) __ptr64 */

void __thiscall
wil::
ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
::
~ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
          (ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
           *this)

{
  int iVar1;
  int *piVar2;
  void *pvVar3;
  
  details::ThreadFailureCallbackHolder::~ThreadFailureCallbackHolder
            ((ThreadFailureCallbackHolder *)(this + 0x120));
  piVar2 = *(int **)(this + 0x118);
  if (piVar2 != (int *)0x0) {
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if ((iVar1 == 1) && (pvVar3 = *(void **)(this + 0x118), pvVar3 != (void *)0x0)) {
      ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
      ::
      ~ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
                ((ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
                  *)((longlong)pvVar3 + 8));
      operator_delete__(pvVar3);
    }
    *(undefined8 *)(this + 0x118) = 0;
  }
  ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>::
  ~ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
            ((ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
              *)(this + 8));
  return;
}

