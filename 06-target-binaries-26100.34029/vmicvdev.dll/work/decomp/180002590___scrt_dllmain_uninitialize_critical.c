
void __scrt_dllmain_uninitialize_critical(void)

{
  __acrt_uninitialize_critical();
  __acrt_uninitialize_critical();
  return;
}

