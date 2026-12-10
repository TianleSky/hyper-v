////////// NotifyIoPortWrite  full-scope: VmbCallback @ 14002ffa0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual void __cdecl VmbCallback::NotifyIoPortWrite(void * __ptr64,unsigned
   short,unsigned short,unsigned int) __ptr64 */

void __thiscall
VmbCallback::NotifyIoPortWrite
          (VmbCallback *this,void *param_1,ushort param_2,ushort param_3,uint param_4)

{
  if (*(code **)((longlong)param_1 + 0x30) != (code *)0x0) {
    (**(code **)((longlong)param_1 + 0x30))
              (*(undefined8 *)((longlong)param_1 + 0x10),param_2,param_3,param_4);
  }
  return;
}

