////////// EvtReceivedStatusReport @ 18002be04 (size=132) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl DynMemProtocolHandler::EvtReceivedStatusReport(struct
   _DYNMEM_STATUS_REPORT_MESSAGE * __ptr64) __ptr64 */

long __thiscall
DynMemProtocolHandler::EvtReceivedStatusReport
          (DynMemProtocolHandler *this,_DYNMEM_STATUS_REPORT_MESSAGE *param_1)

{
  undefined1 auStack_88 [32];
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined4 local_28;
  undefined4 local_24;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_88;
  local_68 = 0;
  local_60 = 0;
  local_48 = *(undefined8 *)(param_1 + 8);
  local_58 = 0;
  uStack_50 = 0;
  local_40 = *(undefined8 *)(param_1 + 0x10);
  local_38 = *(undefined8 *)(param_1 + 0x18);
  local_30 = *(undefined8 *)(param_1 + 0x20);
  local_28 = *(undefined4 *)(param_1 + 0x28);
  local_24 = *(undefined4 *)(param_1 + 0x2c);
  (**(code **)(**(longlong **)this + 0x10))(*(longlong **)this,&local_68);
  return 0;
}

