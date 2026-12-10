////////// Dispatch @ 180016310 (size=109) //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: virtual void __cdecl Vml::VmNewThreadpool::Dispatch(class std::unique_ptr<class
   Vml::VmDispatchContext,struct std::default_delete<class Vml::VmDispatchContext> >) __ptr64 */

void __thiscall Vml::VmNewThreadpool::Dispatch(VmNewThreadpool *this,undefined8 *param_2)

{
  BOOL BVar1;
  undefined1 auStack_58 [32];
  bad_alloc local_38 [24];
  undefined8 *local_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_58;
  local_20 = param_2;
  BVar1 = TrySubmitThreadpoolCallback
                    (DispatchSimpleCallback,(PVOID)*param_2,(PTP_CALLBACK_ENVIRON)(this + 0x18));
  if (BVar1 != 0) {
    *param_2 = 0;
    return;
  }
  std::bad_alloc::bad_alloc(local_38);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_38,(ThrowInfo *)&_TI2_AVbad_alloc_std__);
}

