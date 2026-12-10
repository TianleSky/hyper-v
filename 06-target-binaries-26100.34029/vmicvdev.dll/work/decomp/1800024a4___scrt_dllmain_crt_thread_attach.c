
undefined1 __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  
  cVar1 = __acrt_uninitialize_critical();
  if (cVar1 != '\0') {
    cVar1 = __acrt_uninitialize_critical();
    if (cVar1 != '\0') {
      return 1;
    }
    __acrt_uninitialize_critical();
  }
  return 0;
}

