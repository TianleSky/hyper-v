////////// WriteCrashRegister  full-scope: GuestCrashManager @ 1400b2d20 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl GuestCrashManager::WriteCrashRegister(unsigned int,enum
   _HV_REGISTER_NAME,union _HV_REGISTER_VALUE const & __ptr64) __ptr64 */

long __thiscall
GuestCrashManager::WriteCrashRegister
          (GuestCrashManager *this,uint param_1,_HV_REGISTER_NAME param_2,
          _HV_REGISTER_VALUE *param_3)

{
  GuestCrashManager *pGVar1;
  ushort *puVar2;
  longlong lVar3;
  ushort uVar4;
  _GUID *p_Var5;
  _tlgWrapperByVal<1> _Var6;
  bool bVar7;
  char cVar8;
  _HV_REGISTER_VALUE *p_Var9;
  char *pcVar10;
  _GUID *p_Var11;
  VmWorkerTrace *this_00;
  _tlgProvider_t *p_Var12;
  undefined8 uVar13;
  _EVENT_DESCRIPTOR *this_01;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *this_02;
  __uint64 _Var14;
  uint uVar15;
  uint uVar16;
  wchar_t *pwVar17;
  _GUID *p_Var18;
  code *pcVar19;
  longlong *plVar20;
  int iVar21;
  int iVar22;
  long lVar23;
  void *unaff_retaddr;
  uint local_res10 [6];
  undefined1 auStackY_568 [32];
  _tlgWrapperByVal<1> local_4a8;
  _tlgWrapperByVal<1> local_4a6;
  _tlgWrapperByVal<1> local_4a5;
  _tlgWrapperByVal<1> local_4a4 [4];
  uint local_4a0;
  uint local_49c;
  uint local_498;
  uint local_494;
  uint local_490;
  uint local_48c;
  _GUID *local_488;
  ushort *local_480;
  uint local_478;
  GuestCrashManager *local_470;
  uint *local_468;
  GuestCrashManager *local_450;
  uint local_448 [2];
  GuestCrashManager *local_440;
  uint local_438;
  uint local_434;
  uint local_430;
  undefined4 local_42c;
  uint local_428;
  uint local_424;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_420 [32];
  _GUID *local_400 [2];
  __uint64 local_3f0 [2];
  __uint64 local_3e0 [2];
  __uint64 local_3d0 [2];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_3c0 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_3a0 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_380 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_360 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_340 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_320 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_300 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_2e0 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_2c0 [32];
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_2a0 [64];
  uint local_260 [2];
  __uint64 local_258 [2];
  undefined4 local_248;
  undefined4 local_244;
  char *local_240;
  uchar local_238 [8];
  __uint64 local_230;
  __uint64 local_228;
  __uint64 local_220;
  _GUID *local_218;
  uint local_210;
  uint local_20c;
  undefined8 local_e8;
  undefined8 uStack_e0;
  int local_d8 [2];
  _GUID *local_d0;
  __uint64 local_c8;
  _RTL_SRWLOCK local_c0;
  _GUID local_b8;
  __uint64 local_a8;
  __uint64 local_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  longlong local_88;
  undefined8 local_80;
  int local_78 [4];
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 local_50;
  ulonglong local_48;
  
  local_48 = __security_cookie ^ (ulonglong)auStackY_568;
  uVar13 = 0;
  lVar23 = 0;
  local_c0.Ptr = (PVOID)0x0;
  p_Var9 = param_3;
  local_res10[0] = param_1;
  local_450 = this;
  wil::AcquireSRWLockExclusive(&local_c0);
  iVar21 = 4;
  if (param_2 - 0x210 < 5) {
    *(undefined8 *)(this + (ulonglong)(param_2 - 0x210) * 8 + 0x48) = *(undefined8 *)param_3;
  }
  else {
    if (param_2 != 0x215) {
      lVar23 = -0x7ff8ffa9;
LAB_1400b3d48:
      wil::details::
      unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
      ::
      ~unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                ((unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                  *)&local_c0);
      return lVar23;
    }
    puVar2 = *(ushort **)param_3;
    local_480 = puVar2;
    if (((ulonglong)puVar2 & ~*(ulonglong *)(this + 0x78)) == 0) {
      this[0x74] = (GuestCrashManager)0x1;
      if (((longlong)puVar2 < 0) && (*(uint *)(this + 0x70) < 2)) {
        LOCK();
        pGVar1 = this + 0x70;
        iVar22 = *(int *)pGVar1;
        *(int *)pGVar1 = *(int *)pGVar1 + 1;
        UNLOCK();
        if (iVar22 + 1U < 3) {
          local_b8.Data4 = *(uchar (*) [8])(this + 0x48);
          local_a8 = *(__uint64 *)(this + 0x50);
          local_a0 = *(__uint64 *)(this + 0x58);
          local_c8 = *(__uint64 *)(this + 0x60);
          local_d0 = *(_GUID **)(this + 0x68);
          local_d8[0] = 0;
          local_b8.Data1 = 0;
          pGVar1 = this + 0x38;
          p_Var11 = &local_b8;
          local_440 = pGVar1;
          (**(code **)(**(longlong **)(*(longlong *)pGVar1 + 0x430) + 0x50))
                    (*(longlong **)(*(longlong *)pGVar1 + 0x430),local_d8);
          local_468 = local_res10;
          local_470 = this;
          _Var6 = (_tlgWrapperByVal<1>)
                  <lambda_435b4ec2a75b9b6b0ddb19993033b763>::operator()(&local_470);
          uStack_90 = 0;
          local_88 = 0;
          local_80 = 0xf;
          local_98 = 0;
          if (((local_d8[0] == 0) && (((ulonglong)puVar2 >> 0x3e & 1) != 0)) &&
             (local_d0 != (_GUID *)0x0)) {
            local_488 = local_d0;
            if ((_GUID *)0x1000 < local_d0) {
              local_488 = (_GUID *)0x1000;
            }
            std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::resize
                      ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_98,
                       (__uint64)local_488,(char)p_Var11);
            plVar20 = *(longlong **)(*(longlong *)pGVar1 + 0x3e0);
            pcVar19 = *(code **)(*plVar20 + 0xe0);
            p_Var9 = (_HV_REGISTER_VALUE *)
                     std::_String_val<std::_Simple_types<char>_>::_Myptr
                               ((_String_val<std::_Simple_types<char>_> *)&local_98);
            p_Var11 = local_488;
            uVar16 = (*pcVar19)(plVar20);
            if ((int)uVar16 < 0) {
              p_Var9 = (_HV_REGISTER_VALUE *)(ulonglong)uVar16;
              wil::details::in1diag3::_Log_Hr
                        (unaff_retaddr,0x1cb,"onecore\\vm\\worker\\wpcore\\guestcrashmanager.cpp",
                         uVar16);
              pcVar10 = std::_String_val<std::_Simple_types<char>_>::_Myptr
                                  ((_String_val<std::_Simple_types<char>_> *)&local_98);
              local_88 = 0;
              *pcVar10 = '\0';
              p_Var11 = (_GUID *)(ulonglong)uVar16;
              Vml::FormatString((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                                &local_98,"Guest crash message is not available, error 0x%08x");
            }
            else {
              pcVar10 = std::_String_val<std::_Simple_types<char>_>::_Myptr
                                  ((_String_val<std::_Simple_types<char>_> *)&local_98);
              _Var14 = 0xffffffffffffffff;
              do {
                _Var14 = _Var14 + 1;
              } while (pcVar10[_Var14] != '\0');
              std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::resize
                        ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                         &local_98,_Var14,(char)p_Var11);
              local_c8 = 0;
              local_d0 = (_GUID *)0x0;
            }
          }
          uVar16 = (uint)((ulonglong)puVar2 >> 0x20);
          local_260[0] = uVar16 >> 0x1a & 7;
          local_258[0] = 0;
          uVar15 = 0x70000;
          local_258[0] = (**(code **)(*(longlong *)
                                       (*(longlong *)(*(longlong *)pGVar1 + 0x400) + 0x18) + 0x10))
                                   ();
          local_488 = (_GUID *)(ulonglong)(byte)_Var6;
          local_480 = (ushort *)(*(longlong *)pGVar1 + 0x478);
          this_01 = (_EVENT_DESCRIPTOR *)(*(longlong *)pGVar1 + 0x10);
          local_450 = (GuestCrashManager *)VirtualMachine::GetVmName((VirtualMachine *)this_01);
          VmEventWriteAndReport<unsigned_short_const*___ptr64,unsigned_short_const*___ptr64,unsigned___int64&___ptr64,unsigned___int64&___ptr64,unsigned___int64&___ptr64,unsigned___int64&___ptr64,unsigned___int64&___ptr64,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>&___ptr64,unsigned_int&___ptr64,unsigned___int64&___ptr64,unsigned___int64>
                    (this_01,uVar15,p_Var11,(ushort *)p_Var9,(ushort **)&local_450,&local_480,
                     (__uint64 *)local_b8.Data4,&local_a8,&local_a0,&local_c8,(__uint64 *)&local_d0,
                     (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_98,
                     local_260,local_258,(__uint64 *)&local_488);
          local_e8 = 0;
          uStack_e0 = 0;
          std::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                    ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470,(ushort *)L"Name");
          std::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          _Try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,unsigned_short_const_(&___ptr64)[19]>
                    ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8,local_420,(ushort *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              *)&local_470);
          Vml::MultiByteToWide
                    ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)local_420,
                     (uint)&local_98);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470,(ushort *)L"CrashMessage");
          std::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                    ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)local_3d0,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate(local_420);
          std::to_wstring((uint)local_420);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470,(ushort *)L"PreOsId");
          std::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                    ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)local_3e0,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate(local_420);
          std::to_wstring((__uint64)local_420);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470,(ushort *)L"GuestOsId");
          std::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                    ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)local_3f0,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate(local_420);
          p_Var11 = (_GUID *)std::to_wstring((__uint64)local_420);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470,(ushort *)L"vpVtl");
          std::
          map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                    ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)local_400,
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)&local_470);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              *)&local_470);
          this_02 = local_420;
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate(this_02);
          this_00 = wil::details::static_lazy<VmWorkerTrace>::get
                              ((static_lazy<VmWorkerTrace> *)this_02,
                               <lambda_f90d4020ca5a3ee22356c2a70c24b4bd>::<lambda_invoker_cdecl>);
          p_Var18 = (_GUID *)0x400000000000;
          bVar7 = wil::TraceLoggingProvider::IsEnabled_
                            ((TraceLoggingProvider *)this_00,'\x04',0x400000000000);
          if (bVar7) {
            local_4a0 = 0;
            local_49c = 0;
            local_498 = 0;
            local_494 = 0;
            local_488 = (_GUID *)0x0;
            local_490 = 0;
            local_48c = 0;
            uVar4 = (ushort)(local_258[0] >> 0x30);
            local_478 = uVar4 & 0x7fff;
            if (-1 < (longlong)local_258[0]) {
              local_4a0 = (uint)local_258[0] & 0xffff;
              local_49c = (uint)(local_258[0] >> 0x10) & 0xff;
              local_498 = (uint)(local_258[0] >> 0x20) & 0xff;
              local_494 = (uint)(local_258[0] >> 0x18) & 0xff;
              uVar15 = (uint)(byte)(local_258[0] >> 0x28);
            }
            else {
              local_490 = (uint)local_258[0] & 0xffff;
              local_488 = (_GUID *)(local_258[0] >> 0x10);
              local_48c = uVar4 & 0xff;
              uVar15 = (byte)(local_258[0] >> 0x38) & 0x7f;
            }
            p_Var5 = local_488;
            local_4a8 = (_tlgWrapperByVal<1>)(-1 >= (longlong)local_258[0]);
            p_Var12 = VmWorkerTrace::Provider();
            if ((4 < *(uint *)p_Var12) &&
               (cVar8 = _tlgKeywordOn(p_Var12,0x400000000000), cVar8 != '\0')) {
              local_434 = local_48c;
              local_430 = local_490;
              local_42c = SUB84(p_Var5,0);
              local_428 = local_494;
              local_424 = local_498;
              local_438 = local_49c;
              local_448[0] = local_4a0;
              local_440 = (GuestCrashManager *)CONCAT44(local_440._4_4_,uVar15);
              local_450 = (GuestCrashManager *)CONCAT44(local_450._4_4_,local_478);
              local_4a5 = local_4a8;
              local_480 = (ushort *)CONCAT44(local_480._4_4_,local_260[0]);
              local_4a4[0] = (_tlgWrapperByVal<1>)((byte)((ulonglong)puVar2 >> 0x3d) & 1);
              local_400[0] = local_d0;
              local_3f0[0] = local_c8;
              local_3e0[0] = local_a0;
              local_3d0[0] = local_a8;
              local_420[0] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[0];
              local_420[1] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[1];
              local_420[2] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[2];
              local_420[3] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[3];
              local_420[4] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[4];
              local_420[5] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[5];
              local_420[6] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[6];
              local_420[7] = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              )local_b8.Data4[7];
              local_470 = (GuestCrashManager *)(*(longlong *)pGVar1 + 0x468);
              local_4a6 = _Var6;
              _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
              ::
              Write<_tlgWrapperByRef<16>,_tlgWrapperByVal<8>,_tlgWrapperByVal<8>,_tlgWrapperByVal<8>,_tlgWrapperByVal<8>,_tlgWrapperByVal<8>,_tlgWrapperByVal<1>,_tlgWrapperByVal<4>,_tlgWrapperByVal<1>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<4>,_tlgWrapperByVal<1>_>
                        (p_Var12,&DAT_1402e0fa8,p_Var18,p_Var11,(_tlgWrapperByRef<16> *)&local_470,
                         (_tlgWrapperByVal<8> *)local_420,(_tlgWrapperByVal<8> *)local_3d0,
                         (_tlgWrapperByVal<8> *)local_3e0,(_tlgWrapperByVal<8> *)local_3f0,
                         (_tlgWrapperByVal<8> *)local_400,local_4a4,
                         (_tlgWrapperByVal<4> *)&local_480,&local_4a5,
                         (_tlgWrapperByVal<4> *)&local_450,(_tlgWrapperByVal<4> *)&local_440,
                         (_tlgWrapperByVal<4> *)local_448,(_tlgWrapperByVal<4> *)&local_438,
                         (_tlgWrapperByVal<4> *)&local_424,(_tlgWrapperByVal<4> *)&local_428,
                         (_tlgWrapperByVal<4> *)&local_42c,(_tlgWrapperByVal<4> *)&local_430,
                         (_tlgWrapperByVal<4> *)&local_434,&local_4a6);
            }
            pwVar17 = L"true";
            local_470 = (GuestCrashManager *)0x1402800e0;
            if (((ulonglong)puVar2 & 0x2000000000000000) == 0) {
              local_470 = (GuestCrashManager *)0x1402800f0;
            }
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_420,(ushort *)L"NoCrashDump");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::try_emplace<unsigned_short_const*___ptr64>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_3c0,(ushort **)local_420);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_420);
            if (!(bool)local_4a8) {
              pwVar17 = L"false";
            }
            local_470 = (GuestCrashManager *)pwVar17;
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_3c0,(ushort *)L"Osinfo_IsOpenSource");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::try_emplace<unsigned_short_const*___ptr64>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_3a0,(ushort **)local_3c0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_3c0);
            std::to_wstring((uint)local_3c0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_3a0,(ushort *)L"Osinfo_VendorID");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_380,local_3a0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_3a0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_3c0);
            std::to_wstring((uint)local_3a0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_380,(ushort *)L"osinfo_OSID");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_360,local_380);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_380);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_3a0);
            std::to_wstring((uint)local_380);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_360,(ushort *)L"Osinfo_WindowsBuildNumber");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_340,local_360);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_360);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_380);
            std::to_wstring((uint)local_360);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_340,(ushort *)L"Osinfo_WindowsServiceVersion");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_320,local_340);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_340);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_360);
            std::to_wstring((uint)local_340);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_320,(ushort *)L"Osinfo_WindowsMajorVersion");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_300,local_320);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_320);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_340);
            std::to_wstring((uint)local_320);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_300,(ushort *)L"Osinfo_WindowsMinorVersion");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_2e0,local_300);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_300);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_320);
            std::to_wstring((uint)local_300);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_2e0,(ushort *)L"Osinfo_OpenVersion");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_2c0,local_2e0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_2e0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_300);
            std::to_wstring((uint)local_2e0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_2c0,(ushort *)L"Osinfo_OpenVendorSpecific1");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,local_2a0,local_2c0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_2c0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_2e0);
            std::to_wstring((uint)local_2c0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_2a0,(ushort *)L"Osinfo_OpenVendorSpecific2");
            std::
            map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
            ::
            try_emplace<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>
                      ((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                        *)&local_e8,
                       (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                        *)local_78,local_2a0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_2a0);
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::_Tidy_deallocate(local_2c0);
          }
          memset(&local_248,0,0x158);
          local_248 = 2;
          uVar16 = uVar16 >> 0x1d & 1;
          local_244 = 1;
          if (uVar16 != 0) {
            local_244 = 3;
          }
          local_20c = (uint)(byte)_Var6;
          local_210 = local_260[0];
          local_238[0] = local_b8.Data4[0];
          local_238[1] = local_b8.Data4[1];
          local_238[2] = local_b8.Data4[2];
          local_238[3] = local_b8.Data4[3];
          local_238[4] = local_b8.Data4[4];
          local_238[5] = local_b8.Data4[5];
          local_238[6] = local_b8.Data4[6];
          local_238[7] = local_b8.Data4[7];
          local_230 = local_a8;
          local_228 = local_a0;
          local_220 = local_c8;
          local_218 = local_d0;
          if (local_88 != 0) {
            local_240 = std::_String_val<std::_Simple_types<char>_>::_Myptr
                                  ((_String_val<std::_Simple_types<char>_> *)&local_98);
          }
          VirtualMachine::SignalGuestCrash
                    ((VirtualMachine *)(*(longlong *)(this + 0x38) + 0x28),
                     (_GUEST_CRASH_INFO *)&local_248);
          if (_Var6 == (_tlgWrapperByVal<1>)0x2) {
            iVar22 = iVar21;
            iVar21 = 0x25;
          }
          else {
            iVar22 = (uVar16 != 0) + 1;
          }
          cVar8 = (**(code **)(**(longlong **)(*(longlong *)(this + 0x38) + 0x550) + 0x178))();
          if (cVar8 != '\0') {
            local_68 = 0;
            uStack_60 = 0;
            local_58 = 0;
            local_50 = 0;
            local_78[1] = 1;
            local_78[2] = 0;
            local_78[0] = iVar21;
            local_78[3] = iVar22;
            VirtualMachine::SignalGuestStop
                      (*(VirtualMachine **)(this + 0x38),
                       (((ulonglong)puVar2 & 0x2000000000000000) != 0) + 3,true,
                       (VmStopContext *)local_78,(ushort *)L"GuestCrashManager::WriteCrashRegister")
            ;
            std::
            vector<Schema::Responses::Attribution::AttributionRecord,std::allocator<Schema::Responses::Attribution::AttributionRecord>_>
            ::_Tidy((vector<Schema::Responses::Attribution::AttributionRecord,std::allocator<Schema::Responses::Attribution::AttributionRecord>_>
                     *)&local_68);
          }
          lVar3 = *(longlong *)(this + 0x38);
          Marshal::DelayedBase<void,Marshal::Details::DelayedJsonTraits>::
          DelayedBase<void,Marshal::Details::DelayedJsonTraits><std::map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>&___ptr64>
                    ((DelayedBase<void,Marshal::Details::DelayedJsonTraits> *)local_2a0,
                     (map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8);
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)local_78,(ushort *)L"Critical Events");
          VmPeriodicTraceLogger::AddEvent
                    ((VmPeriodicTraceLogger *)(lVar3 + 0x900),
                     (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      *)local_78,(DelayedBase<void,Marshal::Details::DelayedJsonTraits> *)local_2a0)
          ;
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Tidy_deallocate((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                              *)local_78);
          Marshal::DelayedBase<Config::Devices::Device,Marshal::Details::DelayedXmlTraits>::
          ~DelayedBase<Config::Devices::Device,Marshal::Details::DelayedXmlTraits>
                    ((DelayedBase<Config::Devices::Device,Marshal::Details::DelayedXmlTraits> *)
                     local_2a0);
          std::
          _Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
          ::
          _Erase_head<std::allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>,void*___ptr64>_>_>
                    ((_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                      *)&local_e8,
                     (allocator<std::_Tree_node<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>,void*___ptr64>_>
                      *)&local_e8);
          std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::_Tidy_deallocate
                    ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_98);
          goto LAB_1400b3d48;
        }
      }
    }
    else {
      if (g_BreakOnChildAssert == 0) {
        uVar13 = 0x4000;
      }
      iVar21 = VmlIsDebugTraceEnabled(uVar13);
      if (iVar21 != 0) {
        VmlDebugTraceEx(~-(uint)(g_BreakOnChildAssert != 0) & 0x4000,
                        &PTR_u_Unexpected_erro_1402716e0);
      }
    }
  }
  wil::details::
  unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
  ::
  ~unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
            ((unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
              *)&local_c0);
  return 0;
}

