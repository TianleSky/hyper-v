////////// entry @ 180002a20 (size=61) //////////

void entry(VmDllModule<VmDynMemModule> *param_1,uint param_2,void *param_3)

{
  if (param_2 == 1) {
    __security_init_cookie();
  }
  dllmain_dispatch(param_1,param_2,param_3);
  return;
}

