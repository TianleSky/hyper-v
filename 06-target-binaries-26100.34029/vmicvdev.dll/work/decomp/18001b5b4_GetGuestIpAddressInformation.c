
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl ICKvpExchangeParent::GetGuestIpAddressInformation(unsigned short const *
   __ptr64,unsigned char * __ptr64,int * __ptr64,unsigned short * __ptr64 * __ptr64,unsigned short *
   __ptr64 * __ptr64,unsigned short * __ptr64 * __ptr64,unsigned short * __ptr64 * __ptr64,struct
   tagSAFEARRAY * __ptr64 * __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeParent::GetGuestIpAddressInformation
          (ICKvpExchangeParent *this,ushort *param_1,uchar *param_2,int *param_3,ushort **param_4,
          ushort **param_5,ushort **param_6,ushort **param_7,tagSAFEARRAY **param_8)

{
  int iVar1;
  longlong *plVar2;
  uchar uVar3;
  long lVar4;
  longlong *plVar5;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined1 *_Dst;
  ushort uVar6;
  longlong lVar7;
  char *pcVar8;
  int *piVar9;
  void *unaff_retaddr;
  undefined1 auStackY_3ae8 [32];
  uint local_3aa8;
  undefined4 local_3aa4;
  tagSAFEARRAY **local_3aa0;
  ushort **local_3a98;
  ushort **local_3a90;
  ushort **local_3a88;
  longlong *local_3a80;
  ICKvpIPAddressInformation *local_3a78;
  longlong *plStack_3a70;
  undefined2 local_3a68;
  undefined1 local_3a66 [26];
  undefined1 local_3a4c [7412];
  undefined1 local_1d58 [2];
  _IC_KVP_EXCHANGE_IP_ADDRESS_VALUE local_1d56 [2];
  _IC_KVP_EXCHANGE_IP_ADDRESS_VALUE_BINARY local_1d54 [7436];
  ulonglong local_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x18001b5ca;
  local_48 = __security_cookie ^ (ulonglong)auStackY_3ae8;
  local_3a88 = param_5;
  local_3a90 = param_6;
  local_3a98 = param_7;
  local_3aa0 = param_8;
  local_3aa4 = 0;
  piVar9 = param_3;
  memset(local_3a66,0,0x1d02);
  pcVar8 = (char *)0x1d04;
  memset(local_1d58,0,0x1d04);
  local_3a68 = 0x104;
  lVar7 = -1;
  do {
    lVar7 = lVar7 + 1;
  } while (param_1[lVar7] != 0);
  if (lVar7 * 2 - 1U < 0x100) {
    ICEndpoint::GetNegotiatedMessageVersion
              (*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)&local_3aa4);
    uVar6 = (ushort)local_3aa4;
    if (uVar6 < 5) {
      if (uVar6 != 4) {
        uVar3 = VmlIsDebugTraceEnabled(0x4102);
        if ((int)CONCAT71(extraout_var,uVar3) != 0) {
          VmlDebugTrace(0x4102,
                        L"[ICKvpExchangeParent::GetGuestIpAddressInformation] Get IP Address version mismatch!\n"
                        ,pcVar8,piVar9);
        }
        piVar9 = (int *)0x32;
        pcVar8 = "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp";
        wil::details::in1diag3::Throw_Win32
                  (unaff_retaddr,0x457,
                   "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",0x32);
        goto LAB_18001b874;
      }
      _Dst = local_3a66;
    }
    else {
      _Dst = local_3a4c;
    }
    memcpy(_Dst,param_1,lVar7 * 2);
    local_3aa8 = 0x1d04;
    lVar4 = ICEndpoint::MsgTransactRequest
                      (*(ICEndpoint **)(this + 0x18),2,&local_3a68,0x1d04,local_1d58,&local_3aa8,1,
                       5000);
    if (-1 < lVar4) {
      local_3a78 = (ICKvpIPAddressInformation *)0x0;
      plStack_3a70 = (longlong *)0x0;
      plVar5 = operator_new(0xd0);
      local_3a80 = plVar5;
      if (uVar6 < 5) {
        *(undefined4 *)(plVar5 + 1) = 1;
        *(undefined4 *)((longlong)plVar5 + 0xc) = 1;
        *plVar5 = (longlong)std::_Ref_count_obj2<ICKvpIPAddressInformation>::vftable;
        ICKvpIPAddressInformation::ICKvpIPAddressInformation
                  ((ICKvpIPAddressInformation *)(plVar5 + 2),local_1d56);
      }
      else {
        *(undefined4 *)(plVar5 + 1) = 1;
        *(undefined4 *)((longlong)plVar5 + 0xc) = 1;
        *plVar5 = (longlong)std::_Ref_count_obj2<ICKvpIPAddressInformation>::vftable;
        ICKvpIPAddressInformation::ICKvpIPAddressInformation
                  ((ICKvpIPAddressInformation *)(plVar5 + 2),local_1d54);
      }
      local_3a78 = (ICKvpIPAddressInformation *)(plVar5 + 2);
      plStack_3a70 = plVar5;
      ICKvpIPAddressInformation::GetIPAddressData
                (local_3a78,param_2,param_3,param_4,local_3a88,local_3a90,local_3a98,local_3aa0);
      plVar2 = plStack_3a70;
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar5 = plVar5 + 1;
        lVar7 = *plVar5;
        *(int *)plVar5 = (int)*plVar5 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*plStack_3a70)(plStack_3a70);
          LOCK();
          piVar9 = (int *)((longlong)plVar2 + 0xc);
          iVar1 = *piVar9;
          *piVar9 = *piVar9 + -1;
          UNLOCK();
          if (iVar1 == 1) {
            (**(code **)(*plStack_3a70 + 8))();
          }
        }
      }
      lVar4 = 0;
    }
    return lVar4;
  }
LAB_18001b874:
  uVar3 = VmlIsDebugTraceEnabled(0x4102);
  if ((int)CONCAT71(extraout_var_00,uVar3) != 0) {
    VmlDebugTrace(0x4102,
                  L"[ICKvpExchangeParent::GetGuestIpAddressInformation] Invalid MAC address size\n",
                  pcVar8,piVar9);
  }
  lVar4 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0x447,
             "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangeparent.cpp",lVar4);
}

