
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual long __cdecl ConfigurationSchema<struct
   Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<class
   ICVdevDeviceBase>::Initialize(struct IVirtualDeviceRepository * __ptr64,unsigned __int64,struct
   IUnknown * __ptr64) __ptr64 */

long __thiscall
ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>
::Initialize(Mixin<ICVdevDeviceBase> *this,IVirtualDeviceRepository *param_1,__uint64 param_2,
            IUnknown *param_3)

{
  char cVar1;
  long lVar2;
  int iVar3;
  char *pcVar4;
  Mixin<ICVdevDeviceBase> *pMVar5;
  void *unaff_retaddr;
  undefined1 auStack_98 [48];
  Mixin<ICVdevDeviceBase> *local_68;
  IVirtualDeviceRepository *local_60;
  vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
  local_58 [24];
  IVirtualDeviceRepository *local_40;
  undefined4 local_38 [2];
  IVirtualDeviceRepository *local_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStack_98;
  local_40 = param_1;
  lVar2 = ICVdevDeviceBase::Initialize((ICVdevDeviceBase *)this,param_1,param_2,param_3);
  if (lVar2 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x1fe,"onecore\\vm\\dv\\inc\\VirtualDevice.h",lVar2);
  }
  local_30 = (IVirtualDeviceRepository *)0x0;
  local_38[0] = 0xffffffff;
  iVar3 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,0,0);
  local_30 = (IVirtualDeviceRepository *)0x0;
  if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x203,"onecore\\vm\\dv\\inc\\VirtualDevice.h",iVar3);
  }
  local_30 = param_1;
  iVar3 = (**(code **)(*(longlong *)param_1 + 0x38))(param_1,0x100,0x100,local_38);
  if (iVar3 < 0) {
    lVar2 = wil::verify_hresult<long>(iVar3);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x20d,"onecore\\vm\\dv\\inc\\VirtualDevice.h",lVar2);
  }
  pMVar5 = this + 0x90;
  local_68 = pMVar5;
  pcVar4 = (char *)Marshal::
                   FromRepositoryXml<IVirtualDeviceRepository*___ptr64&___ptr64,Config::Devices::IC::KvpExchangeIc>
                             (&local_60,(KvpExchangeIc *)&local_40,(UnmarshalFlags)pMVar5);
  cVar1 = *pcVar4;
  std::
  vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
  ::
  ~vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
            (local_58);
  if (cVar1 == '\0') {
    lVar2 = wil::verify_hresult<long>(-0x7ff8fff3);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x217,"onecore\\vm\\dv\\inc\\VirtualDevice.h",lVar2);
  }
  *(undefined4 *)pMVar5 = local_38[0];
  if (param_1 != (IVirtualDeviceRepository *)0x0) {
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
  }
  return 0;
}

