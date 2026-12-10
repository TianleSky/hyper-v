// ===== Initialize_overload4 @ 18001090c (Initialize) =====

/* public: virtual long __cdecl VirtualDeviceBaseLegacy::Initialize(struct IVirtualDeviceRepository
   * __ptr64,unsigned __int64,struct IUnknown * __ptr64) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::Initialize
          (VirtualDeviceBaseLegacy *this,IVirtualDeviceRepository *param_1,__uint64 param_2,
          IUnknown *param_3)

{
  long lVar1;
  void *unaff_retaddr;
  
  lVar1 = VirtualDeviceBase::Initialize((VirtualDeviceBase *)this,param_1,param_2,param_3);
  if (-1 < lVar1) {
    *(undefined4 *)(this + 0xd8) = *(undefined4 *)(this + 0xb0);
    *(undefined4 *)(this + 0xb0) = 2;
    return 0;
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0x2dd,"onecore\\vm\\dv\\inc\\VirtualDevice.h",lVar1);
}

