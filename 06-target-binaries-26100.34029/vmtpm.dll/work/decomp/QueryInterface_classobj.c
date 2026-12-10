// ===== QueryInterface_classobj @ 180014a60 (QueryInterface) =====

/* public: virtual long __cdecl Vml::VmComClassObject<class VTpmDevice>::QueryInterface(struct _GUID
   const & __ptr64,void * __ptr64 * __ptr64) __ptr64 */

long __thiscall
Vml::VmComClassObject<VTpmDevice>::QueryInterface
          (VmComClassObject<VTpmDevice> *this,_GUID *param_1,void **param_2)

{
  long lVar1;
  
  lVar1 = InnerQueryInterface(this + -0x10,param_1,param_2);
  return lVar1;
}

