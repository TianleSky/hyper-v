////////// ActuallyAttemptEmulation  full-scope: EmulatorVp @ 14000da3c //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: int __cdecl EmulatorVp::ActuallyAttemptEmulation(unsigned int,unsigned char *
   __ptr64,unsigned char,unsigned char,unsigned char,unsigned char,unsigned char,unsigned
   __int64,unsigned __int64,struct _HV_VP_REGISTER_PAGE * __ptr64) __ptr64 */

int __thiscall
EmulatorVp::ActuallyAttemptEmulation
          (EmulatorVp *this,uint param_1,uchar *param_2,uchar param_3,uchar param_4,uchar param_5,
          uchar param_6,uchar param_7,__uint64 param_8,__uint64 param_9,
          _HV_VP_REGISTER_PAGE *param_10)

{
  EmulatorVp EVar1;
  undefined8 uVar2;
  DWORD DVar3;
  int iVar4;
  EmuStatus EVar5;
  uchar *puVar6;
  uint uVar7;
  _HV_VP_REGISTER_PAGE *p_Var8;
  longlong lVar9;
  EmulatorVp *pEVar10;
  ulonglong uVar11;
  PARSED_INSTRUCTION *_Dst;
  undefined8 *puVar12;
  ulonglong uVar13;
  EmulatorVp *pEVar14;
  longlong lVar15;
  uint uVar16;
  undefined7 in_register_00000089;
  uchar *puVar18;
  longlong lVar19;
  undefined1 auStack_98 [32];
  EmulatorVp *local_78;
  int local_68 [4];
  undefined8 local_58;
  undefined8 uStack_50;
  ulonglong local_48;
  uchar *puVar17;
  
  p_Var8 = (_HV_VP_REGISTER_PAGE *)CONCAT71(in_register_00000089,param_3);
  local_48 = __security_cookie ^ (ulonglong)auStack_98;
  puVar18 = (uchar *)0x0;
  uVar16 = (uint)param_3;
  this[0x244] = (EmulatorVp)0x0;
  *(uint *)(this + 8) = param_1;
  this[0x254] = (EmulatorVp)0x0;
  *(undefined4 *)(this + 0x250) = 0;
  this[0x210] = (EmulatorVp)0x0;
  this[0x21f] = (EmulatorVp)0x0;
  *(undefined8 *)(this + 0x14c0) = 0;
  if (*(int *)(this + 0x1480) != 1) {
    DVar3 = GetTickCount();
    *(DWORD *)(this + 600) = DVar3;
    *(undefined4 *)(this + 0x25c) = 0;
    this[0x260] = (EmulatorVp)(param_4 != '\0');
  }
  *(undefined4 *)(this + 0x211) = 0;
  *(undefined2 *)(this + 0x215) = 0;
  lVar19 = 0x20;
  this[0x217] = (EmulatorVp)0x0;
  LOCK();
  *(undefined4 *)(this + 0x24c) = 0;
  UNLOCK();
  if ((*(int *)(this + 0x1480) != 1) && (this[0x249] != (EmulatorVp)0x0)) goto LAB_14000de2d;
  pEVar10 = this + 0x10;
  if (param_10 == (_HV_VP_REGISTER_PAGE *)0x0) {
    p_Var8 = (_HV_VP_REGISTER_PAGE *)CONCAT71((int7)((ulonglong)p_Var8 >> 8),0x20);
    local_78 = pEVar10;
    iVar4 = (**(code **)(**(longlong **)this + 0x38))
                      (*(longlong **)this,*(undefined4 *)(this + 8),&VP_STATE_CODE_LIST,p_Var8);
    if (iVar4 == 0) goto LAB_14000de2d;
  }
  else {
    pEVar14 = this + 0x30;
    *(longlong *)pEVar10 = *(longlong *)(param_10 + 0x88);
    p_Var8 = param_10 + 8;
    *(undefined8 *)(this + 0x20) = *(undefined8 *)(param_10 + 0x90);
    puVar6 = puVar18;
    do {
      uVar7 = (int)puVar6 + 1;
      puVar6 = (uchar *)(ulonglong)uVar7;
      *(undefined8 *)pEVar14 = *(undefined8 *)p_Var8;
      pEVar14 = pEVar14 + 0x10;
      p_Var8 = p_Var8 + 8;
    } while (uVar7 < 0x10);
    pEVar14 = this + 0x130;
    puVar6 = puVar18;
    do {
      uVar2 = *(undefined8 *)(pEVar14 + (longlong)(param_10 + (-0x20 - (longlong)pEVar10)) + 8);
      uVar7 = (int)puVar6 + 1;
      puVar6 = (uchar *)(ulonglong)uVar7;
      *(undefined8 *)pEVar14 =
           *(undefined8 *)(pEVar14 + (longlong)(param_10 + (-0x20 - (longlong)pEVar10)));
      *(undefined8 *)(pEVar14 + 8) = uVar2;
      pEVar14 = pEVar14 + 0x10;
    } while (uVar7 < 6);
    *(undefined8 *)(this + 400) = *(undefined8 *)(param_10 + 0x188);
    *(undefined8 *)(this + 0x1a0) = *(undefined8 *)(param_10 + 0x160);
    *(undefined8 *)(this + 0x1b0) = *(undefined8 *)(param_10 + 0x168);
    *(undefined8 *)(this + 0x1c0) = *(undefined8 *)(param_10 + 0x170);
    *(undefined8 *)(this + 0x1d0) = *(undefined8 *)(param_10 + 0x1a8);
    *(undefined8 *)(this + 0x1e0) = *(undefined8 *)(param_10 + 0x180);
    *(undefined8 *)(this + 0x1f0) = *(undefined8 *)(param_10 + 400);
    *(undefined8 *)(this + 0x200) = *(undefined8 *)(param_10 + 0x1a0);
    *(_HV_VP_REGISTER_PAGE **)(this + 0x14c0) = param_10;
  }
  EVar1 = this[0x200];
  if (((byte)this[0x1f0] & 1) != 0) {
    this[0x244] = (EmulatorVp)0x1;
    goto LAB_14000de2d;
  }
  if (param_5 != '\0') {
    iVar4 = DebugRegistersRequireExit(this);
    if ((iVar4 != 0) || (((byte)EVar1 & 1) != 0)) goto LAB_14000de2d;
    *(undefined4 *)(this + 0x250) = 1;
    this[0x210] = (EmulatorVp)0x1;
  }
  iVar4 = SetupForEmulation(this);
  if (iVar4 == 0) goto LAB_14000de2d;
  if ((param_6 == '\0') || (param_7 == '\x02')) {
    if (this[0x21f] == (EmulatorVp)0x0) {
      if (((*(uint *)(this + 0x1c0) >> 0x17 & 1) == 0) || (((byte)this[0x1a0] & 1) == 0)) {
        *(undefined8 *)(this + 0x220) = 0;
      }
      else {
        local_78 = (EmulatorVp *)&local_58;
        local_68[0] = (this[0x218] != (EmulatorVp)0x3) + 0x8008c;
        p_Var8 = (_HV_VP_REGISTER_PAGE *)CONCAT71((int7)((ulonglong)p_Var8 >> 8),1);
        local_58 = 0;
        uStack_50 = 0;
        iVar4 = (**(code **)(**(longlong **)this + 0x38))
                          (*(longlong **)this,*(undefined4 *)(this + 8),local_68,p_Var8);
        if (iVar4 == 0) goto LAB_14000de2d;
        *(undefined8 *)(this + 0x220) = local_58;
      }
      this[0x21f] = (EmulatorVp)0x1;
    }
    if ((*(ulonglong *)(this + 0x220) & 0x804) == 0x804) goto LAB_14000de2d;
    if (param_6 != '\0') goto LAB_14000dc7a;
  }
  else {
LAB_14000dc7a:
    uVar13 = param_8 >> 0xc;
    if ((this[0x21a] == (EmulatorVp)0x0) && (0xfffff < uVar13)) goto LAB_14000de2d;
    uVar7 = *(uint *)(this + 0xe68);
    p_Var8 = (_HV_VP_REGISTER_PAGE *)(ulonglong)uVar7;
    if (uVar7 == 0x20) goto LAB_14000de2d;
    *(uint *)(this + 0xe68) = uVar7 + 1;
    pEVar10 = this + (longlong)p_Var8 * 0x58 + 0x368;
    *(undefined8 *)(pEVar10 + 0x18) = 0xffffffffffffffff;
    *(ulonglong *)pEVar10 = uVar13;
    uVar13 = (ulonglong)((uint)uVar13 & 0x1f);
    *(undefined8 *)(pEVar10 + 8) = 0;
    *(undefined4 *)(pEVar10 + 0x10) = 0;
    *(undefined8 *)(pEVar10 + 0x20) = 0;
    *(undefined8 *)(pEVar10 + 0x28) = 0;
    *(undefined8 *)(pEVar10 + 0x40) = 0;
    *(undefined8 *)(pEVar10 + 0x48) = 0;
    *(undefined8 *)(pEVar10 + 0x50) = *(undefined8 *)(this + uVar13 * 8 + 0x268);
    *(EmulatorVp **)(this + uVar13 * 8 + 0x268) = pEVar10;
    if (param_7 == '\0') {
      *(undefined8 *)(pEVar10 + 8) = 1;
    }
    else if (param_7 == '\x01') {
      *(undefined8 *)(pEVar10 + 8) = 3;
    }
    else if (param_7 == '\x02') {
      *(undefined8 *)(pEVar10 + 8) = 4;
      pEVar10[0x10] = (EmulatorVp)0x1;
    }
    if ((((*(ulonglong *)(pEVar10 + 8) & 1) != 0) && (this[0x21e] != (EmulatorVp)0x0)) &&
       ((*(uint *)(this + 0x20) & 0x40000) == 0)) {
      *(ulonglong *)(pEVar10 + 8) = *(ulonglong *)(pEVar10 + 8) | 0x100;
    }
    *(__uint64 *)(pEVar10 + 0x18) = param_9 >> 0xc;
    pEVar10[0x13] = (EmulatorVp)0x1;
  }
  do {
    while( true ) {
      if (this[0x14a8] != (EmulatorVp)0x0) {
        FlushInstructionCache(this);
      }
      if (*(int *)(this + 0x1484) == 2000) {
        FlushInstructionCache(this);
      }
      _Dst = (PARSED_INSTRUCTION *)
             ((ulonglong)*(uint *)(this + 0x1484) * 200 + *(longlong *)(this + 0x1478));
      *(uint *)(this + 0x1484) = *(uint *)(this + 0x1484) + 1;
      memset(_Dst,0,200);
      *(undefined4 *)(_Dst + 0xc) = *(undefined4 *)(this + 0x22c);
      _Dst[0x40] = (PARSED_INSTRUCTION)0x1;
      *(undefined8 *)(_Dst + 0x20) = *(undefined8 *)(this + 0x10);
      *(undefined2 *)(_Dst + 0x28) = *(undefined2 *)(this + 0x14c);
      *(undefined4 *)(this + 0x1488) = 0;
      if ((byte)uVar16 != 0) {
        if (0xf < (byte)uVar16) {
          uVar16 = 0x10;
        }
        memcpy(_Dst + 0x30,param_2,(ulonglong)uVar16);
        *(uint *)(_Dst + 0x2c) = uVar16;
      }
      EVar5 = DecodePrimaryOp(this,_Dst);
      if ((EVar5 != 1) && (EVar5 != 2)) break;
      if (EVar5 != 1) {
        if (EVar5 != 2) goto LAB_14000e029;
        goto LAB_14000de2d;
      }
      if (*(int *)(this + 0x1480) == 1) goto LAB_14000de2d;
LAB_14000e1da:
      param_2 = (uchar *)0x0;
      uVar16 = 0;
      FlushCaches(this);
    }
    uVar16 = *(uint *)(this + 0x1488);
    *(uint *)(_Dst + 0x2c) = uVar16;
    if (_Dst[0x40] != (PARSED_INSTRUCTION)0x0) {
      uVar11 = *(longlong *)(_Dst + 0x20) + (ulonglong)uVar16;
      _Dst[0x40] = (PARSED_INSTRUCTION)0x0;
      uVar13 = uVar11;
      if ((this[0x21a] == (EmulatorVp)0x0) &&
         (uVar13 = uVar11 & 0xffff, this[0x21c] == (EmulatorVp)0x0)) {
        uVar13 = uVar11 & 0xffffffff;
      }
      *(ulonglong *)(_Dst + 0x48) = uVar13;
      if (uVar13 != uVar11) break;
    }
LAB_14000e029:
    uVar16 = 0;
    EVar5 = ExecuteInstructions(this,(byte)EVar1 & 1);
    if (EVar5 == 1) goto LAB_14000e1da;
    param_2 = puVar18;
  } while (EVar5 != 2);
LAB_14000de2d:
  if (this[0x210] != (EmulatorVp)0x0) {
    pEVar10 = this + 0x10;
    if (param_10 == (_HV_VP_REGISTER_PAGE *)0x0) {
      uVar13 = CONCAT71((int7)((ulonglong)p_Var8 >> 8),-(this[0x217] != (EmulatorVp)0x0)) &
               0xffffffffffffff06;
      local_78 = pEVar10;
      (**(code **)(**(longlong **)this + 0x40))
                (*(longlong **)this,*(undefined4 *)(this + 8),&VP_STATE_CODE_LIST,
                 CONCAT71((int7)(uVar13 >> 8),(char)uVar13 + '\x12'));
    }
    else {
      puVar6 = puVar18;
      if (*(longlong *)pEVar10 != *(longlong *)(param_10 + 0x88)) {
        *(longlong *)(param_10 + 0x88) = *(longlong *)pEVar10;
        puVar6 = &DAT_00000002;
      }
      if (*(longlong *)(this + 0x20) != *(longlong *)(param_10 + 0x90)) {
        *(longlong *)(param_10 + 0x90) = *(longlong *)(this + 0x20);
        puVar6 = (uchar *)(ulonglong)((uint)puVar6 | 0x10);
      }
      pEVar14 = this + 0x30;
      puVar17 = puVar18;
      p_Var8 = param_10;
      do {
        p_Var8 = p_Var8 + 8;
        if (*(longlong *)pEVar14 != *(longlong *)p_Var8) {
          *(longlong *)p_Var8 = *(longlong *)pEVar14;
          puVar6 = (uchar *)(ulonglong)((uint)puVar6 | 1);
        }
        uVar16 = (int)puVar17 + 1;
        puVar17 = (uchar *)(ulonglong)uVar16;
        pEVar14 = pEVar14 + 0x10;
      } while (uVar16 < 0x10);
      p_Var8 = param_10 + 0x100;
      do {
        lVar15 = (longlong)(int)puVar18 * 0x10;
        lVar9 = *(longlong *)(pEVar10 + lVar15 + 0x120) - *(longlong *)(param_10 + lVar15 + 0x100);
        if (lVar9 == 0) {
          lVar9 = *(longlong *)(pEVar10 + lVar15 + 0x128) - *(longlong *)(param_10 + lVar15 + 0x108)
          ;
        }
        if (lVar9 != 0) {
          uVar2 = *(undefined8 *)(p_Var8 + (longlong)(pEVar10 + (0x20 - (longlong)param_10)) + 8);
          puVar6 = (uchar *)(ulonglong)((uint)puVar6 | 8);
          *(undefined8 *)p_Var8 =
               *(undefined8 *)(p_Var8 + (longlong)(pEVar10 + (0x20 - (longlong)param_10)));
          *(undefined8 *)(p_Var8 + 8) = uVar2;
        }
        uVar16 = (int)puVar18 + 1;
        puVar18 = (uchar *)(ulonglong)uVar16;
        p_Var8 = p_Var8 + 0x10;
      } while (uVar16 < 6);
      if ((uint)puVar6 != 0) {
        *(uint *)(param_10 + 4) = *(uint *)(param_10 + 4) | (uint)puVar6;
      }
    }
  }
  FlushInstructionCache(this);
  pEVar10 = this + 0x268;
  do {
    for (lVar9 = *(longlong *)pEVar10; lVar9 != 0; lVar9 = *(longlong *)(lVar9 + 0x50)) {
      if (*(longlong **)(lVar9 + 0x20) != (longlong *)0x0) {
        (**(code **)(**(longlong **)(lVar9 + 0x20) + 8))();
      }
      if (*(longlong *)(lVar9 + 0x28) != 0) {
        if (*(longlong *)(lVar9 + 0x40) != 0) {
          (**(code **)(**(longlong **)this + 0x30))
                    (*(longlong **)this,*(undefined8 *)(lVar9 + 0x48));
        }
        (**(code **)(**(longlong **)(lVar9 + 0x28) + 8))();
      }
    }
    *(undefined8 *)pEVar10 = 0;
    pEVar10 = pEVar10 + 8;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  *(undefined4 *)(this + 0xe68) = 0;
  pEVar10 = this + 0xe70;
  lVar19 = 0x40;
  do {
    for (puVar12 = *(undefined8 **)pEVar10; puVar12 != (undefined8 *)0x0;
        puVar12 = (undefined8 *)puVar12[1]) {
      (**(code **)(*(longlong *)*puVar12 + 8))();
    }
    *(undefined8 *)pEVar10 = 0;
    pEVar10 = pEVar10 + 8;
    lVar19 = lVar19 + -1;
  } while (lVar19 != 0);
  *(undefined4 *)(this + 0x1470) = 0;
  LOCK();
  *(undefined4 *)(this + 0x24c) = 0;
  UNLOCK();
  if (this[0x254] != (EmulatorVp)0x0) {
    (**(code **)**(undefined8 **)this)(*(undefined8 **)this,*(undefined4 *)(this + 8),0);
  }
  return (int)(byte)this[0x210];
}

