
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: void __cdecl ICEndpoint::DispatchBuffer(unsigned char * __ptr64,unsigned int) __ptr64 */

void __thiscall ICEndpoint::DispatchBuffer(ICEndpoint *this,uchar *param_1,uint param_2)

{
  LPCRITICAL_SECTION lpCriticalSection;
  short sVar1;
  ulonglong extraout_RAX;
  char *pcVar2;
  short sVar3;
  uint uVar4;
  undefined4 *puVar5;
  void *unaff_retaddr;
  undefined1 auStackY_d8 [32];
  undefined8 local_98;
  undefined8 uStack_90;
  uint local_88 [2];
  char local_80 [16];
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined1 local_58;
  longlong local_50;
  undefined4 *puStack_48;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStackY_d8;
  if ((param_2 == 0) || (0x33ec < param_2 - 0x14)) {
    wil::details::in1diag3::Log_Win32
              (unaff_retaddr,0x475,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0x57);
  }
  else {
    do {
      local_88[0] = 0;
      if (param_2 < 0x14) {
        pcVar2 = "Truncated or partial message header";
        uVar4 = 0x486;
        goto LAB_1800211bc;
      }
      lpCriticalSection = (LPCRITICAL_SECTION)(this + 0xa8);
      EnterCriticalSection(lpCriticalSection);
      local_60 = 0;
      local_58 = 0;
      local_80[0] = '\0';
      local_80[1] = '\0';
      local_80[2] = '\0';
      local_80[3] = '\0';
      local_80[4] = '\0';
      local_80[5] = '\0';
      local_80[6] = '\0';
      local_80[7] = '\0';
      local_80[8] = '\0';
      local_80[9] = '\0';
      local_80[10] = '\0';
      local_80[0xb] = '\0';
      local_80[0xc] = '\0';
      local_80[0xd] = '\0';
      local_80[0xe] = '\0';
      local_80[0xf] = '\0';
      local_70 = 0;
      uStack_68 = 0;
      puVar5 = (undefined4 *)
               EpIcMsgValidateIcMsgHdr
                         (local_88,local_80,DefaultErrorHandler,(longlong)param_1,(ulonglong)param_2
                         );
      if (0xfffffffffffffff < extraout_RAX) {
        if (local_80[0] != '\0') {
          EpIcMsgEverParseError(local_70,uStack_68,local_60);
        }
        LeaveCriticalSection(lpCriticalSection);
        pcVar2 = "Invalid message header";
        uVar4 = 0x491;
        goto LAB_1800211bc;
      }
      LeaveCriticalSection(lpCriticalSection);
      if (*(ushort *)((longlong)puVar5 + 10) + 0x14 != local_88[0]) {
        pcVar2 = "Invalid message header size";
        uVar4 = 0x49b;
        goto LAB_1800211bc;
      }
      if (*(short *)(puVar5 + 1) != 0) {
        EnterCriticalSection(lpCriticalSection);
        sVar3 = (short)*puVar5;
        if ((sVar3 != 0) || ((short)((uint)*puVar5 >> 0x10) != 0)) {
          sVar1 = (short)*(undefined4 *)((longlong)puVar5 + 6);
          if (((sVar1 != 0) || ((short)((uint)*(undefined4 *)((longlong)puVar5 + 6) >> 0x10) != 0))
             && ((sVar3 == *(short *)(this + 0x108) && (sVar1 == *(short *)(this + 0x10c))))) {
            LeaveCriticalSection(lpCriticalSection);
            goto LAB_180021061;
          }
        }
        LeaveCriticalSection(lpCriticalSection);
        pcVar2 = "Invalid message header with incorrect version.";
        uVar4 = 0x4b6;
LAB_1800211bc:
        wil::details::in1diag3::Log_Win32Msg
                  (unaff_retaddr,uVar4,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0xd,pcVar2);
        return;
      }
      if (((((short)*puVar5 != 0) || ((short)((uint)*puVar5 >> 0x10) != 0)) ||
          ((short)*(undefined4 *)((longlong)puVar5 + 6) != 0)) ||
         ((short)((uint)*(undefined4 *)((longlong)puVar5 + 6) >> 0x10) != 0)) {
        pcVar2 = "Invalid message header for version negotiation.";
        uVar4 = 0x4a7;
        goto LAB_1800211bc;
      }
LAB_180021061:
      if (((ulonglong)local_88[0] < 0x14) || (puVar5 == (undefined4 *)0x0)) {
        wil::details::in1diag3::Log_Win32Msg
                  (unaff_retaddr,0x4e1,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0xd,
                   "Invalid message header");
      }
      else {
        local_50 = (ulonglong)local_88[0] - 0x14;
        if (local_50 == -1) {
LAB_180021215:
          puStack_48 = (undefined4 *)0x0;
                    /* WARNING: Subroutine does not return */
          gsl::details::terminate();
        }
        puStack_48 = puVar5 + 5;
        if ((*(byte *)((longlong)puVar5 + 0x11) & 5) == 5) {
          if ((puStack_48 == (undefined4 *)0x0) && (local_50 != 0)) goto LAB_180021215;
          local_98 = local_50;
          uStack_90 = puStack_48;
          ICMsgTransactionTbl::Complete
                    ((ICMsgTransactionTbl *)this,
                     CONCAT71((int7)((ulonglong)puStack_48 >> 8),*(undefined1 *)(puVar5 + 4)),
                     puVar5[3],&local_98);
        }
        else if (*(code **)(this + (ulonglong)*(ushort *)(puVar5 + 1) * 8 + 0x40) == (code *)0x0) {
          wil::details::in1diag3::Log_Win32Msg
                    (unaff_retaddr,0x4ff,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0x32,
                     "No registered message handler, msgtype = %d");
        }
        else {
          (**(code **)(this + (ulonglong)*(ushort *)(puVar5 + 1) * 8 + 0x40))(this,puVar5,&local_50)
          ;
        }
      }
      param_1 = (uchar *)((longlong)puVar5 + (ulonglong)local_88[0]);
      param_2 = param_2 - local_88[0];
    } while (param_2 != 0);
  }
  return;
}

