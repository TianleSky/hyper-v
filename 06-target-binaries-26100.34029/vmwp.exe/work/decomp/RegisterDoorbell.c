////////// RegisterDoorbell  full-scope: VND_MMIO_DOORBELL @ 140210d3c //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VND_MMIO_DOORBELL::RegisterDoorbell(void * __ptr64,unsigned __int64,unsigned
   __int64,unsigned __int64,void * __ptr64,bool) __ptr64 */

long __thiscall
VND_MMIO_DOORBELL::RegisterDoorbell
          (VND_MMIO_DOORBELL *this,void *param_1,__uint64 param_2,__uint64 param_3,__uint64 param_4,
          void *param_5,bool param_6)

{
  long lVar1;
  int iVar2;
  DWORD DVar3;
  undefined1 auStack_98 [32];
  undefined4 *local_78;
  undefined8 local_70;
  VND_MMIO_DOORBELL *local_68;
  undefined4 local_58;
  undefined4 local_54;
  __uint64 local_50;
  __uint64 local_48;
  __uint64 local_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_98;
  lVar1 = RegisterEventHandle(this,param_5);
  if (-1 < lVar1) {
    *(__uint64 *)(this + 0x18) = param_4;
    *(void **)(this + 0x40) = param_1;
    *(__uint64 *)(this + 0x20) = param_2;
    *(__uint64 *)(this + 0x38) = param_3;
    if (!param_6) {
      local_54 = 0;
      local_40 = param_4;
      local_70 = *(undefined8 *)(this + 0x28);
      local_78 = &local_58;
      local_58 = 4;
      local_68 = this;
      local_50 = param_2;
      local_48 = param_3;
      iVar2 = VidCreateSynicPort(param_1,0,0,0);
      if (iVar2 == 0) {
        DVar3 = GetLastError();
        if ((DVar3 & 0x1fff0000) != 0) {
          if ((int)DVar3 < 1) {
            return DVar3;
          }
          return DVar3 & 0xfffffff | 0x80000000;
        }
        if ((int)DVar3 < 1) {
          return DVar3;
        }
        return DVar3 & 0xffff | 0x80070000;
      }
      this[0x48] = (VND_MMIO_DOORBELL)0x1;
    }
    lVar1 = 0;
  }
  return lVar1;
}

