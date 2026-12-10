// ===== Initialize_overload3 @ 180010628 (Initialize) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl VirtualDeviceBase::Initialize(struct IVirtualDeviceRepository *
   __ptr64,unsigned __int64,struct IUnknown * __ptr64) __ptr64 */

long __thiscall
VirtualDeviceBase::Initialize
          (VirtualDeviceBase *this,IVirtualDeviceRepository *param_1,__uint64 param_2,
          IUnknown *param_3)

{
  ulonglong uVar1;
  void *pvVar2;
  BSTR _Src;
  int iVar3;
  ushort *_Dst;
  void *pvVar4;
  allocator<unsigned_short> *paVar5;
  ushort ***pppuVar6;
  ulonglong uVar7;
  ushort uVar8;
  VirtualDeviceBase *_Dst_00;
  void *unaff_retaddr;
  undefined1 auStack_98 [32];
  allocator<unsigned_short> *local_78;
  ushort **local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  ulonglong uStack_58;
  BSTR local_50;
  undefined8 local_48;
  undefined8 uStack_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_98;
  local_78 = (allocator<unsigned_short> *)((ulonglong)local_78 & 0xffffffff00000000);
  local_50 = (BSTR)0x0;
  uVar8 = (short)this + 0x48;
  iVar3 = (**(code **)(*(longlong *)param_1 + 0x58))(param_1,&local_50);
  if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x95,"onecore\\vm\\dv\\inc\\VirtualDevice.h",iVar3);
  }
  uStack_68 = 0;
  local_60 = 0;
  uStack_58 = 7;
  local_70 = (ushort **)0x0;
  local_78 = (allocator<unsigned_short> *)CONCAT44(local_78._4_4_,1);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::resize((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            *)&local_70,0x24,uVar8);
  pppuVar6 = &local_70;
  if (7 < uStack_58) {
    pppuVar6 = (ushort ***)local_70;
  }
  Vml::VmGuid::ToStringInternal((_GUID *)(this + 0x48),(ushort *)pppuVar6);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::operator=((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
               *)(this + 8),
              (basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
               *)&local_70);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)&local_70);
  _Src = local_50;
  _Dst_00 = this + 0x28;
  uVar7 = 0xffffffffffffffff;
  do {
    uVar7 = uVar7 + 1;
  } while (local_50[uVar7] != L'\0');
  uVar1 = *(ulonglong *)(this + 0x40);
  if (uVar1 < uVar7) {
    if (0x7ffffffffffffffe < uVar7) {
                    /* WARNING: Subroutine does not return */
      std::_Xlen_string();
    }
    paVar5 = (allocator<unsigned_short> *)(uVar7 | 7);
    local_78 = (allocator<unsigned_short> *)0x7ffffffffffffffe;
    if (((paVar5 < (allocator<unsigned_short> *)0x7fffffffffffffff) &&
        (uVar1 <= 0x7ffffffffffffffe - (uVar1 >> 1))) &&
       (local_78 = (allocator<unsigned_short> *)((uVar1 >> 1) + uVar1), local_78 <= paVar5)) {
      local_78 = paVar5;
    }
    _Dst = std::
           basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
           ::_Allocate_for_capacity<0>(local_78,(__uint64 *)&local_78);
    *(ulonglong *)(this + 0x38) = uVar7;
    *(allocator<unsigned_short> **)(this + 0x40) = local_78;
    memcpy(_Dst,_Src,uVar7 * 2);
    _Dst[uVar7] = 0;
    if (7 < uVar1) {
      pvVar2 = *(void **)_Dst_00;
      pvVar4 = pvVar2;
      if (0xfff < uVar1 * 2 + 2) {
        pvVar4 = *(void **)((longlong)pvVar2 + -8);
        if (0x1f < ((longlong)pvVar2 - (longlong)pvVar4) - 8U) {
          _o__invalid_parameter_noinfo_noreturn
                    ((longlong)pvVar2 - (longlong)pvVar4,uVar1 * 2 + 0x29);
          uVar8 = (ushort)pvVar4;
          goto LAB_180010827;
        }
      }
      operator_delete__(pvVar4);
    }
    *(ushort **)_Dst_00 = _Dst;
  }
  else {
    if (7 < uVar1) {
      _Dst_00 = *(VirtualDeviceBase **)_Dst_00;
    }
    *(ulonglong *)(this + 0x38) = uVar7;
    memmove(_Dst_00,local_50,uVar7 * 2);
    *(undefined2 *)(_Dst_00 + uVar7 * 2) = 0;
  }
  local_48 = 0;
  uStack_40 = 0;
  uVar8 = (short)this + 0x58;
  iVar3 = (**(code **)(*(longlong *)param_1 + 0x18))(param_1,&local_48);
  if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x9a,"onecore\\vm\\dv\\inc\\VirtualDevice.h",iVar3);
  }
LAB_180010827:
  uStack_68 = 0;
  local_60 = 0;
  uStack_58 = 7;
  local_70 = (ushort **)0x0;
  local_78 = (allocator<unsigned_short> *)CONCAT44(local_78._4_4_,2);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::resize((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            *)&local_70,0x24,uVar8);
  pppuVar6 = &local_70;
  if (7 < uStack_58) {
    pppuVar6 = (ushort ***)local_70;
  }
  Vml::VmGuid::ToStringInternal((_GUID *)(this + 0x58),(ushort *)pppuVar6);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::operator=((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
               *)(this + 0x68),
              (basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
               *)&local_70);
  std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  ::~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)&local_70);
  if (local_50 != (BSTR)0x0) {
    SysFreeString(local_50);
  }
  return 0;
}

