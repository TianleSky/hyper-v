// ===== PowerOff @ 180011960 (PowerOff) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl VTpmDevice::PowerOff(enum VDEVStateFlags) __ptr64 */

long __thiscall VTpmDevice::PowerOff(VTpmDevice *this,VDEVStateFlags param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  longlong *plVar1;
  uchar uVar2;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  
  uVar2 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    param_1 = 0x80022b08;
    VmlDebugTrace(0xc163,L"VTpmDevice::PowerOff",in_R8,in_R9);
  }
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0x88);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
  *(undefined4 *)(this + 0xb0) = 4;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  if (*(longlong **)(this + 0x118) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0x118) + 0x18))();
    plVar1 = *(longlong **)(this + 0x118);
    *(undefined8 *)(this + 0x118) = 0;
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x10))();
    }
  }
  if (*(longlong **)(this + 0x120) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0x120) + 0x18))();
    plVar1 = *(longlong **)(this + 0x120);
    *(undefined8 *)(this + 0x120) = 0;
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x10))();
    }
  }
  CleanupDeviceState(this + -0x18,param_1);
  return 0;
}

