
/* public: virtual bool __cdecl ICParent::Run(void) __ptr64 */

bool __thiscall ICParent::Run(ICParent *this)

{
  ICEventMonitor *this_00;
  uchar uVar1;
  bool bVar2;
  DWORD DVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  uint uVar4;
  undefined8 in_R8;
  char *in_R9;
  void *unaff_retaddr;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc100);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc100,L"[ICParent::Run] Enter\n",in_R8,in_R9);
  }
  this_00 = *(ICEventMonitor **)(*(longlong *)(this + 0x10) + 0x20);
  while( true ) {
    uVar4 = 0xffffffff;
    bVar2 = ICEventMonitor::WaitUntilRunnable(this_00,0xffffffff);
    if (!bVar2) break;
    bVar2 = ConnectSafe(this,uVar4);
    if (bVar2) {
      DVar3 = WaitForSingleObject(*(HANDLE *)(*(longlong *)(this + 0x18) + 0xa0),0xffffffff);
      if (DVar3 != 0) {
        in_R9 = "Wait for thread failed";
        wil::details::in1diag3::Log_GetLastErrorMsg
                  (unaff_retaddr,699,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
                   "Wait for thread failed");
      }
      ICEndpoint::Disconnect(*(ICEndpoint **)(this + 0x18),true);
      this[0x59] = (ICParent)0x0;
    }
  }
  ICEndpoint::Disconnect(*(ICEndpoint **)(this + 0x18),false);
  this[0x59] = (ICParent)0x0;
  uVar1 = VmlIsDebugTraceEnabled(0xc100);
  if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
    VmlDebugTrace(0xc100,L"[ICParent::Run] Leave: 0x%x\n",0,in_R9);
  }
  return true;
}

