////////// ReadMsrCallback  full-scope: GuestCrashManager @ 1400b2c50 //////////

/* public: static long __cdecl GuestCrashManager::ReadMsrCallback(void * __ptr64,unsigned
   int,unsigned int,unsigned __int64 * __ptr64) */

long __cdecl
GuestCrashManager::ReadMsrCallback(void *param_1,uint param_2,uint param_3,__uint64 *param_4)

{
  _HV_REGISTER_NAME _Var1;
  __uint64 local_18 [2];
  
  _Var1 = 0x215;
  if (param_3 != 0x40000105) {
    _Var1 = param_3 + 0xc0000110;
  }
  local_18[0] = 0;
  local_18[1] = 0;
  ReadCrashRegister(param_1,_Var1,(_HV_REGISTER_VALUE *)local_18);
  *param_4 = local_18[0];
  return 0;
}

