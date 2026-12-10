
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICVdevDeviceBase::PowerOnRestore(struct IVirtualDeviceRepository *
   __ptr64,enum VDEVStateFlags) __ptr64 */

long __thiscall
ICVdevDeviceBase::PowerOnRestore
          (ICVdevDeviceBase *this,IVirtualDeviceRepository *param_1,VDEVStateFlags param_2)

{
  uchar uVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  long lVar5;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  undefined7 extraout_var_04;
  undefined7 extraout_var_05;
  undefined4 in_register_00000084;
  undefined8 uVar6;
  ulonglong uVar7;
  ulonglong *puVar8;
  undefined8 in_R9;
  int *piVar9;
  void *unaff_retaddr;
  undefined1 auStack_88 [48];
  longlong **local_58;
  undefined1 local_50;
  longlong *local_48;
  undefined8 local_40;
  int local_38 [2];
  ulonglong local_30;
  IVirtualDeviceRepository *local_28;
  ulonglong local_20;
  
  uVar6 = CONCAT44(in_register_00000084,param_2);
  local_20 = __security_cookie ^ (ulonglong)auStack_88;
  uVar1 = VmlIsDebugTraceEnabled(0xc100);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    VmlDebugTrace(0xc100,L"[ICVdevDeviceBase::PowerOnRestore] Enter\n",uVar6,in_R9);
  }
  local_28 = (IVirtualDeviceRepository *)0x0;
  iVar3 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,0,0);
  local_28 = (IVirtualDeviceRepository *)0x0;
  if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x1d3,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",iVar3);
  }
  local_38[0] = 0;
  piVar9 = local_38;
  uVar7 = (ulonglong)*(uint *)(this + 0x84);
  local_28 = param_1;
  uVar4 = (**(code **)(*(longlong *)param_1 + 0x38))(param_1,*(undefined4 *)(this + 0x80));
  if (uVar4 == 0x80070002) {
    local_30 = local_30 & 0xffffffff00000000;
    iVar3 = (**(code **)(*(longlong *)param_1 + 0x20))(param_1,&local_30);
    if (-1 < iVar3) {
      if (0x4ff < (uint)local_30) {
        lVar5 = wil::verify_hresult<long>(-0x7fff0001);
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x1f0,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",lVar5);
      }
      uVar1 = VmlIsDebugTraceEnabled(0xc100);
      if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
        VmlDebugTrace(0xc100,
                      L"[ICVdevDeviceBase::PowerOnRestore] Saved state information not found in an older saved state.\n"
                      ,uVar7,piVar9);
      }
      uVar4 = 0;
    }
  }
  else {
    if ((int)uVar4 < 0) {
      lVar5 = wil::verify_hresult<long>(uVar4);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x1f6,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",lVar5);
    }
    if (local_38[0] != *(int *)(this + 0x88)) {
      lVar5 = wil::verify_hresult<long>(-0x7fff0001);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x1fb,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",lVar5);
    }
  }
  if (*(longlong *)(this + 0x20) != 0) {
    local_30 = 0;
    puVar8 = &local_30;
    uVar4 = (**(code **)(*(longlong *)param_1 + 0x120))(param_1,L"VMBusStateInfo");
    if (((int)uVar4 < 0) || (local_30 == 0)) {
      uVar1 = VmlIsDebugTraceEnabled(0xc100);
      if ((int)CONCAT71(extraout_var_02,uVar1) != 0) {
        VmlDebugTrace(0xc100,L"[ICVdevDeviceBase::PowerOnRestore] Transport state info not found\n",
                      puVar8,piVar9);
      }
      uVar4 = 0;
      if ((this[0x58] != (ICVdevDeviceBase)0x0) &&
         (cVar2 = (**(code **)(**(longlong **)(*(longlong *)(this + 0x20) + 0x10) + 0x38))(),
         cVar2 == '\0')) {
        uVar4 = 0x80004005;
        uVar1 = VmlIsDebugTraceEnabled(0x4100);
        if ((int)CONCAT71(extraout_var_03,uVar1) != 0) {
          VmlDebugTrace(0x4100,
                        L"[ICVdevDeviceBase::PowerOnRestore] Failed to offer VMBus channel.\n",
                        puVar8,piVar9);
        }
      }
    }
    else {
      local_40 = 0;
      local_48 = *(longlong **)(*(longlong *)(this + 0x20) + 0x10);
      iVar3 = (**(code **)(*local_48 + 0x50))();
      if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x228,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",iVar3);
      }
      local_58 = &local_48;
      local_50 = 1;
      iVar3 = (**(code **)(*local_48 + 0x60))(local_48,&local_40,&local_30);
      if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x22f,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",iVar3);
      }
      local_50 = 0;
      uVar1 = VmlIsDebugTraceEnabled(0xc100);
      if ((int)CONCAT71(extraout_var_01,uVar1) != 0) {
        VmlDebugTrace(0xc100,
                      L"[ICVdevDeviceBase::PowerOnRestore] Reading state info from repository, bytes=%Iu\n"
                      ,local_30,piVar9);
      }
      piVar9 = (int *)(local_30 & 0xffffffff);
      uVar6 = local_40;
      iVar3 = (**(code **)(*(longlong *)param_1 + 0xa8))(param_1,L"VMBusStateInfo");
      if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x23e,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",iVar3);
      }
      cVar2 = (**(code **)(*local_48 + 0x38))();
      if ((cVar2 == '\0') || (cVar2 = (**(code **)(*local_48 + 0x30))(), cVar2 == '\0')) {
        uVar1 = VmlIsDebugTraceEnabled(0x4100);
        if ((int)CONCAT71(extraout_var_05,uVar1) != 0) {
          VmlDebugTrace(0x4100,
                        L"[ICVdevDeviceBase::PowerOnRestore] Unable to offer VMBus channel and restore VMBus state.\n"
                        ,uVar6,piVar9);
        }
        lVar5 = wil::verify_hresult<long>(-0x7fffbffb);
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x245,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",lVar5);
      }
    }
    if (this[0x58] != (ICVdevDeviceBase)0x0) {
      ICLaunch(*(IC **)(this + 0x20),(void **)(this + 0x28));
    }
  }
  this[0x5c] = (ICVdevDeviceBase)0x1;
  if (param_1 != (IVirtualDeviceRepository *)0x0) {
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
  }
  if (((int)uVar4 < 0) &&
     (uVar1 = VmlIsDebugTraceEnabled(0x4100), (int)CONCAT71(extraout_var_04,uVar1) != 0)) {
    VmlDebugTrace(0x4100,
                  L"[ICVdevDeviceBase::PowerOnRestore] Failed to restore state information: 0x%X\n",
                  (ulonglong)uVar4,piVar9);
  }
  return uVar4;
}

