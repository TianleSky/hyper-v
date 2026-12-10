// ===== QuiesceSelf_overload1 @ 180011ed0 (QuiesceSelf) =====

/* protected: virtual void __cdecl Vml::VmSharableObject::QuiesceSelf(void) __ptr64 */

void __thiscall Vml::VmSharableObject::QuiesceSelf(VmSharableObject *this)

{
  void *unaff_retaddr;
  
  if (*(longlong *)(this + 8) != 0) {
    if ((*(uint *)(this + 0x10) >> 0x1e & 1) != 0) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_FailFast_Unexpected
                (unaff_retaddr,0x1688,"onecore\\vm\\common\\vml\\VmSharableObject.h");
    }
    if ((*(longlong *)(*(longlong *)(this + 8) + 8) != 0) &&
       ((*(uint *)(*(longlong *)(this + 8) + 0x10) >> 0x1e & 1) != 0)) {
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_FailFast_Unexpected
                (unaff_retaddr,0x168d,"onecore\\vm\\common\\vml\\VmSharableObject.h");
    }
  }
  return;
}

