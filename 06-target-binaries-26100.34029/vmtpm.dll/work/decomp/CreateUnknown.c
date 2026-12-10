// ===== CreateUnknown @ 180014500 (CreateUnknown) =====

/* public: static struct IUnknown * __ptr64 __cdecl Vml::VmComSingletonObject<class
   Vml::VmComClassObject<class VTpmDevice> >::CreateUnknown(void) */

IUnknown * __cdecl
Vml::VmComSingletonObject<Vml::VmComClassObject<VTpmDevice>_>::CreateUnknown(void)

{
  int iVar1;
  VmComClassObject<VTpmDevice> *pVVar2;
  uint uVar3;
  long lVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  VmComClassObject<VTpmDevice> *pVVar7;
  bool bVar8;
  void *unaff_retaddr;
  undefined8 local_res8;
  
  EnterCriticalSection
            ((LPCRITICAL_SECTION)
             &VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
              ::gm_SingletonLock);
  pVVar2 = VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
           ::gm_SingletonInstance;
  if (VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
      ::gm_SingletonInstance + -1 < (VmComClassObject<VTpmDevice> *)0xfffffffffffffffe) {
    iVar1 = *(int *)(*(longlong *)
                      (VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
                       ::gm_SingletonInstance + 8) + 4);
    uVar5 = *(ulonglong *)
             (VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
              ::gm_SingletonInstance + (longlong)iVar1 + 0x18);
    do {
      uVar3 = (uint)uVar5;
      if ((uVar3 & 0x7000000) == 0x2000000) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_FailFast_Unexpected
                  (unaff_retaddr,0xcc5,"onecore\\vm\\common\\vml\\VmSharableObject.h");
      }
      if (((uVar5 & 0xffffff) == 0) || ((uVar3 & 0xffffff) == 0xffffff)) goto LAB_180014590;
      local_res8 = CONCAT44((int)(uVar5 >> 0x20),uVar3 + 1 & 0xffffff | uVar3 & 0xff000000);
      LOCK();
      uVar6 = *(ulonglong *)(pVVar2 + (longlong)iVar1 + 0x18);
      if (uVar5 == uVar6) {
        *(longlong *)(pVVar2 + (longlong)iVar1 + 0x18) = local_res8;
        uVar6 = uVar5;
      }
      UNLOCK();
      bVar8 = uVar6 != uVar5;
      uVar5 = uVar6;
      pVVar7 = VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
               ::gm_SingletonInstance;
    } while (bVar8);
  }
  else {
LAB_180014590:
    pVVar7 = VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
             ::OpenSharedInternal();
  }
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             &VmSingletonObject<Vml::VmComClassObject<VTpmDevice>,Vml::VmComClassObject<class_VTpmDevice>_>
              ::gm_SingletonLock);
  if (pVVar7 == (VmComClassObject<VTpmDevice> *)0x0) {
    lVar4 = wil::verify_hresult<long>(-0x7ff8fff2);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr(unaff_retaddr,0x1c9,"onecore\\vm\\common/vml/VmCom.h",lVar4);
  }
  return (IUnknown *)(pVVar7 + 0x10);
}

