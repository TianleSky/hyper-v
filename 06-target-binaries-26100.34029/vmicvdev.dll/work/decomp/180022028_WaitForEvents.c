
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: bool __cdecl ICEventMonitor::WaitForEvents(unsigned int,void * __ptr64 *
   __ptr64,bool,unsigned int,unsigned int & __ptr64) __ptr64 */

bool __thiscall
ICEventMonitor::WaitForEvents
          (ICEventMonitor *this,uint param_1,void **param_2,bool param_3,uint param_4,uint *param_5)

{
  bool bVar1;
  undefined1 auStackY_b8 [32];
  void *local_88 [10];
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStackY_b8;
  memset(local_88,0,0x50);
  if (param_1 != 0) {
    memcpy(local_88,param_2,(ulonglong)param_1 << 3);
  }
  local_88[param_1] = *(void **)(this + 8);
  bVar1 = WaitInternal(this,param_1 + 1,local_88,param_3,param_4,param_5);
  if ((bVar1) && (local_88[*param_5] == *(void **)(this + 8))) {
    bVar1 = false;
  }
  return bVar1;
}

