
/* public: virtual long __cdecl ICKvpExchangeVdevDevice::PowerOff(enum VDEVStateFlags) __ptr64 */

long __thiscall
ICKvpExchangeVdevDevice::PowerOff(ICKvpExchangeVdevDevice *this,VDEVStateFlags param_1)

{
  if (*(ICKvpExchangeParent **)(this + 0x20) != (ICKvpExchangeParent *)0x0) {
    ICKvpExchangeParent::ClearGuestIpInformation(*(ICKvpExchangeParent **)(this + 0x20));
  }
  ICVdevDeviceBase::PowerOff((ICVdevDeviceBase *)this,param_1);
  return 0;
}

