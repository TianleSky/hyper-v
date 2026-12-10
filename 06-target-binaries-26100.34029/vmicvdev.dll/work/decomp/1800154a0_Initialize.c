
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ServiceDependencies<struct ISecurityManager,struct
   IVmbusServices,struct IVmManagementAccess,struct IVmMemoryManagement,struct
   IVmPartitionServices>::Mixin<class ConfigurationSchema<struct
   Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<class ICVdevDeviceBase>
   >::Initialize(struct IVirtualDeviceRepository * __ptr64,unsigned __int64,struct IUnknown *
   __ptr64) __ptr64 */

long __thiscall
ServiceDependencies<ISecurityManager,IVmbusServices,IVmManagementAccess,IVmMemoryManagement,IVmPartitionServices>
::
Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
::Initialize(Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
             *this,IVirtualDeviceRepository *param_1,__uint64 param_2,IUnknown *param_3)

{
  code *pcVar1;
  longlong *plVar2;
  longlong *plVar3;
  long lVar4;
  array<bool,5> *paVar5;
  Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
  *pMVar6;
  uint uVar7;
  ulonglong uVar8;
  void *unaff_retaddr;
  undefined1 auStack_88 [32];
  __uint64 local_68;
  longlong *local_60;
  ulonglong local_58;
  
  local_58 = __security_cookie ^ (ulonglong)auStack_88;
  pMVar6 = this + 200;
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
LAB_18001561e:
    uVar7 = 0x1cf;
  }
  else {
    uVar8 = 0;
    paVar5 = &Details::
              ServiceList<ISecurityManager,IVmbusServices,IVmManagementAccess,IVmMemoryManagement,IVmPartitionServices>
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
                                ServiceList<ISecurityManager,IVmbusServices,IVmManagementAccess,IVmMemoryManagement,IVmPartitionServices>
                                ::IID + uVar8 * 0x10,pMVar6);
      plVar2 = local_60;
      if ((lVar4 < 0) && ((lVar4 != -0x7fffbffe || (*paVar5 == (array<bool,5>)0x0)))) {
        wil::details::in1diag3::Return_Hr
                  (unaff_retaddr,0x93,"onecore\\vm\\dv\\inc\\VirtualDeviceServices.h",lVar4);
        plVar2 = local_60;
        if (local_60 != (longlong *)0x0) {
          local_60 = (longlong *)0x0;
          (**(code **)(*plVar2 + 0x10))();
        }
        goto LAB_18001561e;
      }
      uVar7 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar7;
      pMVar6 = pMVar6 + 8;
      paVar5 = paVar5 + 1;
    } while (uVar7 < 5);
    if (local_60 != (longlong *)0x0) {
      local_60 = (longlong *)0x0;
      (**(code **)(*plVar2 + 0x10))();
    }
    lVar4 = ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::
            Mixin<ICVdevDeviceBase>::Initialize
                      ((Mixin<ICVdevDeviceBase> *)this,param_1,local_68,param_3);
    if (-1 < lVar4) {
      return 0;
    }
    uVar7 = 0x1d0;
  }
  wil::details::in1diag3::Return_Hr
            (unaff_retaddr,uVar7,"onecore\\vm\\dv\\inc\\VirtualDevice.h",lVar4);
  return lVar4;
}

