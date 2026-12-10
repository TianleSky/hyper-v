// ===== ConnectTrustlet @ 18000ec48 (ConnectTrustlet) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl VTpmDevice::ConnectTrustlet(void) __ptr64 */

long __thiscall VTpmDevice::ConnectTrustlet(VTpmDevice *this)

{
  VTpmDevice *Binding;
  longlong *plVar1;
  uchar uVar2;
  uint uVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  undefined7 extraout_var_04;
  CLIENT_CALL_RETURN CVar4;
  undefined7 extraout_var_05;
  undefined7 extraout_var_06;
  wchar_t *pwVar5;
  RPC_WSTR Endpoint;
  undefined1 auStackY_128 [32];
  RPC_WSTR local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  RPC_SECURITY_QOS local_b0;
  ushort local_98 [64];
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_128;
  local_c8 = (RPC_WSTR)0x0;
  local_c0 = 0;
  memset(local_98,0,0x80);
  local_b0.Version = 0;
  local_b0.Capabilities = 0;
  local_b0.IdentityTracking = 0;
  local_b0.ImpersonationType = 0;
  local_b8 = 0;
  plVar1 = *(longlong **)(this + 0xf8);
  if (plVar1 != (longlong *)0x0) {
    __castguard_check_failure_fastfail(*plVar1);
  }
  uVar3 = (**(code **)(*plVar1 + 0x40))(plVar1,&local_c0);
  if (-1 < (int)uVar3) {
    uVar3 = StringCchPrintfW(local_98,0x40,(ushort *)L"%016llX",local_c0);
    if (-1 < (int)uVar3) {
      Endpoint = local_98;
      uVar3 = RpcStringBindingComposeW
                        ((RPC_WSTR)0x0,(RPC_WSTR)L"ncalrpc",(RPC_WSTR)0x0,Endpoint,(RPC_WSTR)0x0,
                         &local_c8);
      if (uVar3 == 0) {
        Binding = this + 0x268;
        uVar3 = RpcBindingFromStringBindingW(local_c8,(RPC_BINDING_HANDLE *)Binding);
        if (uVar3 == 0) {
          uVar3 = RpcEpResolveBinding(*(RPC_BINDING_HANDLE *)Binding,&DAT_18001fc40);
          if (uVar3 == 0) {
            uVar3 = RpcBindingSetOption(*(RPC_BINDING_HANDLE *)Binding,0xc,90000);
            if (uVar3 == 0) {
              local_b0.Version = 1;
              local_b0.Capabilities = 0;
              local_b0.IdentityTracking = 0;
              local_b0.ImpersonationType = 2;
              Endpoint = (RPC_WSTR)0xa;
              uVar3 = RpcBindingSetAuthInfoExW
                                (*(RPC_BINDING_HANDLE *)Binding,(RPC_WSTR)0x0,6,10,
                                 (RPC_AUTH_IDENTITY_HANDLE)0x0,0,&local_b0);
              if (uVar3 == 0) {
                plVar1 = *(longlong **)(this + 0xf8);
                if (plVar1 != (longlong *)0x0) {
                  __castguard_check_failure_fastfail(*plVar1);
                }
                uVar3 = (**(code **)(*plVar1 + 0x48))(plVar1,&local_b8);
                CVar4.Simple._4_4_ = 0;
                CVar4.Simple._0_4_ = uVar3;
                if ((int)uVar3 < 0) {
                  uVar2 = VmlIsDebugTraceEnabled(0x4163);
                  if ((int)CONCAT71(extraout_var_04,uVar2) == 0) goto LAB_18000f014;
                  pwVar5 = L"VTpmDevice GetSecurityCookie FAILED (0x%x)";
                }
                else {
                  Endpoint = *(RPC_WSTR *)Binding;
                  CVar4 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,0,
                                         (void *)0x0);
                  uVar3 = (uint)CVar4.Simple;
                  if ((int)uVar3 < 0) {
                    uVar2 = VmlIsDebugTraceEnabled(0x4163);
                    if ((int)CONCAT71(extraout_var_05,uVar2) == 0) goto LAB_18000f014;
                    pwVar5 = L"RpcVmspOpenSecureHandle FAILED (0x%x)";
                  }
                  else {
                    Endpoint = *(RPC_WSTR *)Binding;
                    CVar4 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,8,
                                           (void *)0x0);
                    uVar3 = (uint)CVar4.Simple;
                    CVar4.Simple = CVar4.Simple & 0xffffffff;
                    if (-1 < (int)uVar3) goto LAB_18000f014;
                    uVar2 = VmlIsDebugTraceEnabled(0x4163);
                    if ((int)CONCAT71(extraout_var_06,uVar2) == 0) goto LAB_18000f014;
                    pwVar5 = L"RpcVTpmSetTargetVersion FAILED (0x%x)";
                  }
                }
              }
              else {
                if (0 < (int)uVar3) {
                  uVar3 = uVar3 & 0xffff | 0x80070000;
                }
                CVar4.Simple._4_4_ = 0;
                CVar4.Simple._0_4_ = uVar3;
                uVar2 = VmlIsDebugTraceEnabled(0x4163);
                if ((int)CONCAT71(extraout_var_03,uVar2) == 0) goto LAB_18000f014;
                pwVar5 = L"RpcBindingSetAuthInfoEx FAILED (0x%x)";
              }
            }
            else {
              if (0 < (int)uVar3) {
                uVar3 = uVar3 & 0xffff | 0x80070000;
              }
              CVar4.Simple._4_4_ = 0;
              CVar4.Simple._0_4_ = uVar3;
              uVar2 = VmlIsDebugTraceEnabled(0x4163);
              if ((int)CONCAT71(extraout_var_02,uVar2) == 0) goto LAB_18000f014;
              pwVar5 = L"RpcBindingSetOption FAILED (0x%x)";
            }
          }
          else {
            if (0 < (int)uVar3) {
              uVar3 = uVar3 & 0xffff | 0x80070000;
            }
            CVar4.Simple._4_4_ = 0;
            CVar4.Simple._0_4_ = uVar3;
            uVar2 = VmlIsDebugTraceEnabled(0x4163);
            if ((int)CONCAT71(extraout_var_01,uVar2) == 0) goto LAB_18000f014;
            pwVar5 = L"RpcEpResolveBinding FAILED (0x%x)";
          }
        }
        else {
          if (0 < (int)uVar3) {
            uVar3 = uVar3 & 0xffff | 0x80070000;
          }
          CVar4.Simple._4_4_ = 0;
          CVar4.Simple._0_4_ = uVar3;
          uVar2 = VmlIsDebugTraceEnabled(0x4163);
          if ((int)CONCAT71(extraout_var_00,uVar2) == 0) goto LAB_18000f014;
          pwVar5 = L"RpcBindingFromStringBinding FAILED (0x%x)";
        }
      }
      else {
        if (0 < (int)uVar3) {
          uVar3 = uVar3 & 0xffff | 0x80070000;
        }
        CVar4.Simple._4_4_ = 0;
        CVar4.Simple._0_4_ = uVar3;
        uVar2 = VmlIsDebugTraceEnabled(0x4163);
        if ((int)CONCAT71(extraout_var,uVar2) == 0) goto LAB_18000f014;
        pwVar5 = L"RpcStringBindingCompose FAILED (0x%x)";
      }
      uVar3 = (uint)CVar4.Simple;
      VmlDebugTrace(0x4163,pwVar5,CVar4.Simple & 0xffffffff,Endpoint);
    }
  }
LAB_18000f014:
  if (local_c8 != (RPC_WSTR)0x0) {
    RpcStringFreeW(&local_c8);
  }
  return uVar3;
}

