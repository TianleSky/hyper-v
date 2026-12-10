////////// WriteMsrCallback  full-scope: GuestCrashManager @ 1400b3d90 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: static long __cdecl GuestCrashManager::WriteMsrCallback(void * __ptr64,unsigned
   int,unsigned int,unsigned __int64) */

long __cdecl
GuestCrashManager::WriteMsrCallback(void *param_1,uint param_2,uint param_3,__uint64 param_4)

{
  _HV_REGISTER_NAME _Var1;
  undefined1 auStack_48 [32];
  __uint64 local_28 [2];
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_48;
  if (param_3 == 0x40000105) {
    _Var1 = 0x215;
  }
  else {
    _Var1 = param_3 + 0xc0000110;
  }
  local_28[1] = 0;
  local_28[0] = param_4;
  WriteCrashRegister(param_1,param_2,_Var1,(_HV_REGISTER_VALUE *)local_28);
  return 0;
}

