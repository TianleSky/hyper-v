////////// RegisterMmioDoorbell  full-scope: VidNotificationDispatcher @ 14020f0b4 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VidNotificationDispatcher::RegisterMmioDoorbell(void * __ptr64,unsigned
   __int64,unsigned __int64,unsigned __int64,void * __ptr64) __ptr64 */

long __thiscall
VidNotificationDispatcher::RegisterMmioDoorbell
          (VidNotificationDispatcher *this,void *param_1,__uint64 param_2,__uint64 param_3,
          __uint64 param_4,void *param_5)

{
  VidNotificationDispatcher *pVVar1;
  code *pcVar2;
  ushort uVar3;
  short sVar4;
  DWORD DVar5;
  uint uVar6;
  uint uVar7;
  long lVar8;
  int iVar9;
  VND_MMIO_DOORBELL *this_00;
  VND_MMIO_DOORBELL *pVVar10;
  undefined8 *puVar11;
  ulonglong uVar12;
  undefined8 *puVar13;
  undefined1 *puVar14;
  undefined1 *puVar15;
  short sVar16;
  bool bVar17;
  bool bVar18;
  void *unaff_retaddr;
  undefined1 auStackY_c8 [8];
  undefined1 auStackY_c0 [24];
  _RTL_SRWLOCK local_58;
  VND_MMIO_DOORBELL *local_50;
  ulonglong local_48;
  
  puVar14 = auStackY_c8;
  puVar15 = auStackY_c8;
  local_48 = __security_cookie ^ (ulonglong)auStackY_c8;
  pVVar1 = this + 0x1790;
  DVar5 = GetCurrentThreadId();
  LOCK();
  uVar6 = *(uint *)pVVar1;
  bVar18 = uVar6 == 0;
  if (bVar18) {
    *(uint *)pVVar1 = 1;
    uVar6 = 0;
  }
  UNLOCK();
  if (bVar18) {
LAB_14020f157:
    *(DWORD *)(this + 0x1794) = DVar5;
  }
  else {
    if (*(DWORD *)(this + 0x1794) != DVar5) {
      do {
        while (((uVar6 & 1) != 0 || (3 < uVar6))) {
          iVar9 = RrwpLockWait(pVVar1,0xffffffff,1);
          if (iVar9 == 0) {
                    /* WARNING: Subroutine does not return */
            wil::details::in1diag3::Throw_Win32
                      (unaff_retaddr,0x2fe,"onecore\\vm\\common\\vml\\VmReaderWriterLock.h",0x102);
          }
          uVar6 = *(uint *)pVVar1;
        }
        LOCK();
        uVar7 = *(uint *)pVVar1;
        if (uVar6 == uVar7) {
          *(uint *)pVVar1 = uVar6 + 1;
          uVar7 = uVar6;
        }
        UNLOCK();
        bVar18 = uVar7 != uVar6;
        uVar6 = uVar7;
      } while (bVar18);
      goto LAB_14020f157;
    }
    *(int *)(this + 0x1798) = *(int *)(this + 0x1798) + 1;
  }
  if (*(int *)((longlong)param_1 + 0x68) == 0) {
    uVar12 = param_2 >> 0xc;
    if ((param_4 & 7) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1 << (((byte)param_4 & 7) - 1 & 0x1f);
    }
    if (((((ulonglong)uVar3 == 0) || (uVar12 == (param_2 - 1) + (ulonglong)uVar3 >> 0xc)) &&
        (*(ulonglong *)((longlong)param_1 + 0xb0) <= uVar12)) &&
       (uVar12 - *(ulonglong *)((longlong)param_1 + 0xb0) < *(ulonglong *)((longlong)param_1 + 0xb8)
       )) {
      local_50 = (VND_MMIO_DOORBELL *)0x0;
      this_00 = operator_new(0x50);
      memset(this_00,0,0x50);
      *(undefined8 *)this_00 = 0xffffffffffffffff;
      bVar18 = (param_4 >> 0x1e & 1) != 0;
      if (bVar18) {
        param_4 = param_4 & 0xffffffffbfffffff;
      }
      local_50 = this_00;
      lVar8 = VND_MMIO_DOORBELL::RegisterDoorbell
                        (this_00,*(void **)(this + 0x28),param_2,param_3,param_4,param_5,bVar18);
      puVar15 = auStackY_c8;
      if (-1 < lVar8) {
        local_58.Ptr = (PVOID)0x0;
        wil::AcquireSRWLockExclusive(&local_58);
        if ((param_4 & 7) == 0) {
          sVar16 = 0;
        }
        else {
          sVar16 = 1 << (((byte)param_4 & 7) - 1 & 0x1f);
        }
        for (puVar13 = *(undefined8 **)(*(longlong *)((longlong)param_1 + 0xc0) + 0x10);
            puVar13 != (undefined8 *)(*(longlong *)((longlong)param_1 + 0xc0) + 0x10);
            puVar13 = (undefined8 *)*puVar13) {
          bVar17 = (ulonglong)puVar13[3] < param_2;
          bVar18 = false;
          if (puVar13[3] == param_2) {
            if ((*(byte *)(puVar13 + 2) & 7) == 0) {
              sVar4 = 0;
            }
            else {
              sVar4 = 1 << ((*(byte *)(puVar13 + 2) & 7) - 1 & 0x1f);
            }
            if (((sVar16 != sVar4) || (puVar13[6] == param_3)) ||
               ((*(int *)(puVar13 + 2) < 0 || ((param_4 >> 0x1f & 1) != 0)))) {
              lVar8 = -0x7ff8ffa9;
              wil::details::
              unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
              ::
              ~unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                        ((unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                          *)&local_58);
              puVar15 = auStackY_c8;
              goto LAB_14020f32f;
            }
            bVar17 = (ulonglong)puVar13[6] < param_3;
            bVar18 = puVar13[6] == param_3;
          }
          if (!bVar17 && !bVar18) break;
        }
        pVVar10 = this_00 + 8;
        puVar11 = (undefined8 *)puVar13[1];
        if ((undefined8 *)*puVar11 != puVar13) {
          puVar11 = (undefined8 *)&DAT_00000003;
          pcVar2 = (code *)swi(0x29);
          pVVar10 = (VND_MMIO_DOORBELL *)(*pcVar2)();
          puVar14 = auStackY_c0;
        }
        *(undefined8 **)pVVar10 = puVar13;
        *(undefined8 **)(pVVar10 + 8) = puVar11;
        *puVar11 = pVVar10;
        puVar13[1] = pVVar10;
        *(void **)(this_00 + 0x30) = param_1;
        *(undefined8 *)(puVar14 + 0x78) = 0;
        LOCK();
        **(undefined1 **)((longlong)param_1 + 0xc0) = 1;
        UNLOCK();
        *(undefined8 *)(puVar14 + -8) = 0x14020f32d;
        wil::details::
        unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
        ::
        ~unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                  ((unique_storage<wil::details::resource_policy<_RTL_SRWLOCK*___ptr64,void_(__cdecl*)(_RTL_SRWLOCK*___ptr64),&void___cdecl_ReleaseSRWLockExclusive(struct__RTL_SRWLOCK*___ptr64),wistd::integral_constant<unsigned___int64,1>,_RTL_SRWLOCK*___ptr64,_RTL_SRWLOCK*___ptr64,0,std::nullptr_t>_>
                    *)(puVar14 + 0x70));
        puVar15 = puVar14;
        lVar8 = 0;
      }
LAB_14020f32f:
      *(undefined8 *)(puVar15 + -8) = 0x14020f339;
      std::unique_ptr<VND_MMIO_DOORBELL,std::default_delete<VND_MMIO_DOORBELL>_>::
      ~unique_ptr<VND_MMIO_DOORBELL,std::default_delete<VND_MMIO_DOORBELL>_>
                ((unique_ptr<VND_MMIO_DOORBELL,std::default_delete<VND_MMIO_DOORBELL>_> *)
                 (puVar15 + 0x78));
      *(undefined8 *)(puVar15 + -8) = 0x14020f342;
      RrwLockRelease(pVVar1);
      goto LAB_14020f344;
    }
  }
  RrwLockRelease(pVVar1);
  lVar8 = -0x7ff8ffa9;
LAB_14020f344:
  *(undefined8 *)(puVar15 + -8) = 0x14020f354;
  return lVar8;
}

