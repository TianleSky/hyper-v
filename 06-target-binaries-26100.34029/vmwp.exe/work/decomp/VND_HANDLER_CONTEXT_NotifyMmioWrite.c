////////// NotifyMmioWrite  full-scope: VND_HANDLER_CONTEXT @ 14002d530 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual void __cdecl VND_HANDLER_CONTEXT::NotifyMmioWrite(void * __ptr64,unsigned
   __int64,unsigned __int64,void * __ptr64) __ptr64 */

void __thiscall
VND_HANDLER_CONTEXT::NotifyMmioWrite
          (VND_HANDLER_CONTEXT *this,void *param_1,__uint64 param_2,__uint64 param_3,void *param_4)

{
  bool bVar1;
  
  if (((*(int *)(this + 8) != 0) || (**(char **)(this + 0x60) == '\0')) ||
     (bVar1 = MmioWriteCheckDoorbell(this + -0x60,param_2,param_3,param_4), !bVar1)) {
    (**(code **)(**(longlong **)(this + 0x20) + 0x28))
              (*(longlong **)(this + 0x20),param_1,param_2,param_3,param_4);
  }
  return;
}

