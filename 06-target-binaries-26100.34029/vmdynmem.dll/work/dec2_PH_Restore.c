////////// Restore @ 18002d130 (size=1087) //////////

/* public: long __cdecl DynMemProtocolHandler::Restore(void const * __ptr64,unsigned int,unsigned
   __int64) __ptr64 */

long __thiscall
DynMemProtocolHandler::Restore
          (DynMemProtocolHandler *this,void *param_1,uint param_2,__uint64 param_3)

{
  uint uVar1;
  int iVar2;
  long lVar3;
  _tlgWrapSz<char> *p_Var4;
  DynMemProtocolHandler *pDVar5;
  ulonglong uVar6;
  _tlgProvider_t *p_Var7;
  ulonglong *puVar8;
  undefined4 in_register_00000084;
  _GUID *p_Var9;
  _GUID *p_Var10;
  ulonglong uVar11;
  undefined8 *local_res8;
  wchar_t *local_res10;
  long local_res18 [2];
  _tlgWrapperByRef<16> *p_Var12;
  char *local_48;
  char *local_40;
  char *local_38;
  undefined8 local_30;
  undefined8 uStack_28;
  
  p_Var9 = (_GUID *)CONCAT44(in_register_00000084,param_2);
  *(undefined8 *)(this + 0x48) = 0;
  if (*(longlong *)(this + 0x50) != *(longlong *)(this + 0x58)) {
    *(longlong *)(this + 0x58) = *(longlong *)(this + 0x50);
  }
  *(undefined4 *)(this + 0x40) = 0;
  *(undefined4 *)(this + 0x28) = 0;
  *(undefined8 *)(this + 0x30) = 0;
  *(undefined8 *)(this + 0x38) = 0xffffffffffffffff;
  *(undefined4 *)(this + 0x24) = 2;
  pDVar5 = this;
  if ((param_2 < 0x20) ||
     (pDVar5 = (DynMemProtocolHandler *)((ulonglong)*(uint *)((longlong)param_1 + 0x1c) << 3),
     (DynMemProtocolHandler *)((ulonglong)param_2 - 0x20) < pDVar5)) {
    if (DAT_18004e168 < 3) {
      return -0x7ff8fa90;
    }
    local_30 = *(undefined8 *)(this + 8);
    uStack_28 = *(undefined8 *)(this + 0x10);
    local_res10 = L"DynMem: Save state structure too small.\n";
    local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,0x30d);
  }
  else if (*(DynMemProtocolState *)((longlong)param_1 + 0x10) - 1 < 0xe) {
    p_Var10 = (_GUID *)param_3;
    ChangeState(this,*(DynMemProtocolState *)((longlong)param_1 + 0x10));
    if (2 < *(int *)(this + 0x24)) {
      p_Var9 = (_GUID *)0x0;
      pDVar5 = this;
      iVar2 = TryToSetVersion(this,*(undefined4 *)((longlong)param_1 + 0x18));
      if (iVar2 == 0) {
        if (DAT_18004e168 < 3) {
          return -0x7ff8fa90;
        }
        local_30 = *(undefined8 *)(this + 8);
        uStack_28 = *(undefined8 *)(this + 0x10);
        local_res10 = L"DynMem: Unexpected saved state protocol version.\n";
        local_48 = (char *)&local_30;
        local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,0x32b);
        local_38 = "DynMemProtocolHandler::Restore";
        p_Var12 = (_tlgWrapperByRef<16> *)&local_48;
        p_Var4 = (_tlgWrapSz<char> *)&local_38;
        param_3 = (__uint64)p_Var10;
        goto LAB_18002d550;
      }
    }
    if ((*(int *)(this + 0x24) < 7) ||
       (pDVar5 = this, iVar2 = TryToSetCapabilities(this,*(undefined8 *)((longlong)param_1 + 8)),
       p_Var9 = (_GUID *)param_3, iVar2 != 0)) {
      uVar1 = *(uint *)((longlong)param_1 + 0x1c);
      pDVar5 = (DynMemProtocolHandler *)(ulonglong)uVar1;
      iVar2 = *(int *)((longlong)param_1 + 0x14);
      if (uVar1 <= iVar2 + uVar1) {
        *(int *)(this + 0x40) = iVar2;
        pDVar5 = this;
        lVar3 = ReserveRangeSpace(this,iVar2 + *(int *)((longlong)param_1 + 0x1c));
        if (lVar3 < 0) {
          if (DAT_18004e168 < 3) {
            return lVar3;
          }
          local_30 = *(undefined8 *)(this + 8);
          uStack_28 = *(undefined8 *)(this + 0x10);
          local_res10 = (wchar_t *)&local_30;
          local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,0x34d);
          local_38 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
          local_40 = "DynMemProtocolHandler::Restore";
          local_res18[0] = lVar3;
          _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
          ::
          Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
                    ((_tlgProvider_t *)pDVar5,&DAT_180045967,p_Var9,p_Var10,
                     (_tlgWrapSz<char> *)&local_40,(_tlgWrapSz<char> *)&local_38,
                     (_tlgWrapperByVal<4> *)&local_res8,(_tlgWrapperByRef<16> *)&local_res10,
                     (_tlgWrapperByVal<4> *)local_res18);
          return lVar3;
        }
        std::vector<_VID_PAGE_RANGE,std::allocator<_VID_PAGE_RANGE>_>::resize
                  ((vector<_VID_PAGE_RANGE,std::allocator<_VID_PAGE_RANGE>_> *)(this + 0x50),
                   (ulonglong)*(uint *)((longlong)param_1 + 0x1c));
        p_Var9 = (_GUID *)((longlong)param_1 + 0x20);
        puVar8 = *(ulonglong **)(this + 0x50);
        if (*(int *)((longlong)param_1 + 0x1c) != 0) {
          uVar11 = (ulonglong)*(uint *)((longlong)param_1 + 0x1c);
          p_Var9 = (_GUID *)((longlong)p_Var9 - (longlong)puVar8);
          do {
            uVar6 = *(ulonglong *)((longlong)puVar8 + (longlong)(p_Var9->Data4 + -8));
            *puVar8 = *puVar8 & 0xffffffffff000000;
            uVar6 = uVar6 >> 0x28;
            *puVar8 = *puVar8 | uVar6;
            *puVar8 = *(longlong *)((longlong)puVar8 + (longlong)(p_Var9->Data4 + -8)) << 0x18 |
                      uVar6;
            puVar8 = puVar8 + 1;
            uVar11 = uVar11 - 1;
            p_Var10 = (_GUID *)0x0;
          } while (uVar11 != 0);
        }
        uVar11 = *(ulonglong *)param_1;
        *(ulonglong *)(this + 0x48) = *(ulonglong *)(this + 0x48) & 0xffffffffff000000;
        p_Var7 = (_tlgProvider_t *)(uVar11 >> 0x28);
        *(ulonglong *)(this + 0x48) = *(ulonglong *)(this + 0x48) | (ulonglong)p_Var7;
        *(ulonglong *)(this + 0x48) = *(longlong *)param_1 << 0x18 | (ulonglong)p_Var7;
        if (DAT_18004e168 < 6) {
          return 0;
        }
        local_30 = *(undefined8 *)(this + 8);
        uStack_28 = *(undefined8 *)(this + 0x10);
        local_res8 = &local_30;
        local_res18[0] = 0x35c;
        local_res10 = L"onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
        local_38 = "DynMemProtocolHandler::Restore";
        _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
        ::Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>_>
                  (p_Var7,&DAT_180045fe9,p_Var9,p_Var10,(_tlgWrapSz<char> *)&local_38,
                   (_tlgWrapSz<char> *)&local_res10,(_tlgWrapperByVal<4> *)local_res18,
                   (_tlgWrapperByRef<16> *)&local_res8);
        return 0;
      }
      if (DAT_18004e168 < 3) {
        return -0x7ff8fa90;
      }
      local_30 = *(undefined8 *)(this + 8);
      uStack_28 = *(undefined8 *)(this + 0x10);
      local_res10 = L"DynMem: Restore failure, range count overflow.\n";
      local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,0x344);
      param_3 = (__uint64)p_Var10;
    }
    else {
      if (DAT_18004e168 < 3) {
        return -0x7ff8fa90;
      }
      local_30 = *(undefined8 *)(this + 8);
      uStack_28 = *(undefined8 *)(this + 0x10);
      local_res10 = L"DynMem: Unexpected capability set.\n";
      local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,0x339);
      param_3 = (__uint64)p_Var10;
    }
  }
  else {
    if (DAT_18004e168 < 3) {
      return -0x7ff8fa90;
    }
    local_30 = *(undefined8 *)(this + 8);
    uStack_28 = *(undefined8 *)(this + 0x10);
    local_res10 = L"DynMem: Unexpected saved state value.\n";
    local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,0x31c);
  }
  local_38 = (char *)&local_30;
  local_48 = "DynMemProtocolHandler::Restore";
  p_Var12 = (_tlgWrapperByRef<16> *)&local_38;
  p_Var4 = (_tlgWrapSz<char> *)&local_48;
LAB_18002d550:
  local_40 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemprotocolhandler.cpp";
  local_res18[0] = 0x80070570;
  _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
  ::
  Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapSz<unsigned_short>,_tlgWrapperByVal<4>_>
            ((_tlgProvider_t *)pDVar5,&DAT_180045a3f,p_Var9,(_GUID *)param_3,p_Var4,
             (_tlgWrapSz<char> *)&local_40,(_tlgWrapperByVal<4> *)&local_res8,p_Var12,
             (_tlgWrapSz<unsigned_short> *)&local_res10,(_tlgWrapperByVal<4> *)local_res18);
  return -0x7ff8fa90;
}

