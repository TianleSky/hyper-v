
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: bool __cdecl ICEventMonitor::WaitInternal(unsigned int,void * __ptr64 *
   __ptr64,bool,unsigned int,unsigned int & __ptr64) __ptr64 */

bool __thiscall
ICEventMonitor::WaitInternal
          (ICEventMonitor *this,uint param_1,void **param_2,bool param_3,uint param_4,uint *param_5)

{
  DWORD DVar1;
  LONG LVar2;
  bool bVar3;
  void *unaff_retaddr;
  undefined1 auStack_d8 [32];
  uint local_b8;
  _FILETIME local_a8 [2];
  HANDLE local_98 [10];
  ulonglong local_48;
  
  local_48 = __security_cookie ^ (ulonglong)auStack_d8;
  LVar2 = 0;
  local_a8[0].dwLowDateTime = 0;
  local_a8[0].dwHighDateTime = 0;
  *param_5 = 0xffffffff;
  while( true ) {
    GetSystemTimeAsFileTime(local_a8);
    DVar1 = WaitForMultipleObjects(param_1,param_2,0,param_4);
    if (DVar1 != 0x102) break;
    if (!param_3) goto LAB_1800222a7;
    if ((FILETIME *)(this + 0x10) != (FILETIME *)0x0) {
      LVar2 = CompareFileTime((FILETIME *)(this + 0x10),local_a8);
    }
    if (LVar2 < 1) goto LAB_1800222a7;
    memset(local_98,0,0x50);
    if (param_1 != 0) {
      memcpy(local_98,param_2,(ulonglong)param_1 << 3);
    }
    local_98[param_1] = *(HANDLE *)this;
    DVar1 = WaitForMultipleObjects(param_1 + 1,local_98,0,0xffffffff);
    if ((param_1 + 1 <= DVar1) || (local_98[DVar1] != *(HANDLE *)this)) break;
  }
  if (DVar1 == 0x102) {
LAB_1800222a7:
    bVar3 = false;
    DVar1 = 0x102;
  }
  else {
    if (DVar1 == 0xffffffff) {
      SetLastError(0x45d);
      wil::details::in1diag3::Log_GetLastErrorMsg
                (unaff_retaddr,0x189,"onecore\\vm\\ic\\framework\\iceventmonitor.cpp","Wait failed")
      ;
      return false;
    }
    if (param_1 <= DVar1) {
      SetLastError(0x45d);
      local_b8 = DVar1;
      wil::details::in1diag3::Log_GetLastErrorMsg
                (unaff_retaddr,0x195,"onecore\\vm\\ic\\framework\\iceventmonitor.cpp",
                 "Unexpected wait status, sts=0x%X");
      return false;
    }
    bVar3 = true;
    *param_5 = DVar1;
    DVar1 = 0;
  }
  SetLastError(DVar1);
  return bVar3;
}

