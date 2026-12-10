////////// NotifyMmioRead  full-scope: VmbCallback @ 14003d2e0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual void __cdecl VmbCallback::NotifyMmioRead(void * __ptr64,unsigned __int64,unsigned
   __int64,void * __ptr64) __ptr64 */

void __thiscall
VmbCallback::NotifyMmioRead
          (VmbCallback *this,void *param_1,__uint64 param_2,__uint64 param_3,void *param_4)

{
  if (*(code **)((longlong)param_1 + 0x30) != (code *)0x0) {
    (**(code **)((longlong)param_1 + 0x30))
              (*(undefined8 *)((longlong)param_1 + 0x10),
               *(ulonglong *)((longlong)param_1 + 0x28) >> 0xc,
               param_2 - *(ulonglong *)((longlong)param_1 + 0x28),param_3,param_4);
  }
  return;
}

