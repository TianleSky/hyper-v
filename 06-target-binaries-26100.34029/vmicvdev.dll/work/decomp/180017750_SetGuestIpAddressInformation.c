
/* public: virtual long __cdecl ICKvpExchangeVdevDevice::SetGuestIpAddressInformation(unsigned short
   const * __ptr64,unsigned char,int,unsigned short const * __ptr64,unsigned short const *
   __ptr64,unsigned short const * __ptr64,unsigned short const * __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeVdevDevice::SetGuestIpAddressInformation
          (ICKvpExchangeVdevDevice *this,ushort *param_1,uchar param_2,int param_3,ushort *param_4,
          ushort *param_5,ushort *param_6,ushort *param_7)

{
  ICKvpExchangeParent *this_00;
  long lVar1;
  
  lVar1 = -0x7fffbffb;
  if ((this[-0x98] != (ICKvpExchangeVdevDevice)0x0) && (this[-0x97] != (ICKvpExchangeVdevDevice)0x0)
     ) {
    EnterCriticalSection((LPCRITICAL_SECTION)(this + -0xc0));
    this_00 = *(ICKvpExchangeParent **)(this + -0xd0);
    if (this_00 != (ICKvpExchangeParent *)0x0) {
      if (((this[-0x96] == (ICKvpExchangeVdevDevice)0x0) || (*(longlong *)(this_00 + 0x10) == 0)) ||
         ((*(byte *)(*(longlong *)(this_00 + 0x10) + 0x38) & 4) == 0)) {
        __castguard_slow_path_check_fastfail(*(longlong *)this_00,8,0);
        ICKvpExchangeParent::StageGuestIpInformation
                  (this_00,param_1,param_2,param_3,param_4,param_5,param_6,param_7);
        lVar1 = 1;
      }
      else {
        __castguard_slow_path_check_fastfail(*(longlong *)this_00,8,0);
        lVar1 = ICKvpExchangeParent::SetGuestIpAddressInformation
                          (this_00,param_1,param_2,param_3,param_4,param_5,param_6,param_7);
      }
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)(this + -0xc0));
  }
  return lVar1;
}

