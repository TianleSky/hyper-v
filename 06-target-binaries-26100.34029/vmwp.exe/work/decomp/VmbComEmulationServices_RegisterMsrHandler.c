////////// RegisterMsrHandler  scope: VmbComEmulationServices @ 14022be60 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl VmbComEmulationServices::RegisterMsrHandler(unsigned int,struct
   IVndMsrHandler * __ptr64,struct IVndRegisteredNotifier * __ptr64 * __ptr64) __ptr64 */

long __thiscall
VmbComEmulationServices::RegisterMsrHandler
          (VmbComEmulationServices *this,uint param_1,IVndMsrHandler *param_2,
          IVndRegisteredNotifier **param_3)

{
  VmReferencePtr<class_VmMigrationConnection,class_Vml::VmUserReferenceTraits> *pVVar1;
  long lVar2;
  VmbComMsrHandlerAdapter *this_00;
  void *pvVar3;
  VmSharableObject *this_01;
  void *unaff_retaddr;
  undefined1 auStackY_88 [32];
  void *local_40;
  undefined8 local_38;
  ulonglong local_30;
  
  local_30 = __security_cookie ^ (ulonglong)auStackY_88;
  local_38 = 0;
  pVVar1 = (VmReferencePtr<class_VmMigrationConnection,class_Vml::VmUserReferenceTraits> *)
           (this + 8);
  Vml::VmReferencePtr<VmMigrationConnection,Vml::VmUserReferenceTraits>::
  VmReferencePtr<VmMigrationConnection,Vml::VmUserReferenceTraits>
            ((VmReferencePtr<VmMigrationConnection,Vml::VmUserReferenceTraits> *)&local_38,pVVar1);
  local_40 = (void *)0x0;
  this_00 = operator_new(0x90);
  memset(this_00,0,0x90);
  pvVar3 = (void *)VmbComMsrHandlerAdapter::VmbComMsrHandlerAdapter
                             (this_00,*(VirtualMotherboard **)pVVar1,param_2);
  if (pvVar3 == (void *)0x0) {
    this_01 = (VmSharableObject *)0x0;
  }
  else {
    this_01 = (VmSharableObject *)
              ((longlong)*(int *)(*(longlong *)((longlong)pvVar3 + 8) + 4) + 8 + (longlong)pvVar3);
  }
  Vml::VmSharableObject::IncrementUserCount(this_01);
  local_40 = pvVar3;
  lVar2 = VirtualMotherboard::RegisterMsrHandler
                    (*(VirtualMotherboard **)pVVar1,param_1,VmbComMsrHandlerAdapter::ReadCallback,
                     VmbComMsrHandlerAdapter::WriteCallback,pvVar3,
                     VmbComVndHandlerAdapter<IVndMmioHandler,VmbComMmioHandlerAdapter>::
                     UnregisterCompletionCallback,(void **)((longlong)pvVar3 + 0x20));
  if (lVar2 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x572,"onecore\\vm\\worker\\vmb\\vmbcomemulationservices.cpp",lVar2);
  }
  local_40 = (void *)0x0;
  *param_3 = (IVndRegisteredNotifier *)
             (-(ulonglong)(pvVar3 != (void *)0x0) & (longlong)pvVar3 + 0x18U);
  Vml::VmComPtr<VmbComNotificationWithHandle>::~VmComPtr<VmbComNotificationWithHandle>
            ((VmComPtr<VmbComNotificationWithHandle> *)&local_40);
  Vml::VmReferencePtr<PhysicalNumaNodeMemoryInfo,Vml::VmUserReferenceTraits>::
  ~VmReferencePtr<PhysicalNumaNodeMemoryInfo,Vml::VmUserReferenceTraits>
            ((VmReferencePtr<PhysicalNumaNodeMemoryInfo,Vml::VmUserReferenceTraits> *)&local_38);
  return 0;
}

