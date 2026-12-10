// ===== PersistState @ 180011800 (PersistState) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl VTpmDevice::PersistState(unsigned char * __ptr64,unsigned long)
   __ptr64 */

long __thiscall VTpmDevice::PersistState(VTpmDevice *this,uchar *param_1,ulong param_2)

{
  longlong *plVar1;
  int iVar2;
  
  plVar1 = *(longlong **)(this + 0xf8);
  if (plVar1 != (longlong *)0x0) {
    __castguard_check_failure_fastfail(*plVar1);
  }
  iVar2 = (**(code **)(*plVar1 + 0xe0))(plVar1,param_1,param_2);
  if (-1 < iVar2) {
    *(undefined4 *)(this + 0x278) = 1;
  }
  return iVar2;
}

