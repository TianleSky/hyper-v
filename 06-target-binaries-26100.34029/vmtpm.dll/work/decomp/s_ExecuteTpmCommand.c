// ===== s_ExecuteTpmCommand @ 180013690 (s_ExecuteTpmCommand) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: static unsigned long __cdecl VTpmDevice::s_ExecuteTpmCommand(void * __ptr64) */

ulong __cdecl VTpmDevice::s_ExecuteTpmCommand(void *param_1)

{
  uchar uVar1;
  long lVar2;
  DWORD DVar3;
  undefined7 extraout_var;
  undefined8 uVar4;
  undefined1 auStack_48 [32];
  HANDLE local_28;
  undefined8 local_20;
  undefined8 local_18;
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_48;
  local_28 = *(HANDLE *)((longlong)param_1 + 0x2c0);
  local_20 = *(undefined8 *)((longlong)param_1 + 0x250);
  local_18 = *(undefined8 *)((longlong)param_1 + 600);
  while( true ) {
    uVar4 = 0xffffffff;
    DVar3 = WaitForMultipleObjects(3,&local_28,0,0xffffffff);
    if ((DVar3 == 0x102) || (DVar3 == 0xffffffff)) break;
    ResetEvent(*(HANDLE *)((longlong)param_1 + 0x260));
    if (DVar3 == 0) {
      RenewEkCert(param_1);
    }
    else if (DVar3 == 1) {
      lVar2 = ExecuteTpmCommandFromGuest(param_1);
      if (lVar2 < 0) goto LAB_180013769;
    }
    else if (DVar3 == 2) goto LAB_180013769;
    SetEvent(*(HANDLE *)((longlong)param_1 + 0x260));
  }
  uVar1 = VmlIsDebugTraceEnabled(0x4163);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0x4163,L"WaitForMultipleObjects FAILED (0x%x)",(ulonglong)DVar3,uVar4);
  }
LAB_180013769:
  SetEvent(*(HANDLE *)((longlong)param_1 + 0x260));
  return 0;
}

