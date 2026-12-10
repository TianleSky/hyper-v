
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl ICKvpExchangeParent::EnumerateUsingHypervisor(enum
   _IC_KVP_EXCHANGE_POOL,unsigned int,bool,unsigned short * __ptr64,unsigned int & __ptr64,unsigned
   int & __ptr64,void * __ptr64,unsigned int & __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeParent::EnumerateUsingHypervisor
          (ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1,uint param_2,bool param_3,
          ushort *param_4,uint *param_5,uint *param_6,void *param_7,uint *param_8)

{
  uint uVar1;
  bool bVar2;
  ulonglong uVar3;
  uint uVar4;
  wchar_t *_Src;
  byte bVar5;
  uint uVar6;
  undefined7 in_register_00000089;
  short *_Src_00;
  undefined1 auStack_c8 [32];
  uint local_a8;
  uint local_a4;
  void *local_a0;
  uint *local_98;
  uint *local_90;
  ulonglong local_88 [2];
  short local_78 [32];
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_c8;
  local_90 = param_6;
  local_a0 = param_7;
  local_98 = param_8;
  if (param_1 != 2) {
    return -0x7ff8fefd;
  }
  local_88[0] = 0;
  (**(code **)(**(longlong **)(this + 0x70) + 0x18))
            (*(longlong **)(this + 0x70),0x70000,local_88,CONCAT71(in_register_00000089,param_3));
  if (local_88[0] == 0) {
    return -0x7ff8fefd;
  }
  _Src = (wchar_t *)0x0;
  local_a8 = 0;
  _Src_00 = (short *)0x0;
  local_a4 = 0;
  if ((longlong)local_88[0] < 0) {
    if (param_2 == 0) {
      uVar6 = (byte)(local_88[0] >> 0x38) | 0x80;
LAB_18001a8f1:
      uVar4 = 0x1a;
      _Src = L"OSPlatformId";
    }
    else {
      if (param_2 == 1) {
        _Src = L"OSDistributionName";
        bVar5 = (byte)(local_88[0] >> 0x30);
        uVar4 = 0x26;
        goto LAB_18001a7dd;
      }
      if (param_2 == 2) {
        _Src = L"OSKernelVersion";
        uVar6 = (uint)(local_88[0] >> 0x10);
        uVar4 = 0x20;
      }
      else {
        if (param_2 != 3) {
          return -0x7ff8fefd;
        }
        _Src = L"OSDistributionData";
        uVar4 = 0x26;
LAB_18001a7f2:
        uVar6 = (uint)local_88[0] & 0xffff;
      }
    }
  }
  else {
    if (param_2 == 0) {
      _Src = L"OSVendor";
      uVar6 = (uint)(ushort)(local_88[0] >> 0x30);
      uVar4 = 0x12;
LAB_18001a841:
      `anonymous_namespace'::ICKvpExchangeUInt32ToStringValue<32>
                (local_78,(int *)&local_a8,&local_a4,uVar6);
      _Src_00 = local_78;
LAB_18001a856:
      if (_Src == (wchar_t *)0x0) {
        return -0x7ff8fefd;
      }
      if (uVar4 < 4) {
        return -0x7ff8fff3;
      }
      goto LAB_18001a912;
    }
    bVar5 = (byte)(local_88[0] >> 0x28);
    if (param_2 == 1) {
      _Src = L"OSSignature";
      uVar4 = 0x18;
    }
    else if (param_2 == 2) {
      _Src = L"OSMajorVersion";
      bVar5 = (byte)(local_88[0] >> 0x20);
      uVar4 = 0x1e;
    }
    else if (param_2 == 3) {
      _Src = L"OSMinorVersion";
      bVar5 = (byte)(local_88[0] >> 0x18);
      uVar4 = 0x1e;
    }
    else {
      if (param_2 == 4) {
        _Src = L"OSBuildNumber";
        uVar4 = 0x1c;
        goto LAB_18001a7f2;
      }
      if (param_2 != 5) {
        uVar4 = 0;
        if (param_2 == 6) {
          if ((local_88[0] >> 0x30 == 1) && (bVar5 == 4)) {
            uVar6 = 2;
            goto LAB_18001a8f1;
          }
          uVar4 = 0;
          if ((bVar5 == 0x7f) &&
             (bVar2 = wil::details::FeatureImpl<__WilFeatureTraits_Feature_Servicing_Dom0>::
                      __private_IsEnabled((FeatureImpl<__WilFeatureTraits_Feature_Servicing_Dom0> *)
                                          &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_Servicing_Dom0>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_Servicing_Dom0>::GetImpl(void)'
                                           ::__l2::impl), bVar2)) {
            uVar4 = 0x1a;
            _Src = L"OSPlatformId";
            uVar6 = 0x7f;
            goto LAB_18001a841;
          }
        }
        goto LAB_18001a856;
      }
      _Src = L"ServicePackMajor";
      bVar5 = (byte)(local_88[0] >> 0x10);
      uVar4 = 0x22;
    }
LAB_18001a7dd:
    uVar6 = (uint)bVar5;
  }
  `anonymous_namespace'::ICKvpExchangeUInt32ToStringValue<32>
            (local_78,(int *)&local_a8,&local_a4,uVar6);
  _Src_00 = local_78;
LAB_18001a912:
  uVar3 = ICKvpExchangeVerifySimpleString(_Src,uVar4);
  uVar1 = local_a4;
  uVar6 = local_a8;
  if ((((char)uVar3 != '\0') && (_Src_00 != (short *)0x0)) &&
     (bVar2 = ICKvpExchangeVerifyValue(local_a4,_Src_00,local_a8), bVar2)) {
    memcpy(param_4,_Src,(ulonglong)uVar4);
    *param_5 = uVar4;
    memcpy(local_a0,_Src_00,(ulonglong)uVar6);
    *local_98 = uVar6;
    *local_90 = uVar1;
    return 0;
  }
  return -0x7ff8fff3;
}

