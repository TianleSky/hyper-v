
undefined8 FUN_fffff80000338bcc(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  longlong lVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined8 local_res20;
  
  pvVar3 = ExceptionList;
  lVar1 = *(longlong *)((longlong)ExceptionList + 0x2e940);
  if ((((lVar1 == 0) || (*(char *)(lVar1 + 0x38) == '\0')) || ((*(byte *)(lVar1 + 0x3b) & 1) != 0))
     || (*(char *)(lVar1 + 0x3a) != '\0')) {
    local_res20 = 8;
  }
  else {
    *(undefined1 *)(lVar1 + 0x3a) = 1;
    LOCK();
    UNLOCK();
    plVar2 = *(longlong **)(*(longlong *)((longlong)pvVar3 + 0x2e940) + 0x10);
    if (*plVar2 != 0) {
      FUN_fffff800003395e0(pvVar3);
    }
    local_res20 = FUN_fffff80000394840(plVar2,param_1,param_2,param_3);
    *(undefined1 *)(*(longlong *)((longlong)pvVar3 + 0x2e940) + 0x3a) = 0;
  }
  return local_res20;
}

