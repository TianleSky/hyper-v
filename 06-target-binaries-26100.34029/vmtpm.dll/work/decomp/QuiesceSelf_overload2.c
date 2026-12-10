// ===== QuiesceSelf_overload2 @ 180014a88 (QuiesceSelf) =====

/* protected: virtual void __cdecl Vml::VmComSingletonObject<class Vml::VmComClassObject<class
   VTpmDevice> >::QuiesceSelf(void) __ptr64 */

void __thiscall
Vml::VmComSingletonObject<Vml::VmComClassObject<VTpmDevice>_>::QuiesceSelf
          (VmComSingletonObject<Vml::VmComClassObject<VTpmDevice>_> *this)

{
  longlong lVar1;
  void *unaff_retaddr;
  
  lVar1 = (longlong)*(int *)(*(longlong *)(this + -0x10) + 4);
  if (*(longlong *)(this + lVar1 + -8) != 0) {
    if ((*(uint *)(this + lVar1) >> 0x1e & 1) != 0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_FailFast_Unexpected
                (unaff_retaddr,0x1688,"onecore\\vm\\common\\vml\\VmSharableObject.h");
    }
    if ((*(longlong *)(*(longlong *)(this + lVar1 + -8) + 8) != 0) &&
       ((*(uint *)(*(longlong *)(this + lVar1 + -8) + 0x10) >> 0x1e & 1) != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_FailFast_Unexpected
                (unaff_retaddr,0x168d,"onecore\\vm\\common\\vml\\VmSharableObject.h");
    }
  }
  return;
}

