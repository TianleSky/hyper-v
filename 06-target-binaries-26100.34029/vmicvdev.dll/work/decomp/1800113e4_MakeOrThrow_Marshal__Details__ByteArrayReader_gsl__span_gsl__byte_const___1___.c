
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* class Microsoft::WRL::ComPtr<class Marshal::Details::ByteArrayReader> __cdecl
   wil::MakeOrThrow<class Marshal::Details::ByteArrayReader,class gsl::span<enum gsl::byte const
   ,-1> >(class gsl::span<enum gsl::byte const ,-1> && __ptr64) */

span<gsl::byte_const_,_1> * __cdecl
wil::MakeOrThrow<Marshal::Details::ByteArrayReader,gsl::span<gsl::byte_const_,_1>_>
          (span<gsl::byte_const_,_1> *param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  undefined8 *in_RDX;
  void *unaff_retaddr;
  
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)param_1 = 0;
  puVar3 = operator_new(0x20,&std::nothrow);
  if (puVar3 != (undefined8 *)0x0) {
    uVar1 = *in_RDX;
    uVar2 = in_RDX[1];
    *(undefined4 *)((longlong)puVar3 + 0xc) = 1;
    *puVar3 = Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<6>,ISequentialStream>::
              vftable;
    if (Microsoft::WRL::Details::ModuleBase::module_ != (ModuleBase *)0x0) {
      (**(code **)(*(longlong *)Microsoft::WRL::Details::ModuleBase::module_ + 8))();
    }
    *puVar3 = Marshal::Details::ByteArrayReader::vftable;
    puVar3[2] = uVar1;
    puVar3[3] = uVar2;
    if (*(longlong **)param_1 != (longlong *)0x0) {
      (**(code **)(**(longlong **)param_1 + 0x10))();
    }
    *(undefined8 **)param_1 = puVar3;
  }
  if (*(longlong *)param_1 != 0) {
    return param_1;
  }
                    /* WARNING: Subroutine does not return */
  details::in1diag3::_Throw_NullAlloc
            (unaff_retaddr,0x3f,"onecore\\internal\\sdk\\inc\\wil\\opensource\\wil\\wrl.h");
}

