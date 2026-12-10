
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* class Microsoft::WRL::ComPtr<class Marshal::Details::UTF16StringWriter> __cdecl
   wil::MakeOrThrow<class Marshal::Details::UTF16StringWriter>(void) */

void __cdecl wil::MakeOrThrow<Marshal::Details::UTF16StringWriter>(void)

{
  undefined8 *puVar1;
  longlong *in_RCX;
  void *unaff_retaddr;
  
  *in_RCX = 0;
  puVar1 = operator_new(0x30,&std::nothrow);
  if (puVar1 != (undefined8 *)0x0) {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<6>,ISequentialStream>::
              vftable;
    if (Microsoft::WRL::Details::ModuleBase::module_ != (ModuleBase *)0x0) {
      (**(code **)(*(longlong *)Microsoft::WRL::Details::ModuleBase::module_ + 8))();
    }
    *puVar1 = Marshal::Details::UTF16StringWriter::vftable;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 7;
    *(undefined2 *)(puVar1 + 2) = 0;
    if ((longlong *)*in_RCX != (longlong *)0x0) {
      (**(code **)(*(longlong *)*in_RCX + 0x10))();
    }
    *in_RCX = (longlong)puVar1;
  }
  if (*in_RCX != 0) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  details::in1diag3::_Throw_NullAlloc
            (unaff_retaddr,0x3f,"onecore\\internal\\sdk\\inc\\wil\\opensource\\wil\\wrl.h");
}

