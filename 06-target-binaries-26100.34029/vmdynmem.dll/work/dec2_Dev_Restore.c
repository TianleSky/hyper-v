////////// Restore @ 180023074 (size=1831) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: long __cdecl DynMemDevice::Restore(struct IVirtualDeviceRepository * __ptr64) __ptr64 */

long __thiscall DynMemDevice::Restore(DynMemDevice *this,IVirtualDeviceRepository *param_1)

{
  longlong lVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  _tlgWrapSz<char> *p_Var5;
  _GUID *p_Var6;
  ulonglong uVar7;
  int iVar8;
  DynMemDevice *pDVar9;
  VirtualDeviceBaseLegacy *this_00;
  _tlgProvider_t *p_Var10;
  DynMemProtocolHandler *this_01;
  _GUID *p_Var11;
  ulonglong uVar12;
  longlong lVar13;
  _GUID *in_R9;
  bool bVar14;
  undefined1 auStackY_d8 [32];
  _tlgWrapSz<char> *p_Var15;
  _tlgWrapperByVal<4> *p_Var16;
  _tlgWrapperByRef<16> *p_Var17;
  _tlgWrapSz<unsigned_short> *p_Var18;
  _tlgWrapperByVal<4> *p_Var19;
  DynMemDevice *local_88;
  DynMemDevice *local_80;
  wchar_t *local_78;
  undefined1 local_70 [12];
  uint uStack_64;
  IVirtualDeviceRepository *local_60;
  _GUID *local_58;
  undefined4 local_50 [2];
  _GUID *local_48;
  uchar local_40 [8];
  undefined8 local_38;
  ulonglong local_30;
  
  local_30 = __security_cookie ^ (ulonglong)auStackY_d8;
  local_60 = (IVirtualDeviceRepository *)0x0;
  local_50[0] = 0;
  local_48 = (_GUID *)0xffffffffffffffff;
  p_Var11 = (_GUID *)0x0;
  pDVar9 = (DynMemDevice *)param_1;
  uVar3 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,0);
  local_60 = (IVirtualDeviceRepository *)0x0;
  if ((int)uVar3 < 0) {
    param_1 = local_60;
    if (DAT_18004e168 < 3) goto LAB_180023757;
    local_60 = (IVirtualDeviceRepository *)(ulonglong)uVar3;
    local_78 = L"DynMem: failure opening runtime repository.\n";
    local_88 = this + 0x60;
    local_70._8_4_ = 0x465;
    local_80 = (DynMemDevice *)0x18003e490;
    local_58 = (_GUID *)0x18003e760;
    p_Var19 = (_tlgWrapperByVal<4> *)&local_60;
    p_Var18 = (_tlgWrapSz<unsigned_short> *)&local_78;
    p_Var17 = (_tlgWrapperByRef<16> *)&local_88;
    p_Var16 = (_tlgWrapperByVal<4> *)(local_70 + 8);
    p_Var15 = (_tlgWrapSz<char> *)&local_80;
    p_Var5 = (_tlgWrapSz<char> *)&local_58;
LAB_18002315e:
    _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
    ::
    Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapperByVal<4>_>
              ((_tlgProvider_t *)pDVar9,&DAT_180045a3f,p_Var11,in_R9,p_Var5,p_Var15,p_Var16,p_Var17,
               p_Var18,p_Var19);
    goto LAB_180023757;
  }
  local_70._8_4_ = 0;
  in_R9 = (_GUID *)(local_70 + 8);
  p_Var11 = (_GUID *)(ulonglong)*(uint *)(this + 0xf8);
  this_00 = (VirtualDeviceBaseLegacy *)param_1;
  local_60 = param_1;
  uVar3 = (**(code **)(*(longlong *)param_1 + 0x38))();
  if (((uVar3 + 0x80000000 & 0x80000000) == 0) && (uVar3 != 0x80070002)) {
    this_00 = (VirtualDeviceBaseLegacy *)(this + 0x18);
    VirtualDeviceBaseLegacy::LogDeviceError
              (this_00,(_EVENT_DESCRIPTOR *)(ulonglong)(uVar3 + 0x80000000));
  }
  else if (-1 < (int)uVar3) {
    local_70._0_4_ = 0;
    p_Var11 = (_GUID *)local_70;
    uVar3 = (**(code **)(*(longlong *)param_1 + 0x120))(param_1,L"DynMem/State");
    if ((int)uVar3 < 0) {
      if (DAT_18004e168 < 3) goto LAB_180023757;
      local_58 = (_GUID *)0x18003e780;
      pDVar9 = this + 0x60;
      local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x483);
      local_88 = (DynMemDevice *)0x18003e490;
      local_78 = L"DynMemDevice::Restore";
      p_Var19 = (_tlgWrapperByVal<4> *)(local_70 + 8);
      p_Var18 = (_tlgWrapSz<unsigned_short> *)&local_58;
      p_Var17 = (_tlgWrapperByRef<16> *)&local_80;
      p_Var16 = (_tlgWrapperByVal<4> *)&local_60;
      p_Var15 = (_tlgWrapSz<char> *)&local_88;
      p_Var5 = (_tlgWrapSz<char> *)&local_78;
      local_80 = pDVar9;
      local_70._8_4_ = uVar3;
      goto LAB_18002315e;
    }
    p_Var10 = (_tlgProvider_t *)(ulonglong)(uint)local_70._0_4_;
    p_Var6 = operator_new__((__uint64)p_Var10,&std::nothrow);
    local_58 = p_Var6;
    if (p_Var6 == (_GUID *)0x0) {
      uVar3 = 0x8007000e;
      if (2 < DAT_18004e168) {
        local_70._8_4_ = 0x8007000e;
        local_58 = (_GUID *)(this + 0x60);
        local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x493);
        local_80 = (DynMemDevice *)0x18003e490;
        local_88 = (DynMemDevice *)0x18003e760;
        _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
        ::
        Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                  (p_Var10,&DAT_180045967,p_Var11,in_R9,(_tlgWrapSz<char> *)&local_88,
                   (_tlgWrapSz<char> *)&local_80,(_tlgWrapperByVal<4> *)&local_60,
                   (_tlgWrapperByRef<16> *)&local_58,(_tlgWrapperByVal<4> *)(local_70 + 8));
      }
      p_Var6 = (_GUID *)0x0;
    }
    else {
      in_R9 = (_GUID *)(ulonglong)(uint)local_70._0_4_;
      this_01 = (DynMemProtocolHandler *)param_1;
      p_Var11 = p_Var6;
      uVar3 = (**(code **)(*(longlong *)param_1 + 0xa8))(param_1,L"DynMem/State");
      if ((int)uVar3 < 0) {
        if (2 < DAT_18004e168) {
          local_58 = (_GUID *)0x18003e780;
          local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x49f);
          local_70._8_4_ = uVar3;
LAB_1800233df:
          uVar3 = local_70._8_4_;
          local_80 = this + 0x60;
          local_88 = (DynMemDevice *)0x18003e490;
          local_78 = L"DynMemDevice::Restore";
          _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
          ::
          Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapperByVal<4>_>
                    ((_tlgProvider_t *)this_01,&DAT_180045a3f,p_Var11,in_R9,
                     (_tlgWrapSz<char> *)&local_78,(_tlgWrapSz<char> *)&local_88,
                     (_tlgWrapperByVal<4> *)&local_60,(_tlgWrapperByRef<16> *)&local_80,
                     (_tlgWrapSz<unsigned_short> *)&local_58,(_tlgWrapperByVal<4> *)(local_70 + 8));
        }
      }
      else {
        iVar2 = (**(code **)(*(longlong *)param_1 + 0x120))
                          (param_1,L"DynMem/GuestLimitMaximumPages",local_50);
        if (-1 < iVar2) {
          p_Var11 = (_GUID *)&local_48;
          this_01 = (DynMemProtocolHandler *)param_1;
          uVar3 = (**(code **)(*(longlong *)param_1 + 200))
                            (param_1,L"DynMem/GuestLimitMaximumPages");
          if ((int)uVar3 < 0) {
            if (2 < DAT_18004e168) {
              local_58 = (_GUID *)0x18003e7d0;
              local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x4b3);
              local_70._8_4_ = uVar3;
              goto LAB_1800233df;
            }
            goto LAB_180023377;
          }
        }
        p_Var11 = (_GUID *)(ulonglong)(uint)local_70._0_4_;
        this_01 = *(DynMemProtocolHandler **)(this + 400);
        in_R9 = local_48;
        uVar3 = DynMemProtocolHandler::Restore(this_01,p_Var6,local_70._0_4_,(__uint64)local_48);
        if (-1 < (int)uVar3) {
          operator_delete__(p_Var6);
          p_Var6 = (_GUID *)(this + 0x590);
          uVar12._0_4_ = p_Var6->Data1;
          uVar12._4_2_ = p_Var6->Data2;
          uVar12._6_2_ = p_Var6->Data3;
          if (((uVar12 == 0xffffffffffffffff) &&
              (iVar2 = (**(code **)(*(longlong *)param_1 + 0x120))
                                 (param_1,L"DynMem/MaximumPages",local_50), -1 < iVar2)) &&
             (pDVar9 = (DynMemDevice *)param_1, p_Var11 = p_Var6,
             uVar3 = (**(code **)(*(longlong *)param_1 + 200))(param_1,L"DynMem/MaximumPages"),
             (int)uVar3 < 0)) {
            if (DAT_18004e168 < 3) goto LAB_180023757;
            local_58 = (_GUID *)0x18003e8b0;
            local_80 = this + 0x60;
            local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x4df);
            local_88 = (DynMemDevice *)0x18003e490;
            local_78 = L"DynMemDevice::Restore";
            p_Var19 = (_tlgWrapperByVal<4> *)(local_70 + 8);
            p_Var18 = (_tlgWrapSz<unsigned_short> *)&local_58;
            p_Var17 = (_tlgWrapperByRef<16> *)&local_80;
            p_Var16 = (_tlgWrapperByVal<4> *)&local_60;
            p_Var15 = (_tlgWrapSz<char> *)&local_88;
            p_Var5 = (_tlgWrapSz<char> *)&local_78;
            local_70._8_4_ = uVar3;
            goto LAB_18002315e;
          }
          p_Var11 = local_48;
          if (*(_GUID **)p_Var6 < local_48) {
            p_Var11 = *(_GUID **)p_Var6;
          }
          (**(code **)(**(longlong **)(this + 0x140) + 0x40))(*(longlong **)(this + 0x140),p_Var11);
          local_38 = 0;
          local_40[0] = '\0';
          local_40[1] = '\0';
          local_40[2] = '\0';
          local_40[3] = '\0';
          local_40[4] = '\0';
          local_40[5] = '\0';
          local_40[6] = '\0';
          local_40[7] = '\0';
          (**(code **)(**(longlong **)(this + 0x140) + 0x48))
                    (*(longlong **)(this + 0x140),&local_38,local_40);
          (**(code **)(**(longlong **)(this + 0x580) + 0x20))(*(longlong **)(this + 0x580),local_40)
          ;
          local_70._8_4_ = ZEXT14((byte)this[0x100]);
          bVar14 = ((byte)this[0x188] & 3) == 3;
          uStack_64 = (uint)bVar14;
          (**(code **)(**(longlong **)(this + 0x580) + 0x28))
                    (*(longlong **)(this + 0x580),(ulonglong)CONCAT14(bVar14,local_70._8_4_));
          lVar1 = *(longlong *)(this + 400);
          iVar2 = *(int *)(lVar1 + 0x24);
          iVar8 = 1;
          iVar4 = iVar8;
          if (iVar2 == 0xb) {
LAB_180023725:
            *(undefined4 *)(this + 0x654) = 4;
            if (iVar4 == 1) {
              iVar2 = (**(code **)(**(longlong **)(this + 0x140) + 0x58))();
              iVar8 = 3 - (uint)(iVar2 != 0);
            }
            *(int *)(this + 0x658) = iVar8;
          }
          else {
            if ((iVar2 == 0xc) || (iVar2 == 0xd)) {
              iVar4 = 2;
              goto LAB_180023725;
            }
            if (iVar2 == 0xe) {
              iVar4 = 3;
              goto LAB_180023725;
            }
            if (((*(uint *)(lVar1 + 0x48) & 0xffffff) == 0) || ((iVar2 - 0xeU & 0xfffffffd) == 0)) {
              lVar13 = 0;
              uVar3 = 0;
              uVar12 = *(longlong *)(lVar1 + 0x58) - *(longlong *)(lVar1 + 0x50) >> 3;
              if (uVar12 != *(uint *)(lVar1 + 0x18)) {
                uVar7 = 0;
                do {
                  lVar13 = lVar13 + ((ulonglong)*(uint *)(*(longlong *)(lVar1 + 0x50) + uVar7 * 8) &
                                    0xffffff);
                  uVar3 = uVar3 + 1;
                  uVar7 = (ulonglong)uVar3;
                } while (uVar7 < uVar12 - *(uint *)(lVar1 + 0x18));
                if (lVar13 != 0) goto LAB_180023705;
              }
              *(undefined4 *)(this + 0x654) = 0;
            }
            else {
LAB_180023705:
              *(undefined4 *)(this + 0x654) = 3;
            }
          }
          uVar3 = 0;
          goto LAB_180023757;
        }
        if (2 < DAT_18004e168) {
          local_58 = (_GUID *)0x18003e850;
          local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x4c3);
          local_70._8_4_ = uVar3;
          goto LAB_1800233df;
        }
      }
    }
LAB_180023377:
    operator_delete__(p_Var6);
    goto LAB_180023757;
  }
  if (2 < DAT_18004e168) {
    local_58 = (_GUID *)(this + 0x60);
    local_60 = (IVirtualDeviceRepository *)CONCAT44(local_60._4_4_,0x474);
    local_80 = (DynMemDevice *)0x18003e490;
    local_88 = (DynMemDevice *)0x18003e760;
    local_70._8_4_ = uVar3;
    _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
    ::
    Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
              ((_tlgProvider_t *)this_00,&DAT_180045967,p_Var11,in_R9,(_tlgWrapSz<char> *)&local_88,
               (_tlgWrapSz<char> *)&local_80,(_tlgWrapperByVal<4> *)&local_60,
               (_tlgWrapperByRef<16> *)&local_58,(_tlgWrapperByVal<4> *)(local_70 + 8));
  }
LAB_180023757:
  if (param_1 != (IVirtualDeviceRepository *)0x0) {
    (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
  }
  return uVar3;
}

