
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: void __cdecl ICKvpExchangeParent::StageGuestIpInformation(unsigned short const *
   __ptr64,unsigned char,int,unsigned short const * __ptr64,unsigned short const * __ptr64,unsigned
   short const * __ptr64,unsigned short const * __ptr64) __ptr64 */

void __thiscall
ICKvpExchangeParent::StageGuestIpInformation
          (ICKvpExchangeParent *this,ushort *param_1,uchar param_2,int param_3,ushort *param_4,
          ushort *param_5,ushort *param_6,ushort *param_7)

{
  int *piVar1;
  vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
  *this_00;
  longlong *plVar2;
  int iVar3;
  long lVar4;
  longlong *plVar5;
  longlong *plVar6;
  ulonglong uVar7;
  shared_ptr<class_ICKvpIPAddressInformation> *psVar8;
  _Ref_count_obj2<ICKvpIPAddressInformation> *p_Var9;
  longlong lVar10;
  uint uVar11;
  void *unaff_retaddr;
  undefined1 auStackY_c8 [32];
  ushort *local_88;
  ushort *local_80;
  ushort *local_78;
  ushort *local_70;
  ushort *local_68;
  uchar local_60 [8];
  _Ref_count_obj2<ICKvpIPAddressInformation> *local_58;
  longlong *plStack_50;
  int local_40 [2];
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStackY_c8;
  local_68 = param_4;
  local_70 = param_5;
  local_78 = param_6;
  local_80 = param_7;
  local_88 = param_1;
  local_60[0] = param_2;
  local_40[0] = param_3;
  if (((param_2 & 1) != 0) && (param_3 == 0)) {
    if (param_4 != (ushort *)0x0) {
      iVar3 = _o__wcsicmp(L"",param_4);
      if (iVar3 != 0) {
        if (param_5 != (ushort *)0x0) {
          iVar3 = _o__wcsicmp(L"",param_5);
          if (iVar3 != 0) goto LAB_18001cb44;
        }
        lVar4 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x7ac,
                   "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",lVar4);
      }
    }
    lVar4 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x7a6,
               "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",lVar4);
  }
LAB_18001cb44:
  local_58 = operator_new(0xd0);
  plVar5 = (longlong *)
           std::_Ref_count_obj2<ICKvpIPAddressInformation>::
           _Ref_count_obj2<ICKvpIPAddressInformation><unsigned_short_const*___ptr64&___ptr64,unsigned_char&___ptr64,int&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64>
                     (local_58,&local_88,local_60,local_40,&local_68,&local_70,&local_78,&local_80);
  p_Var9 = (_Ref_count_obj2<ICKvpIPAddressInformation> *)(plVar5 + 2);
  uVar11 = 0;
  this_00 = (vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
             *)(this + 0xa0);
  psVar8 = *(shared_ptr<class_ICKvpIPAddressInformation> **)(this + 0xa8);
  lVar10 = *(longlong *)this_00;
  local_58 = p_Var9;
  plStack_50 = plVar5;
  if ((longlong)psVar8 - lVar10 >> 4 != 0) {
    uVar7 = 0;
    do {
      plVar6 = *(longlong **)(lVar10 + uVar7 * 0x10);
      if (7 < (ulonglong)plVar6[3]) {
        plVar6 = (longlong *)*plVar6;
      }
      iVar3 = _o__wcsicmp(local_88,plVar6);
      if (iVar3 == 0) {
        plVar6 = (longlong *)((ulonglong)uVar11 * 0x10 + *(longlong *)this_00);
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          *(int *)(plVar5 + 1) = (int)plVar5[1] + 1;
          UNLOCK();
          p_Var9 = local_58;
        }
        *plVar6 = (longlong)p_Var9;
        plVar2 = (longlong *)plVar6[1];
        plVar6[1] = (longlong)plVar5;
        if (plVar2 != (longlong *)0x0) {
          LOCK();
          plVar5 = plVar2 + 1;
          lVar10 = *plVar5;
          *(int *)plVar5 = (int)*plVar5 + -1;
          UNLOCK();
          if ((int)lVar10 == 1) {
            (**(code **)*plVar2)(plVar2);
            LOCK();
            piVar1 = (int *)((longlong)plVar2 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar2 + 8))(plVar2);
            }
          }
        }
        goto LAB_18001ccc2;
      }
      uVar11 = uVar11 + 1;
      psVar8 = *(shared_ptr<class_ICKvpIPAddressInformation> **)(this + 0xa8);
      lVar10 = *(longlong *)this_00;
      uVar7 = (ulonglong)uVar11;
    } while (uVar7 < (ulonglong)((longlong)psVar8 - lVar10 >> 4));
  }
  if (0x3f < (ulonglong)((longlong)psVar8 - lVar10 >> 4)) {
    lVar4 = wil::verify_hresult<long>(-0x7ff8fff2);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x7cc,
               "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",lVar4);
  }
  if (psVar8 == *(shared_ptr<class_ICKvpIPAddressInformation> **)(this + 0xb0)) {
    std::
    vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
    ::_Emplace_reallocate<std::shared_ptr<ICKvpIPAddressInformation>_const&___ptr64>
              (this_00,psVar8,(shared_ptr<class_ICKvpIPAddressInformation> *)&local_58);
  }
  else {
    *(undefined8 *)psVar8 = 0;
    *(undefined8 *)(psVar8 + 8) = 0;
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar5 + 1) = (int)plVar5[1] + 1;
      UNLOCK();
      p_Var9 = local_58;
    }
    *(_Ref_count_obj2<ICKvpIPAddressInformation> **)psVar8 = p_Var9;
    *(longlong **)(psVar8 + 8) = plVar5;
    *(longlong *)(this + 0xa8) = *(longlong *)(this + 0xa8) + 0x10;
  }
LAB_18001ccc2:
  plVar5 = plStack_50;
  if (plStack_50 != (longlong *)0x0) {
    LOCK();
    plVar6 = plStack_50 + 1;
    lVar10 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar10 == 1) {
      (**(code **)*plStack_50)(plStack_50);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plStack_50 + 8))();
      }
    }
  }
  return;
}

