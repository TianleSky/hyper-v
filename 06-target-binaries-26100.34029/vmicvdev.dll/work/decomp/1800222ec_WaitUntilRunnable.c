
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: bool __cdecl ICEventMonitor::WaitUntilRunnable(unsigned int) __ptr64 */

bool __thiscall ICEventMonitor::WaitUntilRunnable(ICEventMonitor *this,uint param_1)

{
  bool bVar1;
  bool bVar2;
  undefined1 auStackY_58 [32];
  uint local_28 [2];
  void *local_20 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStackY_58;
  local_20[0] = *(void **)(this + 8);
  local_28[0] = 0;
  local_20[1] = *(void **)this;
  bVar1 = WaitInternal(this,2,local_20,false,param_1,local_28);
  bVar2 = false;
  if (bVar1) {
    bVar2 = local_20[local_28[0]] == *(void **)this;
  }
  return bVar2;
}

