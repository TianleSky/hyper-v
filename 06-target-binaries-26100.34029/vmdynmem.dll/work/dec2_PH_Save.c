////////// Save @ 18002d770 (size=784) //////////

/* public: long __cdecl DynMemProtocolHandler::Save(void * __ptr64,unsigned int * __ptr64,unsigned
   __int64 * __ptr64) __ptr64 */

long __thiscall
DynMemProtocolHandler::Save
          (DynMemProtocolHandler *this,void *param_1,uint *param_2,__uint64 *param_3)

{
  DynMemProtocolHandler *pDVar1;
  longlong lVar2;
  __uint64 _Var3;
  bool bVar4;
  uint uVar5;
  _tlgWrapSz<char> *p_Var6;
  FeatureImpl<struct___WilFeatureTraits_Feature_3168154938> *pFVar7;
  ulonglong uVar8;
  _GUID *p_Var9;
  _VID_PAGE_RANGE *p_Var10;
  _GUID *p_Var11;
  long lVar12;
  uint uVar13;
  ulonglong uVar14;
  _tlgWrapperByVal<4> *p_Var15;
  _tlgWrapperByRef<16> *p_Var16;
  _tlgWrapperByVal<4> *p_Var17;
  undefined4 local_58;
  undefined4 local_54;
  char *local_50;
  char *local_48;
  char *local_40;
  undefined8 local_38;
  undefined8 uStack_30;
  
  pDVar1 = this + 0x50;
  pFVar7 = &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_3168154938>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_3168154938>::GetImpl(void)'
            ::__l2::impl;
  p_Var9 = (_GUID *)param_2;
  p_Var11 = (_GUID *)param_3;
  bVar4 = wil::details::FeatureImpl<__WilFeatureTraits_Feature_3168154938>::__private_IsEnabled
                    ((FeatureImpl<__WilFeatureTraits_Feature_3168154938> *)
                     &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_3168154938>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_3168154938>::GetImpl(void)'
                      ::__l2::impl);
  uVar5 = DAT_18004e168;
  if (bVar4) {
    uVar8 = *(longlong *)(this + 0x58) - *(longlong *)pDVar1 >> 3;
    if (((0xffffffff < uVar8) || (uVar14 = (uVar8 & 0xffffffff) << 3, 0xffffffff < uVar14)) ||
       (uVar13 = (int)uVar14 + 0x20, uVar13 < 0x20)) {
      lVar12 = -0x2fffff6b;
      if (DAT_18004e168 < 3) {
        return -0x2fffff6b;
      }
      local_38 = *(undefined8 *)(this + 8);
      uStack_30 = *(undefined8 *)(this + 0x10);
      local_50 = (char *)&local_38;
      local_58 = 0xd0000095;
      local_54 = 0x2a0;
      local_40 = "DynMemProtocolHandler::Save";
      p_Var17 = (_tlgWrapperByVal<4> *)&local_58;
      p_Var16 = (_tlgWrapperByRef<16> *)&local_50;
      p_Var15 = (_tlgWrapperByVal<4> *)&local_54;
      p_Var6 = (_tlgWrapSz<char> *)&local_40;
      goto LAB_18002da52;
    }
  }
  else {
    uVar14 = *(longlong *)(this + 0x58) - *(longlong *)pDVar1 >> 3;
    uVar8 = uVar14 & 0xffffffff;
    uVar13 = (int)uVar14 * 8 + 0x20;
  }
  if ((param_1 == (void *)0x0) || (*param_2 < uVar13)) {
    lVar12 = -0x7ff8ff91;
    *param_2 = uVar13;
    if (uVar5 < 3) {
      return -0x7ff8ff91;
    }
    local_38 = *(undefined8 *)(this + 8);
    uStack_30 = *(undefined8 *)(this + 0x10);
    local_54 = 0x8007006f;
    local_58 = 0x2af;
  }
  else {
    if (*(int *)(this + 0x24) < 0xf) {
      memset(param_1,0,(ulonglong)uVar13);
      *(undefined4 *)((longlong)param_1 + 0x10) = *(undefined4 *)(this + 0x24);
      *(undefined4 *)((longlong)param_1 + 0x18) = *(undefined4 *)(this + 0x28);
      *(undefined8 *)((longlong)param_1 + 8) = *(undefined8 *)(this + 0x30);
      *(undefined4 *)((longlong)param_1 + 0x14) = *(undefined4 *)(this + 0x40);
      lVar2 = *(longlong *)(this + 0x48);
      *(ulonglong *)param_1 = *(ulonglong *)param_1 & 0xffffffffff;
      *(ulonglong *)param_1 = *(ulonglong *)param_1 | lVar2 << 0x28;
      *(ulonglong *)param_1 = *(ulonglong *)(this + 0x48) >> 0x18 | lVar2 << 0x28;
      pFVar7 = &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_3168154938>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_3168154938>::GetImpl(void)'
                ::__l2::impl;
      bVar4 = wil::details::FeatureImpl<__WilFeatureTraits_Feature_3168154938>::__private_IsEnabled
                        ((FeatureImpl<__WilFeatureTraits_Feature_3168154938> *)
                         &`private:_static_class_wil::details::FeatureImpl<__WilFeatureTraits_Feature_3168154938>&___ptr64___cdecl_wil::Feature<__WilFeatureTraits_Feature_3168154938>::GetImpl(void)'
                          ::__l2::impl);
      uVar5 = (uint)uVar8;
      if (!bVar4) {
        uVar5 = (uint)(*(longlong *)(this + 0x58) - *(longlong *)pDVar1 >> 3);
      }
      *(uint *)((longlong)param_1 + 0x1c) = uVar5;
      p_Var10 = *(_VID_PAGE_RANGE **)pDVar1;
      p_Var9 = (_GUID *)(uVar8 & 0xffffffff);
      VidToDynMemRanges((DynMemProtocolHandler *)pFVar7,
                        (_DYNMEM_PAGE_RANGE *)((longlong)param_1 + 0x20),p_Var10,(uint)uVar8);
      uVar5 = DAT_18004e168;
      _Var3 = *(__uint64 *)(this + 0x38);
      *param_2 = uVar13;
      *param_3 = _Var3;
      if (uVar5 < 6) {
        return 0;
      }
      local_38 = *(undefined8 *)(this + 8);
      uStack_30 = *(undefined8 *)(this + 0x10);
      local_40 = (char *)&local_38;
      local_54 = 0x2dc;
      local_48 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
      local_50 = "DynMemProtocolHandler::Save";
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>_>
                ((_tlgProvider_t *)param_3,&DAT_180045fe9,(_GUID *)p_Var10,p_Var9,
                 (_tlgWrapSz<char> *)&local_50,(_tlgWrapSz<char> *)&local_48,
                 (_tlgWrapperByVal<4> *)&local_54,(_tlgWrapperByRef<16> *)&local_40);
      return 0;
    }
    lVar12 = -0x7ff8ec61;
    if (DAT_18004e168 < 3) {
      return -0x7ff8ec61;
    }
    local_38 = *(undefined8 *)(this + 8);
    uStack_30 = *(undefined8 *)(this + 0x10);
    local_54 = 0x8007139f;
    local_58 = 0x2b8;
  }
  local_40 = (char *)&local_38;
  local_50 = "DynMemProtocolHandler::Save";
  p_Var17 = (_tlgWrapperByVal<4> *)&local_54;
  p_Var16 = (_tlgWrapperByRef<16> *)&local_40;
  p_Var15 = (_tlgWrapperByVal<4> *)&local_58;
  p_Var6 = (_tlgWrapSz<char> *)&local_50;
LAB_18002da52:
  local_48 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
  _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
  ::
  Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
            ((_tlgProvider_t *)pFVar7,&DAT_180045967,p_Var9,p_Var11,p_Var6,
             (_tlgWrapSz<char> *)&local_48,p_Var15,p_Var16,p_Var17);
  return lVar12;
}

