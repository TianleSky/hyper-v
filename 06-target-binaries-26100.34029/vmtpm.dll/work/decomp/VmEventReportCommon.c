// ===== VmEventReportCommon @ 1800134e8 (VmEventReportCommon) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl VmEventReportCommon(struct _EVENT_DESCRIPTOR const * __ptr64,unsigned int,struct
   _GUID const & __ptr64,unsigned short const * __ptr64,unsigned long,struct _EVENT_DATA_DESCRIPTOR
   const * __ptr64,unsigned int const * __ptr64) */

void __cdecl
VmEventReportCommon(_EVENT_DESCRIPTOR *param_1,uint param_2,_GUID *param_3,ushort *param_4,
                   ulong param_5,_EVENT_DATA_DESCRIPTOR *param_6,uint *param_7)

{
  HRESULT HVar1;
  int iVar2;
  undefined1 auStackY_68 [32];
  longlong *local_18;
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStackY_68;
  if (g_VmlEtwTrace != (_VML_ETW_TRACE *)0x0) {
    local_18 = (longlong *)0x0;
    HVar1 = CoCreateInstance((IID *)&_GUID_0c27cfdd_1613_4a0c_bd12_e8d369669152,(LPUNKNOWN)0x0,0x17,
                             (IID *)&_GUID_758f8814_50a5_44fe_8266_c908cde5e74d,&local_18);
    if (-1 < HVar1) {
      iVar2 = (**(code **)(*local_18 + 0x40))(local_18,g_VmlEtwTrace,&GUID_NULL,0x604);
      if (-1 < iVar2) {
        (**(code **)(*local_18 + 0x68))(local_18,0);
        SetVmErrInfo(local_18);
      }
    }
    if (local_18 != (longlong *)0x0) {
      (**(code **)(*local_18 + 0x10))();
    }
  }
  return;
}

