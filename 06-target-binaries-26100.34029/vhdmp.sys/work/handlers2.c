
////////// VhdmpiExecuteScsiRequest @ 140012e40 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong VhdmpiExecuteScsiRequest(longlong *param_1)

{
  VHD_SCSI_REQUEST *pVVar1;
  VHD_SCSI_STATE *pVVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  _VHD_SRB_EXTENSION *p_Var7;
  _VHD_SURFACE *p_Var8;
  void *_Dst;
  code *pcVar9;
  undefined4 uVar10;
  bool bVar11;
  __uint64 _Var12;
  byte bVar13;
  char cVar14;
  _VHD_SRB_EXTENSION _Var15;
  _VHD_SRB_EXTENSION _Var16;
  byte extraout_AL;
  undefined1 uVar17;
  int iVar18;
  longlong lVar19;
  ulonglong uVar20;
  undefined4 extraout_var;
  undefined8 uVar21;
  longlong lVar22;
  undefined1 *puVar23;
  undefined1 *puVar24;
  uint uVar25;
  undefined1 auStackY_98 [8];
  undefined1 auStackY_90 [24];
  longlong local_68;
  ulonglong uStack_60;
  ulonglong local_58;
  ulonglong auStack_50 [2];
  uint *puStack_40;
  undefined8 local_38;
  
  puVar23 = auStackY_98;
  lVar19 = KeQueryPerformanceCounter(0);
  lVar22 = *param_1;
  param_1[0x3d] = lVar19;
  if (*(char *)((longlong)param_1 + 0x111) == '\0') {
    *(undefined1 *)((longlong)param_1 + 0x111) = 1;
    if (((*(uint *)(param_1 + 8) & 0x80000) == 0) &&
       (uVar20 = DvEnterRundownBarrier((longlong *)(lVar22 + 0x980),param_1 + 0x13),
       (int)uVar20 == 0x103)) {
switchD_1400130c1_caseD_0:
      return uVar20 & 0xffffffffffffff00;
    }
    param_1[1] = *(longlong *)(lVar22 + 0x90);
  }
  _Var12 = _DAT_fffff78000000008;
  lVar22 = param_1[3];
  local_38 = 0;
  local_68 = 0;
  uStack_60 = 0;
  p_Var7 = *(_VHD_SRB_EXTENSION **)(lVar22 + 0x38);
  local_58 = 0;
  auStack_50[0] = 0;
  auStack_50[1] = 0;
  puStack_40 = (uint *)0x0;
  pVVar1 = (VHD_SCSI_REQUEST *)(p_Var7 + 0x180);
  uVar25 = *(uint *)(p_Var7 + 0x40) >> 10 & 1;
  p_Var8 = *(_VHD_SURFACE **)(*(longlong *)p_Var7 + 200);
  pVVar2 = (VHD_SCSI_STATE *)(p_Var8 + 0x290);
  bVar13 = *(byte *)(lVar22 + 10);
  uVar3 = *(undefined4 *)(lVar22 + 0x10);
  uVar21 = *(undefined8 *)(lVar22 + 0x18);
  uVar4 = *(undefined4 *)(lVar22 + 0xc);
  *(_VHD_SRB_EXTENSION **)pVVar1 = (_VHD_SRB_EXTENSION *)(lVar22 + 0x48);
  *(uint *)(p_Var7 + 0x194) = (uint)bVar13;
  *(undefined4 *)(p_Var7 + 0x198) = 0;
  p_Var7[0x1a4] = *(_VHD_SRB_EXTENSION *)(lVar22 + 0x48);
  *(undefined8 *)(p_Var7 + 0x188) = uVar21;
  *(undefined4 *)(p_Var7 + 400) = uVar3;
  *(undefined2 *)(p_Var7 + 0x1a5) = 0;
  uVar5 = uVar25 | 2;
  if ((*(uint *)(p_Var7 + 0x40) >> 0xf & 1) == 0) {
    uVar5 = uVar25;
  }
  p_Var7[0x1a9] = (_VHD_SRB_EXTENSION)0x0;
  *(uint *)(p_Var7 + 0x1a0) = uVar5;
  *(__uint64 *)(p_Var7 + 0x1c8) = _Var12;
  *(undefined4 *)(p_Var7 + 0x19c) = uVar4;
  if (*(int *)(p_Var8 + 0x298) == 0) {
    bVar13 = VhdmpiVhdExecuteScsi((longlong)pVVar2,(longlong *)pVVar1,&local_68);
  }
  else {
    VhdmpiIsoExecuteScsi(pVVar2,(longlong)pVVar1,&local_68);
    bVar13 = extraout_AL;
  }
  if (bVar13 == 0) {
    bVar11 = false;
  }
  else {
    VhdmpiUpdateCompletedScsiRequest(pVVar2,pVVar1,bVar13);
    bVar11 = true;
  }
  while( true ) {
    if ((int)auStack_50[0] != 0) {
      VhdmpiPerformExtraScsiActions(p_Var8,(VHD_SCSI_EXTRA_ACTIONS *)auStack_50);
    }
    if (bVar11) break;
    uVar20 = (ulonglong)(int)local_58;
    lVar22 = 0;
    iVar18 = 0;
    if ((int)local_58 == 2) {
      lVar22 = 2;
      goto LAB_140012fdd;
    }
    switch((int)local_58) {
    case 0:
      goto switchD_1400130c1_caseD_0;
    case 1:
      if ((uStack_60 & 0x100000000) != 0) {
        *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 2;
      }
      lVar22 = 1;
      break;
    default:
      goto switchD_1400130c1_caseD_2;
    case 3:
      lVar22 = 3;
      break;
    case 4:
      uVar21 = VhdmpiZeroCheckToken(puStack_40);
      if ((int)uVar21 == 0x117) {
        *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 0x10;
      }
    case 5:
      lVar22 = 4;
      *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 0x100;
      *(uint **)(p_Var7 + 0xe8) = puStack_40;
      *(undefined8 *)(p_Var7 + 0xf0) = local_38;
      if ((int)local_58 == 4) break;
      lVar22 = 5;
LAB_140013037:
      if ((int)lVar22 != 0) break;
      goto switchD_1400130c1_caseD_2;
    case 6:
      cVar14 = (**(code **)(**(longlong **)(p_Var7 + 8) + 0x1d8))(8);
      if (cVar14 != '\0') {
        if ((uStack_60 & 0x400000000) != 0) {
          *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 0x80;
        }
        lVar22 = 8;
      }
      goto LAB_140013037;
    case 7:
      if ((uStack_60 & 0x200000000) != 0) {
        *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 0x200;
      }
      lVar22 = 9;
      break;
    case 8:
      *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 0x800;
      lVar22 = 1;
      break;
    case 9:
      *(uint *)(p_Var7 + 0x40) = *(uint *)(p_Var7 + 0x40) | 0x1000;
      lVar22 = 1;
      break;
    case 10:
      lVar22 = 0xb;
    }
LAB_140012fdd:
    iVar18 = VhdmpiQueueIoRequest(*(char **)p_Var7,p_Var7,(uint)uStack_60,local_68,(int)lVar22);
    uVar20 = CONCAT44(extraout_var,iVar18);
    if (iVar18 == 0x103) goto switchD_1400130c1_caseD_0;
switchD_1400130c1_caseD_2:
    uVar5 = *(uint *)(p_Var7 + 0x38);
    local_58 = local_58 & 0xffffffff00000000;
    auStack_50[0] = auStack_50[0] & 0xffffffff00000000;
    iVar6 = *(int *)(p_Var7 + 0x198);
    if (iVar6 == 0) {
      if (iVar18 == 0) {
        _Var16 = (_VHD_SRB_EXTENSION)0x1;
      }
      else if (iVar18 == -0x3ffffff0) {
        _Var16 = (_VHD_SRB_EXTENSION)0x6;
      }
      else if (iVar18 == -0x3fffff81) {
        _Var16 = (_VHD_SRB_EXTENSION)0xa;
      }
      else if (iVar18 == -0x3ffffee0) {
        _Var16 = (_VHD_SRB_EXTENSION)0x2;
      }
      else {
        _Var16 = (_VHD_SRB_EXTENSION)0x23;
        if (iVar18 != -0x3ffffdd3) {
          _Var16 = (_VHD_SRB_EXTENSION)0x4;
        }
      }
LAB_140013071:
      p_Var7[0x1a6] = _Var16;
      if (p_Var7[0x1a9] == (_VHD_SRB_EXTENSION)0x0) {
        _Var15 = (_VHD_SRB_EXTENSION)0x0;
        if (1 < (byte)_Var16) {
          _Var15 = (_VHD_SRB_EXTENSION)0x2;
        }
        p_Var7[0x1a5] = _Var15;
        if (p_Var8[0x2d8] != (_VHD_SURFACE)0x0) {
          p_Var8[0x2d8] = (_VHD_SURFACE)0x0;
        }
      }
      else {
        uVar17 = KeAcquireSpinLockRaiseToDpc(p_Var8 + 0x2e0);
        p_Var8[0x2d8] = (_VHD_SURFACE)0x1;
        uVar3 = *(undefined4 *)(p_Var7 + 0x1ae);
        uVar4 = *(undefined4 *)(p_Var7 + 0x1b2);
        uVar10 = *(undefined4 *)(p_Var7 + 0x1b6);
        *(undefined4 *)(p_Var8 + 0x2e8) = *(undefined4 *)(p_Var7 + 0x1aa);
        *(undefined4 *)(p_Var8 + 0x2ec) = uVar3;
        *(undefined4 *)(p_Var8 + 0x2f0) = uVar4;
        *(undefined4 *)(p_Var8 + 0x2f4) = uVar10;
        *(undefined2 *)(p_Var8 + 0x2f8) = *(undefined2 *)(p_Var7 + 0x1ba);
        KeReleaseSpinLock(p_Var8 + 0x2e0,uVar17);
      }
      if (iVar18 == -0x7e8ffe3a) {
        p_Var7[0x1a5] = (_VHD_SRB_EXTENSION)0x18;
      }
      bVar11 = true;
    }
    else {
      if (iVar6 == 1) {
        _Var16 = (_VHD_SRB_EXTENSION)
                 VhdmpiUnmapNextBlock(pVVar2,pVVar1,(VHD_SCSI_ACTION *)&local_68);
      }
      else if (iVar6 == 2) {
        _Var16 = (_VHD_SRB_EXTENSION)
                 VhdmpiCompleteOffloadRequest
                           (pVVar2,pVVar1,iVar18,uVar5,_DAT_fffff78000000008,
                            (VHD_SCSI_ACTION *)&local_68);
      }
      else if (iVar6 == 3) {
        if ((iVar18 == -0x3fffffff) && (uVar5 < *(uint *)(p_Var7 + 0x1d0))) {
          p_Var7[0x1a5] = (_VHD_SRB_EXTENSION)0x2;
          _Var16 = (_VHD_SRB_EXTENSION)0x4;
          *(undefined8 *)(p_Var7 + 0x1aa) = 0;
          *(undefined8 *)(p_Var7 + 0x1b2) = 0;
          *(undefined2 *)(p_Var7 + 0x1ba) = 0;
          *(undefined2 *)(p_Var7 + 0x1a9) = 0x7001;
          p_Var7[0x1b1] = (_VHD_SRB_EXTENSION)0xa;
          *(undefined2 *)(p_Var7 + 0x1b6) = 0x1d;
          p_Var7[0x1ac] = (_VHD_SRB_EXTENSION)((byte)p_Var7[0x1ac] & 0xfe | 0xe);
          p_Var7[0x1aa] = (_VHD_SRB_EXTENSION)0xf0;
          *(uint *)(p_Var7 + 0x1ad) =
               uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 | uVar5 << 0x18;
          goto LAB_140013071;
        }
        _Var16 = (_VHD_SRB_EXTENSION)VhdmpiMapNtStatusToSrbStatus(iVar18);
      }
      else {
        if (iVar6 != 4) {
          pcVar9 = (code *)swi(0x29);
          (*pcVar9)(5);
          puVar24 = auStackY_90;
LAB_1400133c5:
          bVar13 = 0;
          puVar23 = puVar24;
LAB_1400130e2:
          _Dst = *(void **)(lVar22 + 0x20);
          if (p_Var7[0x1a9] == (_VHD_SRB_EXTENSION)0x0) {
            bVar13 = 0;
          }
          else {
            if (0x11 < bVar13) {
              bVar13 = 0x12;
            }
            *(undefined8 *)(puVar23 + -8) = 0x1400133e9;
            memmove(_Dst,p_Var7 + 0x1aa,(ulonglong)bVar13);
          }
          *(byte *)(lVar22 + 0xb) = bVar13;
          *(_VHD_SRB_EXTENSION *)(lVar22 + 4) = p_Var7[0x1a5];
          *(undefined4 *)(lVar22 + 0x10) = *(undefined4 *)(p_Var7 + 400);
          _Var16 = (_VHD_SRB_EXTENSION)((byte)p_Var7[0x1a6] | 0x80);
          if (bVar13 == 0) {
            _Var16 = p_Var7[0x1a6];
          }
          return (ulonglong)(byte)_Var16;
        }
        _Var16 = (_VHD_SRB_EXTENSION)VhdmpiMapNtStatusToSrbStatus(iVar18);
        if ((-1 < iVar18) && (p_Var7[0x1a5] != (_VHD_SRB_EXTENSION)0x0)) {
          _Var16 = (_VHD_SRB_EXTENSION)0x4;
        }
        local_58 = CONCAT44(local_58._4_4_,10);
        uStack_60 = CONCAT44(uStack_60._4_4_,*(undefined4 *)(p_Var7 + 400));
      }
      if (_Var16 != (_VHD_SRB_EXTENSION)0x0) goto LAB_140013071;
      bVar11 = false;
    }
  }
  lVar22 = *(longlong *)(p_Var7 + 0x18);
  puVar24 = auStackY_98;
  if (((*(uint *)(lVar22 + 0xc) & 0x20) != 0) ||
     (bVar13 = *(byte *)(lVar22 + 0xb), puVar24 = auStackY_98, bVar13 == 0)) goto LAB_1400133c5;
  goto LAB_1400130e2;
}


////////// VhdmpiVhdExecuteScsi @ 140014460 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

byte VhdmpiVhdExecuteScsi(longlong param_1,longlong *param_2,undefined8 param_3)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  uint uVar4;
  ulonglong uVar5;
  __uint64 _Var6;
  int iVar7;
  char cVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  
  if (0x10 < *(uint *)((longlong)param_2 + 0x14)) {
    return 6;
  }
  if ((((*(char *)((longlong)param_2 + 0x24) != '\x12') &&
       (*(char *)((longlong)param_2 + 0x24) != '\x03')) && ((*(uint *)(param_2 + 4) & 1) == 0)) &&
     ((*(char *)(param_1 + 0x6a) != '\0' || (*(char *)(param_1 + 0x6b) != '\0')))) {
    KeAcquireSpinLockRaiseToDpc(param_1 + 0x50);
    if (*(char *)(param_1 + 0x6a) != '\0') {
      *(undefined1 *)(param_1 + 0x6a) = 0;
      KeReleaseSpinLock();
      uVar9 = 2;
      uVar10 = 0x3f;
LAB_140014684:
      *(undefined8 *)((longlong)param_2 + 0x2a) = 0;
      *(undefined8 *)((longlong)param_2 + 0x32) = 0;
      *(undefined2 *)((longlong)param_2 + 0x3a) = 0;
      *(undefined1 *)((longlong)param_2 + 0x2a) = 0x70;
      *(byte *)((longlong)param_2 + 0x2c) = *(byte *)((longlong)param_2 + 0x2c) & 0xf6 | 6;
      *(undefined1 *)((longlong)param_2 + 0x31) = 10;
      *(undefined1 *)((longlong)param_2 + 0x36) = uVar10;
      *(undefined1 *)((longlong)param_2 + 0x37) = uVar9;
      *(undefined1 *)((longlong)param_2 + 0x29) = 1;
      *(undefined1 *)((longlong)param_2 + 0x25) = 2;
      return 4;
    }
    if (*(char *)(param_1 + 0x6b) != '\0') {
      *(undefined1 *)(param_1 + 0x6b) = 0;
      KeReleaseSpinLock();
      uVar9 = 9;
      uVar10 = 0x2a;
      goto LAB_140014684;
    }
    KeReleaseSpinLock(param_1 + 0x50);
  }
  cVar2 = '\0';
  cVar8 = '\0';
  switch(*(undefined1 *)((longlong)param_2 + 0x24)) {
  case 0:
  case 8:
  case 0x25:
  case 0x28:
  case 0x2f:
  case 0x5e:
  case 0x5f:
  case 0x84:
  case 0x88:
  case 0x9e:
  case 0xa8:
switchD_14001464e_caseD_0:
    cVar2 = '\x01';
    break;
  case 0x1b:
  case 0x35:
  case 0x91:
    if ((*(char *)(param_1 + 0x46) != '\0') && (*(char *)(param_1 + 0x44) == '\0')) {
      return 1;
    }
  case 10:
  case 0x2a:
  case 0x2e:
  case 0x41:
  case 0x42:
  case 0x89:
  case 0x8a:
  case 0x93:
  case 0xaa:
switchD_14001464e_caseD_a:
    cVar8 = '\x01';
    break;
  case 0x83:
    bVar1 = *(byte *)(*param_2 + 1) & 0x1f;
    if (bVar1 == 0x10) goto switchD_14001464e_caseD_0;
    if (bVar1 == 0x11) goto switchD_14001464e_caseD_a;
  }
  if (*(char *)(param_1 + 0x45) != '\0') {
    bVar1 = 0x23;
    goto LAB_140014841;
  }
  if (cVar2 == '\0') {
    if ((cVar8 != '\0') &&
       ((((*(char *)(param_1 + 0x18) != '\0' || (*(char *)(param_1 + 0x47) != '\0')) ||
         (*(char *)(param_1 + 0x44) != '\0')) || (*(char *)(param_1 + 0x46) != '\0')))) {
      bVar1 = 4;
      goto LAB_140014841;
    }
  }
  else if (*(char *)(param_1 + 0x44) != '\0') {
    bVar1 = 10;
    goto LAB_140014841;
  }
  *(char *)((longlong)param_2 + 0x27) = cVar2;
  uVar5 = (ulonglong)*(byte *)((longlong)param_2 + 0x24);
  *(char *)(param_2 + 5) = cVar8;
  if ((&VhdScsiDispatchTable)[uVar5] == (_VHDMP_SCSI_DISPATCH_ENTRY *)0x0) {
    *(undefined1 *)((longlong)param_2 + 0x25) = 2;
    bVar1 = 6;
    *(undefined8 *)((longlong)param_2 + 0x2a) = 0;
    *(undefined8 *)((longlong)param_2 + 0x32) = 0;
    *(undefined2 *)((longlong)param_2 + 0x3a) = 0;
    *(undefined2 *)((longlong)param_2 + 0x29) = 0x7001;
    *(undefined1 *)((longlong)param_2 + 0x31) = 10;
    *(undefined2 *)((longlong)param_2 + 0x36) = 0x20;
    *(byte *)((longlong)param_2 + 0x2c) = *(byte *)((longlong)param_2 + 0x2c) & 0xf5 | 5;
    if ((5 < DAT_140088708) && (cVar2 = _tlgKeywordOn(0x140088708,0x20), cVar2 != '\0')) {
      TraceEvents("VhdmpiVhdExecuteScsi",0x605,5,0x20,"unhandled opcode 0x%x");
    }
    goto LAB_140014841;
  }
  if (((int)param_2[2] == 0) || ((*(uint *)(param_2 + 4) & 2) == 0)) {
switchD_14001462a_caseD_0:
    bVar1 = (*(code *)(&VhdScsiDispatchTable)[uVar5])(param_1,param_2,param_3);
    if (bVar1 < 2) {
      return bVar1;
    }
  }
  else {
    if (*(byte *)((longlong)param_2 + 0x24) == 0x5e) {
switchD_14001462a_caseD_3:
      uVar4 = 0x40;
LAB_140014521:
      if (uVar4 == (*(uint *)((longlong)param_2 + 0x1c) & 0xc0)) goto switchD_14001462a_caseD_0;
    }
    else {
      switch(uVar5) {
      case 0:
      case 4:
      case 0x16:
      case 0x17:
      case 0x1b:
      case 0x1d:
      case 0x1e:
      case 0x2e:
      case 0x2f:
      case 0x35:
      case 0x83:
      case 0x8f:
      case 0x91:
        goto switchD_14001462a_caseD_0;
      case 3:
      case 8:
      case 0x12:
      case 0x1a:
      case 0x25:
      case 0x28:
      case 0x43:
      case 0x46:
      case 0x4a:
      case 0x51:
      case 0x52:
      case 0x5a:
      case 0x5c:
      case 0x84:
      case 0x88:
      case 0x9e:
      case 0xa8:
      case 0xac:
      case 0xad:
      case 0xbd:
        goto switchD_14001462a_caseD_3;
      case 10:
      case 0x15:
      case 0x2a:
      case 0x41:
      case 0x42:
      case 0x55:
      case 0x5f:
      case 0x89:
      case 0x8a:
      case 0x93:
      case 0xaa:
      case 0xb6:
        uVar4 = 0x80;
        goto LAB_140014521;
      }
    }
    *(undefined1 *)((longlong)param_2 + 0x25) = 2;
    bVar1 = 6;
    *(undefined8 *)((longlong)param_2 + 0x2a) = 0;
    *(undefined8 *)((longlong)param_2 + 0x32) = 0;
    *(undefined2 *)((longlong)param_2 + 0x3a) = 0;
    *(undefined2 *)((longlong)param_2 + 0x29) = 0x7001;
    *(undefined1 *)((longlong)param_2 + 0x31) = 10;
    *(undefined2 *)((longlong)param_2 + 0x36) = 0x20;
    *(byte *)((longlong)param_2 + 0x2c) = *(byte *)((longlong)param_2 + 0x2c) & 0xf5 | 5;
    if ((2 < DAT_140088708) && (cVar2 = _tlgKeywordOn(0x140088708,0x20), cVar2 != '\0')) {
      TraceEvents("VhdmpiVhdExecuteScsi",0x61c,2,0x20,
                  "Invalid data transfer flags: OpCode = 0x%02X, SrbFlags = 0x%08X");
    }
  }
LAB_140014841:
  if ((((*(char *)((longlong)param_2 + 0x24) - 0x12U & 0xb7) == 0) &&
      (*(char *)((longlong)param_2 + 0x24) != 'R')) && (bVar1 == 6)) {
    if (DAT_140088708 < 6) {
      return 6;
    }
    cVar2 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar2 == '\0') {
      return 6;
    }
    _Var6 = 0x634;
    pcVar3 = "MODE_SENSE CDB %d failed (0x%x)";
    iVar7 = 5;
  }
  else {
    if (DAT_140088708 < 3) {
      return bVar1;
    }
    cVar2 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar2 == '\0') {
      return bVar1;
    }
    _Var6 = 0x63b;
    iVar7 = 2;
    pcVar3 = "CDB %d failed (0x%x)";
  }
  TraceEvents("VhdmpiVhdExecuteScsi",_Var6,iVar7,0x20,pcVar3);
  return bVar1;
}


////////// VhdmpiIsoExecuteScsi @ 140017154 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

byte VhdmpiIsoExecuteScsi(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  char cVar1;
  undefined8 uVar2;
  __uint64 _Var3;
  int iVar4;
  uint uVar5;
  _VHDMP_SCSI_DISPATCH_ENTRY *p_Var6;
  byte in_stack_00000010;
  byte bVar7;
  
  uVar5 = DAT_140088708;
  if ((5 < DAT_140088708) && (cVar1 = _tlgKeywordOn(0x140088708,0x20), cVar1 != '\0')) {
    TraceEvents("VhdmpiIsoExecuteScsi",0xb11,5,0x20,"VhdmpiIsoExecuteScsi: entering...");
    uVar5 = DAT_140088708;
  }
  if (0x10 < *(uint *)(param_2 + 0x14)) {
    return in_stack_00000010;
  }
  p_Var6 = (&IsoScsiDispatchTable)[*(byte *)(param_2 + 0x24)];
  if (p_Var6 == (_VHDMP_SCSI_DISPATCH_ENTRY *)0x0) {
    if ((5 < uVar5) && (cVar1 = _tlgKeywordOn(0x140088708,0x20), cVar1 != '\0')) {
      TraceEvents("VhdmpiIsoExecuteScsi",0xb1f,5,0x20,"VhdmpiIsoExecuteScsi: unhandled opcode 0x%x")
      ;
      uVar5 = DAT_140088708;
    }
  }
  else {
    if (((*(int *)(param_2 + 0x10) == 0) || ((*(uint *)(param_2 + 0x20) & 2) == 0)) ||
       (uVar2 = DvScsiValidateDataTransferDirection
                          (*(byte *)(param_2 + 0x24),*(uint *)(param_2 + 0x1c)), (char)uVar2 != '\0'
       )) {
      bVar7 = (*(code *)p_Var6)(param_1,param_2,param_3);
      uVar5 = DAT_140088708;
      if (bVar7 < 2) {
        return bVar7;
      }
      goto LAB_140017314;
    }
    if ((2 < uVar5) && (cVar1 = _tlgKeywordOn(0x140088708,0x20), cVar1 != '\0')) {
      TraceEvents("VhdmpiIsoExecuteScsi",0xb34,2,0x20,
                  "Invalid data transfer flags: OpCode = 0x%02X, SrbFlags = 0x%08X");
      uVar5 = DAT_140088708;
    }
  }
  bVar7 = 6;
LAB_140017314:
  if (*(char *)(param_2 + 0x29) == '\0') {
    if ((2 < uVar5) && (cVar1 = _tlgKeywordOn(0x140088708,0x20), cVar1 != '\0')) {
      TraceEvents("VhdmpiIsoExecuteScsi",0xb65,2,0x20,
                  "VhdmpiIsoExecuteScsi: SCSI Error - cdb: %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X srb status: %X; sense info not valid"
                 );
    }
  }
  else {
    if (*(char *)(param_2 + 0x36) == ':') {
      if (uVar5 < 6) {
        return bVar7;
      }
      cVar1 = _tlgKeywordOn(0x140088708,0x20);
      if (cVar1 == '\0') {
        return bVar7;
      }
      _Var3 = 0xb4d;
      iVar4 = 5;
    }
    else {
      if (uVar5 < 3) {
        return bVar7;
      }
      cVar1 = _tlgKeywordOn(0x140088708,0x20);
      if (cVar1 == '\0') {
        return bVar7;
      }
      _Var3 = 0xb59;
      iVar4 = 2;
    }
    TraceEvents("VhdmpiIsoExecuteScsi",_Var3,iVar4,0x20,
                "VhdmpiIsoExecuteScsi: SCSI Error - cdb: %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X srb status: %X; sense: %02X/%02X/%02X"
               );
  }
  return bVar7;
}


////////// VhdmpiScsiCommandPassthrough @ 140043ec0 //////////

/* unsigned char __cdecl VhdmpiScsiCommandPassthrough(struct VHD_SCSI_STATE * __ptr64,struct
   VHD_SCSI_REQUEST * __ptr64,struct VHD_SCSI_ACTION * __ptr64) */

uchar __cdecl
VhdmpiScsiCommandPassthrough
          (VHD_SCSI_STATE *param_1,VHD_SCSI_REQUEST *param_2,VHD_SCSI_ACTION *param_3)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_2 + 0x10);
  *(undefined4 *)(param_2 + 0x18) = 4;
  *(undefined8 *)param_3 = 0;
  *(undefined4 *)(param_3 + 0xc) = 0;
  *(undefined4 *)(param_3 + 8) = uVar1;
  *(undefined4 *)(param_3 + 0x10) = 10;
  return '\0';
}


////////// VhdmpiProcessRawScsiCommand @ 140047418 //////////

/* long __cdecl VhdmpiProcessRawScsiCommand(struct _VHD_HANDLE_CONTEXT * __ptr64,struct _IRP *
   __ptr64) */

long __cdecl VhdmpiProcessRawScsiCommand(_VHD_HANDLE_CONTEXT *param_1,_IRP *param_2)

{
  _VHD_RAW_SCSI _Var1;
  undefined1 uVar2;
  uint uVar3;
  longlong lVar4;
  _VHD_RAW_SCSI *p_Var5;
  _STORAGE_RAW_SCSI_COMMAND_REQUEST *p_Var6;
  byte bVar7;
  long lVar8;
  longlong lVar9;
  longlong *plVar10;
  ulonglong uVar11;
  ulong local_res8 [2];
  _VHD_RAW_SCSI *local_res18;
  _STORAGE_RAW_SCSI_COMMAND_REQUEST *local_res20;
  _STORAGE_RAW_SCSI_COMMAND_RESPONSE *local_48 [2];
  
  local_res20 = (_STORAGE_RAW_SCSI_COMMAND_REQUEST *)0x0;
  local_48[0] = (_STORAGE_RAW_SCSI_COMMAND_RESPONSE *)0x0;
  local_res18 = (_VHD_RAW_SCSI *)0x0;
  plVar10 = (longlong *)0x0;
  local_res8[0] = 0;
  lVar4 = *(longlong *)(param_1 + 0x38);
  lVar9 = VhdmpiAddHiddenSurfaceAndHandleContextRundownRefs((longlong)param_1);
  if (lVar9 == 0) {
    lVar8 = -0x3ffffe7c;
  }
  else {
    lVar8 = VhdmpiValidateRawScsiCommand(param_2,&local_res20,local_48,local_res8);
    if (-1 < lVar8) {
      plVar10 = (longlong *)
                VhdmpiAllocateSrbExtension(lVar4,0x90,0x61444856,(longlong *)&local_res18);
      p_Var5 = local_res18;
      if (plVar10 == (longlong *)0x0) {
        lVar8 = -0x3fffff66;
      }
      else {
        memset(local_res18,0,0x90);
        p_Var6 = local_res20;
        *(longlong **)(p_Var5 + 8) = plVar10;
        *(_STORAGE_RAW_SCSI_COMMAND_REQUEST **)(p_Var5 + 0x68) = local_res20;
        *(_STORAGE_RAW_SCSI_COMMAND_RESPONSE **)(p_Var5 + 0x70) = local_48[0];
        *(_VHD_HANDLE_CONTEXT **)p_Var5 = param_1;
        *(undefined2 *)(p_Var5 + 0x10) = 0x58;
        p_Var5[0x15] = *(_VHD_RAW_SCSI *)(*(longlong *)(lVar4 + 200) + 0x20);
        p_Var5[0x16] = *(_VHD_RAW_SCSI *)(*(longlong *)(lVar4 + 200) + 0x21);
        _Var1 = *(_VHD_RAW_SCSI *)(*(longlong *)(lVar4 + 200) + 0x22);
        *(undefined2 *)(p_Var5 + 0x13) = 0;
        p_Var5[0x17] = _Var1;
        memmove(p_Var5 + 0x58,local_res20 + 0x18,(ulonglong)(byte)local_res20[5]);
        p_Var5[0x1a] = *(_VHD_RAW_SCSI *)(p_Var6 + 5);
        *(_VHD_RAW_SCSI **)(p_Var5 + 0x30) = p_Var5 + 0x78;
        p_Var5[0x1b] = (_VHD_RAW_SCSI)0x12;
        uVar3 = *(uint *)p_Var6;
        *(longlong **)(p_Var5 + 0x48) = plVar10;
        *(uint *)(p_Var5 + 0x1c) = uVar3 & 0x80c0;
        plVar10[3] = (longlong)(p_Var5 + 0x10);
        *(undefined4 *)(plVar10 + 6) = 0x103;
        *(undefined4 *)((longlong)plVar10 + 0x44) = 1;
        *plVar10 = lVar4;
        plVar10[2] = (longlong)param_1;
        plVar10[1] = *(longlong *)(lVar4 + 0x90);
        plVar10[0xb] = (longlong)VhdmpiRawScsiEndIo;
        plVar10[10] = (longlong)p_Var5;
        plVar10[0xc] = (longlong)param_2;
        uVar2 = *(undefined1 *)(lVar4 + 0x5b);
        *(uint *)(plVar10 + 8) = *(uint *)(plVar10 + 8) | 1;
        *(undefined1 *)((longlong)plVar10 + 0x112) = uVar2;
        lVar8 = VhdmpiExtractRawScsiUserBuffer(p_Var5);
        if (-1 < lVar8) {
          *(byte *)(*(longlong *)(param_2 + 0xb8) + 3) =
               *(byte *)(*(longlong *)(param_2 + 0xb8) + 3) | 1;
          uVar11 = VhdmpiExecuteScsiRequest(plVar10);
          bVar7 = (byte)uVar11;
          if (bVar7 == 0) {
            return 0x103;
          }
          VhdmpiCompleteScsiRequest(plVar10,bVar7);
          lVar8 = VhdmpiMapSrbStatusToNtStatus(bVar7);
          VhdmpiRawScsiEndIo(p_Var5,lVar8);
          return 0x103;
        }
      }
    }
    ExReleaseRundownProtection(param_1 + 0x110);
    VhdmpiReleaseRundownRefVirtualDiskSurface(lVar9,'\0');
    if (plVar10 != (longlong *)0x0) {
      if (plVar10[9] != 0) {
        MmUnlockPages();
        IoFreeMdl(plVar10[9]);
      }
      ExFreePoolWithTag(plVar10[-2],0x61444856);
    }
  }
  return lVar8;
}


////////// VhdmpiProcessShutdown @ 14004765c //////////

/* unsigned char __cdecl VhdmpiProcessShutdown(struct _SCSI_REQUEST_BLOCK * __ptr64) */

uchar __cdecl VhdmpiProcessShutdown(_SCSI_REQUEST_BLOCK *param_1)

{
  longlong lVar1;
  char cVar2;
  uint uVar3;
  
  uVar3 = DAT_140088708;
  if (4 < DAT_140088708) {
    cVar2 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar2 != '\0') {
      TraceEvents("VhdmpiProcessShutdown",0x2078,4,0x20,"VhdmpiProcessShutdown: enter...");
      uVar3 = DAT_140088708;
    }
  }
  lVar1 = **(longlong **)(param_1 + 0x38);
  if (4 < uVar3) {
    cVar2 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar2 != '\0') {
      TraceEvents("VhdmpiProcessShutdown",0x2088,4,0x20,"VhdmpiProcessShutdown: leaving... (0x%x)");
    }
  }
  return (-(lVar1 != 0) & 0xf9U) + 8;
}


////////// VhdmpiProcessLunReset @ 140047344 //////////

/* unsigned char __cdecl VhdmpiProcessLunReset(struct _SCSI_REQUEST_BLOCK * __ptr64) */

uchar __cdecl VhdmpiProcessLunReset(_SCSI_REQUEST_BLOCK *param_1)

{
  char cVar1;
  uchar uVar2;
  
  if (4 < DAT_140088708) {
    cVar1 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpiProcessLunReset",0x203e,4,0x20,"VhdmpiProcessLunReset: enter...");
    }
  }
  if (**(longlong **)(param_1 + 0x38) == 0) {
    uVar2 = '\b';
  }
  else {
    uVar2 = (-(*(int *)(**(longlong **)(param_1 + 0x38) + 0x104) != 0) & 9U) + 1;
  }
  if (4 < DAT_140088708) {
    cVar1 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpiProcessLunReset",0x2054,4,0x20,"VhdmpiProcessLunReset: leaving... (0x%x)");
    }
  }
  return uVar2;
}


////////// VhdmpiHandlePnpSrbRequest @ 140046e2c //////////

/* unsigned char __cdecl VhdmpiHandlePnpSrbRequest(struct _VHD_ADAPTER_EXTENSION * __ptr64,struct
   _SCSI_PNP_REQUEST_BLOCK * __ptr64) */

uchar __cdecl
VhdmpiHandlePnpSrbRequest(_VHD_ADAPTER_EXTENSION *param_1,_SCSI_PNP_REQUEST_BLOCK *param_2)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  char *pcVar4;
  uint uVar5;
  
  uVar3 = DAT_140088708;
  if ((4 < DAT_140088708) && (cVar2 = _tlgKeywordOn(0x140088708,2), cVar2 != '\0')) {
    TraceEvents("VhdmpiHandlePnpSrbRequest",0x7d8,4,2,"VhdmpiHandlePnpSrbRequest: enter...");
    uVar3 = DAT_140088708;
  }
  iVar1 = *(int *)(param_2 + 8);
  if (iVar1 == 0) {
    if (uVar3 < 5) {
      return '\x01';
    }
    uVar3 = 0x20;
    cVar2 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar2 == '\0') {
      return '\x01';
    }
    uVar5 = 0x7de;
    pcVar4 = "VhdmpiHandlePnpSrbRequest: StartDevice";
  }
  else {
    if (iVar1 == 2) {
      if (4 < uVar3) {
        uVar3 = 0x20;
        cVar2 = _tlgKeywordOn(0x140088708,0x20);
        if (cVar2 != '\0') {
          TraceEvents("VhdmpiHandlePnpSrbRequest",0x7e6,4,uVar3,
                      "VhdmpiHandlePnpSrbRequest: RemoveDevice");
        }
      }
      if ((*(uint *)(param_2 + 0x40) & 1) != 0) {
        *param_1 = (_VHD_ADAPTER_EXTENSION)0x0;
        return '\x01';
      }
      return '\x01';
    }
    if (iVar1 == 4) {
      if (uVar3 < 5) {
        return '\x01';
      }
      uVar3 = 0x20;
      cVar2 = _tlgKeywordOn(0x140088708,0x20);
      if (cVar2 == '\0') {
        return '\x01';
      }
      uVar5 = 0x7f2;
      pcVar4 = "VhdmpiHandlePnpSrbRequest: StopDevice";
    }
    else {
      if (iVar1 == 9) {
        if (4 < uVar3) {
          uVar3 = 0x20;
          cVar2 = _tlgKeywordOn(0x140088708,0x20);
          if (cVar2 != '\0') {
            TraceEvents("VhdmpiHandlePnpSrbRequest",0x7fa,4,uVar3,
                        "VhdmpiHandlePnpSrbRequest: QueryCapabilities");
          }
        }
        if (**(longlong **)(param_2 + 0x38) != 0) {
          uVar3 = *(uint *)(*(longlong *)(param_2 + 0x18) + 4) & 0xffffffef;
          if (*(char *)(**(longlong **)(param_2 + 0x38) + 0x50) == '\0') {
            uVar3 = uVar3 | 0x108;
          }
          *(uint *)(*(longlong *)(param_2 + 0x18) + 4) = uVar3;
          return '\x01';
        }
        return '\b';
      }
      if (iVar1 != 0xd) {
        if (4 < uVar3) {
          uVar3 = 0x20;
          cVar2 = _tlgKeywordOn(0x140088708,0x20);
          if (cVar2 != '\0') {
            TraceEvents("VhdmpiHandlePnpSrbRequest",0x854,4,uVar3,
                        "VhdmpiHandlePnpSrbRequest: unexpected!");
          }
        }
        return '\x06';
      }
      if (uVar3 < 5) {
        return '\x01';
      }
      uVar3 = 0x20;
      cVar2 = _tlgKeywordOn(0x140088708,0x20);
      if (cVar2 == '\0') {
        return '\x01';
      }
      uVar5 = 0x84c;
      pcVar4 = "VhdmpiHandlePnpSrbRequest: FilterResourceRequirements";
    }
  }
  TraceEvents("VhdmpiHandlePnpSrbRequest",(ulonglong)uVar5,4,uVar3,pcVar4);
  return '\x01';
}


////////// VhdmpiStorPortEndIo @ 1400202a0 //////////

/* void __cdecl VhdmpiStorPortEndIo(void * __ptr64,long) */

void __cdecl VhdmpiStorPortEndIo(void *param_1,long param_2)

{
  StorPortNotification(0,VhdmpAdapterExtension,param_1);
  return;
}


////////// VhdmpiCompletionTimerExpired @ 140034ce0 //////////

/* void __cdecl VhdmpiCompletionTimerExpired(struct _KDPC * __ptr64,void * __ptr64,void *
   __ptr64,void * __ptr64) */

void __cdecl VhdmpiCompletionTimerExpired(_KDPC *param_1,void *param_2,void *param_3,void *param_4)

{
  int *piVar1;
  uint uVar2;
  char cVar3;
  undefined1 uVar4;
  long lVar5;
  _VHD_SURFACE *p_Var6;
  ulong local_res10 [2];
  undefined4 local_18;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  
  local_res10[0] = 0;
  if ((4 < DAT_140088708) && (cVar3 = _tlgKeywordOn(0x140088708,0x10), cVar3 != '\0')) {
    TraceEvents("VhdmpiCompletionTimerExpired",0x1010,4,0x10,
                "Completion Timer expired on surface %p");
  }
  piVar1 = (int *)((longlong)param_2 + 0x1e0);
  *piVar1 = *piVar1 - *(int *)((longlong)param_2 + 0x1e4);
  if (*piVar1 != 0) {
    local_13 = *(undefined1 *)((longlong)param_2 + 0x20);
    local_12 = *(undefined1 *)((longlong)param_2 + 0x21);
    local_11 = *(undefined1 *)((longlong)param_2 + 0x22);
    local_18 = 8;
    local_14 = 0;
    p_Var6 = VhdmpiAddRundownRefSurfaceByAddress((longlong)&local_18);
    if (p_Var6 != (_VHD_SURFACE *)0x0) {
      uVar2 = DAT_14008f344;
      if (*(uint *)((longlong)param_2 + 0x1e0) < DAT_14008f344) {
        uVar2 = *(uint *)((longlong)param_2 + 0x1e0);
      }
      *(uint *)((longlong)param_2 + 0x1e4) = uVar2;
      KeSetTimer((longlong)param_2 + 0x160,(ulonglong)uVar2 * -10000000,(longlong)param_2 + 0x1a0);
      StorPortNotification
                (0x1005,VhdmpAdapterExtension,1,(longlong)param_2 + 0x18,0,
                 VhdmpHwStateChangeCallback,param_2,local_res10);
      lVar5 = VhdmpiStorportStatusToNtStatus(local_res10[0]);
      if (lVar5 < 0) {
        VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)param_2,'\0');
        return;
      }
      uVar4 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
      VhdmpiMarkSurfaceAsReported((longlong)param_2);
      KeReleaseSpinLock(VhdmpAdapterExtension + 0x30,uVar4);
      if (DAT_140088708 < 5) {
        return;
      }
      cVar3 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar3 == '\0') {
        return;
      }
      TraceEvents("VhdmpiCompletionTimerExpired",0x105c,4,0x10,
                  "Retry targeted scan request for (%u,%u,%u), surface %p");
      return;
    }
  }
  if ((3 < DAT_140088708) && (cVar3 = _tlgKeywordOn(0x140088708,0x10), cVar3 != '\0')) {
    TraceEvents("VhdmpiCompletionTimerExpired",0x1066,3,0x10,
                "Surface timeout on surface %p. Cancelling surface operation.");
  }
  VhdmpiCancelSurfaceDiskRequestAndRelease((longlong)param_2,-0x3fffff4b);
  return;
}


////////// VhdmpiScsiTimerFired @ 1400279c8 //////////

void VhdmpiScsiTimerFired(VHD_SCSI_STATE *param_1,longlong param_2,uint *param_3)

{
  VHD_SCSI_STATE *pVVar1;
  VHD_SCSI_STATE *pVVar2;
  VHD_SCSI_STATE *pVVar3;
  longlong lVar4;
  VHD_SCSI_REQUEST *pVVar5;
  longlong *plVar6;
  longlong ******pppppplVar7;
  code *pcVar8;
  undefined1 uVar9;
  longlong ******pppppplVar10;
  longlong *****local_38;
  VHD_SCSI_STATE *local_30;
  
  param_3[2] = 0;
  param_3[3] = 0;
  local_30 = (VHD_SCSI_STATE *)&local_38;
  local_38 = (longlong *****)&local_38;
  *param_3 = 8;
  uVar9 = KeAcquireSpinLockRaiseToDpc(param_1 + 0x50);
  pVVar1 = param_1 + 0x278;
  pVVar2 = param_1 + 0x288;
  if ((*(VHD_SCSI_STATE **)pVVar1 != pVVar1) || (*(VHD_SCSI_STATE **)pVVar2 != pVVar2)) {
    *param_3 = *param_3 | 4;
    while ((pVVar3 = *(VHD_SCSI_STATE **)pVVar2, pVVar3 != pVVar2 &&
           (39999999 < (ulonglong)(param_2 - *(longlong *)(pVVar3 + 0x48))))) {
      if ((*(VHD_SCSI_STATE **)(pVVar3 + 8) != pVVar2) ||
         (lVar4 = *(longlong *)pVVar3, *(VHD_SCSI_STATE **)(lVar4 + 8) != pVVar3))
      goto LAB_140027b87;
      *(longlong *)pVVar2 = lVar4;
      *(VHD_SCSI_STATE **)(lVar4 + 8) = pVVar2;
      pVVar5 = *(VHD_SCSI_REQUEST **)(pVVar3 + 0x28);
      *(longlong *)(pVVar3 + 0x28) = 0;
      VhdmpiReceiveRodTokenInformation(pVVar5,(_VHD_OFFLOAD_OP *)(pVVar3 + -0x20));
      VhdmpiUpdateCompletedScsiRequest(param_1,pVVar5,'\x01');
      *(undefined8 *)(pVVar5 + 0x40) = *(undefined8 *)(param_3 + 2);
      *(VHD_SCSI_REQUEST **)(param_3 + 2) = pVVar5 + 0x40;
    }
    while ((pVVar2 = *(VHD_SCSI_STATE **)pVVar1, pVVar2 != pVVar1 &&
           (pVVar3 = pVVar2 + -0x10, 99999999 < (ulonglong)(param_2 - *(longlong *)(pVVar2 + 0x50)))
           )) {
      if ((*(VHD_SCSI_STATE **)(pVVar2 + 8) != pVVar1) ||
         (lVar4 = *(longlong *)pVVar2, *(VHD_SCSI_STATE **)(lVar4 + 8) != pVVar2))
      goto LAB_140027b87;
      *(longlong *)pVVar1 = lVar4;
      *(VHD_SCSI_STATE **)(lVar4 + 8) = pVVar1;
      lVar4 = *(longlong *)pVVar3;
      if ((*(VHD_SCSI_STATE **)(lVar4 + 8) != pVVar3) ||
         (plVar6 = *(longlong **)(pVVar2 + -8), (VHD_SCSI_STATE *)*plVar6 != pVVar3))
      goto LAB_140027b87;
      *plVar6 = lVar4;
      *(longlong **)(lVar4 + 8) = plVar6;
      *(int *)(param_1 + 0x298) = *(int *)(param_1 + 0x298) + -1;
      if (*(longlong *******)local_30 != &local_38) goto LAB_140027b87;
      *(VHD_SCSI_STATE **)(pVVar2 + 8) = local_30;
      *(longlong *******)pVVar2 = &local_38;
      *(VHD_SCSI_STATE **)local_30 = pVVar2;
      local_30 = pVVar2;
    }
  }
  KeReleaseSpinLock(param_1 + 0x50,uVar9);
  while( true ) {
    if ((longlong ******)local_38 == &local_38) {
      return;
    }
    if (((longlong ******)local_38[1] != &local_38) ||
       (pppppplVar7 = (longlong ******)*local_38, pppppplVar7[1] != local_38)) break;
    pppppplVar7[1] = (longlong *****)&local_38;
    pppppplVar10 = (longlong ******)(local_38 + -2);
    local_38 = (longlong *****)pppppplVar7;
    ExFreePoolWithTag(pppppplVar10,0);
  }
LAB_140027b87:
  pcVar8 = (code *)swi(0x29);
  (*pcVar8)(3);
  return;
}


////////// VhdmpCreateControlObject @ 1400b3ac4 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* long __cdecl VhdmpCreateControlObject(unsigned short const * __ptr64,unsigned short const *
   __ptr64,unsigned short const * __ptr64,struct _GUID const * __ptr64,struct _DEVICE_OBJECT *
   __ptr64 * __ptr64) */

long __cdecl
VhdmpCreateControlObject
          (ushort *param_1,ushort *param_2,ushort *param_3,_GUID *param_4,_DEVICE_OBJECT **param_5)

{
  longlong *plVar1;
  longlong *_Dst;
  int iVar2;
  _ACL *p_Var3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong local_res18;
  _DEVICE_OBJECT *local_res20;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_res20 = (_DEVICE_OBJECT *)0x0;
  local_res18 = 0;
  local_38 = 0;
  uStack_30 = 0;
  local_18 = 0;
  uStack_10 = 0;
  local_28 = 0;
  uStack_20 = 0;
  RtlInitUnicodeString(&local_38,L"\\Device\\VHDMP");
  RtlInitUnicodeString(&local_28,L"\\DosDevices\\VHDMP");
  RtlInitUnicodeString
            (&local_18,
             L"D:P(A;;GA;;;SY)(A;;GA;;;BA)(A;;GA;;;AU)(A;;GA;;;S-1-15-3-1024-2268835264-3721307629-241982045-173645152-1490879176-104643441-2915960892-1612460704)"
            );
  uVar4 = VhdmpDriverObject;
  if (WdmlibInitialized == '\0') {
    WdmlibInit();
  }
  uVar5 = 0x198;
  iVar2 = (*PfnIoCreateDeviceSecure)
                    (uVar4,0x198,&local_38,0x53,0x100,0,&local_18,&GUID_VHDMP_CONTROL_OBJECT,
                     &local_res20);
  if (-1 < iVar2) {
    p_Var3 = VhdmpiCreateNonGenericSecurityDescriptorFromSddlString(uVar4,uVar5,&local_res18);
    iVar2 = (int)p_Var3;
    if (-1 < iVar2) {
      iVar2 = VhdmpiSetDeviceSecurity(local_res20,local_res18);
      if (-1 < iVar2) {
        *(uint *)(local_res20 + 0x30) = *(uint *)(local_res20 + 0x30) | 0x10;
        _Dst = *(longlong **)(local_res20 + 0x40);
        memset(_Dst,0,0x198);
        *_Dst = (longlong)local_res20;
        IoDeleteSymbolicLink(&local_28);
        iVar2 = IoCreateSymbolicLink(&local_28,&local_38);
        if (-1 < iVar2) {
          iVar2 = VhdmpiInitializeIoctlQueue((longlong)_Dst);
          if (-1 < iVar2) {
            plVar1 = _Dst + 0x16;
            _Dst[0x17] = (longlong)plVar1;
            *plVar1 = (longlong)plVar1;
            VhdmpiInitializePassiveLock(_Dst + 0x18);
          }
        }
      }
    }
  }
  if (local_res18 != 0) {
    ExFreePoolWithTag(local_res18,0);
  }
  if (iVar2 < 0) {
    if (local_res20 != (_DEVICE_OBJECT *)0x0) {
      VhdmpiDeleteControlDevice(local_res20);
    }
  }
  else {
    *param_5 = local_res20;
  }
  return iVar2;
}


////////// VhdmpiRegisterWithRootEnumerator @ 1400b4468 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl VhdmpiRegisterWithRootEnumerator(struct _VHD_ADAPTER_EXTENSION * __ptr64) */

void __cdecl VhdmpiRegisterWithRootEnumerator(_VHD_ADAPTER_EXTENSION *param_1)

{
  undefined1 auStack_68 [32];
  undefined4 local_48;
  undefined4 local_44;
  _VHD_ADAPTER_EXTENSION *local_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  code *local_20;
  code *local_18;
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_68;
  local_44 = 0;
  local_24 = 0;
  local_48 = 0x38;
  local_38 = 2;
  local_34 = 0xec984aec;
  uStack_30 = 0x47e9a0f9;
  uStack_2c = 0x41711f90;
  uStack_28 = 0x5b34665a;
  local_20 = VhdmpQuerySymbolicLink;
  local_18 = VhdmpNotifySystemEventDismount;
  local_40 = param_1;
  (**(code **)(param_1 + 0x60))(*(undefined8 *)(param_1 + 0x48),&local_48,0);
  return;
}


////////// VhdmpiDriverUnload @ 1400c7980 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* void __cdecl VhdmpiDriverUnload(struct _DRIVER_OBJECT * __ptr64) */

void __cdecl VhdmpiDriverUnload(_DRIVER_OBJECT *param_1)

{
  if (VhdmpiIsoSecurityDescriptor != (void *)0x0) {
    SeDeassignSecurity(&VhdmpiIsoSecurityDescriptor);
  }
  if (VhdmpiVhdSecurityDescriptor != (void *)0x0) {
    SeDeassignSecurity(&VhdmpiVhdSecurityDescriptor);
  }
  VhdmpiCleanupSurfaceRundown();
  VhdmpiTeardownPrefetchEngine();
  if (StorportDriverUnload != (_func_void__DRIVER_OBJECT_ptr *)0x0) {
    (*StorportDriverUnload)(param_1);
  }
  VhdmpiCleanupSrbExtensionWorkQueues();
  VhdmpiShutdownThreadPool();
  VhdmpiFreeGlobalData('\x01');
  RtlFreeUnicodeString(&DAT_14008f330);
  if (VhdmpTraceBuffersInitialized != '\0') {
    ExDeleteLookasideListEx(&VhdmpTraceBuffers);
    VhdmpTraceBuffersInitialized = '\0';
  }
  wil_UninitializeFeatureStaging();
  McGenEventUnregister_EtwUnregister();
  return;
}


////////// VhdmpiCreateHandler @ 1400df834 //////////

uint VhdmpiCreateHandler(_IRP *param_1)

{
  short sVar1;
  longlong lVar2;
  uchar uVar3;
  char cVar4;
  undefined8 uVar5;
  _VHD_HANDLE_CONTEXT *p_Var6;
  char *pcVar7;
  ulonglong uVar8;
  uint uVar9;
  _VHDMP_CREATE_INFORMATION *p_Var10;
  _VHDMP_CREATE_INFORMATION *p_Var11;
  _VHD_HANDLE_CONTEXT *p_Var12;
  _VHD_HANDLE_CONTEXT *p_Var13;
  _UNICODE_STRING *p_Var14;
  ulonglong uVar15;
  uint uVar16;
  _GUID *p_Var17;
  undefined8 *puVar18;
  _VIRTUAL_DISK_EA_BUFFER *p_Var19;
  _VIRTUAL_DISK_EA_BUFFER *p_Var20;
  undefined **ppuVar21;
  _UNICODE_STRING local_res8 [8];
  _VHDMP_CREATE_INFORMATION local_res10 [8];
  uint local_res18 [2];
  int local_res20;
  char *in_stack_ffffffffffffff08;
  undefined4 local_98 [2];
  _VHD_HANDLE_CONTEXT *local_90;
  void *local_88;
  longlong local_80;
  longlong local_78;
  longlong local_70;
  undefined8 local_68;
  short *psStack_60;
  _VIRTUAL_DISK_EA_BUFFER *local_58;
  undefined8 *puStack_50;
  
  lVar2 = *(longlong *)(param_1 + 0xb8);
  p_Var6 = (_VHD_HANDLE_CONTEXT *)0x0;
  local_68 = 0;
  psStack_60 = (short *)0x0;
  local_98[0] = 0;
  local_80 = 0;
  uVar9 = 0x10;
  local_78 = *(longlong *)(lVar2 + 8);
  local_70 = *(longlong *)(lVar2 + 0x30);
  local_58 = (_VIRTUAL_DISK_EA_BUFFER *)0x0;
  puStack_50 = (undefined8 *)0x0;
  local_res10[0] = (_VHDMP_CREATE_INFORMATION)0x0;
  local_res8[0] = (_UNICODE_STRING)0x0;
  local_90 = (_VHD_HANDLE_CONTEXT *)0x0;
  pcVar7 = (char *)param_1;
  if (5 < DAT_140088708) {
    pcVar7 = (char *)&DAT_140088708;
    cVar4 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar4 != '\0') {
      in_stack_ffffffffffffff08 = "VhdmpiCreateHandler: enter with file object %p";
      pcVar7 = "VhdmpiCreateHandler";
      TraceEvents("VhdmpiCreateHandler",0xdcd,5,uVar9,
                  "VhdmpiCreateHandler: enter with file object %p");
    }
  }
  if ((Microsoft_Windows_VHDMPEnableBits & 1) != 0) {
    McTemplateK0p_EtwWriteTransfer(pcVar7,&VirtualDiskHandleCreateBegin);
  }
  p_Var14 = local_res8;
  p_Var10 = (_VHDMP_CREATE_INFORMATION *)&local_58;
  local_res18[0] = VhdmpiValidateCreateRequest(param_1,p_Var10,(uchar *)p_Var14);
  p_Var20 = local_58;
  p_Var17 = (_GUID *)(ulonglong)local_res18[0];
  p_Var12 = (_VHD_HANDLE_CONTEXT *)0x0;
  p_Var13 = (_VHD_HANDLE_CONTEXT *)0x0;
  p_Var19 = (_VIRTUAL_DISK_EA_BUFFER *)0x0;
  if (((int)local_res18[0] < 0) || (local_res8[0] != (_UNICODE_STRING)0x0)) {
LAB_1400df9ba:
    p_Var6 = p_Var13;
    p_Var20 = p_Var19;
    if ((int)p_Var17 < 0) goto LAB_1400dfadc;
  }
  else {
    p_Var10 = (_VHDMP_CREATE_INFORMATION *)0x0;
    local_res20 = VhdmpiGetDriveType((int *)(local_58 + 0x10),(ushort *)0x0);
    p_Var12 = p_Var6;
    if (local_res20 != 0) {
      p_Var13 = p_Var6;
      p_Var19 = p_Var20;
      if (local_res20 == 1) {
        ppuVar21 = &Vhd1Parser;
LAB_1400df914:
        local_88 = VhdmpiVhdSecurityDescriptor;
      }
      else {
        if (local_res20 == 2) {
LAB_1400df90d:
          ppuVar21 = &Vhd2Parser;
          goto LAB_1400df914;
        }
        if (local_res20 != 3) {
          ppuVar21 = (undefined **)p_Var6;
          if (local_res20 != 4) goto LAB_1400df914;
          goto LAB_1400df90d;
        }
        ppuVar21 = &IsoParser;
        local_res18[0] = VhdmpiValidateIsoFlags(p_Var20);
        p_Var17 = (_GUID *)(ulonglong)local_res18[0];
        if ((int)local_res18[0] < 0) goto LAB_1400df9ba;
        local_88 = VhdmpiIsoSecurityDescriptor;
      }
      if ((*(byte *)(lVar2 + 2) & 1) == 0) {
        local_res8[0] = *(_UNICODE_STRING *)(param_1 + 0x40);
      }
      else {
        local_res8[0] = (_UNICODE_STRING)0x1;
      }
      uVar5 = IoGetFileObjectGenericMapping();
      p_Var10 = (_VHDMP_CREATE_INFORMATION *)(*(longlong *)(local_78 + 8) + 0x20);
      p_Var14 = (_UNICODE_STRING *)0x0;
      local_res8[0] =
           (_UNICODE_STRING)
           SeAccessCheck(local_88,p_Var10,0,*(undefined4 *)(local_78 + 0x10),
                         (ulonglong)in_stack_ffffffffffffff08 & 0xffffffff00000000,&local_80,uVar5,
                         local_res8[0],local_98,local_res18);
      if (local_80 != 0) {
        SeFreePrivileges();
      }
      p_Var17 = (_GUID *)(ulonglong)local_res18[0];
      if ((local_res8[0] == (_UNICODE_STRING)0x0) || ((int)local_res18[0] < 0)) {
        if (2 < DAT_140088708) {
          p_Var11 = (_VHDMP_CREATE_INFORMATION *)0x10;
          cVar4 = _tlgKeywordOn(0x140088708,0x10);
          p_Var10 = p_Var11;
          if (cVar4 != '\0') {
            p_Var10 = (_VHDMP_CREATE_INFORMATION *)0xe25;
            p_Var14 = (_UNICODE_STRING *)0x2;
            TraceEvents("VhdmpiCreateHandler",0xe25,2,(uint)p_Var11,
                        "VhdmpiCreateHandler: Access not granted.");
            p_Var17 = (_GUID *)(ulonglong)local_res18[0];
          }
        }
      }
      else {
        p_Var10 = local_res10;
        local_res18[0] = VhdmpiCheckForSharedVhd(param_1,(uchar *)p_Var10);
        p_Var17 = (_GUID *)(ulonglong)local_res18[0];
        if (-1 < (int)local_res18[0]) {
          if (((*(byte *)(lVar2 + 2) & 1) != 0) || (param_1[0x40] == (_IRP)0x1)) {
            p_Var12 = (_VHD_HANDLE_CONTEXT *)&DAT_00000001;
          }
          uVar8 = *(ulonglong *)(local_70 + 0x58);
          psStack_60 = *(short **)(local_70 + 0x60);
          local_68 = uVar8;
          if (*psStack_60 == 0x5c) {
            psStack_60 = psStack_60 + 1;
            local_68._0_2_ = (ushort)uVar8;
            sVar1 = (ushort)local_68 - 2;
            local_68._2_2_ = (short)(uVar8 >> 0x10);
            local_68._2_2_ = local_68._2_2_ + -2;
            local_68._4_4_ = (undefined4)(uVar8 >> 0x20);
            local_68._0_4_ = CONCAT22(local_68._2_2_,sVar1);
          }
          p_Var10 = (_VHDMP_CREATE_INFORMATION *)&local_90;
          VhdmpiDuplicateUnicodeStringToString((ushort *)&local_68,(undefined8 *)p_Var10);
          uVar3 = VhdmpiIsEmptyPathToken((_UNICODE_STRING *)&local_68);
          if (uVar3 != '\0') {
            if (*(int *)(p_Var20 + 0x10) != 1) {
              if (2 < DAT_140088708) {
                p_Var11 = (_VHDMP_CREATE_INFORMATION *)0x10;
                cVar4 = _tlgKeywordOn(0x140088708,0x10);
                p_Var10 = p_Var11;
                if (cVar4 != '\0') {
                  p_Var10 = (_VHDMP_CREATE_INFORMATION *)0xe54;
                  p_Var14 = (_UNICODE_STRING *)0x2;
                  TraceEvents("VhdmpiCreateHandler",0xe54,2,(uint)p_Var11,
                              "VhdmpiCreateHandler: File object in IRP indicates empty token, but is not for a DVD device."
                             );
                }
              }
              p_Var17 = (_GUID *)0xc000000d;
              p_Var12 = local_90;
              goto LAB_1400dfad4;
            }
            local_68 = local_68 & 0xffffffffffff0000;
          }
          p_Var10 = (_VHDMP_CREATE_INFORMATION *)0x1c0;
          p_Var14 = (_UNICODE_STRING *)0x63444856;
          p_Var6 = (_VHD_HANDLE_CONTEXT *)ExAllocatePool2(0x48);
          if (p_Var6 == (_VHD_HANDLE_CONTEXT *)0x0) {
            if (2 < DAT_140088708) {
              p_Var11 = (_VHDMP_CREATE_INFORMATION *)&DAT_00000001;
              cVar4 = _tlgKeywordOn(0x140088708,1);
              p_Var10 = p_Var11;
              if (cVar4 != '\0') {
                p_Var10 = (_VHDMP_CREATE_INFORMATION *)0xe6f;
                p_Var14 = (_UNICODE_STRING *)0x2;
                TraceEvents("VhdmpiCreateHandler",0xe6f,2,(uint)p_Var11,
                            "Failed to allocate handle context");
              }
            }
            p_Var17 = (_GUID *)0xc000009a;
            p_Var12 = local_90;
            goto LAB_1400dfad4;
          }
          p_Var10 = (_VHDMP_CREATE_INFORMATION *)&local_68;
          p_Var14 = (_UNICODE_STRING *)p_Var20;
          local_res18[0] =
               VhdmpiInitializeHandleContext
                         (p_Var6,(_UNICODE_STRING *)p_Var10,p_Var20,(uchar)local_res10[0],
                          (uchar)p_Var12,puStack_50,
                          (_SECURITY_SUBJECT_CONTEXT *)(*(longlong *)(local_78 + 8) + 0x20));
          p_Var17 = (_GUID *)(ulonglong)local_res18[0];
          p_Var12 = local_90;
          p_Var13 = p_Var6;
          if (-1 < (int)local_res18[0]) {
            if (local_res20 == 4) {
              p_Var10 = (_VHDMP_CREATE_INFORMATION *)&local_68;
              local_res18[0] = VhdmpiCreateOrShareVhdSet(p_Var6,(_UNICODE_STRING *)p_Var10);
              p_Var17 = (_GUID *)(ulonglong)local_res18[0];
              p_Var12 = local_90;
              if (-1 < (int)local_res18[0]) goto LAB_1400dfdc2;
            }
            else {
              p_Var14 = (_UNICODE_STRING *)&local_68;
              p_Var10 = (_VHDMP_CREATE_INFORMATION *)p_Var6;
              local_res18[0] =
                   VhdmpiCreateOrShareVirtualDisk((_BACKING_STORE_PARSER *)ppuVar21,p_Var6,p_Var14);
              p_Var17 = (_GUID *)(ulonglong)local_res18[0];
              if (-1 < (int)local_res18[0]) {
LAB_1400dfdc2:
                p_Var12 = local_90;
                uVar9 = 0;
                *(_VHD_HANDLE_CONTEXT **)(local_70 + 0x20) = p_Var6;
                if ((Microsoft_Windows_VHDMPEnableBits & 1) != 0) {
                  puVar18 = &VhdmpZeroGuid;
                  if (puStack_50 != (undefined8 *)0x0) {
                    puVar18 = puStack_50;
                  }
                  p_Var6 = (_VHD_HANDLE_CONTEXT *)L"";
                  if (local_90 != (_VHD_HANDLE_CONTEXT *)0x0) {
                    p_Var6 = local_90;
                  }
                  McTemplateK0qzjqqqqqttppp_EtwWriteTransfer
                            ((ulonglong)*(uint *)(p_Var20 + 0x38),&VirtualDiskHandleCreateSuccess,
                             (ulonglong)*(uint *)(p_Var20 + 0x2c),0,(wchar_t *)p_Var6,puVar18);
                }
                local_res18[0] = 0;
                goto LAB_1400df9d5;
              }
              p_Var12 = local_90;
              if (2 < DAT_140088708) {
                p_Var10 = (_VHDMP_CREATE_INFORMATION *)0x10;
                cVar4 = _tlgKeywordOn(0x140088708,0x10);
                p_Var12 = local_90;
                if (cVar4 != '\0') {
                  p_Var14 = (_UNICODE_STRING *)0x2;
                  p_Var11 = (_VHDMP_CREATE_INFORMATION *)0xe90;
                  TraceEvents("VhdmpiCreateHandler",0xe90,2,(uint)p_Var10,
                              "VhdmpiCreateHandler: unable to open backing store (0x%08x)");
                  p_Var17 = (_GUID *)(ulonglong)local_res18[0];
                  p_Var10 = p_Var11;
                  p_Var12 = local_90;
                }
              }
            }
          }
        }
      }
      goto LAB_1400df9ba;
    }
    if (2 < DAT_140088708) {
      p_Var11 = (_VHDMP_CREATE_INFORMATION *)0x10;
      cVar4 = _tlgKeywordOn(0x140088708,0x10);
      p_Var10 = p_Var11;
      if (cVar4 != '\0') {
        p_Var10 = (_VHDMP_CREATE_INFORMATION *)0xde0;
        p_Var14 = (_UNICODE_STRING *)0x2;
        TraceEvents("VhdmpiCreateHandler",0xde0,2,(uint)p_Var11,
                    "VhdmpiCreateHandler: invalid EA device or vendor id");
      }
    }
    p_Var17 = (_GUID *)0xc000000d;
LAB_1400dfad4:
    local_res18[0] = (uint)p_Var17;
LAB_1400dfadc:
    *(undefined8 *)(param_1 + 0x38) = 0;
    if (2 < DAT_140088708) {
      p_Var11 = (_VHDMP_CREATE_INFORMATION *)0x10;
      cVar4 = _tlgKeywordOn(0x140088708,0x10);
      p_Var10 = p_Var11;
      if (cVar4 != '\0') {
        p_Var14 = (_UNICODE_STRING *)0x2;
        p_Var10 = (_VHDMP_CREATE_INFORMATION *)0xecf;
        TraceEvents("VhdmpiCreateHandler",0xecf,2,(uint)p_Var11,
                    "VhdmpiCreateHandler: VHD open attempt failed (0x%08x)");
        p_Var17 = (_GUID *)(ulonglong)local_res18[0];
      }
    }
  }
  if (p_Var6 != (_VHD_HANDLE_CONTEXT *)0x0) {
    if (*(longlong *)(p_Var6 + 0x38) != 0) {
      VhdmpiDetachHandleFromVirtualDisk(p_Var6,p_Var10,p_Var14,p_Var17);
    }
    if (*(longlong *)(p_Var6 + 0x130) != 0) {
      VhdmpiReleaseVhdSetFileRef((longlong)p_Var6);
    }
    VhdmpiCleanupSecurityContext();
    ExFreePoolWithTag(p_Var6,0x63444856);
    p_Var17 = (_GUID *)(ulonglong)local_res18[0];
  }
  uVar9 = (uint)p_Var17;
  if (((int)uVar9 < 0) && ((Microsoft_Windows_VHDMPEnableBits & 2) != 0)) {
    if (p_Var20 == (_VIRTUAL_DISK_EA_BUFFER *)0x0) {
      uVar15 = 0;
      uVar8 = 0;
    }
    else {
      uVar15 = (ulonglong)*(uint *)(p_Var20 + 0x30);
      uVar8 = (ulonglong)*(uint *)(p_Var20 + 0x28);
    }
    puVar18 = &VhdmpZeroGuid;
    if (puStack_50 != (undefined8 *)0x0) {
      puVar18 = puStack_50;
    }
    p_Var6 = (_VHD_HANDLE_CONTEXT *)L"";
    if (p_Var12 != (_VHD_HANDLE_CONTEXT *)0x0) {
      p_Var6 = p_Var12;
    }
    McTemplateK0qzjqqqqqttppp_EtwWriteTransfer
              (uVar8,&VirtualDiskHandleCreateError,uVar15,uVar9,(wchar_t *)p_Var6,puVar18);
    uVar9 = local_res18[0];
  }
LAB_1400df9d5:
  if (p_Var12 != (_VHD_HANDLE_CONTEXT *)0x0) {
    ExFreePoolWithTag(p_Var12,0x7a444856);
    uVar9 = local_res18[0];
  }
  *(uint *)(param_1 + 0x30) = uVar9;
  IofCompleteRequest(param_1,0);
  uVar9 = local_res18[0];
  if (((int)local_res18[0] < 0) && (2 < DAT_140088708)) {
    uVar16 = 0x80000;
    cVar4 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar4 != '\0') {
      TraceEvents("VhdmpiCreateHandler",0xefd,2,uVar16,"Return with status 0x%08X");
    }
  }
  return uVar9;
}


////////// VhdmpiRawIoHandler @ 1400ea34c //////////

/* long __cdecl VhdmpiRawIoHandler(struct _VHD_HANDLE_CONTEXT * __ptr64,struct _IRP * __ptr64) */

long __cdecl VhdmpiRawIoHandler(_VHD_HANDLE_CONTEXT *param_1,_IRP *param_2)

{
  char cVar1;
  char *pcVar2;
  long lVar3;
  _VHD_SURFACE *p_Var4;
  ulonglong uVar5;
  _MDL *p_Var6;
  ulong uVar7;
  _UPPER_IO_TYPE _Var8;
  uchar uVar9;
  
  p_Var4 = (_VHD_SURFACE *)VhdmpiAddHiddenSurfaceAndHandleContextRundownRefs((longlong)param_1);
  if (p_Var4 == (_VHD_SURFACE *)0x0) {
    lVar3 = -0x3ffffe7c;
    goto LAB_1400ea42c;
  }
  pcVar2 = *(char **)(param_2 + 0xb8);
  cVar1 = *pcVar2;
  if (cVar1 == '\x03') {
    _Var8 = 2;
  }
  else if (cVar1 == '\x04') {
    _Var8 = 1;
  }
  else {
    _Var8 = 3;
  }
  if ((byte)(cVar1 - 3U) < 2) {
    uVar5 = *(ulonglong *)(pcVar2 + 0x18);
    uVar7 = *(ulong *)(pcVar2 + 8);
    if (uVar7 == 0) {
      lVar3 = 0;
    }
    else {
      p_Var6 = *(_MDL **)(param_2 + 8);
      if (p_Var6 != (_MDL *)0x0) goto LAB_1400ea3bc;
      lVar3 = -0x3ffffff3;
    }
  }
  else {
    uVar5 = 0;
    uVar7 = 0;
    p_Var6 = (_MDL *)0x0;
LAB_1400ea3bc:
    uVar9 = '\0';
    if (((param_1[0x118] != (_VHD_HANDLE_CONTEXT)0x0) && (cVar1 == '\x04')) &&
       ((uVar5 >> 0x3e & 1) != 0)) {
      uVar9 = '\x01';
      uVar5 = uVar5 & 0x3fffffffffffffff;
    }
    lVar3 = VhdmpiIssueRawIoForIrp(param_1,p_Var4,param_2,_Var8,uVar5,uVar7,p_Var6,uVar9);
    if (lVar3 == 0x103) {
      return 0x103;
    }
  }
  ExReleaseRundownProtection(param_1 + 0x110);
  VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)p_Var4,'\0');
LAB_1400ea42c:
  if (param_2 != (_IRP *)0x0) {
    *(long *)(param_2 + 0x30) = lVar3;
    IofCompleteRequest(param_2,0);
  }
  return lVar3;
}


////////// VhdmpiRootControlObjectDeviceControlHandlerKernelMode @ 14004863c //////////

/* long __cdecl VhdmpiRootControlObjectDeviceControlHandlerKernelMode(struct _IRP * __ptr64) */

long __cdecl VhdmpiRootControlObjectDeviceControlHandlerKernelMode(_IRP *param_1)

{
  char cVar1;
  long lVar2;
  uint uVar3;
  
  if (5 < DAT_140088708) {
    uVar3 = 4;
    cVar1 = _tlgKeywordOn(0x140088708,4);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpiRootControlObjectDeviceControlHandlerKernelMode",0xfda,uVar3 + 1,uVar3,
                  "VhdmpiRootControlObjectDeviceControlHandlerKernelMode: IOCTL was not in kernel mode. Looking for user mode IOCTLs..."
                 );
    }
  }
  lVar2 = VhdmpiRootControlObjectDeviceControlHandlerUserMode(param_1);
  return lVar2;
}


////////// VhdmpiRootControlObjectDeviceControlHandlerUserMode @ 1400486a0 //////////

/* long __cdecl VhdmpiRootControlObjectDeviceControlHandlerUserMode(struct _IRP * __ptr64) */

long __cdecl VhdmpiRootControlObjectDeviceControlHandlerUserMode(_IRP *param_1)

{
  char cVar1;
  long lVar2;
  uint uVar3;
  
  if (*(int *)(*(longlong *)(param_1 + 0xb8) + 0x18) == 0x2d19dc) {
    lVar2 = VhdmpiQueryAttachedVirtualDisks(param_1);
    if ((lVar2 < 0) && (2 < DAT_140088708)) {
      uVar3 = 4;
      cVar1 = _tlgKeywordOn(0x140088708,4);
      if (cVar1 != '\0') {
        TraceEvents("VhdmpiRootControlObjectDeviceControlHandlerUserMode",0xffe,uVar3 - 2,uVar3,
                    "VhdmpiRootControlObjectDeviceControlHandlerUserMode: query attached loopback disks request failed (0x%08x)"
                   );
      }
    }
    if (lVar2 == 0x103) goto LAB_140048777;
  }
  else {
    *(undefined8 *)(param_1 + 0x38) = 0;
    lVar2 = -0x3fffff45;
    if (2 < DAT_140088708) {
      uVar3 = 4;
      cVar1 = _tlgKeywordOn(0x140088708,4);
      if (cVar1 != '\0') {
        TraceEvents("VhdmpiRootControlObjectDeviceControlHandlerUserMode",0x100a,uVar3 - 2,uVar3,
                    "VhdmpiRootControlObjectDeviceControlHandlerUserMode: unknown IOCTL request failed (0x%08x)"
                   );
      }
    }
  }
  *(long *)(param_1 + 0x30) = lVar2;
LAB_140048777:
  IofCompleteRequest(param_1,0);
  return lVar2;
}


////////// VhdmpiIsoControlObjectDeviceControlHandler @ 14004706c //////////

/* long __cdecl VhdmpiIsoControlObjectDeviceControlHandler(struct _VHD_HANDLE_CONTEXT *
   __ptr64,struct _IRP * __ptr64) */

long __cdecl VhdmpiIsoControlObjectDeviceControlHandler(_VHD_HANDLE_CONTEXT *param_1,_IRP *param_2)

{
  uint uVar1;
  char cVar2;
  long lVar3;
  char *pcVar4;
  undefined8 uVar5;
  __uint64 _Var6;
  
  uVar1 = *(uint *)(*(longlong *)(param_2 + 0xb8) + 0x18);
  if (uVar1 < 0x2d19e1) {
    if (uVar1 == 0x2d19e0) goto LAB_1400472bc;
    if (uVar1 != 0x41018) {
      if (uVar1 == 0x2d191c) {
        lVar3 = VhdmpiSurfaceVirtualDisk(param_1,param_2);
        if (-1 < lVar3) goto LAB_14004730f;
        if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
        goto LAB_140047317;
        _Var6 = 0x1277;
        pcVar4 = "VhdmpiIsoControlObjectDeviceControlHandler: surface request failed (0x%08x)";
      }
      else if (uVar1 == 0x2d1920) {
        lVar3 = VhdmpiUnsurfaceVirtualDisk(param_1,param_2,0);
        if (-1 < lVar3) goto LAB_14004730f;
        if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
        goto LAB_140047317;
        _Var6 = 0x1285;
        pcVar4 = "VhdmpiIsoControlObjectDeviceControlHandler: unsurface request failed (0x%08x)";
      }
      else if (uVar1 == 0x2d1934) {
        lVar3 = VhdmpiQueryVirtualDiskName(param_1,param_2);
        if (-1 < lVar3) goto LAB_14004730f;
        if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
        goto LAB_140047317;
        _Var6 = 0x12a1;
        pcVar4 = 
        "VhdmpiIsoControlObjectDeviceControlHandler: query virtual disk name request failed (0x%08x)"
        ;
      }
      else {
        if (uVar1 != 0x2d1940) goto LAB_140047250;
        lVar3 = VhdmpiGetMetaInformation(param_1,param_2);
        if (-1 < lVar3) goto LAB_14004730f;
        if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
        goto LAB_140047317;
        _Var6 = 0x1293;
        pcVar4 = 
        "VhdmpiIsoControlObjectDeviceControlHandler: query virtual disk metadata request failed (0x%08x)"
        ;
      }
LAB_140047285:
      TraceEvents("VhdmpiIsoControlObjectDeviceControlHandler",_Var6,2,4,pcVar4);
      goto LAB_140047317;
    }
    uVar5 = VhdmpiGetInternalScsiAddress((longlong)param_1,(longlong)param_2);
    lVar3 = (long)uVar5;
    if (lVar3 < 0) {
      if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
      goto LAB_140047317;
      _Var6 = 0x12af;
      pcVar4 = 
      "VhdmpiIsoControlObjectDeviceControlHandler: SCSI get address request failed (0x%08x)";
      goto LAB_140047285;
    }
  }
  else {
    if (uVar1 != 0x2d19e4) {
      if (uVar1 == 0x2d1a08) {
        lVar3 = VhdmpiProcessRawScsiCommand(param_1,param_2);
      }
      else if (uVar1 == 0x2d1a14) {
        lVar3 = VhdmpiSetVirtualDiskQoSPolicy((longlong)param_1,(longlong)param_2,(void **)0x0);
      }
      else {
        if (uVar1 != 0x2d1a18) {
LAB_140047250:
          lVar3 = -0x3fffff45;
          if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
          goto LAB_140047317;
          _Var6 = 0x12db;
          pcVar4 = 
          "VhdmpiIsoControlObjectDeviceControlHandler: unknown ioctl request failed (0x%08x)";
          goto LAB_140047285;
        }
        lVar3 = VhdmpiGetVirtualDiskQoSStatus(param_1,param_2);
      }
      goto LAB_14004730f;
    }
LAB_1400472bc:
    lVar3 = VhdmpiStartVirtualDiskAsyncOp(param_1,param_2);
    if (((lVar3 < 0) && (2 < DAT_140088708)) &&
       (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 != '\0')) {
      TraceEvents("VhdmpiIsoControlObjectDeviceControlHandler",0x12be,2,4,
                  "VhdmpiIsoControlObjectDeviceControlHandler: insert/eject meta operation request failed (0x%08x)"
                 );
    }
  }
LAB_14004730f:
  if (lVar3 == 0x103) {
    return 0x103;
  }
LAB_140047317:
  *(long *)(param_2 + 0x30) = lVar3;
  IofCompleteRequest(param_2,0);
  return lVar3;
}


////////// VhdmpiPnpHandler @ 1400b4fc4 //////////

void VhdmpiPnpHandler(_DEVICE_OBJECT *param_1,_IRP *param_2)

{
  if (**(int **)(param_1 + 0x40) == 0x41445452) {
    VhdmpiAdapterPnp(param_1,param_2);
  }
  else {
    VhdmpiUnitPnp(param_1,param_2);
  }
  return;
}


////////// VhdmpiCleanupHandler @ 1400e3158 //////////

/* long __cdecl VhdmpiCleanupHandler(struct _IRP * __ptr64) */

long __cdecl VhdmpiCleanupHandler(_IRP *param_1)

{
  _VHD_SURFACE *p_Var1;
  longlong lVar2;
  _VHD_SURFACE *p_Var3;
  code *pcVar4;
  char cVar5;
  _VHD_HANDLE_CONTEXT *p_Var6;
  _IRP *p_Var7;
  _VHD_SURFACE *in_RDX;
  undefined1 *puVar8;
  ulonglong in_R8;
  _GUID *in_R9;
  undefined1 auStackY_38 [8];
  undefined1 auStackY_30 [24];
  
  puVar8 = auStackY_38;
  p_Var7 = param_1;
  p_Var6 = (_VHD_HANDLE_CONTEXT *)VhdmpiGetHandleContextFromIrp((longlong)param_1);
  if (p_Var6 == (_VHD_HANDLE_CONTEXT *)0x0) {
    VhdmpiDecrementDriverUserCount();
  }
  else {
    if ((Microsoft_Windows_VHDMPEnableBits & 1) != 0) {
      in_RDX = (_VHD_SURFACE *)&VirtualDiskHandleCloseBegin;
      McTemplateK0pp_EtwWriteTransfer(p_Var7,&VirtualDiskHandleCloseBegin);
    }
    if (5 < DAT_140088708) {
      in_RDX = (_VHD_SURFACE *)0x10;
      cVar5 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar5 != '\0') {
        in_RDX = (_VHD_SURFACE *)0xf31;
        in_R9 = (_GUID *)0x10;
        in_R8 = 5;
        TraceEvents("VhdmpiCleanupHandler",0xf31,5,0x10,
                    "VhdmpiCleanupHandler: enter... VirtualDisk %p");
      }
    }
    VhdmpiDisableCachedRundowns((longlong)p_Var6);
    VhdmpiCancelAllQueuedIoctlsOnHandle((longlong)p_Var6);
    ExWaitForRundownProtectionRelease(p_Var6 + 0x108);
    puVar8 = auStackY_38;
    if (*(longlong *)(p_Var6 + 0x38) != 0) {
      VhdmpiAcquirePassiveLock(*(longlong *)(p_Var6 + 0x38) + 0xb8);
      p_Var3 = *(_VHD_SURFACE **)(p_Var6 + 0x50);
      puVar8 = auStackY_38;
      if (p_Var3 != (_VHD_SURFACE *)0x0) {
        LOCK();
        p_Var1 = p_Var3 + 0x48;
        lVar2 = *(longlong *)p_Var1;
        *(longlong *)p_Var1 = *(longlong *)p_Var1 + 1;
        UNLOCK();
        puVar8 = auStackY_38;
        if (lVar2 + 1 < 2) {
          pcVar4 = (code *)swi(0x29);
          (*pcVar4)(0xe);
          puVar8 = auStackY_30;
        }
      }
      lVar2 = *(longlong *)(p_Var6 + 0x38);
      *(undefined8 *)(puVar8 + -8) = 0x1400e32dd;
      VhdmpiReleasePassiveLock(lVar2 + 0xb8);
      if (p_Var3 != (_VHD_SURFACE *)0x0) {
        *(undefined8 *)(puVar8 + -8) = 0x1400e32f1;
        in_RDX = p_Var3;
        VhdmpiRemoveSurfaceOwnershipFromHandle((longlong)p_Var6,p_Var3,in_R8);
        *(undefined8 *)(puVar8 + -8) = 0x1400e32f9;
        VhdmpiReleaseSurface((longlong)p_Var3);
      }
    }
    *(undefined8 *)(puVar8 + -8) = 0x1400e31e0;
    KeFlushQueuedDpcs();
    if (*(longlong *)(p_Var6 + 0x38) != 0) {
      *(undefined8 *)(puVar8 + -8) = 0x1400e3306;
      VhdmpiDetachHandleFromVirtualDisk(p_Var6,in_RDX,in_R8,in_R9);
    }
    if (*(longlong *)(p_Var6 + 0x130) != 0) {
      *(undefined8 *)(puVar8 + -8) = 0x1400e3313;
      VhdmpiReleaseVhdSetFileRef((longlong)p_Var6);
    }
    p_Var6 = p_Var6 + 0x10;
    *(undefined8 *)(puVar8 + -8) = 0x1400e3207;
    VhdmpiCleanupSecurityContext();
    if ((Microsoft_Windows_VHDMPEnableBits & 8) != 0) {
      *(undefined8 *)(puVar8 + -8) = 0x1400e3324;
      McTemplateK0pp_EtwWriteTransfer(p_Var6,&VirtualDiskHandleClose);
    }
  }
  if (5 < DAT_140088708) {
    *(undefined8 *)(puVar8 + -8) = 0x1400e3338;
    cVar5 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar5 != '\0') {
      *(undefined8 *)(puVar8 + 0x28) = 0;
      *(char **)(puVar8 + 0x20) = "VhdmpiCleanupHandler: leaving... (0x%x)";
      *(undefined8 *)(puVar8 + -8) = 0x1400e336c;
      TraceEvents("VhdmpiCleanupHandler",0xf7a,5,0x10,*(char **)(puVar8 + 0x20));
    }
  }
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(puVar8 + -8) = 0x1400e3231;
  IofCompleteRequest(param_1,0);
  return 0;
}


////////// VhdmpiIoPerfTimerHandler @ 140002850 //////////

longlong * VhdmpiIoPerfTimerHandler(void)

{
  uint uVar1;
  char cVar2;
  longlong *plVar3;
  
  plVar3 = VhdmpControlExtension + 0x16;
  if ((longlong *)*plVar3 != plVar3) {
    plVar3 = (longlong *)0x0;
    LOCK();
    uVar1 = *(uint *)(VhdmpControlExtension + 0x31);
    if (uVar1 == 0) {
      *(uint *)(VhdmpControlExtension + 0x31) = 1;
    }
    else {
      plVar3 = (longlong *)(ulonglong)uVar1;
    }
    UNLOCK();
    if (uVar1 == 0) {
      cVar2 = ExAcquireRundownProtection();
      plVar3 = VhdmpControlExtension;
      if (cVar2 == '\0') {
        *(undefined4 *)(VhdmpControlExtension + 0x31) = 0;
      }
      else {
        plVar3 = (longlong *)VhdmpiTriggerWorkItem(0,(longlong)(VhdmpControlExtension + 0x2c));
      }
    }
  }
  return plVar3;
}


////////// VhdmpiCheckpointDiskWorker @ 1400e1b40 //////////

/* void __cdecl VhdmpiCheckpointDiskWorker(struct _VHD_THREAD_POOL_WORK_ITEM * __ptr64) */

void __cdecl VhdmpiCheckpointDiskWorker(_VHD_THREAD_POOL_WORK_ITEM *param_1)

{
  longlong lVar1;
  undefined8 uVar2;
  _VHD_VIRTUAL_DISK *p_Var3;
  _VHD_VIRTUAL_DISK *p_Var4;
  
  VhdmpiAcquirePassiveLock(VhdmpControlExtension + 0xc0);
  if (*(longlong **)(VhdmpControlExtension + 0xb0) != (longlong *)(VhdmpControlExtension + 0xb0)) {
    uVar2 = IoPerfPrepareToSendData();
    if ((char)uVar2 != '\0') {
      p_Var3 = (_VHD_VIRTUAL_DISK *)(VhdmpControlExtension + 0xb0);
      for (p_Var4 = *(_VHD_VIRTUAL_DISK **)p_Var3; p_Var4 != p_Var3;
          p_Var4 = *(_VHD_VIRTUAL_DISK **)p_Var4) {
        VhdmpIoPerfSendDiskData(p_Var4);
        p_Var3 = (_VHD_VIRTUAL_DISK *)(VhdmpControlExtension + 0xb0);
      }
      IoPerfCleanupPeriodicData();
    }
  }
  VhdmpiReleasePassiveLock(VhdmpControlExtension + 0xc0);
  lVar1 = VhdmpControlExtension;
  *(undefined4 *)(VhdmpControlExtension + 0x188) = 0;
  ExReleaseRundownProtection(lVar1 + 400);
  return;
}


////////// VhdmpNotifySystemEventDismount @ 1400a56a0 //////////

int VhdmpNotifySystemEventDismount(undefined8 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  if (5 < DAT_140088708) {
    uVar3 = 0x40;
    cVar1 = _tlgKeywordOn(0x140088708,0x40);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpNotifySystemEventDismount",0x92c,uVar3 - 0x3b,uVar3,
                  "VhdmpiNotifySystemEventDismount: enter...");
    }
  }
  if (param_2 == 1) {
    iVar2 = DependentFSDismountForSystemEvent();
    if (-1 < iVar2) {
      return iVar2;
    }
    if (DAT_140088708 < 3) {
      return iVar2;
    }
    cVar1 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpNotifySystemEventDismount",0x931,2,0x80000,"Cleanup with status 0x%08X");
    }
  }
  else {
    iVar2 = -0x3ffffff3;
    if (DAT_140088708 < 3) {
      return -0x3ffffff3;
    }
    cVar1 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpNotifySystemEventDismount",0x92e,2,0x80000,
                  "Cleanup [Status = ((NTSTATUS)0xC000000DL)]");
    }
  }
  if ((2 < DAT_140088708) && (cVar1 = _tlgKeywordOn(0x140088708,0x80000), cVar1 != '\0')) {
    TraceEvents("VhdmpNotifySystemEventDismount",0x935,2,0x80000,"Return with status 0x%08X");
  }
  return iVar2;
}


////////// VhdmpiNonPnpRead @ 14004b134 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong VhdmpiNonPnpRead(longlong param_1,longlong param_2)

{
  longlong lVar1;
  char cVar2;
  uint uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined1 auStackY_a8 [32];
  undefined8 in_stack_ffffffffffffff90;
  undefined8 local_58;
  ulonglong local_50;
  longlong local_48;
  undefined8 uStack_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStackY_a8;
  cVar2 = ExAcquireRundownProtection(param_1 + 0x158U);
  uVar6 = -(ulonglong)(cVar2 != '\0') & param_1 + 0x158U;
  if (uVar6 == 0) {
    if (2 < DAT_140088708) {
      uVar3 = 0x80000;
      cVar2 = _tlgKeywordOn(0x140088708,0x80000);
      if (cVar2 != '\0') {
        TraceEvents("VhdmpiNonPnpRead",0x3b4,2,uVar3,"Return with status 0x%08X");
      }
    }
    uVar4 = 0xc00000c0;
  }
  else {
    lVar1 = *(longlong *)(param_2 + 0xb8);
    local_58 = 0;
    local_50 = 0;
    uVar5 = VhdmpiNonPnpTranslateRange
                      (param_1,*(ulonglong *)(lVar1 + 0x18),(ulonglong)*(uint *)(lVar1 + 8),
                       &local_58,&local_50);
    uVar4 = uVar5 & 0xffffffff;
    if ((int)uVar5 < 0) {
      if (2 < DAT_140088708) {
        uVar3 = 0x80000;
        cVar2 = _tlgKeywordOn(0x140088708,0x80000);
        if (cVar2 != '\0') {
          TraceEvents("VhdmpiNonPnpRead",0x3c0,2,uVar3,
                      "Return with status 0x%08X [VhdmpiNonPnpTranslateRange( Device, Parameters.ByteOffset.QuadPart, Parameters.Length, &Lba, &SectorCount64)]"
                     );
        }
      }
    }
    else {
      local_48 = (ulonglong)
                 CONCAT51(CONCAT41(CONCAT31(CONCAT21(CONCAT11(local_58._2_1_,local_58._3_1_),
                                                     local_58._4_1_),local_58._5_1_),local_58._6_1_)
                          ,local_58._7_1_) << 0x10;
      uStack_40._0_3_ =
           CONCAT12((char)(local_50 >> 0x18),CONCAT11((undefined1)local_58,local_58._1_1_));
      uStack_40 = (ulonglong)
                  CONCAT33(CONCAT12((char)local_50,
                                    CONCAT11((char)(local_50 >> 8),(char)(local_50 >> 0x10))),
                           (undefined3)uStack_40);
      local_48 = CONCAT71(local_48._1_7_,0x88);
      uVar3 = VhdmpiNonPnpIo(param_1,param_2,*(longlong *)(param_2 + 8),0,*(undefined4 *)(lVar1 + 8)
                             ,(undefined4 *)&local_48,0x10,in_stack_ffffffffffffff90,'\0');
      uVar4 = (ulonglong)uVar3;
    }
    ExReleaseRundownProtection(uVar6);
  }
  return uVar4;
}


////////// VhdmpiNonPnpWrite @ 14004b5e4 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong VhdmpiNonPnpWrite(longlong param_1,longlong param_2)

{
  longlong lVar1;
  char cVar2;
  uint uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined1 auStackY_a8 [32];
  undefined8 in_stack_ffffffffffffff90;
  undefined8 local_58;
  ulonglong local_50;
  undefined1 local_48;
  undefined7 uStack_47;
  undefined8 uStack_40;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStackY_a8;
  cVar2 = ExAcquireRundownProtection(param_1 + 0x158U);
  uVar6 = -(ulonglong)(cVar2 != '\0') & param_1 + 0x158U;
  if (uVar6 == 0) {
    uVar4 = 0xc00000c0;
  }
  else {
    if ((*(uint *)(*(longlong *)(param_1 + 0x160) + 0x38) & 0x100) == 0) {
      lVar1 = *(longlong *)(param_2 + 0xb8);
      local_58 = 0;
      local_50 = 0;
      uVar5 = VhdmpiNonPnpTranslateRange
                        (param_1,*(ulonglong *)(lVar1 + 0x18),(ulonglong)*(uint *)(lVar1 + 8),
                         &local_58,&local_50);
      uVar4 = uVar5 & 0xffffffff;
      if ((int)uVar5 < 0) {
        if (2 < DAT_140088708) {
          uVar3 = 0x80000;
          cVar2 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar2 != '\0') {
            TraceEvents("VhdmpiNonPnpWrite",0x3e4,2,uVar3,
                        "Return with status 0x%08X [VhdmpiNonPnpTranslateRange( Device, Parameters.ByteOffset.QuadPart, Parameters.Length, &Lba, &SectorCount64)]"
                       );
          }
        }
      }
      else {
        uStack_40._0_3_ =
             CONCAT12((char)(local_50 >> 0x18),CONCAT11((undefined1)local_58,local_58._1_1_));
        uStack_40 = (ulonglong)
                    CONCAT33(CONCAT12((char)local_50,
                                      CONCAT11((char)(local_50 >> 8),(char)(local_50 >> 0x10))),
                             (undefined3)uStack_40);
        _local_48 = CONCAT71(CONCAT61(CONCAT51(CONCAT41(CONCAT31(CONCAT21(CONCAT11(local_58._2_1_,
                                                                                   local_58._3_1_),
                                                                          local_58._4_1_),
                                                                 local_58._5_1_),local_58._6_1_),
                                               local_58._7_1_),(*(byte *)(lVar1 + 2) & 4) * '\x02'),
                             0x8a);
        uVar3 = VhdmpiNonPnpIo(param_1,param_2,*(longlong *)(param_2 + 8),0,
                               *(undefined4 *)(lVar1 + 8),(undefined4 *)&local_48,0x10,
                               in_stack_ffffffffffffff90,'\0');
        uVar4 = (ulonglong)uVar3;
      }
    }
    else {
      uVar4 = 0xc00000a2;
    }
    ExReleaseRundownProtection(uVar6);
  }
  return uVar4;
}


////////// VhdmpiNonPnpFlushBuffers @ 14004ab84 //////////

undefined4 VhdmpiNonPnpFlushBuffers(longlong param_1,longlong param_2)

{
  char cVar1;
  undefined4 uVar2;
  ulonglong uVar3;
  undefined8 in_stack_ffffffffffffffd0;
  undefined8 local_18;
  undefined8 uStack_10;
  
  cVar1 = ExAcquireRundownProtection(param_1 + 0x158U);
  uVar3 = -(ulonglong)(cVar1 != '\0') & param_1 + 0x158U;
  if (uVar3 == 0) {
    uVar2 = 0xc00000c0;
  }
  else {
    if ((*(uint *)(*(longlong *)(param_1 + 0x160) + 0x38) & 0x100) == 0) {
      uStack_10 = 0;
      local_18 = 0x91;
      uVar2 = VhdmpiNonPnpIo(param_1,param_2,0,0,0,(undefined4 *)&local_18,0x10,
                             in_stack_ffffffffffffffd0,'\0');
    }
    else {
      uVar2 = 0xc00000a2;
    }
    ExReleaseRundownProtection(uVar3);
  }
  return uVar2;
}


////////// VhdmpiHandleScsiParsingResult @ 140011f90 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* unsigned char __cdecl VhdmpiHandleScsiParsingResult(struct _VHD_SURFACE * __ptr64,struct
   _VHD_SRB_EXTENSION * __ptr64,struct VHD_SCSI_ACTION * __ptr64,unsigned char,unsigned char) */

uchar __cdecl
VhdmpiHandleScsiParsingResult
          (_VHD_SURFACE *param_1,_VHD_SRB_EXTENSION *param_2,VHD_SCSI_ACTION *param_3,uchar param_4,
          uchar param_5)

{
  int iVar1;
  undefined4 uVar2;
  void *_Dst;
  longlong lVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  __uint64 _Var7;
  _VHD_SRB_EXTENSION _Var8;
  uchar uVar9;
  char cVar10;
  undefined1 uVar11;
  uint uVar12;
  undefined8 uVar13;
  _VHD_SRB_EXTENSION _Var14;
  int iVar15;
  ulonglong uVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  byte bVar19;
  uint uVar20;
  uint uVar21;
  VHD_SCSI_ACTION *pVVar22;
  uint uVar23;
  undefined1 auStackY_68 [8];
  undefined1 auStackY_60 [24];
  
  puVar17 = auStackY_68;
  uVar23 = 0;
  while( true ) {
    if (*(int *)(param_3 + 0x18) != 0) {
      VhdmpiPerformExtraScsiActions(param_1,(VHD_SCSI_EXTRA_ACTIONS *)(param_3 + 0x18));
    }
    uVar12 = 2;
    if (param_4 != '\0') break;
    pVVar22 = param_3 + 0x10;
    uVar16 = (ulonglong)uVar23;
    if (*(int *)(param_3 + 0x10) == 2) goto LAB_140011ffe;
    switch(*(int *)(param_3 + 0x10)) {
    case 0:
      uVar16 = 0x103;
      goto switchD_140012033_caseD_2;
    case 1:
      if ((*(uint *)(param_3 + 0xc) & 1) != 0) {
        *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 2;
      }
      uVar12 = 1;
      break;
    default:
      goto switchD_140012033_caseD_2;
    case 3:
      uVar12 = 3;
      break;
    case 4:
      uVar13 = VhdmpiZeroCheckToken(*(uint **)(param_3 + 0x28));
      if ((int)uVar13 == 0x117) {
        *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x10;
        pVVar22 = param_3 + 0x10;
      }
    case 5:
      *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x100;
      *(undefined8 *)(param_2 + 0xe8) = *(undefined8 *)(param_3 + 0x28);
      *(undefined8 *)(param_2 + 0xf0) = *(undefined8 *)(param_3 + 0x30);
      uVar12 = CONCAT31((int3)(uVar23 >> 8),*(int *)pVVar22 != 4) + 4;
      goto LAB_140012069;
    case 6:
      cVar10 = (**(code **)(**(longlong **)(param_2 + 8) + 0x1d8))(8);
      uVar12 = uVar23;
      if (cVar10 != '\0') {
        if ((*(uint *)(param_3 + 0xc) & 4) != 0) {
          *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x80;
        }
        uVar12 = 8;
      }
LAB_140012069:
      if (uVar12 != 0) break;
      goto switchD_140012033_caseD_2;
    case 7:
      if ((*(uint *)(param_3 + 0xc) & 2) != 0) {
        *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x200;
      }
      uVar12 = 9;
      break;
    case 8:
      *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x800;
      uVar12 = 1;
      break;
    case 9:
      *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) | 0x1000;
      uVar12 = 1;
      break;
    case 10:
      uVar12 = 0xb;
    }
LAB_140011ffe:
    uVar12 = VhdmpiQueueIoRequest
                       (*(char **)param_2,param_2,*(uint *)(param_3 + 8),*(longlong *)param_3,uVar12
                       );
    uVar16 = (ulonglong)uVar12;
switchD_140012033_caseD_2:
    _Var7 = _DAT_fffff78000000008;
    iVar15 = (int)uVar16;
    if (iVar15 == 0x103) {
      return '\0';
    }
    uVar12 = *(uint *)(param_2 + 0x38);
    *(uint *)(param_3 + 0x10) = uVar23;
    *(uint *)(param_3 + 0x18) = uVar23;
    iVar1 = *(int *)(param_2 + 0x198);
    if (iVar1 == 0) {
      if (iVar15 == 0) {
        _Var14 = (_VHD_SRB_EXTENSION)0x1;
      }
      else if (iVar15 == -0x3ffffff0) {
        _Var14 = (_VHD_SRB_EXTENSION)0x6;
      }
      else if (iVar15 == -0x3fffff81) {
        _Var14 = (_VHD_SRB_EXTENSION)0xa;
      }
      else if (iVar15 == -0x3ffffee0) {
        _Var14 = (_VHD_SRB_EXTENSION)0x2;
      }
      else {
        _Var14 = (_VHD_SRB_EXTENSION)0x23;
        if (iVar15 != -0x3ffffdd3) {
          _Var14 = (_VHD_SRB_EXTENSION)0x4;
        }
      }
LAB_1400120ca:
      param_2[0x1a6] = _Var14;
      if (param_2[0x1a9] == (_VHD_SRB_EXTENSION)0x0) {
        _Var8 = SUB41(uVar23,0);
        if (1 < (byte)_Var14) {
          _Var8 = (_VHD_SRB_EXTENSION)0x2;
        }
        param_2[0x1a5] = _Var8;
        if (param_1[0x2d8] != (_VHD_SURFACE)0x0) {
          param_1[0x2d8] = (_VHD_SURFACE)0x0;
        }
      }
      else {
        uVar11 = KeAcquireSpinLockRaiseToDpc(param_1 + 0x2e0);
        param_1[0x2d8] = (_VHD_SURFACE)0x1;
        uVar2 = *(undefined4 *)(param_2 + 0x1ae);
        uVar5 = *(undefined4 *)(param_2 + 0x1b2);
        uVar6 = *(undefined4 *)(param_2 + 0x1b6);
        *(undefined4 *)(param_1 + 0x2e8) = *(undefined4 *)(param_2 + 0x1aa);
        *(undefined4 *)(param_1 + 0x2ec) = uVar2;
        *(undefined4 *)(param_1 + 0x2f0) = uVar5;
        *(undefined4 *)(param_1 + 0x2f4) = uVar6;
        *(undefined2 *)(param_1 + 0x2f8) = *(undefined2 *)(param_2 + 0x1ba);
        KeReleaseSpinLock(param_1 + 0x2e0,uVar11);
      }
      if (iVar15 == -0x7e8ffe3a) {
        param_2[0x1a5] = (_VHD_SRB_EXTENSION)0x18;
      }
      param_4 = '\x01';
    }
    else {
      if (iVar1 == 1) {
        uVar2 = *(undefined4 *)(param_1 + 0x2d0);
        uVar23 = *(uint *)(param_1 + 0x29c);
        uVar12 = 0xffffffff >> ((byte)uVar2 & 0x1f);
        do {
          uVar20 = *(uint *)(param_2 + 0x1e0);
          if (uVar20 != 0) break;
          *(short *)(param_2 + 0x1d0) = *(short *)(param_2 + 0x1d0) + 1;
          if (*(ushort *)(param_2 + 0x1d2) <= *(ushort *)(param_2 + 0x1d0)) goto LAB_1400121a3;
          uVar9 = VhdmpiSetUnmapDescriptor
                            ((VHD_SCSI_STATE *)(param_1 + 0x290),
                             (VHD_SCSI_REQUEST *)(param_2 + 0x180));
          if (uVar9 == '\0') {
            _Var14 = (_VHD_SRB_EXTENSION)0x4;
            goto LAB_1400121a5;
          }
          uVar20 = *(uint *)(param_2 + 0x1e0);
        } while (uVar20 == 0);
        lVar3 = *(longlong *)(param_2 + 0x1d8);
        uVar21 = uVar20;
        if (uVar12 < uVar20) {
          uVar21 = uVar12 - (int)(((ulonglong)uVar12 + lVar3) %
                                 (ulonglong)(uVar23 >> ((byte)uVar2 & 0x1f)));
        }
        *(uint *)(param_2 + 0x1e0) = uVar20 - uVar21;
        *(ulonglong *)(param_2 + 0x1d8) = (ulonglong)uVar21 + lVar3;
        uVar2 = *(undefined4 *)(param_1 + 0x2d0);
        bVar19 = (byte)uVar2 & 0x1f;
        if ((5 < DAT_140088708) && (cVar10 = _tlgKeywordOn(0x140088708,0x2000), cVar10 != '\0')) {
          TraceEvents("VhdmpiUnmapNextBlock",0x11f8,5,0x2000,
                      "Dispatching inner unmap: LBA 0x%I64x LBA Count 0x%x");
        }
        if (param_1[0x2d6] == (_VHD_SURFACE)0x0) {
          *(uint *)(param_3 + 8) = uVar21 << bVar19;
          uVar23 = 0 << bVar19;
          *(uint *)(param_3 + 0xc) = uVar23;
          *(undefined4 *)(param_3 + 0x10) = 6;
          *(longlong *)param_3 = lVar3 << ((byte)uVar2 & 0x3f);
          if ((*(uint *)(param_2 + 0x19c) & 0x8000) != 0) {
            *(undefined4 *)(param_3 + 0xc) = 4;
          }
          _Var14 = (_VHD_SRB_EXTENSION)0x0;
        }
        else {
LAB_1400121a3:
          _Var14 = (_VHD_SRB_EXTENSION)0x1;
LAB_1400121a5:
          uVar23 = 0;
        }
      }
      else if (iVar1 == 2) {
        _Var14 = (_VHD_SRB_EXTENSION)
                 VhdmpiCompleteOffloadRequest
                           ((VHD_SCSI_STATE *)(param_1 + 0x290),
                            (VHD_SCSI_REQUEST *)(param_2 + 0x180),iVar15,uVar12,_Var7,param_3);
      }
      else if (iVar1 == 3) {
        if ((iVar15 == -0x3fffffff) && (uVar12 < *(uint *)(param_2 + 0x1d0))) {
          param_2[0x1a5] = (_VHD_SRB_EXTENSION)0x2;
          _Var14 = (_VHD_SRB_EXTENSION)0x4;
          *(undefined8 *)(param_2 + 0x1aa) = 0;
          *(undefined8 *)(param_2 + 0x1b2) = 0;
          *(undefined2 *)(param_2 + 0x1ba) = 0;
          *(undefined2 *)(param_2 + 0x1a9) = 0x7001;
          param_2[0x1b1] = (_VHD_SRB_EXTENSION)0xa;
          *(undefined2 *)(param_2 + 0x1b6) = 0x1d;
          param_2[0x1ac] = (_VHD_SRB_EXTENSION)((byte)param_2[0x1ac] & 0xfe | 0xe);
          param_2[0x1aa] = (_VHD_SRB_EXTENSION)0xf0;
          *(uint *)(param_2 + 0x1ad) =
               uVar12 >> 0x18 | (uVar12 & 0xff0000) >> 8 | (uVar12 & 0xff00) << 8 | uVar12 << 0x18;
          goto LAB_1400120ca;
        }
        _Var14 = (_VHD_SRB_EXTENSION)VhdmpiMapNtStatusToSrbStatus(iVar15);
      }
      else {
        if (iVar1 != 4) {
          pcVar4 = (code *)swi(0x29);
          (*pcVar4)(5);
          puVar18 = auStackY_60;
LAB_140012506:
          bVar19 = 0;
          puVar17 = puVar18;
LAB_140012128:
          _Dst = *(void **)(uVar16 + 0x20);
          if (param_2[0x1a9] == (_VHD_SRB_EXTENSION)0x0) {
            bVar19 = 0;
          }
          else {
            if (0x11 < bVar19) {
              bVar19 = 0x12;
            }
            *(undefined8 *)(puVar17 + -8) = 0x14001252a;
            memmove(_Dst,param_2 + 0x1aa,(ulonglong)bVar19);
          }
          *(byte *)(uVar16 + 0xb) = bVar19;
          *(_VHD_SRB_EXTENSION *)(uVar16 + 4) = param_2[0x1a5];
          *(undefined4 *)(uVar16 + 0x10) = *(undefined4 *)(param_2 + 400);
          _Var14 = (_VHD_SRB_EXTENSION)((byte)param_2[0x1a6] | 0x80);
          if (bVar19 == 0) {
            _Var14 = param_2[0x1a6];
          }
          return (uchar)_Var14;
        }
        _Var14 = (_VHD_SRB_EXTENSION)VhdmpiMapNtStatusToSrbStatus(iVar15);
        if ((-1 < iVar15) && (param_2[0x1a5] != (_VHD_SRB_EXTENSION)0x0)) {
          _Var14 = (_VHD_SRB_EXTENSION)0x4;
        }
        *(undefined4 *)(param_3 + 0x10) = 10;
        *(undefined4 *)(param_3 + 8) = *(undefined4 *)(param_2 + 400);
      }
      if (_Var14 != (_VHD_SRB_EXTENSION)0x0) goto LAB_1400120ca;
      param_4 = '\0';
    }
  }
  uVar16 = *(ulonglong *)(param_2 + 0x18);
  puVar18 = auStackY_68;
  if (((*(uint *)(uVar16 + 0xc) & 0x20) != 0) ||
     (bVar19 = *(byte *)(uVar16 + 0xb), puVar18 = auStackY_68, bVar19 == 0)) goto LAB_140012506;
  goto LAB_140012128;
}


!! NOT FOUND: VhdmpiLockBackingFileThread

////////// VhdmpiIsoAsyncNotify @ 140049110 //////////

void VhdmpiIsoAsyncNotify(longlong param_1)

{
  undefined4 local_res8 [8];
  
  local_res8[0] = 0xc1000002;
  StorPortNotification
            (0x1007,VhdmpAdapterExtension,*(longlong *)(param_1 + 200) + 0x18,1,local_res8);
  return;
}

