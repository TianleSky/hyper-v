
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl ICVdevDeviceBase::PowerOnCold(enum VDEVStateFlags) __ptr64 */

long __thiscall ICVdevDeviceBase::PowerOnCold(ICVdevDeviceBase *this,VDEVStateFlags param_1)

{
  longlong *plVar1;
  uchar uVar2;
  char cVar3;
  long lVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  uVar2 = VmlIsDebugTraceEnabled(0xc100);
  if ((int)CONCAT71(extraout_var,uVar2) != 0) {
    VmlDebugTrace(0xc100,L"[ICVdevDeviceBase::PowerOnCold] Enter\n",in_R8,in_R9);
  }
  if (((this[0x58] != (ICVdevDeviceBase)0x0) && (*(longlong *)(this + 0x20) != 0)) &&
     (plVar1 = *(longlong **)(*(longlong *)(this + 0x20) + 0x10), plVar1 != (longlong *)0x0)) {
    cVar3 = (**(code **)(*plVar1 + 0x38))();
    if (cVar3 == '\0') {
      uVar2 = VmlIsDebugTraceEnabled(0x4100);
      if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
        VmlDebugTrace(0x4100,L"[ICVdevDeviceBase::PowerOnCold] Failed to offer VMBus channel.\n",
                      in_R8,in_R9);
      }
      lVar4 = wil::verify_hresult<long>(-0x7fffbffb);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x1a4,"onecore\\vm\\ic\\vdev\\common\\icvdevdevice.cpp",lVar4);
    }
    ICLaunch(*(IC **)(this + 0x20),(void **)(this + 0x28));
  }
  this[0x5c] = (ICVdevDeviceBase)0x1;
  return 0;
}

