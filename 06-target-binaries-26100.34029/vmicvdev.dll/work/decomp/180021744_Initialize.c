
/* public: bool __cdecl ICEndpoint::Initialize(unsigned short,struct _IC_VERSION * __ptr64) __ptr64
    */

bool __thiscall ICEndpoint::Initialize(ICEndpoint *this,ushort param_1,_IC_VERSION *param_2)

{
  undefined1 auVar1 [16];
  HANDLE pvVar2;
  __uint64 _Var3;
  void *_Dst;
  
  InitializeCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
  InitializeCriticalSection((LPCRITICAL_SECTION)(this + 0xd0));
  pvVar2 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,1,(LPCWSTR)0x0);
  *(HANDLE *)(this + 0xa0) = pvVar2;
  if (pvVar2 != (HANDLE)0x0) {
    auVar1._8_8_ = 0;
    auVar1._0_8_ = CONCAT62(0,param_1);
    _Var3 = SUB168(ZEXT816(4) * auVar1,0);
    if (SUB168(ZEXT816(4) * auVar1,8) != 0) {
      _Var3 = 0xffffffffffffffff;
    }
    _Dst = operator_new__(_Var3,&std::nothrow);
    *(void **)(this + 0x100) = _Dst;
    if (_Dst != (void *)0x0) {
      memcpy(_Dst,param_2,CONCAT62(0,param_1) * 4);
      *(ushort *)(this + 0xf8) = param_1;
      return true;
    }
  }
  return false;
}

