// ===== NotifyUnprepared @ 180011468 (NotifyUnprepared) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: void __cdecl Vml::VmSharableObject::NotifyUnprepared(void) __ptr64 */

void __thiscall Vml::VmSharableObject::NotifyUnprepared(VmSharableObject *this)

{
  longlong *plVar1;
  code *pcVar2;
  BOOL BVar3;
  HANDLE hEvent;
  HANDLE pvVar4;
  type_info *in_RDX;
  bool bVar5;
  void *unaff_retaddr;
  VmSharableObject *local_res8;
  
  hEvent = *(HANDLE *)(this + 0x40);
  do {
    if (hEvent != (HANDLE)0x0) {
      BVar3 = SetEvent(hEvent);
      if (BVar3 == 0) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_FailFast_Unexpected
                  (unaff_retaddr,0x16e8,"onecore\\vm\\common\\vml\\VmSharableObject.h");
      }
      break;
    }
    LOCK();
    pvVar4 = *(HANDLE *)(this + 0x40);
    bVar5 = pvVar4 == (HANDLE)0x0;
    if (bVar5) {
      *(longlong *)(this + 0x40) = -1;
      pvVar4 = hEvent;
    }
    UNLOCK();
    hEvent = pvVar4;
  } while (!bVar5);
  if (*(longlong *)(this + 0x48) != 0) {
    plVar1 = *(longlong **)(this + 0x48);
    pcVar2 = *(code **)(*plVar1 + 0x38);
    local_res8 = this;
    AddWeakUserInternal(this,in_RDX);
    (*pcVar2)(plVar1,&local_res8);
    if (local_res8 != (VmSharableObject *)0x0) {
      DecrementWeakUserCount(local_res8);
    }
  }
  return;
}

