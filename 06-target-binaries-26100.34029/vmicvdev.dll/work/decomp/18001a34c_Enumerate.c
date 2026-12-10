
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: long __cdecl ICKvpExchangeParent::Enumerate(enum _IC_KVP_EXCHANGE_POOL,unsigned
   int,bool,bool,unsigned short * __ptr64,unsigned int & __ptr64,unsigned int & __ptr64,void *
   __ptr64,unsigned int & __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeParent::Enumerate
          (ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1,uint param_2,bool param_3,
          bool param_4,ushort *param_5,uint *param_6,uint *param_7,void *param_8,uint *param_9)

{
  uint uVar1;
  long lVar2;
  
  if (param_4) {
    lVar2 = EnumerateUsingHypervisor
                      (this,param_1,param_2,param_3,param_5,param_6,param_7,param_8,param_9);
  }
  else {
    uVar1 = (**(code **)(*(longlong *)this + 0x40))();
    if (uVar1 < 2) {
      lVar2 = EnumerateUsingChild(this,param_1,param_2,param_3,param_5,param_6,param_7,param_8,
                                  param_9);
    }
    else {
      lVar2 = -0x7ff8fefd;
    }
  }
  return lVar2;
}

