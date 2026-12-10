////////// OnAddRefBounce @ 18001b980 (size=57) //////////

/* protected: virtual unsigned long __cdecl Vml::VmComObject::OnAddRefBounce(void) __ptr64 */

ulong __thiscall Vml::VmComObject::OnAddRefBounce(VmComObject *this)

{
  uchar uVar1;
  undefined3 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  void *unaff_retaddr;
  
  uVar1 = VmlIsDebugTraceEnabled(3);
  if (CONCAT31(extraout_var,uVar1) != 0) {
    VmlDebugTrace(3,L"Reference count on COM object bounced!\n",in_R8,in_R9);
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_FailFast_Unexpected
            (unaff_retaddr,0x192d,"onecore\\vm\\common\\vml\\VmCom.h");
}

