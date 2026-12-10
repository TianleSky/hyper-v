
/* private: void __cdecl ICKvpExchangeVdevDevice::StageKvpItems(void) __ptr64 */

void __thiscall ICKvpExchangeVdevDevice::StageKvpItems(ICKvpExchangeVdevDevice *this)

{
  uchar uVar1;
  undefined3 extraout_var;
  uint uVar2;
  undefined3 extraout_var_00;
  char *in_R8;
  ulonglong in_R9;
  void *unaff_retaddr;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc102);
  if (CONCAT31(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc102,L"[ICKvpExchangeVdevDevice::StageKvpItems] Enter\n",in_R8,in_R9);
  }
  if (*(int *)(this + 0x110) == 0) {
    RepositorySync(this);
  }
  if (this[0xb4] == (ICKvpExchangeVdevDevice)0x0) {
    ParentInfoKvpSync(this);
  }
  else {
    uVar2 = ClearHostKVPItems(this);
    if ((int)uVar2 < 0) {
      in_R9 = (ulonglong)uVar2;
      wil::details::in1diag3::_Log_Hr(unaff_retaddr,0x105,in_R8,uVar2);
    }
  }
  ConfigKvpSync(this);
  uVar1 = VmlIsDebugTraceEnabled(0xc102);
  if (CONCAT31(extraout_var_00,uVar1) != 0) {
    VmlDebugTrace(0xc102,L"[ICKvpExchangeVdevDevice::StageKvpItems] Leave: 0x%x\n",0,in_R9);
  }
  return;
}

