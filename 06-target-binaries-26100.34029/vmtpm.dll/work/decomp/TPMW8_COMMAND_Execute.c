// ===== TPMW8_COMMAND_Execute @ 180018e34 (Execute) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: long __cdecl tpm12class::TPMW8_COMMAND::Execute(void * __ptr64) __ptr64 */

long __thiscall tpm12class::TPMW8_COMMAND::Execute(TPMW8_COMMAND *this,void *param_1)

{
  TPMW8_SESSION *pTVar1;
  uint uVar2;
  uint uVar3;
  uchar *_Dst;
  uchar *puVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  uchar *puVar7;
  uint local_res8 [2];
  uint local_res18 [4];
  
  uVar6 = 0;
  local_res18[0] = 0x1000;
  local_res8[0] = 0;
  pTVar1 = *(TPMW8_SESSION **)(this + 0xa8);
  _Dst = (uchar *)0x0;
  puVar4 = (uchar *)0x0;
  if (((pTVar1 != (TPMW8_SESSION *)0x0) || (*(longlong *)(this + 0xb0) != 0)) ||
     (*(longlong *)(this + 0xb8) != 0)) {
    *(undefined2 *)(this + 0x38) = 0x8002;
  }
  if ((pTVar1 == (TPMW8_SESSION *)0x0) ||
     ((uVar3 = TPMW8_SESSION::Create(pTVar1,param_1), -1 < (int)uVar3 &&
      ((*(TPMW8_SESSION **)(this + 0xb0) == (TPMW8_SESSION *)0x0 ||
       ((uVar3 = TPMW8_SESSION::Create(*(TPMW8_SESSION **)(this + 0xb0),param_1), -1 < (int)uVar3 &&
        ((*(TPMW8_SESSION **)(this + 0xb8) == (TPMW8_SESSION *)0x0 ||
         (uVar3 = TPMW8_SESSION::Create(*(TPMW8_SESSION **)(this + 0xb8),param_1), -1 < (int)uVar3))
        )))))))) {
    uVar3 = Get(this,(uchar *)0x0,0,local_res8);
    uVar2 = local_res8[0];
    if (-1 < (int)uVar3) {
      _Dst = operator_new((ulonglong)local_res8[0]);
      memset(_Dst,0,(ulonglong)uVar2);
      uVar3 = Get(this,_Dst,local_res8[0],local_res8);
      if (-1 < (int)uVar3) {
        puVar4 = operator_new((ulonglong)local_res18[0]);
        memset(puVar4,0,(ulonglong)local_res18[0]);
        uVar6 = (ulonglong)local_res8[0];
        if (g_fpW8TpmSubmit != (_func_uint_void_ptr_uchar_ptr_uint_uchar_ptr_uint_ptr *)0x0) {
          uVar3 = (*g_fpW8TpmSubmit)(param_1,_Dst,local_res8[0],puVar4,local_res18);
          uVar3 = uVar3 & 0xefffffff;
          if ((int)uVar3 < 0) goto LAB_180018fce;
        }
        uVar3 = Set(this,puVar4,local_res18[0]);
        if (uVar3 == 0) {
          if (*(TPMW8_SESSION **)(this + 0xa8) != (TPMW8_SESSION *)0x0) {
            TPMW8_SESSION::Refresh(*(TPMW8_SESSION **)(this + 0xa8));
            if (*(TPMW8_SESSION **)(this + 0xb0) != (TPMW8_SESSION *)0x0) {
              TPMW8_SESSION::Refresh(*(TPMW8_SESSION **)(this + 0xb0));
              if (*(TPMW8_SESSION **)(this + 0xb8) != (TPMW8_SESSION *)0x0) {
                TPMW8_SESSION::Refresh(*(TPMW8_SESSION **)(this + 0xb8));
              }
            }
          }
          goto LAB_18001901f;
        }
        if (-1 < (int)uVar3) goto LAB_18001901f;
        goto LAB_180018fce;
      }
    }
    uVar6 = (ulonglong)local_res8[0];
    puVar4 = (uchar *)0x0;
  }
LAB_180018fce:
  pTVar1 = *(TPMW8_SESSION **)(this + 0xa8);
  if ((pTVar1 != (TPMW8_SESSION *)0x0) && (((byte)pTVar1[0x2fc] & 1) == 0)) {
    TPMW8_SESSION::Release(pTVar1);
  }
  pTVar1 = *(TPMW8_SESSION **)(this + 0xb0);
  if ((pTVar1 != (TPMW8_SESSION *)0x0) && (((byte)pTVar1[0x2fc] & 1) == 0)) {
    TPMW8_SESSION::Release(pTVar1);
  }
  pTVar1 = *(TPMW8_SESSION **)(this + 0xb8);
  if ((pTVar1 != (TPMW8_SESSION *)0x0) && (((byte)pTVar1[0x2fc] & 1) == 0)) {
    TPMW8_SESSION::Release(pTVar1);
  }
LAB_18001901f:
  if (puVar4 != (uchar *)0x0) {
    puVar7 = puVar4;
    for (uVar5 = (ulonglong)local_res18[0]; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar7 = '\0';
      puVar7 = puVar7 + 1;
    }
    operator_delete(puVar4);
  }
  local_res18[0] = 0;
  puVar4 = _Dst;
  if (_Dst != (uchar *)0x0) {
    for (; uVar6 != 0; uVar6 = uVar6 - 1) {
      *puVar4 = '\0';
      puVar4 = puVar4 + 1;
    }
    operator_delete(_Dst);
  }
  return uVar3;
}

