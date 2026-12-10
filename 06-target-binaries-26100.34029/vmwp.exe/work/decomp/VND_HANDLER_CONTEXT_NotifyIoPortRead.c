////////// NotifyIoPortRead  full-scope: VND_HANDLER_CONTEXT @ 14003cbb0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual unsigned int __cdecl VND_HANDLER_CONTEXT::NotifyIoPortRead(void *
   __ptr64,unsigned short,unsigned short) __ptr64 */

uint __thiscall
VND_HANDLER_CONTEXT::NotifyIoPortRead
          (VND_HANDLER_CONTEXT *this,void *param_1,ushort param_2,ushort param_3)

{
  uint uVar1;
  
  uVar1 = (**(code **)(**(longlong **)(this + 0x28) + 0x10))();
  return uVar1;
}

