////////// MmioWriteCheckDoorbell  full-scope: VND_HANDLER_CONTEXT @ 140210c3c //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: bool __cdecl VND_HANDLER_CONTEXT::MmioWriteCheckDoorbell(unsigned __int64,unsigned
   __int64,void * __ptr64) __ptr64 */

bool __thiscall
VND_HANDLER_CONTEXT::MmioWriteCheckDoorbell
          (VND_HANDLER_CONTEXT *this,__uint64 param_1,__uint64 param_2,void *param_3)

{
  longlong lVar1;
  ushort uVar2;
  int iVar3;
  undefined8 *puVar4;
  bool bVar5;
  bool bVar6;
  undefined1 auStack_48 [32];
  _RTL_SRWLOCK local_28;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStack_48;
  bVar5 = false;
  local_28.Ptr = (PVOID)0x0;
  wil::AcquireSRWLockShared(&local_28);
  lVar1 = *(longlong *)(this + 0xc0);
  puVar4 = *(undefined8 **)(lVar1 + 0x10);
  do {
    bVar6 = bVar5;
    if (puVar4 == (undefined8 *)(lVar1 + 0x10)) {
LAB_140210d01:
      wil::details::
      unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockShared(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
      ::
      ~unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockShared(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                ((unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockShared(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                  *)&local_28);
      return bVar6;
    }
    if (param_1 <= (ulonglong)puVar4[3]) {
      if (puVar4[3] == param_1) {
        if ((*(byte *)(puVar4 + 2) & 7) == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1 << ((*(byte *)(puVar4 + 2) & 7) - 1 & 0x1f);
        }
        if ((ulonglong)uVar2 != 0) {
          if (uVar2 != param_2) goto LAB_140210d01;
          if (-1 < *(int *)(puVar4 + 2)) {
            iVar3 = memcmp(param_3,puVar4 + 6,param_2);
            if (iVar3 != 0) {
              bVar6 = false;
              if (iVar3 < 1) goto LAB_140210ce9;
              goto LAB_140210d01;
            }
          }
        }
        bVar6 = true;
        SetEvent((HANDLE)puVar4[4]);
      }
      goto LAB_140210d01;
    }
LAB_140210ce9:
    puVar4 = (undefined8 *)*puVar4;
  } while( true );
}

