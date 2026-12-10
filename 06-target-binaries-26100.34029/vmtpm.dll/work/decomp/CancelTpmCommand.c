// ===== CancelTpmCommand @ 18000ea10 (CancelTpmCommand) =====

/* WARNING: Restarted to delay deadcode elimination for space: register */
/* private: void __cdecl VTpmDevice::CancelTpmCommand(unsigned int) __ptr64 */

void __thiscall VTpmDevice::CancelTpmCommand(VTpmDevice *this,uint param_1)

{
  VTpmDevice *pVVar1;
  uchar uVar2;
  undefined7 extraout_var;
  CLIENT_CALL_RETURN CVar3;
  undefined7 extraout_var_00;
  undefined8 uVar4;
  
  pVVar1 = this + 0x178;
  if ((*(uint *)pVVar1 != param_1) &&
     (uVar2 = VmlIsDebugTraceEnabled(0xc163), (int)CONCAT71(extraout_var,uVar2) != 0)) {
    VmlDebugTrace(0xc163,L"VTpmDevice::CancelTpmCommand Cancel Flag : %d -> %d",
                  (ulonglong)*(uint *)pVVar1,(ulonglong)param_1);
  }
  uVar4 = *(undefined8 *)(this + 0x268);
  CVar3 = NdrClientCall3((MIDL_STUBLESS_PROXY_INFO *)&PTR_PTR_18001fa10,7,(void *)0x0);
  if ((int)CVar3.Simple < 0) {
    uVar2 = VmlIsDebugTraceEnabled(0x4163);
    if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
      VmlDebugTrace(0x4163,L"RpcVTpmSetCancelFlag FAILED (0x%x)",CVar3.Simple & 0xffffffff,uVar4);
    }
  }
  else {
    *(uint *)pVVar1 = (uint)(param_1 != 0);
  }
  return;
}

