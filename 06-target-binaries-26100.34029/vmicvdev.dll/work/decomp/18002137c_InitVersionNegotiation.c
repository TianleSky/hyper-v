
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: bool __cdecl ICEndpoint::InitVersionNegotiation(unsigned int,bool & __ptr64,bool &
   __ptr64) __ptr64 */

bool __thiscall
ICEndpoint::InitVersionNegotiation(ICEndpoint *this,uint param_1,bool *param_2,bool *param_3)

{
  LPCRITICAL_SECTION lpCriticalSection;
  bool bVar1;
  long lVar2;
  undefined2 *_Dst;
  ushort *_Dst_00;
  undefined8 uVar3;
  ICEndpoint *pIVar4;
  bool bVar5;
  uint uVar6;
  void *unaff_retaddr;
  undefined1 auStackY_a8 [32];
  bool local_68;
  bool local_67 [3];
  uint local_64;
  bool *local_60;
  undefined2 *local_58;
  ushort *local_50;
  ulonglong local_48;
  
  local_48 = __security_cookie ^ (ulonglong)auStackY_a8;
  bVar5 = false;
  *param_2 = false;
  *param_3 = false;
  lpCriticalSection = (LPCRITICAL_SECTION)(this + 0xa8);
  local_60 = param_3;
  EnterCriticalSection(lpCriticalSection);
  if (*(ushort *)(this + 0xf8) == 0) {
    LeaveCriticalSection(lpCriticalSection);
    wil::details::in1diag3::Log_Win32Msg
              (unaff_retaddr,0x58e,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0x32,
               "No supported message versions");
  }
  else {
    uVar6 = (uint)*(ushort *)(this + 0xf8) * 4 + 0x10;
    _Dst = operator_new__((ulonglong)uVar6,&std::nothrow);
    local_58 = _Dst;
    if (_Dst == (undefined2 *)0x0) {
      LeaveCriticalSection(lpCriticalSection);
      wil::details::in1diag3::
      Log_IfNullAllocMsg<std::unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_>,0>
                (unaff_retaddr,0x599,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
                 (unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_> *)&local_58,
                 "Failed to allocate request message buffer");
    }
    else {
      memset(_Dst,0,(ulonglong)uVar6);
      *_Dst = 2;
      *(undefined1 **)(_Dst + 4) = &DAT_300000001;
      _Dst[1] = *(undefined2 *)(this + 0xf8);
      memcpy(_Dst + 8,*(void **)(this + 0x100),(ulonglong)*(ushort *)(this + 0xf8) << 2);
      LeaveCriticalSection(lpCriticalSection);
      _Dst_00 = operator_new__(0x33ec,&std::nothrow);
      local_50 = _Dst_00;
      if (_Dst_00 == (ushort *)0x0) {
        wil::details::in1diag3::
        Log_IfNullAllocMsg<std::unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_>,0>
                  (unaff_retaddr,0x5b1,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
                   (unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_> *)
                   &local_50,"Failed to allocate response message buffer");
      }
      else {
        local_64 = 0x33ec;
        memset(_Dst_00,0,0x33ec);
        uVar3 = 0;
        pIVar4 = this;
        lVar2 = MsgTransactRequest(this,0,_Dst,uVar6,_Dst_00,&local_64,0,60000);
        if (lVar2 < 0) {
          wil::details::in1diag3::Log_HrMsg
                    (unaff_retaddr,0x5c4,"onecore\\vm\\ic\\framework\\icendpoint.cpp",lVar2,
                     "MsgTransactRequest failed");
        }
        else {
          uVar3 = EpIcMsgCheckIcMsgNegotiate(pIVar4,uVar3,_Dst_00,(ulonglong)local_64);
          if ((char)uVar3 == '\0') {
            wil::details::in1diag3::Log_Win32Msg
                      (unaff_retaddr,0x5d1,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0x32,
                       "Received invalid negotiate message");
          }
          else {
            local_68 = false;
            local_67[0] = false;
            local_64 = 0;
            local_58 = (undefined2 *)((ulonglong)local_58 & 0xffffffff00000000);
            bVar1 = ICVersionSelect(2,(_IC_VERSION *)&gm_SupportedFrameworkVersions,*_Dst_00,
                                    (_IC_VERSION *)(_Dst_00 + 4),(_IC_VERSION *)&local_64,&local_68)
            ;
            if (bVar1) {
              EnterCriticalSection(lpCriticalSection);
              bVar1 = ICVersionSelect(*(ushort *)(this + 0xf8),*(_IC_VERSION **)(this + 0x100),
                                      _Dst_00[1],
                                      (_IC_VERSION *)(_Dst_00 + ((ulonglong)*_Dst_00 + 2) * 2),
                                      (_IC_VERSION *)&local_58,local_67);
              if (bVar1) {
                *(uint *)(this + 0x108) = local_64;
                *(undefined4 *)(this + 0x10c) = local_58._0_4_;
                LeaveCriticalSection(lpCriticalSection);
                if ((local_68 != false) && (local_67[0] != false)) {
                  bVar5 = true;
                }
                *local_60 = bVar5;
                *param_2 = true;
                bVar5 = true;
              }
              else {
                LeaveCriticalSection(lpCriticalSection);
                wil::details::in1diag3::Log_Win32Msg
                          (unaff_retaddr,0x5fa,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0x32,
                           "Version negotiation reply contains an unsupported message version: %u.%u"
                          );
              }
              operator_delete__(_Dst_00);
              operator_delete__(_Dst);
              return bVar5;
            }
            wil::details::in1diag3::Log_Win32Msg
                      (unaff_retaddr,0x5e7,"onecore\\vm\\ic\\framework\\icendpoint.cpp",0x32,
                       "Version negotiation reply contains an unsupported framework version: %u.%u")
            ;
          }
        }
        operator_delete__(_Dst_00);
      }
      operator_delete__(_Dst);
    }
  }
  return false;
}

