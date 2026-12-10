////////// CreateInstance @ 1800296d0 (size=383) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl Vml::VmComClassObject<class DynMemDevice>::CreateInstance(struct
   IUnknown * __ptr64,struct _GUID const & __ptr64,void * __ptr64 * __ptr64) __ptr64 */

long __thiscall
Vml::VmComClassObject<DynMemDevice>::CreateInstance
          (VmComClassObject<DynMemDevice> *this,IUnknown *param_1,_GUID *param_2,void **param_3)

{
  longlong lVar1;
  int iVar2;
  long lVar3;
  DynMemDevice *this_00;
  void *pvVar4;
  VmSharableObject *this_01;
  type_info *ptVar5;
  longlong *plVar6;
  void *unaff_retaddr;
  undefined1 auStack_58 [32];
  DynMemDevice *local_38;
  void *local_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStack_58;
  if (param_3 == (void **)0x0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xc88,"onecore\\vm\\common\\vml\\VmCom.h",-0x7fffbffd);
  }
  *param_3 = (void *)0x0;
  if ((param_1 != (IUnknown *)0x0) &&
     ((lVar1._0_4_ = param_2->Data1, lVar1._4_2_ = param_2->Data2, lVar1._6_2_ = param_2->Data3,
      lVar1 != 0 || (*(longlong *)param_2->Data4 != 0x46000000000000c0)))) {
    lVar3 = wil::verify_hresult<long>(-0x7fffbffe);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr(unaff_retaddr,0x338,"onecore\\vm\\common\\vml\\VmCom.h",lVar3)
    ;
  }
  local_30 = (void *)0x0;
  this_00 = operator_new(0x7b8);
  ptVar5 = (type_info *)0x0;
  local_38 = this_00;
  memset(this_00,0,0x7b8);
  pvVar4 = (void *)DynMemDevice::DynMemDevice(this_00);
  if (pvVar4 == (void *)0x0) {
    this_01 = (VmSharableObject *)0x0;
  }
  else {
    this_01 = (VmSharableObject *)
              ((longlong)*(int *)(*(longlong *)((longlong)pvVar4 + 8) + 4) + 8 + (longlong)pvVar4);
  }
  VmSharableObject::AddUserInternal(this_01,ptVar5);
  plVar6 = (longlong *)(-(ulonglong)(pvVar4 != (void *)0x0) & (longlong)pvVar4 + 0x18U);
  if (param_1 == (IUnknown *)0x0) {
    iVar2 = (**(code **)*plVar6)(plVar6,param_2,&local_30);
    (**(code **)(*plVar6 + 0x10))(plVar6);
  }
  else {
    *(IUnknown **)((longlong)pvVar4 + 0x10) = param_1;
    iVar2 = 0;
    local_30 = pvVar4;
  }
  if (-1 < iVar2) {
    *param_3 = local_30;
    return 0;
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr(unaff_retaddr,0x353,"onecore\\vm\\common\\vml\\VmCom.h",iVar2);
}

