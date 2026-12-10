////////// NotifyIoPortRead  full-scope: VmbCallback @ 140039fd0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual unsigned int __cdecl VmbCallback::NotifyIoPortRead(void * __ptr64,unsigned
   short,unsigned short) __ptr64 */

uint __thiscall
VmbCallback::NotifyIoPortRead(VmbCallback *this,void *param_1,ushort param_2,ushort param_3)

{
  uint uVar1;
  
  if (*(code **)((longlong)param_1 + 0x28) != (code *)0x0) {
    uVar1 = (**(code **)((longlong)param_1 + 0x28))
                      (*(undefined8 *)((longlong)param_1 + 0x10),param_2,param_3);
    return uVar1;
  }
  return 0xffffffff;
}

