
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* bool __cdecl ICLaunch(class IC * __ptr64,void * __ptr64 & __ptr64) */

bool __cdecl ICLaunch(IC *param_1,void **param_2)

{
  void *pvVar1;
  void *unaff_retaddr;
  undefined1 auStack_48 [32];
  undefined4 local_28;
  undefined4 *local_20;
  undefined4 local_18 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_48;
  local_20 = local_18;
  local_28 = 0;
  local_18[0] = 0;
  pvVar1 = (void *)_o__beginthreadex(0,0,ICLaunchCallback,param_1);
  *param_2 = pvVar1;
  if (pvVar1 == (void *)0x0) {
    wil::details::in1diag3::Log_GetLastErrorMsg
              (unaff_retaddr,0xc0,"onecore\\vm\\ic\\framework\\ICUtilMisc.h",
               "Failed to create thread");
  }
  return pvVar1 != (void *)0x0;
}

