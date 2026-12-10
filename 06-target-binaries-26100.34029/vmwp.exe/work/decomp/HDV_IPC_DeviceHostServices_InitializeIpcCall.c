////////// InitializeIpcCall  full-scope: HDV::IPC::DeviceHostServices @ 14002f340 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl HDV::IPC::DeviceHostServices::InitializeIpcCall(unsigned
   __int64,unsigned int,struct IVmDeviceHostCall * __ptr64 * __ptr64) __ptr64 */

long __thiscall
HDV::IPC::DeviceHostServices::InitializeIpcCall
          (DeviceHostServices *this,__uint64 param_1,uint param_2,IVmDeviceHostCall **param_3)

{
  DeviceHostServices *SRWLock;
  VmbComTimer *this_00;
  VmbComTimer *this_01;
  VmbComMappedSection *this_02;
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  void *unaff_retaddr;
  undefined1 auStack_68 [32];
  IVmDeviceHostCall **local_48;
  DeviceHostServices *local_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_68;
  local_48 = param_3;
  if (*(longlong *)(this + 0x68) == 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x11e,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp",-0x7ff8ffeb)
    ;
  }
  SRWLock = this + 0x48;
  AcquireSRWLockExclusive((PSRWLOCK)SRWLock);
  plVar3 = *(longlong **)(this + 0x50);
  while( true ) {
    local_40 = SRWLock;
    if (plVar3 == *(longlong **)(this + 0x58)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x12e,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp",
                 -0x7fff0001);
    }
    this_01 = (VmbComTimer *)*plVar3;
    if (this_01[0x40] == (VmbComTimer)0x0) break;
    plVar3 = plVar3 + 1;
  }
  this_01[0x40] = (VmbComTimer)0x1;
  this_02 = *(VmbComMappedSection **)(this_01 + 0x38);
  this_00 = (VmbComTimer *)(this + -0x20);
  *(VmbComTimer **)(this_01 + 0x38) = this_00;
  if (this_00 != (VmbComTimer *)0x0) {
    plVar1 = *(longlong **)(this + -0x10);
    if (plVar1 == (longlong *)0x0) {
      VmbComTimer::InnerAddRef(this_00);
    }
    else {
      (**(code **)(*plVar1 + 8))(plVar1);
    }
  }
  if (this_02 != (VmbComMappedSection *)0x0) {
    if (*(longlong **)(this_02 + 0x10) == (longlong *)0x0) {
      VmbComMappedSection::InnerRelease(this_02);
    }
    else {
      (**(code **)(**(longlong **)(this_02 + 0x10) + 0x10))();
    }
  }
  if (*(longlong **)(this_01 + 0x10) == (longlong *)0x0) {
    VmbComTimer::InnerAddRef(this_01);
  }
  else {
    (**(code **)(**(longlong **)(this_01 + 0x10) + 8))();
  }
  lVar2 = *plVar3;
  *(__uint64 *)(*(longlong *)(lVar2 + 0x20) + 0x10) = param_1;
  *(uint *)(*(longlong *)(lVar2 + 0x20) + 0x18) = param_2;
  *local_48 = (IVmDeviceHostCall *)(-(ulonglong)(*plVar3 != 0) & *plVar3 + 0x18U);
  if (SRWLock != (DeviceHostServices *)0x0) {
    ReleaseSRWLockExclusive((PSRWLOCK)SRWLock);
  }
  return 0;
}

