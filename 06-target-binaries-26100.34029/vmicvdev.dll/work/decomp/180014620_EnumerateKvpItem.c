
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ICKvpExchangeVdevDevice::EnumerateKvpItem(enum
   _IC_KVP_EXCHANGE_POOL,unsigned int,int,unsigned short * __ptr64 * __ptr64,unsigned short *
   __ptr64 * __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeVdevDevice::EnumerateKvpItem
          (ICKvpExchangeVdevDevice *this,_IC_KVP_EXCHANGE_POOL param_1,uint param_2,int param_3,
          ushort **param_4,ushort **param_5)

{
  ICKvpExchangeParent *this_00;
  uchar uVar1;
  long lVar2;
  int iVar3;
  OLECHAR *psz;
  OLECHAR *pOVar4;
  BSTR pOVar5;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  OLECHAR *psz_00;
  uint uVar6;
  undefined4 in_register_00000084;
  undefined8 uVar7;
  undefined1 uVar8;
  undefined4 in_register_0000008c;
  undefined8 uVar9;
  void *unaff_retaddr;
  undefined1 auStackY_f8 [32];
  uint local_a8;
  int local_a4;
  uint local_a0 [3];
  _IC_KVP_EXCHANGE_POOL local_94;
  LPCRITICAL_SECTION local_90;
  OLECHAR local_88 [32];
  ulonglong local_48;
  
  uVar9 = CONCAT44(in_register_0000008c,param_3);
  uVar7 = CONCAT44(in_register_00000084,param_2);
  local_48 = __security_cookie ^ (ulonglong)auStackY_f8;
  uVar6 = 0;
  *param_4 = (ushort *)0x0;
  *param_5 = (ushort *)0x0;
  local_a0[1] = 0;
  local_a0[0] = 0;
  local_a8 = 0;
  local_a4 = param_3;
  local_a0[2] = param_2;
  local_94 = param_1;
  if (((this[-0x98] == (ICKvpExchangeVdevDevice)0x0) ||
      (this[-0x97] == (ICKvpExchangeVdevDevice)0x0)) ||
     (this[-0x96] == (ICKvpExchangeVdevDevice)0x0)) {
    uVar1 = VmlIsDebugTraceEnabled(0x8102);
    if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
      VmlDebugTrace(0x8102,L"[ICKvpExchangeVdevDevice::EnumerateKvpItem] VDEV is not online\n",uVar7
                    ,uVar9);
    }
    ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_KVP_EXCHANGE_NOT_ONLINE_ERROR,false,
               *(IVirtualDeviceRepository **)(this + -0x78),(ushort *)0x0,(ushort *)0x0,
               (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
    lVar2 = -0x7fffbffb;
    goto LAB_180014918;
  }
  if ((*(int *)(this + 8) != 0) && (param_1 < 3)) {
    ICLogError((_EVENT_DESCRIPTOR *)&MSWVMIC_KVP_EXCHANGE_NOT_SUPPORTED_SHIELDED_VM_ERROR,false,
               *(IVirtualDeviceRepository **)(this + -0x78),(ushort *)0x0,(ushort *)0x0,
               (ushort *)0x0,(ushort *)0x0,(ushort *)0x0);
    lVar2 = -0x7ff8ffce;
    goto LAB_180014918;
  }
  psz = operator_new__(0x200,&std::nothrow);
  uVar8 = (undefined1)uVar9;
  if (psz == (OLECHAR *)0x0) {
    lVar2 = -0x7ff8fff2;
    goto LAB_180014918;
  }
  pOVar4 = operator_new__(0x800,&std::nothrow);
  if (pOVar4 == (OLECHAR *)0x0) {
LAB_180014713:
    lVar2 = -0x7ff8fff2;
  }
  else {
    local_90 = (LPCRITICAL_SECTION)(this + -0xc0);
    EnterCriticalSection(local_90);
    this_00 = *(ICKvpExchangeParent **)(this + -0xd0);
    if (this_00 == (ICKvpExchangeParent *)0x0) {
      lVar2 = -0x7fffbffb;
    }
    else {
      __castguard_slow_path_check_fastfail(*(longlong *)this_00,8,0);
      lVar2 = ICKvpExchangeParent::Enumerate
                        (this_00,local_94,local_a0[2],(bool)uVar8,local_a4 != 0,(ushort *)psz,
                         local_a0 + 1,&local_a8,pOVar4,local_a0);
      uVar6 = local_a8;
    }
    LeaveCriticalSection(local_90);
    if (-1 < lVar2) {
      pOVar5 = SysAllocString(psz);
      *param_4 = (ushort *)pOVar5;
      if (pOVar5 != (BSTR)0x0) {
        psz_00 = pOVar4;
        if (1 < uVar6 - 1) {
          if (uVar6 == 4) {
            iVar3 = _o__ultow_s(*(undefined4 *)pOVar4,local_88,0x20,10);
          }
          else {
            if (uVar6 != 0xb) {
              wil::details::in1diag3::Log_Hr
                        (unaff_retaddr,0x2b4,
                         "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangevdevdevice.cpp"
                         ,-0x7fff0001);
              uVar1 = VmlIsDebugTraceEnabled(0);
              if ((int)CONCAT71(extraout_var,uVar1) != 0) {
                VmlDebugTrace(0,L"%hs(%u) : unexpected integer value : %hs == %d\n",
                              "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangevdevdevice.cpp"
                              ,0x2b4);
              }
              lVar2 = -0x7ff8fff3;
              goto LAB_1800148ae;
            }
            iVar3 = _o__ui64tow_s(*(undefined8 *)pOVar4,local_88,0x20,10);
          }
          if (iVar3 != 0) {
            lVar2 = -0x7fffbffb;
            goto LAB_1800148ae;
          }
          psz_00 = local_88;
        }
        pOVar5 = SysAllocString(psz_00);
        *param_5 = (ushort *)pOVar5;
        if (pOVar5 != (BSTR)0x0) {
          lVar2 = 0;
          goto LAB_1800148ae;
        }
      }
      goto LAB_180014713;
    }
  }
LAB_1800148ae:
  operator_delete__(psz);
  if (pOVar4 != (OLECHAR *)0x0) {
    operator_delete__(pOVar4);
  }
  if (-1 < lVar2) {
    return lVar2;
  }
LAB_180014918:
  if ((BSTR)*param_4 != (BSTR)0x0) {
    SysFreeString((BSTR)*param_4);
    *param_4 = (ushort *)0x0;
  }
  if ((BSTR)*param_5 != (BSTR)0x0) {
    SysFreeString((BSTR)*param_5);
    *param_5 = (ushort *)0x0;
  }
  return lVar2;
}

