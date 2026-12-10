
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: long __cdecl ICEndpoint::MsgTransactRequest(unsigned short,void const * __ptr64,unsigned
   int,void * __ptr64,unsigned int & __ptr64,unsigned long,unsigned int) __ptr64 */

long __thiscall
ICEndpoint::MsgTransactRequest
          (ICEndpoint *this,ushort param_1,void *param_2,uint param_3,void *param_4,uint *param_5,
          ulong param_6,uint param_7)

{
  ICEventMonitor *this_00;
  byte bVar1;
  char *pcVar2;
  bool bVar3;
  char cVar4;
  long lVar5;
  DWORD DVar6;
  DWORD DVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  undefined4 uVar11;
  uint uVar12;
  undefined4 uVar13;
  longlong lVar14;
  void *unaff_retaddr;
  undefined1 auStackY_118 [32];
  uint local_c8 [2];
  undefined8 local_c0;
  undefined8 local_b8;
  undefined1 *puStack_b0;
  void *local_a8;
  void **local_a0;
  undefined1 local_98 [8];
  ICEndpoint *local_90;
  byte *local_88;
  undefined1 local_80;
  byte local_78 [4];
  undefined4 local_74;
  void **local_70;
  longlong lStack_68;
  undefined8 local_60;
  void *local_58;
  ulonglong local_50;
  
  local_50 = __security_cookie ^ (ulonglong)auStackY_118;
  local_c8[0] = CONCAT22(local_c8[0]._2_2_,param_1);
  local_a8 = param_2;
  if ((param_2 == (void *)0x0) || (param_3 == 0)) {
    pcVar8 = "Request message body buffer is nullptr or 0-sized.";
    uVar12 = 0x33a;
  }
  else {
    if (param_3 < 0x33ed) {
      if (param_4 == (void *)0x0) {
        if (*param_5 != 0) {
LAB_180021a0c:
          pcVar8 = "Resp message body buffer or size is invalid.";
          uVar12 = 0x345;
          goto LAB_180021d55;
        }
      }
      else {
        if (*param_5 == 0) goto LAB_180021a0c;
        if (0x33ec < *param_5) {
          pcVar8 = "Resp message body size is exeeds the max.";
          uVar12 = 0x34a;
          goto LAB_180021d55;
        }
      }
      if (param_1 == 0) {
        uVar11 = 0;
        uVar13 = 0;
      }
      else {
        EnterCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
        uVar11 = *(undefined4 *)(this + 0x108);
        local_b8 = (void **)CONCAT44(local_b8._4_4_,uVar11);
        uVar13 = *(undefined4 *)(this + 0x10c);
        local_c0 = (void *)CONCAT44(local_c0._4_4_,uVar13);
        LeaveCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
        if ((((short)uVar11 == 0) && (local_b8._2_2_ == 0)) ||
           (((short)uVar13 == 0 && (local_c0._2_2_ == 0)))) {
          lVar5 = wil::details::in1diag3::Return_Win32(unaff_retaddr,0x366,param_2,0x10df);
          return lVar5;
        }
      }
      local_78[0] = 0;
      local_b8 = (void **)0x0;
      bVar3 = ICMsgTransactionTbl::Add
                        ((ICMsgTransactionTbl *)this,param_4,*param_5,local_78,(void **)&local_b8);
      if (bVar3) {
        local_88 = local_78;
        local_80 = 1;
        uVar12 = param_3 + 0x14;
        local_90 = this;
        local_c0 = operator_new__((ulonglong)uVar12);
        memset(local_c0,0,(ulonglong)uVar12);
        local_58 = local_c0;
        ICMsgPack(local_c0,(ulonglong)uVar12,uVar11,uVar13);
        local_74 = 0;
        cVar4 = (**(code **)(**(longlong **)(this + 0x88) + 0x78))
                          (*(longlong **)(this + 0x88),local_c0,uVar12,&local_74);
        if (cVar4 == '\0') {
          DVar6 = GetLastError();
          if (0 < (int)DVar6) {
            DVar6 = DVar6 & 0xffff | 0x80070000;
          }
          if ((int)DVar6 < 0) {
            DVar7 = 0x8007050b;
            if (DVar6 != 0x8007050b) {
              wil::details::in1diag3::Return_Hr
                        (unaff_retaddr,0x395,"onecore\\vm\\ic\\framework\\icendpoint.cpp",DVar6);
              DVar7 = DVar6;
            }
            goto LAB_180021d0b;
          }
        }
        this_00 = *(ICEventMonitor **)(*(longlong *)(this + 0x88) + 0x20);
        local_70 = (void **)0x0;
        lStack_68 = 0;
        local_60 = 0;
        local_a8 = *(void **)(this + 0xa0);
        local_a0 = local_b8;
        local_b8 = &local_a8;
        puStack_b0 = local_98;
        std::vector<void*___ptr64,std::allocator<void*___ptr64>_>::
        vector<void*___ptr64,std::allocator<void*___ptr64>_>
                  ((vector<void*___ptr64,std::allocator<void*___ptr64>_> *)&local_70,&local_b8);
        local_c8[0] = 0;
        bVar3 = ICEventMonitor::WaitForEvents
                          (this_00,(uint)(lStack_68 - (longlong)local_70 >> 3),local_70,param_6 == 0
                           ,param_7,local_c8);
        bVar1 = local_78[0];
        if (bVar3) {
          DVar7 = 0;
          uVar12 = 0;
          EnterCriticalSection((LPCRITICAL_SECTION)(this + 8));
          lVar14 = 0;
          pcVar8 = *(char **)(this + 0x30);
          pcVar2 = *(char **)(pcVar8 + 8);
          pcVar10 = pcVar8;
          while (pcVar9 = pcVar2, pcVar9[0x19] == '\0') {
            if ((byte)pcVar9[0x20] < bVar1) {
              pcVar2 = *(char **)(pcVar9 + 0x10);
            }
            else {
              pcVar2 = *(char **)pcVar9;
              pcVar10 = pcVar9;
            }
          }
          if ((pcVar10[0x19] != '\0') || (bVar1 < (byte)pcVar10[0x20])) {
            pcVar10 = pcVar8;
          }
          if ((pcVar10 != pcVar8) && (lVar14 = *(longlong *)(pcVar10 + 0x28), lVar14 != 0)) {
            DVar7 = *(DWORD *)(lVar14 + 0x14);
            uVar12 = *(uint *)(lVar14 + 0x10);
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)(this + 8));
          if (lVar14 == 0) {
            DVar7 = wil::details::in1diag3::Return_Win32(unaff_retaddr,0x3bb,pcVar8,0x490);
          }
          else {
            *param_5 = uVar12;
            if (DVar7 == 0) {
              std::
              vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>::
              ~vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
                        ((vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
                          *)&local_70);
              operator_delete__(local_c0);
              local_80 = 0;
              <lambda_9bf634b319908160454e7bdada810dc4>::operator()((longlong *)&local_90);
              return 0;
            }
            if (-1 < (int)DVar7) {
              DVar7 = 0x80004005;
              wil::details::in1diag3::Return_HrMsg
                        (unaff_retaddr,0x3c3,"onecore\\vm\\ic\\framework\\icendpoint.cpp",
                         -0x7fffbffb,"Invalid transaction status code: status = 0x%X");
            }
          }
          std::vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
          ::~vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
                    ((vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
                      *)&local_70);
        }
        else {
          std::vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
          ::~vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
                    ((vector<unsigned_short_const*___ptr64,std::allocator<unsigned_short_const*___ptr64>_>
                      *)&local_70);
          if (local_c8[0] == 0) {
            DVar7 = 0x8007045d;
          }
          else {
            DVar7 = 0x800705b4;
          }
        }
LAB_180021d0b:
        operator_delete__(local_c0);
        local_80 = 0;
        <lambda_9bf634b319908160454e7bdada810dc4>::operator()((longlong *)&local_90);
        return DVar7;
      }
      pcVar8 = "Failed to add a transaction to the message transaction table.";
      lVar5 = -0x7fffbffb;
      uVar12 = 0x373;
      goto LAB_180021d5a;
    }
    pcVar8 = "Request message body size exceeds max.";
    uVar12 = 0x33f;
  }
LAB_180021d55:
  lVar5 = -0x7ff8ffa9;
LAB_180021d5a:
  wil::details::in1diag3::Return_HrMsg
            (unaff_retaddr,uVar12,"onecore\\vm\\ic\\framework\\icendpoint.cpp",lVar5,pcVar8);
  return lVar5;
}

