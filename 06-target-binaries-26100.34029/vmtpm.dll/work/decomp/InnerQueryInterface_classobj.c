// ===== InnerQueryInterface_classobj @ 180014780 (InnerQueryInterface) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl Vml::VmComClassObject<class VTpmDevice>::InnerQueryInterface(struct
   _GUID const & __ptr64,void * __ptr64 * __ptr64) __ptr64 */

long __thiscall
Vml::VmComClassObject<VTpmDevice>::InnerQueryInterface
          (VmComClassObject<VTpmDevice> *this,_GUID *param_1,void **param_2)

{
  longlong lVar1;
  longlong lVar2;
  
  if (param_2 == (void **)0x0) {
    return -0x7fffbffd;
  }
  lVar1._0_4_ = param_1->Data1;
  lVar1._4_2_ = param_1->Data2;
  lVar1._6_2_ = param_1->Data3;
  if ((lVar1 != 0) || (*(longlong *)param_1->Data4 != 0x46000000000000c0)) {
    lVar2._0_4_ = param_1->Data1;
    lVar2._4_2_ = param_1->Data2;
    lVar2._6_2_ = param_1->Data3;
    if ((lVar2 != 1) || (*(longlong *)param_1->Data4 != 0x46000000000000c0)) {
      *param_2 = (void *)0x0;
      return -0x7fffbffe;
    }
    this = (VmComClassObject<VTpmDevice> *)
           (-(ulonglong)(this != (VmComClassObject<VTpmDevice> *)0x0) & (ulonglong)(this + 0x10));
  }
  *param_2 = this;
  if (this == (VmComClassObject<VTpmDevice> *)0x0) {
    return -0x7fffbffe;
  }
  (**(code **)(*(longlong *)this + 8))();
  return 0;
}

