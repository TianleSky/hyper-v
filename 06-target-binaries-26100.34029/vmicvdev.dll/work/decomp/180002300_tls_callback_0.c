
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */

void tls_callback_0(undefined8 param_1,int param_2)

{
  longlong lVar1;
  undefined **ppuVar2;
  
  if ((param_2 == 2) &&
     (lVar1 = *(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8),
     *(char *)(lVar1 + 0x10) != '\x01')) {
    *(undefined1 *)(lVar1 + 0x10) = 1;
    for (ppuVar2 = &PTR_tls_TraceContext___18002e678; ppuVar2 != (undefined **)&DAT_18002e680;
        ppuVar2 = ppuVar2 + 1) {
      if ((code *)*ppuVar2 != (code *)0x0) {
        (*(code *)*ppuVar2)();
      }
    }
  }
  return;
}

