// ===== UnmapSharedMemory @ 180013f5c (UnmapSharedMemory) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: void __cdecl VTpmDevice::UnmapSharedMemory(int) __ptr64 */

void __thiscall VTpmDevice::UnmapSharedMemory(VTpmDevice *this,int param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  longlong *plVar1;
  longlong lVar2;
  VTpmDevice *pVVar3;
  undefined1 auStack_48 [32];
  undefined **local_28;
  LPCRITICAL_SECTION p_Stack_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_48;
  local_28 = Vml::VmAutoLock::vftable;
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0xa0);
  p_Stack_20 = lpCriticalSection;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  if (*(longlong **)(this + 0x148) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0x148) + 0x18))();
    plVar1 = *(longlong **)(this + 0x148);
    *(undefined8 *)(this + 0x148) = 0;
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x10))();
    }
  }
  plVar1 = *(longlong **)(this + 0x150);
  *(undefined8 *)(this + 0x150) = 0;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x10))();
  }
  *(undefined8 *)(this + 0x158) = 0;
  plVar1 = *(longlong **)(this + 0x160);
  *(undefined8 *)(this + 0x160) = 0;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x10))();
  }
  *(undefined8 *)(this + 0x168) = 0;
  pVVar3 = this + 0x170;
  for (lVar2 = 0x30; lVar2 != 0; lVar2 = lVar2 + -1) {
    *pVVar3 = (VTpmDevice)0x0;
    pVVar3 = pVVar3 + 1;
  }
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return;
}

