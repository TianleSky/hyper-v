// ===== MapSharedMemory @ 180013810 (MapSharedMemory) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl VTpmDevice::MapSharedMemory(unsigned __int64) __ptr64 */

long __thiscall VTpmDevice::MapSharedMemory(VTpmDevice *this,__uint64 param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  longlong *plVar1;
  uchar uVar2;
  uint uVar3;
  undefined7 extraout_var;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  undefined1 auStack_88 [32];
  wchar_t *local_68;
  VTpmDevice *local_60;
  VTpmDevice *local_58;
  undefined **local_48;
  LPCRITICAL_SECTION p_Stack_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_88;
  uVar3 = 0;
  local_48 = Vml::VmAutoLock::vftable;
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0xa0);
  p_Stack_40 = lpCriticalSection;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  if (*(longlong *)(this + 0x158) != 0) {
    *(undefined4 *)(this + 0x128) = 1;
    goto LAB_180013a0e;
  }
  lVar5 = param_1 + 0x1000;
  *(undefined4 *)(this + 0x188) = 0x1000;
  *(__uint64 *)(this + 0x18c) = param_1;
  *(undefined4 *)(this + 0x194) = 0x1000;
  *(longlong *)(this + 0x198) = lVar5;
  if (*(longlong *)(this + 0x148) == 0) {
    plVar1 = *(longlong **)(this + 0x100);
    if (plVar1 != (longlong *)0x0) {
      __castguard_check_failure_fastfail(*plVar1);
    }
    uVar7 = -(ulonglong)(this != (VTpmDevice *)0x0) & (ulonglong)(this + 0x118);
    local_68 = (wchar_t *)((ulonglong)local_68 & 0xffffffff00000000);
    iVar4 = 0xfed40;
    local_60 = this + 0x148;
    uVar3 = (**(code **)(*plVar1 + 0x18))(plVar1,0xfed40,1);
    uVar6 = (ulonglong)uVar3;
    if (-1 < (int)uVar3) goto LAB_180013936;
  }
  else {
LAB_180013936:
    plVar1 = *(longlong **)(this + 0x108);
    if (plVar1 != (longlong *)0x0) {
      __castguard_check_failure_fastfail(*plVar1);
    }
    local_58 = this + 0x150;
    local_68 = L"VTpm";
    uVar7 = 0;
    local_60 = this + 0x158;
    uVar3 = (**(code **)(*plVar1 + 0x28))(plVar1,param_1,0x1000);
    iVar4 = (int)param_1;
    uVar6 = (ulonglong)uVar3;
    if (-1 < (int)uVar3) {
      plVar1 = *(longlong **)(this + 0x108);
      if (plVar1 != (longlong *)0x0) {
        __castguard_check_failure_fastfail(*plVar1);
      }
      local_58 = this + 0x160;
      local_60 = this + 0x168;
      local_68 = L"VTpm";
      uVar7 = 1;
      uVar3 = (**(code **)(*plVar1 + 0x28))(plVar1,lVar5,0x1000);
      iVar4 = (int)lVar5;
      uVar6 = (ulonglong)uVar3;
      if (-1 < (int)uVar3) goto LAB_180013a0e;
    }
  }
  uVar3 = (uint)uVar6;
  uVar2 = VmlIsDebugTraceEnabled(0x4163);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    iVar4 = -0x7ffdbf10;
    VmlDebugTrace(0x4163,L"VTpmDevice::MapSharedMemory failed (0x%x).",uVar6,uVar7);
  }
  UnmapSharedMemory(this,iVar4);
LAB_180013a0e:
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return uVar3;
}

