
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */

undefined8 dllmain_crt_process_attach(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined **ppuVar6;
  ulonglong uVar7;
  
  uVar4 = __scrt_initialize_crt(0);
  if ((char)uVar4 != '\0') {
    uVar4 = __scrt_acquire_startup_lock();
    bVar1 = true;
    if (__scrt_current_native_startup_state != 0) {
                    /* WARNING: Subroutine does not return */
      __scrt_fastfail(7);
    }
    __scrt_current_native_startup_state = 1;
    bVar2 = __scrt_dllmain_before_initialize_c();
    if (bVar2) {
      _RTC_Initialize();
      __scrt_initialize_type_info();
      __scrt_initialize_default_local_stdio_options();
      iVar3 = _initterm_e(&__xi_a,&__xi_z);
      if ((iVar3 == 0) && (uVar5 = __scrt_dllmain_after_initialize_c(), (char)uVar5 != '\0')) {
        _initterm(&__xc_a,&__xc_z);
        __scrt_current_native_startup_state = 2;
        bVar1 = false;
      }
    }
    __scrt_release_startup_lock((char)uVar4);
    if (!bVar1) {
      ppuVar6 = __scrt_get_dyn_tls_init_callback();
      if ((*ppuVar6 != (undefined *)0x0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)ppuVar6), (char)uVar7 != '\0')) {
        (*(code *)*ppuVar6)(param_1,2,param_2);
      }
      DAT_180048f90 = DAT_180048f90 + 1;
      return 1;
    }
  }
  return 0;
}

