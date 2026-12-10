
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual bool __cdecl ICKvpExchangeParent::Run(void) __ptr64 */

bool __thiscall ICKvpExchangeParent::Run(ICKvpExchangeParent *this)

{
  ICEventMonitor *this_00;
  bool bVar1;
  uchar uVar2;
  bool bVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined8 uVar4;
  undefined8 in_R8;
  undefined8 in_R9;
  undefined1 auStackY_58 [32];
  uint local_28 [2];
  void *local_20 [2];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStackY_58;
  bVar1 = false;
  this_00 = *(ICEventMonitor **)(*(longlong *)(this + 0x10) + 0x20);
  uVar2 = VmlIsDebugTraceEnabled(0xc102);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    VmlDebugTrace(0xc102,L"[ICKvpExchangeParent::Run] Enter\n",in_R8,in_R9);
  }
  uVar4 = 0xffffffff;
  bVar3 = ICEventMonitor::WaitUntilRunnable(this_00,0xffffffff);
  if (bVar3) {
    do {
      bVar3 = ICParent::ConnectSafe((ICParent *)this,(uint)uVar4);
      if (bVar3) {
        in_R9 = 0;
        ICEventMonitor::WaitForEvent(this_00,*(void **)(this + 0x28),true,0);
        StageValueSend(this,0);
        StageValueSend(this,3);
        SendStagedGuestIpInformation(this);
        if (!bVar1) {
          SendGuestOSTelemetry(this);
          bVar1 = true;
        }
        while( true ) {
          local_20[0] = *(void **)(this + 0x28);
          local_28[0] = 0;
          in_R9 = CONCAT71((int7)((ulonglong)in_R9 >> 8),1);
          local_20[1] = *(void **)(*(longlong *)(this + 0x18) + 0xa0);
          bVar3 = ICEventMonitor::WaitForEvents(this_00,2,local_20,true,0xffffffff,local_28);
          if ((!bVar3) || (local_20[local_28[0]] != *(void **)(this + 0x28))) break;
          StageValueSend(this,0);
          SendStagedGuestIpInformation(this);
        }
        ICEndpoint::Disconnect(*(ICEndpoint **)(this + 0x18),true);
        this[0x59] = (ICKvpExchangeParent)0x0;
      }
      uVar4 = 0xffffffff;
      bVar3 = ICEventMonitor::WaitUntilRunnable(this_00,0xffffffff);
    } while (bVar3);
    if (bVar1) goto LAB_18001c0c7;
  }
  SendGuestOSTelemetry(this);
LAB_18001c0c7:
  ICEndpoint::Disconnect(*(ICEndpoint **)(this + 0x18),false);
  this[0x59] = (ICKvpExchangeParent)0x0;
  uVar2 = VmlIsDebugTraceEnabled(0xc102);
  if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
    VmlDebugTrace(0xc102,L"[ICKvpExchangeParent::Run] Leave: 0x%x\n",1,in_R9);
  }
  return true;
}

