// ===== QueryInterface_adjustor256 @ 180011e70 (QueryInterface`adjustor{256}') =====

/* [thunk]:public: virtual long __cdecl VTpmDevice::QueryInterface`adjustor{256}' (struct _GUID
   const & __ptr64,void * __ptr64 * __ptr64) __ptr64 */

long __thiscall
VTpmDevice::QueryInterface_adjustor_256__(VTpmDevice *this,_GUID *param_1,void **param_2)

{
  long lVar1;
  
  lVar1 = QueryInterface(this + -0x100,param_1,param_2);
  return lVar1;
}

