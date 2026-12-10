
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl ICKvpExchangeParent::SetGuestIpAddressInformationInternal(class
   ICKvpIPAddressInformation * __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeParent::SetGuestIpAddressInformationInternal
          (ICKvpExchangeParent *this,ICKvpIPAddressInformation *param_1)

{
  uchar uVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  undefined7 extraout_var;
  undefined8 *puVar5;
  undefined7 extraout_var_00;
  undefined8 *puVar6;
  undefined *puVar7;
  undefined8 uVar8;
  undefined8 in_R9;
  void *unaff_retaddr;
  undefined1 auStackY_1dc8 [32];
  uint local_1d88 [4];
  undefined2 local_1d78;
  _IC_KVP_EXCHANGE_IP_ADDRESS_VALUE local_1d76 [2];
  _IC_KVP_EXCHANGE_IP_ADDRESS_VALUE_BINARY local_1d74 [7436];
  ushort local_68 [16];
  ushort local_48 [16];
  ulonglong local_28;
  undefined8 local_20;
  
  local_20 = 0x18001c801;
  local_28 = __security_cookie ^ (ulonglong)auStackY_1dc8;
  local_1d88[0] = 0;
  uVar8 = 0x1d02;
  memset(local_1d76,0,0x1d02);
  local_1d78 = 0x105;
  ICEndpoint::GetNegotiatedMessageVersion(*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)local_1d88);
  if ((ushort)local_1d88[0] < 5) {
    if ((ushort)local_1d88[0] != 4) {
      uVar1 = VmlIsDebugTraceEnabled(0x4102);
      if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
        VmlDebugTrace(0x4102,
                      L"[ICKvpExchangeParent::SetGuestIpAddressInformationInternal] Get IP Address version mismatch!\n"
                      ,uVar8,in_R9);
      }
      lVar4 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x4fd,
                 "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",lVar4);
    }
    iVar3 = ICKvpIPAddressInformation::GetIPAddressData(param_1,local_1d76);
    if (iVar3 == 0) {
      lVar4 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x4f7,
                 "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",lVar4);
    }
  }
  else {
    ICKvpIPAddressInformation::GetIPAddressData(param_1,local_1d74);
  }
  local_1d88[0] = 0;
  uVar8 = 0x1d04;
  uVar2 = ICEndpoint::MsgTransactRequest
                    (*(ICEndpoint **)(this + 0x18),2,&local_1d78,0x1d04,(void *)0x0,local_1d88,1,
                     60000);
  if ((int)uVar2 < 0) {
    uVar1 = VmlIsDebugTraceEnabled(0x4102);
    if ((int)CONCAT71(extraout_var,uVar1) != 0) {
      VmlDebugTrace(0x4102,
                    L"[ICKvpExchangeParent::SetGuestIpAddressInformationInternal] KVP SetIpAddressInfo transaction failed. Error = 0x%08X\n"
                    ,(ulonglong)uVar2,uVar8);
    }
    puVar6 = *(undefined8 **)(this + 0x68);
    if (puVar6 != (undefined8 *)0x0) {
      if (uVar2 == 0x800705b4) {
        puVar5 = (undefined8 *)*puVar6;
        if (7 < *(ulonglong *)(param_1 + 0x18)) {
          param_1 = *(ICKvpIPAddressInformation **)param_1;
        }
        uVar8 = 0;
        puVar7 = &MSWVMIC_KVP_SET_IP_ADDRESS_INFO_TIMEOUT;
      }
      else {
        _snwprintf_s<16>(local_48,0x10,(ushort *)L"%%%%%u",(ulonglong)(uVar2 & 0xefffffff));
        _snwprintf_s<16>(local_68,0x10,(ushort *)L"0x%08X",(ulonglong)(uVar2 & 0xefffffff));
        puVar6 = *(undefined8 **)(this + 0x68);
        puVar5 = (undefined8 *)*puVar6;
        if (7 < *(ulonglong *)(param_1 + 0x18)) {
          param_1 = *(ICKvpIPAddressInformation **)param_1;
        }
        uVar8 = 1;
        puVar7 = &MSWVMIC_KVP_SET_IP_ADDRESS_INFO_ERROR;
      }
      (*(code *)*puVar5)(puVar6,puVar7,uVar8,param_1);
    }
  }
  else {
    puVar6 = *(undefined8 **)(this + 0x68);
    if (puVar6 != (undefined8 *)0x0) {
      if (7 < *(ulonglong *)(param_1 + 0x18)) {
        param_1 = *(ICKvpIPAddressInformation **)param_1;
      }
      (**(code **)*puVar6)(puVar6,&MSWVMIC_KVP_SET_IP_ADDRESS_INFO_SUCCESS,0,param_1);
    }
  }
  return uVar2;
}

