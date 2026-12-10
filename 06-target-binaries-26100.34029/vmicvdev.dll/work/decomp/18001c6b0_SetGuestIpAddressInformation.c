
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl ICKvpExchangeParent::SetGuestIpAddressInformation(unsigned short const *
   __ptr64,unsigned char,int,unsigned short const * __ptr64,unsigned short const * __ptr64,unsigned
   short const * __ptr64,unsigned short const * __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeParent::SetGuestIpAddressInformation
          (ICKvpExchangeParent *this,ushort *param_1,uchar param_2,int param_3,ushort *param_4,
          ushort *param_5,ushort *param_6,ushort *param_7)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  long lVar5;
  longlong *plVar6;
  undefined1 auStackY_a8 [32];
  ushort *local_68;
  ushort *local_60;
  ushort *local_58;
  ushort *local_50;
  ushort *local_48;
  uchar local_40 [8];
  int local_38 [2];
  _Ref_count_obj2<ICKvpIPAddressInformation> *local_30;
  longlong *plStack_28;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStackY_a8;
  local_50 = param_4;
  local_58 = param_5;
  local_60 = param_6;
  local_68 = param_7;
  local_48 = param_1;
  local_40[0] = param_2;
  local_38[0] = param_3;
  local_30 = operator_new(0xd0);
  plVar6 = (longlong *)
           std::_Ref_count_obj2<ICKvpIPAddressInformation>::
           _Ref_count_obj2<ICKvpIPAddressInformation><unsigned_short_const*___ptr64&___ptr64,unsigned_char&___ptr64,int&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64,unsigned_short_const*___ptr64&___ptr64>
                     (local_30,&local_48,local_40,local_38,&local_50,&local_58,&local_60,&local_68);
  local_30 = (_Ref_count_obj2<ICKvpIPAddressInformation> *)(plVar6 + 2);
  plStack_28 = plVar6;
  lVar5 = SetGuestIpAddressInformationInternal(this,(ICKvpIPAddressInformation *)local_30);
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar6 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*plVar6)(plVar6);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 8))(plVar6);
      }
    }
  }
  return lVar5;
}

