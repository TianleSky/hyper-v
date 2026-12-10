
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: static unsigned int __cdecl ICEndpoint::DispatchThreadFunc(void * __ptr64) */

uint __cdecl ICEndpoint::DispatchThreadFunc(void *param_1)

{
  char cVar1;
  uchar *puVar2;
  void *unaff_retaddr;
  undefined1 auStackY_68 [32];
  uint local_28 [2];
  uchar *local_20;
  ulonglong local_18;
  
  local_18 = __security_cookie ^ (ulonglong)auStackY_68;
  puVar2 = operator_new__(0x3400,&std::nothrow);
  local_20 = puVar2;
  if (puVar2 == (uchar *)0x0) {
    wil::details::in1diag3::
    Log_IfNullAllocMsg<std::unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_>,0>
              (unaff_retaddr,0x53b,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
               (unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_> *)&local_20,
               "Failed to allocate message buffer");
  }
  else {
    while( true ) {
      local_28[0] = 0;
      cVar1 = (**(code **)(**(longlong **)((longlong)param_1 + 0x88) + 0x48))
                        (*(longlong **)((longlong)param_1 + 0x88),puVar2,0x3400,local_28);
      if (cVar1 == '\0') break;
      if (local_28[0] != 0) {
        DispatchBuffer(param_1,puVar2,local_28[0]);
      }
    }
    SetEvent(*(HANDLE *)((longlong)param_1 + 0xa0));
    operator_delete__(puVar2);
  }
  return 0;
}

