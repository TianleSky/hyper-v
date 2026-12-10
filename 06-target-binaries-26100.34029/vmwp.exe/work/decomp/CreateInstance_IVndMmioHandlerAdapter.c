////////// CreateInstance<Vml::VmReferencePtr<VirtualMotherboard,Vml::VmUserReferenceTraits>&___ptr64,IVndMmioHandler*___ptr64&___ptr64>  scope: Vml::VmComMultiInstanceObject<VmbComMmioHandlerAdapter> @ 14002b8dc //////////

/* public: static class VmbComMmioHandlerAdapter * __ptr64 __cdecl
   Vml::VmComMultiInstanceObject<class VmbComMmioHandlerAdapter>::CreateInstance<class
   Vml::VmReferencePtr<class VirtualMotherboard,class Vml::VmUserReferenceTraits> & __ptr64,struct
   IVndMmioHandler * __ptr64 & __ptr64>(class Vml::VmReferencePtr<class VirtualMotherboard,class
   Vml::VmUserReferenceTraits> & __ptr64,struct IVndMmioHandler * __ptr64 & __ptr64) */

VmbComMmioHandlerAdapter * __cdecl
Vml::VmComMultiInstanceObject<VmbComMmioHandlerAdapter>::
CreateInstance<Vml::VmReferencePtr<VirtualMotherboard,Vml::VmUserReferenceTraits>&___ptr64,IVndMmioHandler*___ptr64&___ptr64>
          (VmReferencePtr<VirtualMotherboard,Vml::VmUserReferenceTraits> *param_1,
          IVndMmioHandler **param_2)

{
  VmbComMmioHandlerAdapter *pVVar1;
  VmSharableObject *this;
  
  pVVar1 = operator_new(0x98);
  memset(pVVar1,0,0x98);
  pVVar1 = (VmbComMmioHandlerAdapter *)
           VmbComMmioHandlerAdapter::VmbComMmioHandlerAdapter
                     (pVVar1,*(VirtualMotherboard **)param_1,*param_2);
  this = (VmSharableObject *)0x0;
  if (pVVar1 != (VmbComMmioHandlerAdapter *)0x0) {
    this = (VmSharableObject *)(pVVar1 + (longlong)*(int *)(*(longlong *)(pVVar1 + 8) + 4) + 8);
  }
  VmSharableObject::IncrementUserCount(this);
  return pVVar1;
}

