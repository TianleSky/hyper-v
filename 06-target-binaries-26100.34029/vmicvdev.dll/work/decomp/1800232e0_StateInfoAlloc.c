
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl ICTransport::StateInfoAlloc(unsigned __int64) __ptr64 */

long __thiscall ICTransport::StateInfoAlloc(ICTransport *this,__uint64 param_1)

{
  void *pvVar1;
  
  (**(code **)(*(longlong *)this + 0x58))();
  pvVar1 = operator_new__(param_1,&std::nothrow);
  *(void **)(this + 8) = pvVar1;
  *(ulonglong *)(this + 0x10) = -(ulonglong)(pvVar1 != (void *)0x0) & param_1;
  return ~-(uint)(pvVar1 != (void *)0x0) & 0x8007000e;
}

