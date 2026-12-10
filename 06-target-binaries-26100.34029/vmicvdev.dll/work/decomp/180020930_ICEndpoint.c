
/* public: __cdecl ICEndpoint::ICEndpoint(class ICTransport * __ptr64) __ptr64 */

ICEndpoint * __thiscall ICEndpoint::ICEndpoint(ICEndpoint *this,ICTransport *param_1)

{
  void *pvVar1;
  
  *this = (ICEndpoint)0x0;
  *(undefined8 *)(this + 0x30) = 0;
  *(undefined8 *)(this + 0x38) = 0;
  pvVar1 = operator_new(0x30);
  *(void **)pvVar1 = pvVar1;
  *(void **)((longlong)pvVar1 + 8) = pvVar1;
  *(void **)((longlong)pvVar1 + 0x10) = pvVar1;
  *(undefined2 *)((longlong)pvVar1 + 0x18) = 0x101;
  *(void **)(this + 0x30) = pvVar1;
  InitializeCriticalSection((LPCRITICAL_SECTION)(this + 8));
  *(undefined4 *)(this + 0x108) = 0;
  *(undefined4 *)(this + 0x10c) = 0;
  *(ICTransport **)(this + 0x88) = param_1;
  *(undefined8 *)(this + 0x90) = 0;
  *(undefined4 *)(this + 0x98) = 0;
  *(undefined8 *)(this + 0xa0) = 0;
  *(undefined2 *)(this + 0xf8) = 0;
  *(undefined8 *)(this + 0x100) = 0;
  memset(this + 0x40,0,0x48);
  return this;
}

