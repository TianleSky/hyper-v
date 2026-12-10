////////// RegisterMsrHandler  scope: VirtualMotherboard @ 14021b7d8 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */
/* public: long __cdecl VirtualMotherboard::RegisterMsrHandler(unsigned int,long (__cdecl*)(void *
   __ptr64,unsigned int,unsigned int,unsigned __int64 * __ptr64),long (__cdecl*)(void *
   __ptr64,unsigned int,unsigned int,unsigned __int64),void * __ptr64,void (__cdecl*)(void *
   __ptr64),void * __ptr64 & __ptr64) __ptr64 */

long __thiscall
VirtualMotherboard::RegisterMsrHandler
          (VirtualMotherboard *this,uint param_1,_func_long_void_ptr_uint_uint___uint64_ptr *param_2
          ,_func_long_void_ptr_uint_uint___uint64 *param_3,void *param_4,
          _func_void_void_ptr *param_5,void **param_6)

{
  int iVar1;
  undefined8 *puVar2;
  undefined1 auStack_78 [32];
  undefined8 *local_58;
  undefined8 *local_48;
  int local_40 [2];
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_78;
  local_40[0] = 0;
  local_40[1] = 0;
  (**(code **)(**(longlong **)(this + 0xf8) + 0x50))
            (*(longlong **)(this + 0xf8),local_40,local_40 + 1);
  if (local_40[0] == 0) {
    *param_6 = (void *)0xffffffffffffffff;
    if ((param_2 == (_func_long_void_ptr_uint_uint___uint64_ptr *)0x0) ||
       (param_3 == (_func_long_void_ptr_uint_uint___uint64 *)0x0)) {
      iVar1 = -0x7ff8ffa9;
    }
    else {
      puVar2 = operator_new(0x40,&std::nothrow);
      if (puVar2 != (undefined8 *)0x0) {
        *(undefined4 *)(puVar2 + 1) = 0;
        *puVar2 = _MSR_CALLBACK_INFO::vftable;
        *(undefined4 *)(puVar2 + 1) = 5;
        if (puVar2 != (undefined8 *)0x0) {
          puVar2[3] = param_5;
          puVar2[2] = param_4;
          *(uint *)(puVar2 + 7) = param_1;
          puVar2[5] = param_2;
          puVar2[6] = param_3;
          local_48 = puVar2;
          Vml::VmSharableObject::IncrementUserCount
                    ((VmSharableObject *)(*(longlong *)(this + 200) + 8));
          local_58 = puVar2 + 4;
          iVar1 = (**(code **)(**(longlong **)(this + 0xe0) + 0x20))
                            (*(longlong **)(this + 0xe0),param_1,puVar2,*(undefined8 *)(this + 200))
          ;
          if (-1 < iVar1) {
            *param_6 = puVar2;
            return iVar1;
          }
          Vml::VmSharableObject::DecrementUserCount
                    ((VmSharableObject *)(*(longlong *)(this + 200) + 8));
          (**(code **)*puVar2)(puVar2,1);
          return iVar1;
        }
      }
      iVar1 = -0x7ff8fff2;
    }
  }
  else {
    iVar1 = -0x7ff8fffb;
  }
  return iVar1;
}

