////////// PowerOnHandler @ 18001f490 (size=1735) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* private: long __cdecl DynMemDevice::PowerOnHandler(struct IVirtualDeviceRepository * __ptr64,enum
   VDEVStateFlags) __ptr64 */

long __thiscall
DynMemDevice::PowerOnHandler
          (DynMemDevice *this,IVirtualDeviceRepository *param_1,VDEVStateFlags param_2)

{
  char cVar1;
  int iVar2;
  long lVar3;
  _GUID *p_Var4;
  _tlgWrapSz<char> *p_Var5;
  _EVENT_DESCRIPTOR *this_00;
  uint uVar6;
  _EVENT_DESCRIPTOR *this_01;
  _GUID *in_R9;
  void *unaff_retaddr;
  undefined1 auStackY_228 [32];
  int local_1d8 [2];
  ushort *local_1d0;
  _GUID *local_1c8;
  _tlgWrapSz<char> local_1c0 [8];
  _tlgWrapSz<char> local_1b8 [16];
  DynMemDevice *local_1a8 [2];
  longlong *local_198;
  DynMemDevice *local_190;
  DynMemDevice *local_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_148;
  undefined8 local_144;
  undefined8 uStack_13c;
  undefined8 local_134;
  undefined8 uStack_12c;
  undefined4 local_124;
  undefined2 local_120;
  wchar_t *local_a8;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  longlong *local_78;
  undefined8 local_70;
  int local_68 [16];
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStackY_228;
  local_70 = 0xffffffffffffffff;
  p_Var4 = (_GUID *)0x40;
  memset(local_68,0,0x40);
  (**(code **)(**(longlong **)(this + 0x138) + 0x50))();
  if (local_68[0] != 0) {
    local_78 = (longlong *)((ulonglong)local_78 & 0xffffffff00000000);
    uVar6 = (uint)&local_78;
    iVar2 = (**(code **)(**(longlong **)(this + 0x128) + 0x38))();
    if (iVar2 < 0) {
      if (2 < DAT_18004e168) {
        cVar1 = _tlgKeywordOn();
        if (cVar1 != '\0') {
          local_1d8[0] = iVar2;
          local_1c8 = VirtualDeviceBase::GetVmId((VirtualDeviceBase *)(this + 0x18));
          local_1d0 = (ushort *)CONCAT44(local_1d0._4_4_,0x291);
          p_Var4 = (_GUID *)_tlgWrapSz<char>::_tlgWrapSz<char>
                                      (local_1c0,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp")
          ;
          p_Var5 = (_tlgWrapSz<char> *)
                   _tlgWrapSz<char>::_tlgWrapSz<char>(local_1b8,"DynMemDevice::PowerOnHandler");
          _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
          ::
          Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                    ((_tlgProvider_t *)&local_1d0,&DAT_180045967,p_Var4,in_R9,p_Var5,
                     (_tlgWrapSz<char> *)p_Var4,(_tlgWrapperByVal<4> *)&local_1d0,
                     (_tlgWrapperByRef<16> *)&local_1c8,(_tlgWrapperByVal<4> *)local_1d8);
        }
      }
      lVar3 = wil::verify_hresult<long>(iVar2);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x292,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp",lVar3);
    }
    if ((int)local_78 != 0) {
      this_01 = (_EVENT_DESCRIPTOR *)(this + 0x18);
      this_00 = this_01;
      local_1c8 = (_GUID *)VirtualDeviceBase::GetVmIdString((VirtualDeviceBase *)this_01);
      local_1d0 = VirtualDeviceBase::GetVmName((VirtualDeviceBase *)this_00);
      VmEventWriteAndReport<unsigned_short_const*___ptr64,unsigned_short_const*___ptr64>
                (this_00,uVar6,p_Var4,(ushort *)in_R9,&local_1d0,(ushort **)&local_1c8);
      if (2 < DAT_18004e168) {
        cVar1 = _tlgKeywordOn();
        if (cVar1 != '\0') {
          local_1d0 = (ushort *)CONCAT44(local_1d0._4_4_,0x80070057);
          local_1c8 = VirtualDeviceBase::GetVmId((VirtualDeviceBase *)this_01);
          local_1d8[0] = 0x29f;
          p_Var4 = (_GUID *)_tlgWrapSz<char>::_tlgWrapSz<char>
                                      (local_1b8,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp")
          ;
          p_Var5 = (_tlgWrapSz<char> *)
                   _tlgWrapSz<char>::_tlgWrapSz<char>(local_1c0,"DynMemDevice::PowerOnHandler");
          _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
          ::
          Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                    ((_tlgProvider_t *)local_1d8,&DAT_180045967,p_Var4,in_R9,p_Var5,
                     (_tlgWrapSz<char> *)p_Var4,(_tlgWrapperByVal<4> *)local_1d8,
                     (_tlgWrapperByRef<16> *)&local_1c8,(_tlgWrapperByVal<4> *)&local_1d0);
        }
      }
      lVar3 = wil::verify_hresult<long>(-0x7ff8ffa9);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0x2a0,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp",lVar3);
    }
  }
  memset(local_1a8,0,0x130);
  local_78 = (longlong *)0x0;
  iVar2 = (**(code **)(**(longlong **)(this + 0x120) + 0x20))();
  if (iVar2 < 0) {
    if (2 < DAT_18004e168) {
      cVar1 = _tlgKeywordOn();
      if (cVar1 != '\0') {
        local_1d0 = (ushort *)CONCAT44(local_1d0._4_4_,iVar2);
        local_1c8 = VirtualDeviceBase::GetVmId((VirtualDeviceBase *)(this + 0x18));
        local_1d8[0] = 0x2ae;
        p_Var4 = (_GUID *)_tlgWrapSz<char>::_tlgWrapSz<char>
                                    (local_1b8,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp");
        p_Var5 = (_tlgWrapSz<char> *)
                 _tlgWrapSz<char>::_tlgWrapSz<char>(local_1c0,"DynMemDevice::PowerOnHandler");
        _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
        ::
        Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                  ((_tlgProvider_t *)local_1d8,&DAT_180045967,p_Var4,in_R9,p_Var5,
                   (_tlgWrapSz<char> *)p_Var4,(_tlgWrapperByVal<4> *)local_1d8,
                   (_tlgWrapperByRef<16> *)&local_1c8,(_tlgWrapperByVal<4> *)&local_1d0);
      }
    }
    lVar3 = wil::verify_hresult<long>(iVar2);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x2af,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp",lVar3);
  }
  if (this != (DynMemDevice *)0x0) {
    local_1a8[0] = this + 0x150;
  }
  local_190 = this + 0xa0;
  local_94 = 0x1000;
  local_90 = 0x1000;
  local_8c = 3;
  local_188 = this + 0x40;
  if (7 < *(ulonglong *)(this + 0x58)) {
    local_188 = *(DynMemDevice **)local_188;
  }
  local_180 = *(undefined8 *)(this + 0x60);
  uStack_178 = *(undefined8 *)(this + 0x68);
  local_170 = DYNMEM_DEVICE_ID;
  uStack_168 = DAT_180040360;
  local_198 = local_78;
  memset(&local_160,0,0xc0);
  local_160 = 1;
  local_15c = 0xc0;
  local_148 = 0;
  local_144 = _DYNMEM_CLASS_ID;
  uStack_13c = _UNK_180040188;
  local_134 = _DYNMEM_INSTANCE_ID;
  uStack_12c = _UNK_180040198;
  local_124 = 0;
  local_120 = 0;
  local_a8 = L"DynamicMemory";
  lVar3 = VMBusPipeIO::Initialize((VMBusPipeIO *)(this + 0x298),(Configuration *)local_1a8);
  if (-1 < lVar3) {
    if (local_78 != (longlong *)0x0) {
      (**(code **)(*local_78 + 0x10))();
    }
    if ((param_2 & 2) != 0) {
      lVar3 = Restore(this,param_1);
      if (lVar3 < 0) {
        if (2 < DAT_18004e168) {
          cVar1 = _tlgKeywordOn();
          if (cVar1 != '\0') {
            local_1d0 = (ushort *)CONCAT44(local_1d0._4_4_,lVar3);
            local_1c8 = VirtualDeviceBase::GetVmId((VirtualDeviceBase *)(this + 0x18));
            local_1d8[0] = 0x2d1;
            p_Var4 = (_GUID *)_tlgWrapSz<char>::_tlgWrapSz<char>
                                        (local_1b8,
                                         "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp");
            p_Var5 = (_tlgWrapSz<char> *)
                     _tlgWrapSz<char>::_tlgWrapSz<char>(local_1c0,"DynMemDevice::PowerOnHandler");
            _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
            ::
            Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                      ((_tlgProvider_t *)local_1d8,&DAT_180045967,p_Var4,in_R9,p_Var5,
                       (_tlgWrapSz<char> *)p_Var4,(_tlgWrapperByVal<4> *)local_1d8,
                       (_tlgWrapperByRef<16> *)&local_1c8,(_tlgWrapperByVal<4> *)&local_1d0);
          }
        }
        lVar3 = wil::verify_hresult<long>(lVar3);
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_Throw_Hr
                  (unaff_retaddr,0x2d2,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp",lVar3);
      }
    }
    iVar2 = (**(code **)(**(longlong **)(this + 0x140) + 0x58))();
    if (iVar2 == 0) {
      TimerStart(this);
    }
    lVar3 = SharedRegionManager::MapAllRegions((SharedRegionManager *)(this + 0x6c8));
    if (-1 < lVar3) {
      return 0;
    }
    if (2 < DAT_18004e168) {
      cVar1 = _tlgKeywordOn();
      if (cVar1 != '\0') {
        local_1d0 = (ushort *)CONCAT44(local_1d0._4_4_,lVar3);
        local_1c8 = VirtualDeviceBase::GetVmId((VirtualDeviceBase *)(this + 0x18));
        local_1d8[0] = 0x2e3;
        p_Var4 = (_GUID *)_tlgWrapSz<char>::_tlgWrapSz<char>
                                    (local_1b8,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp");
        p_Var5 = (_tlgWrapSz<char> *)
                 _tlgWrapSz<char>::_tlgWrapSz<char>(local_1c0,"DynMemDevice::PowerOnHandler");
        _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
        ::
        Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                  ((_tlgProvider_t *)local_1d8,&DAT_180045967,p_Var4,in_R9,p_Var5,
                   (_tlgWrapSz<char> *)p_Var4,(_tlgWrapperByVal<4> *)local_1d8,
                   (_tlgWrapperByRef<16> *)&local_1c8,(_tlgWrapperByVal<4> *)&local_1d0);
      }
    }
    lVar3 = wil::verify_hresult<long>(lVar3);
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x2e4,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp",lVar3);
  }
  if (2 < DAT_18004e168) {
    cVar1 = _tlgKeywordOn();
    if (cVar1 != '\0') {
      local_1d0 = (ushort *)CONCAT44(local_1d0._4_4_,lVar3);
      local_1c8 = VirtualDeviceBase::GetVmId((VirtualDeviceBase *)(this + 0x18));
      local_1d8[0] = 0x2c7;
      p_Var4 = (_GUID *)_tlgWrapSz<char>::_tlgWrapSz<char>
                                  (local_1b8,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp");
      p_Var5 = (_tlgWrapSz<char> *)
               _tlgWrapSz<char>::_tlgWrapSz<char>(local_1c0,"DynMemDevice::PowerOnHandler");
      _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
      ::
      Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                ((_tlgProvider_t *)local_1d8,&DAT_180045967,p_Var4,in_R9,p_Var5,
                 (_tlgWrapSz<char> *)p_Var4,(_tlgWrapperByVal<4> *)local_1d8,
                 (_tlgWrapperByRef<16> *)&local_1c8,(_tlgWrapperByVal<4> *)&local_1d0);
    }
  }
  lVar3 = wil::verify_hresult<long>(lVar3);
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0x2c8,"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp",lVar3);
}

