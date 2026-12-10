////////// ReadCallback  full-scope: VmbComMsrHandlerAdapter @ 14022b980 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: static long __cdecl VmbComMsrHandlerAdapter::ReadCallback(void * __ptr64,unsigned
   int,unsigned int,unsigned __int64 * __ptr64) */

long __cdecl
VmbComMsrHandlerAdapter::ReadCallback(void *param_1,uint param_2,uint param_3,__uint64 *param_4)

{
  undefined1 auStack_48 [32];
  long *local_28;
  long local_18 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_48;
  local_28 = local_18;
  local_18[0] = -0x3fffffff;
  (**(code **)(**(longlong **)((longlong)param_1 + 0x38) + 0x20))();
  return local_18[0];
}

