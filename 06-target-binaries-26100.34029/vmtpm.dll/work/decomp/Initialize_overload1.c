// ===== Initialize_overload1 @ 18000ff94 (Initialize) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ServiceDependencies<struct ISecurityManager,struct
   IVmAmd64EmulationServices,struct IVmGuestMemoryAccess>::Mixin<class
   VirtualDeviceBaseLegacy>::Initialize(struct IVirtualDeviceRepository * __ptr64,unsigned
   __int64,struct IUnknown * __ptr64) __ptr64 */

long __thiscall
ServiceDependencies<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>::
Mixin<VirtualDeviceBaseLegacy>::Initialize
          (Mixin<VirtualDeviceBaseLegacy> *this,IVirtualDeviceRepository *param_1,__uint64 param_2,
          IUnknown *param_3)

{
  code *pcVar1;
  longlong *plVar2;
  longlong *plVar3;
  long lVar4;
  array<bool,3> *paVar5;
  Mixin<VirtualDeviceBaseLegacy> *pMVar6;
  uint uVar7;
  ulonglong uVar8;
  void *unaff_retaddr;
  undefined1 auStack_88 [32];
  __uint64 local_68;
  longlong *local_60;
  ulonglong local_58;
  
  local_58 = __security_cookie ^ (ulonglong)auStack_88;
  pMVar6 = this + 0xe0;
  local_60 = (longlong *)0x0;
  local_68 = param_2;
  lVar4 = (*param_3->lpVtbl->QueryInterface)
                    (param_3,(IID *)&_GUID_20beef08_c3ab_44d8_92c3_03ec0cf398dc,&local_60);
  if (lVar4 < 0) {
    wil::details::in1diag3::Return_Hr
              (unaff_retaddr,0x8a,"onecore\\vm\\dv\\inc\\VirtualDeviceServices.h",lVar4);
    plVar2 = local_60;
    if (local_60 != (longlong *)0x0) {
      local_60 = (longlong *)0x0;
      (**(code **)(*plVar2 + 0x10))();
    }
LAB_180010112:
    uVar7 = 0x1cf;
  }
  else {
    uVar8 = 0;
    paVar5 = &Details::ServiceList<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>
              ::Optional;
    do {
      plVar3 = local_60;
      pcVar1 = *(code **)(*local_60 + 0x18);
      plVar2 = *(longlong **)pMVar6;
      if (plVar2 != (longlong *)0x0) {
        *(longlong *)pMVar6 = 0;
        (**(code **)(*plVar2 + 0x10))();
      }
      lVar4 = (*pcVar1)(plVar3,&Details::
                                ServiceList<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>
                                ::IID + uVar8 * 0x10,pMVar6);
      plVar2 = local_60;
      if ((lVar4 < 0) && ((lVar4 != -0x7fffbffe || (*paVar5 == (array<bool,3>)0x0)))) {
        wil::details::in1diag3::Return_Hr
                  (unaff_retaddr,0x93,"onecore\\vm\\dv\\inc\\VirtualDeviceServices.h",lVar4);
        plVar2 = local_60;
        if (local_60 != (longlong *)0x0) {
          local_60 = (longlong *)0x0;
          (**(code **)(*plVar2 + 0x10))();
        }
        goto LAB_180010112;
      }
      uVar7 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar7;
      pMVar6 = pMVar6 + 8;
      paVar5 = paVar5 + 1;
    } while (uVar7 < 3);
    if (local_60 != (longlong *)0x0) {
      local_60 = (longlong *)0x0;
      (**(code **)(*plVar2 + 0x10))();
    }
    lVar4 = VirtualDeviceBaseLegacy::Initialize
                      ((VirtualDeviceBaseLegacy *)this,param_1,local_68,param_3);
    if (-1 < lVar4) {
      return 0;
    }
    uVar7 = 0x1d0;
  }
  wil::details::in1diag3::Return_Hr
            (unaff_retaddr,uVar7,"onecore\\vm\\dv\\inc\\VirtualDevice.h",lVar4);
  return lVar4;
}

