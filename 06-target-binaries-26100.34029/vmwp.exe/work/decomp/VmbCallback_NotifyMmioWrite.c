////////// NotifyMmioWrite  full-scope: VmbCallback @ 140030000 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual void __cdecl VmbCallback::NotifyMmioWrite(void * __ptr64,unsigned
   __int64,unsigned __int64,void * __ptr64) __ptr64 */

void __thiscall
VmbCallback::NotifyMmioWrite
          (VmbCallback *this,void *param_1,__uint64 param_2,__uint64 param_3,void *param_4)

{
  if (*(code **)((longlong)param_1 + 0x38) != (code *)0x0) {
    (**(code **)((longlong)param_1 + 0x38))
              (*(undefined8 *)((longlong)param_1 + 0x10),
               *(ulonglong *)((longlong)param_1 + 0x28) >> 0xc,
               param_2 - *(ulonglong *)((longlong)param_1 + 0x28),param_3,param_4);
  }
  return;
}

