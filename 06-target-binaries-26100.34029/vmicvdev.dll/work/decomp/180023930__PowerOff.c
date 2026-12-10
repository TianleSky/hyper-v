
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: __cdecl IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::~PowerOff(void) __ptr64 */

void __thiscall IcCore::Diagnostics::VmIcCoreTraceProvider::PowerOff::~PowerOff(PowerOff *this)

{
  int *piVar1;
  void *pvVar2;
  bool bVar3;
  int iVar4;
  undefined1 auStack_e8 [32];
  PSRWLOCK local_c8;
  FailureInfo local_b8 [160];
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStack_e8;
  *(undefined ***)this = vftable;
  bVar3 = true;
  if (*(longlong *)(this + 0x118) != 0) {
    local_c8 = (PSRWLOCK)0x0;
    wil::
    ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
    ::LockExclusive((ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
                     *)this);
    piVar1 = *(int **)(this + 0x118);
    if (((piVar1 == (int *)0x0) || (*piVar1 != 1)) && (bVar3 = false, piVar1 != (int *)0x0)) {
      LOCK();
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if ((iVar4 == 1) && (pvVar2 = *(void **)(this + 0x118), pvVar2 != (void *)0x0)) {
        wil::
        ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
        ::
        ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
        ::
        ~ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
                  ((ActivityData<IcCore::Diagnostics::VmIcCoreTraceProvider,_TlgReflectorTag_Param0IsProviderType>
                    *)((longlong)pvVar2 + 8));
        operator_delete__(pvVar2);
      }
      *(undefined8 *)(this + 0x118) = 0;
    }
    if (local_c8 != (PSRWLOCK)0x0) {
      ReleaseSRWLockExclusive(local_c8);
    }
    if (!bVar3) goto LAB_180023a2d;
  }
  piVar1 = *(int **)(this + 0x110);
  if (*piVar1 == 1) {
    iVar4 = -0x7ff8fdc2;
    if (piVar1[0x16] < 0) {
      iVar4 = piVar1[0x16];
    }
    if (piVar1[0x3e] < 1) {
      memset(local_b8,0,0x98);
                    /* WARNING: Subroutine does not return */
      wil::details::WilFailFast(local_b8);
    }
    if (-1 < piVar1[0x12]) {
      piVar1[0x12] = iVar4;
    }
    piVar1[0x3e] = piVar1[0x3e] + -1;
    (**(code **)(*(longlong *)this + 8))(this);
  }
LAB_180023a2d:
  wil::
  ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
  ::
  ~ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
            ((ActivityBase<IcCore::Diagnostics::VmIcCoreTraceProvider,0,1,4,0,_TlgReflectorTag_Param0IsProviderType>
              *)this);
  return;
}

