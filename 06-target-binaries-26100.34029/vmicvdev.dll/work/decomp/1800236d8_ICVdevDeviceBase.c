
/* public: __cdecl ICVdevDeviceBase::ICVdevDeviceBase(unsigned int,unsigned int) __ptr64 */

ICVdevDeviceBase * __thiscall
ICVdevDeviceBase::ICVdevDeviceBase(ICVdevDeviceBase *this,uint param_1,uint param_2)

{
  *(undefined ***)this = vftable_for_IVirtualDevice_;
  *(undefined ***)(this + 8) = vftable_for_IIcDevice_;
  *(undefined ***)(this + 0x10) = vftable_for_ICEventLogger_;
  *(undefined8 *)(this + 0x18) = 0;
  *(undefined8 *)(this + 0x20) = 0;
  *(undefined8 *)(this + 0x28) = 0;
  InitializeCriticalSection((LPCRITICAL_SECTION)(this + 0x30));
  *(undefined8 *)(this + 0x60) = 0;
  *(undefined4 *)(this + 0x58) = 1;
  this[0x5c] = (ICVdevDeviceBase)0x0;
  *(undefined8 *)(this + 0x68) = 0;
  *(undefined8 *)(this + 0x70) = 0;
  *(undefined8 *)(this + 0x78) = 0;
  *(undefined4 *)(this + 0x88) = 0xffffffff;
  *(uint *)(this + 0x84) = param_2;
  *(undefined4 *)(this + 0x80) = 0x100;
  return this;
}

