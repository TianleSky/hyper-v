// ===== PowerOn @ 180011a60 (PowerOn) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl VTpmDevice::PowerOn(struct IVirtualDeviceRepository * __ptr64,int) __ptr64
    */

long __thiscall VTpmDevice::PowerOn(VTpmDevice *this,IVirtualDeviceRepository *param_1,int param_2)

{
  longlong *plVar1;
  uchar uVar2;
  long lVar3;
  undefined7 extraout_var;
  uint uVar4;
  undefined4 in_register_00000084;
  undefined8 uVar5;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  uVar5 = CONCAT44(in_register_00000084,param_2);
  uVar2 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::PowerOn",uVar5,in_R9);
  }
  if ((*(longlong *)(this + 0x130) == 0) && (*(longlong *)(this + 0x138) == 0)) {
    plVar1 = *(longlong **)(this + 0x100);
    if (plVar1 != (longlong *)0x0) {
      __castguard_check_failure_fastfail(*plVar1);
    }
    lVar3 = (**(code **)(*plVar1 + 0x30))
                      (plVar1,0x1040,0x1040,0x13,
                       -(ulonglong)(this != (VTpmDevice *)0x0) & (ulonglong)(this + 0x110),0,
                       this + 0x130);
    if (lVar3 < 0) {
      uVar4 = 0x36;
    }
    else {
      plVar1 = *(longlong **)(this + 0x100);
      if (plVar1 != (longlong *)0x0) {
        __castguard_check_failure_fastfail(*plVar1);
      }
      lVar3 = (**(code **)(*plVar1 + 0x30))(plVar1,0x1044,0x1044,0x13,this + 0x110,0,this + 0x138);
      if (-1 < lVar3) {
        if (param_2 == 0) {
          lVar3 = InitializeDeviceStateCold(this);
          if (-1 < lVar3) {
            return 0;
          }
          uVar4 = 0x318;
        }
        else {
          lVar3 = InitializeDeviceStateRestore(this,param_1);
          if (-1 < lVar3) {
            return 0;
          }
          uVar4 = 0x314;
        }
        wil::details::in1diag3::Return_Hr
                  (unaff_retaddr,uVar4,"onecore\\vm\\dv\\tpm\\vdev\\dll\\vtpmdevice.cpp",lVar3);
        return lVar3;
      }
      uVar4 = 0x3e;
    }
    wil::details::in1diag3::Return_Hr
              (unaff_retaddr,uVar4,"onecore\\vm\\dv\\tpm\\vdev\\dll\\vtpmemulator.cpp",lVar3);
  }
  else {
    lVar3 = -0x7ff8fff3;
  }
  wil::details::in1diag3::Return_Hr
            (unaff_retaddr,0x30d,"onecore\\vm\\dv\\tpm\\vdev\\dll\\vtpmdevice.cpp",lVar3);
  return lVar3;
}

