
////////// VhdmpStartIo @ 1400111c0 //////////

undefined8 VhdmpStartIo(_VHD_ADAPTER_EXTENSION *param_1,_SCSI_REQUEST_BLOCK *param_2)

{
  _SCSI_REQUEST_BLOCK _Var1;
  longlong *_Dst;
  longlong lVar2;
  byte bVar3;
  undefined1 uVar4;
  char cVar5;
  int iVar6;
  _VHD_SURFACE *p_Var7;
  undefined8 uVar8;
  ulonglong uVar9;
  char *pcVar10;
  uint uVar11;
  uint uVar12;
  longlong lVar13;
  char *pcVar14;
  bool bVar15;
  
  _Dst = *(longlong **)(param_2 + 0x38);
  lVar13 = 0;
  param_2[4] = (_SCSI_REQUEST_BLOCK)0x0;
  bVar15 = true;
  memset(_Dst,0,0x260);
  *(undefined4 *)(_Dst + 6) = 0x103;
  _Dst[3] = (longlong)param_2;
  iVar6 = StorPortExtendedFunction(0x28,param_1,param_2,_Dst + 0x20);
  if (-1 < iVar6) {
    *(undefined1 *)(_Dst + 0x22) = 1;
  }
  if (param_2[5] == (_SCSI_REQUEST_BLOCK)0x0) {
    p_Var7 = VhdmpiAddRundownRefSurfaceByTargetAndLun((uchar)param_2[6],(uchar)param_2[7]);
    if (p_Var7 != (_VHD_SURFACE *)0x0) {
      lVar2 = *(longlong *)(p_Var7 + 0x10);
      if ((*(uint *)(p_Var7 + 0x38) & 0x200) != 0) {
        ExReleaseRundownProtection(lVar2 + 0xd8);
        goto LAB_140011393;
      }
      *(uint *)(_Dst + 8) = *(uint *)(_Dst + 8) | 1;
      *_Dst = lVar2;
      lVar13 = lVar2;
    }
  }
  else {
LAB_140011393:
    p_Var7 = (_VHD_SURFACE *)0x0;
  }
  *(undefined4 *)((longlong)_Dst + 0x44) = 0;
  iVar6 = 5;
  _Dst[0xb] = (longlong)VhdmpiStorPortEndIo;
  _Dst[10] = (longlong)param_2;
  *(undefined1 *)((longlong)_Dst + 0x112) = 0;
  pcVar14 = "VhdmpStartIo";
  _Var1 = param_2[2];
  uVar12 = 2;
  if ((byte)_Var1 < 0x14) {
    if (_Var1 == (_SCSI_REQUEST_BLOCK)0x13) {
      if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
        uVar11 = 0x76d;
        pcVar10 = "VhdmpStartIo: reset device";
LAB_1400113e2:
        TraceEvents(pcVar14,(ulonglong)uVar11,4,uVar12,pcVar10);
      }
LAB_14001141e:
      bVar3 = 1;
    }
    else if (_Var1 == (_SCSI_REQUEST_BLOCK)0x0) {
      uVar8 = StorPortExtendedFunction(6,VhdmpAdapterExtension,param_2,_Dst + 9);
      if (param_2[0x48] == (_SCSI_REQUEST_BLOCK)0xa0) {
        bVar3 = VhdmpiScsiCommandReportLuns(param_2);
      }
      else {
        if (p_Var7 == (_VHD_SURFACE *)0x0) {
          uVar9 = CONCAT71((int7)((ulonglong)uVar8 >> 8),8);
        }
        else {
          if ((param_2[0x48] == (_SCSI_REQUEST_BLOCK)0x12) && (((byte)param_2[0x49] & 1) == 0)) {
            uVar4 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
            VhdmpiMarkSurfaceAsReported((longlong)p_Var7);
            KeReleaseSpinLock(VhdmpAdapterExtension + 0x30,uVar4);
            if (*(undefined ***)(lVar13 + 0x20) == &IsoParser) {
              StorPortExtendedFunction(0x2e,VhdmpAdapterExtension,p_Var7 + 0x18);
            }
          }
          uVar9 = VhdmpiExecuteScsiRequest(_Dst);
          bVar15 = (char)uVar9 != '\0';
        }
        bVar3 = (byte)uVar9;
        if (!bVar15) goto LAB_1400112f6;
      }
    }
    else if (_Var1 == (_SCSI_REQUEST_BLOCK)0x2) {
      if ((5 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
        TraceEvents(pcVar14,0x745,iVar6,uVar12,"VhdmpStartIo: ioctl");
      }
LAB_140011329:
      bVar3 = 6;
    }
    else {
      if (_Var1 != (_SCSI_REQUEST_BLOCK)0x7) {
        if (_Var1 == (_SCSI_REQUEST_BLOCK)0x8) {
          if ((5 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
            TraceEvents(pcVar14,0x755,iVar6,uVar12,"VhdmpStartIo: flush");
          }
          param_2[4] = (_SCSI_REQUEST_BLOCK)0x0;
        }
        else {
          if (_Var1 != (_SCSI_REQUEST_BLOCK)0x12) goto LAB_1400115d7;
          if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
            uVar11 = 0x777;
            pcVar10 = "VhdmpStartIo: reset bus";
            goto LAB_1400113e2;
          }
        }
        goto LAB_14001141e;
      }
      if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
        TraceEvents(pcVar14,0x74d,4,uVar12,"VhdmpStartIo: shutdown");
      }
      bVar3 = VhdmpiProcessShutdown(param_2);
    }
  }
  else {
    bVar3 = 4;
    if (_Var1 == (_SCSI_REQUEST_BLOCK)0x20) {
      if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
        TraceEvents(pcVar14,0x764,4,uVar12,"VhdmpStartIo: reset lun");
      }
      bVar3 = VhdmpiProcessLunReset(param_2);
    }
    else {
      if (_Var1 == (_SCSI_REQUEST_BLOCK)0x24) {
        if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
          uVar11 = 0x78c;
          pcVar10 = "VhdmpStartIo: power";
          goto LAB_1400113e2;
        }
        goto LAB_14001141e;
      }
      if (_Var1 == (_SCSI_REQUEST_BLOCK)0x25) {
        if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
          TraceEvents(pcVar14,0x781,4,uVar12,"VhdmpStartIo: pnp");
        }
        bVar3 = VhdmpiHandlePnpSrbRequest(param_1,(_SCSI_PNP_REQUEST_BLOCK *)param_2);
      }
      else {
        if (_Var1 != (_SCSI_REQUEST_BLOCK)0x26) {
LAB_1400115d7:
          if ((3 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
            TraceEvents(pcVar14,0x7a1,3,uVar12,"VhdmpStartIo: invalid request (%x)");
          }
          goto LAB_140011329;
        }
        if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,2), cVar5 != '\0')) {
          TraceEvents(pcVar14,0x796,4,uVar12,"VhdmpStartIo: dump pointers");
        }
      }
    }
  }
  VhdmpiCompleteScsiRequest(_Dst,bVar3);
  if ((bVar3 != 1) && (5 < DAT_140088708)) {
    uVar12 = 0x20;
    cVar5 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar5 != '\0') {
      TraceEvents("VhdmpStartIo",0x7ad,uVar12 - 0x1b,uVar12,"VhdmpiStartIo: sense info 0x%08x");
    }
  }
  uVar9 = StorPortNotification(0,param_1,param_2);
LAB_1400112f6:
  return CONCAT71((int7)(uVar9 >> 8),1);
}


////////// VhdmpParserStartIo @ 140012540 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
VhdmpParserStartIo(longlong param_1,longlong param_2,longlong param_3,longlong *param_4,byte param_5
                  ,undefined4 *param_6)

{
  VHD_SCSI_REQUEST *pVVar1;
  VHD_SCSI_STATE *pVVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  longlong *_Dst;
  _VHD_SRB_EXTENSION *p_Var6;
  _VHD_SURFACE *p_Var7;
  void *_Dst_00;
  code *pcVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  __uint64 _Var11;
  byte bVar12;
  _VHD_SRB_EXTENSION _Var13;
  _VHD_SRB_EXTENSION _Var14;
  byte extraout_AL;
  undefined1 uVar15;
  char cVar16;
  uint uVar17;
  int iVar18;
  ulonglong uVar19;
  longlong lVar20;
  undefined8 uVar21;
  uint uVar22;
  undefined1 *puVar23;
  undefined1 *puVar24;
  longlong lVar25;
  bool bVar26;
  undefined1 auStackY_98 [8];
  undefined1 auStackY_90 [24];
  longlong local_68;
  ulonglong uStack_60;
  ulonglong local_58;
  ulonglong auStack_50 [2];
  uint *puStack_40;
  undefined8 local_38;
  
  puVar24 = auStackY_98;
  puVar23 = auStackY_98;
  _Dst = *(longlong **)(param_3 + 0x38);
  memset(_Dst,0,0x260);
  *(undefined4 *)(_Dst + 6) = 0x103;
  _Dst[3] = param_3;
  uVar22 = ((uint)param_5 << 10 ^ *(uint *)(_Dst + 8)) & 0x400 ^ *(uint *)(_Dst + 8);
  *(uint *)(_Dst + 8) = uVar22;
  if ((param_4 == (longlong *)0x0) || (*param_4 == 0)) {
    uVar17 = 0;
  }
  else {
    uVar17 = 0x2000;
  }
  *(uint *)(_Dst + 8) = uVar22 & 0xffffdfff | uVar17 | 0x8000;
  lVar25 = *(longlong *)(param_1 + 0x38);
  uVar19 = VhdmpiAcquireCachedRundowns(param_1);
  if ((char)uVar19 != '\0') {
    *(uint *)(_Dst + 8) = *(uint *)(_Dst + 8) | 0x80000;
LAB_1400125dc:
    *_Dst = lVar25;
    _Dst[2] = param_1;
    *(uint *)(_Dst + 8) = *(uint *)(_Dst + 8) | 0x10001;
    *(undefined4 *)((longlong)_Dst + 0x44) = 1;
    _Dst[0xb] = *(longlong *)(param_1 + 0x120);
    _Dst[9] = (longlong)param_4;
    _Dst[10] = param_2;
    if (*(char *)(lVar25 + 0x5b) != '\0') {
      *(undefined1 *)((longlong)_Dst + 0x112) = 1;
    }
    if (param_6 != (undefined4 *)0x0) {
      uVar3 = *param_6;
      uVar4 = param_6[1];
      uVar9 = param_6[2];
      uVar10 = param_6[3];
      *(undefined1 *)(_Dst + 0x22) = 1;
      *(undefined4 *)(_Dst + 0x20) = uVar3;
      *(undefined4 *)((longlong)_Dst + 0x104) = uVar4;
      *(undefined4 *)(_Dst + 0x21) = uVar9;
      *(undefined4 *)((longlong)_Dst + 0x10c) = uVar10;
    }
    *(undefined1 *)(param_3 + 4) = 0;
    lVar20 = KeQueryPerformanceCounter(0);
    lVar25 = *_Dst;
    _Dst[0x3d] = lVar20;
    if (*(char *)((longlong)_Dst + 0x111) == '\0') {
      *(undefined1 *)((longlong)_Dst + 0x111) = 1;
      if (((*(uint *)(_Dst + 8) & 0x80000) == 0) &&
         (uVar21 = DvEnterRundownBarrier((longlong *)(lVar25 + 0x980),_Dst + 0x13),
         (int)uVar21 == 0x103)) {
        return 0x103;
      }
      _Dst[1] = *(longlong *)(lVar25 + 0x90);
    }
    _Var11 = _DAT_fffff78000000008;
    lVar25 = _Dst[3];
    local_38 = 0;
    local_68 = 0;
    uStack_60 = 0;
    p_Var6 = *(_VHD_SRB_EXTENSION **)(lVar25 + 0x38);
    local_58 = 0;
    auStack_50[0] = 0;
    auStack_50[1] = 0;
    puStack_40 = (uint *)0x0;
    pVVar1 = (VHD_SCSI_REQUEST *)(p_Var6 + 0x180);
    uVar17 = *(uint *)(p_Var6 + 0x40) >> 10 & 1;
    p_Var7 = *(_VHD_SURFACE **)(*(longlong *)p_Var6 + 200);
    pVVar2 = (VHD_SCSI_STATE *)(p_Var7 + 0x290);
    bVar12 = *(byte *)(lVar25 + 10);
    uVar3 = *(undefined4 *)(lVar25 + 0x10);
    uVar21 = *(undefined8 *)(lVar25 + 0x18);
    uVar4 = *(undefined4 *)(lVar25 + 0xc);
    *(_VHD_SRB_EXTENSION **)pVVar1 = (_VHD_SRB_EXTENSION *)(lVar25 + 0x48);
    *(uint *)(p_Var6 + 0x194) = (uint)bVar12;
    *(undefined4 *)(p_Var6 + 0x198) = 0;
    p_Var6[0x1a4] = *(_VHD_SRB_EXTENSION *)(lVar25 + 0x48);
    *(undefined8 *)(p_Var6 + 0x188) = uVar21;
    *(undefined4 *)(p_Var6 + 400) = uVar3;
    *(undefined2 *)(p_Var6 + 0x1a5) = 0;
    uVar22 = uVar17 | 2;
    if ((*(uint *)(p_Var6 + 0x40) >> 0xf & 1) == 0) {
      uVar22 = uVar17;
    }
    p_Var6[0x1a9] = (_VHD_SRB_EXTENSION)0x0;
    *(uint *)(p_Var6 + 0x1a0) = uVar22;
    *(__uint64 *)(p_Var6 + 0x1c8) = _Var11;
    *(undefined4 *)(p_Var6 + 0x19c) = uVar4;
    if (*(int *)(p_Var7 + 0x298) == 0) {
      bVar12 = VhdmpiVhdExecuteScsi((longlong)pVVar2,(longlong *)pVVar1,&local_68);
    }
    else {
      VhdmpiIsoExecuteScsi(pVVar2,(longlong)pVVar1,&local_68);
      bVar12 = extraout_AL;
    }
    bVar26 = bVar12 != 0;
    if (bVar26) {
      VhdmpiUpdateCompletedScsiRequest(pVVar2,pVVar1,bVar12);
    }
LAB_14001275a:
    do {
      if ((int)auStack_50[0] != 0) {
        VhdmpiPerformExtraScsiActions(p_Var7,(VHD_SCSI_EXTRA_ACTIONS *)auStack_50);
      }
      if (bVar26) {
        lVar25 = *(longlong *)(p_Var6 + 0x18);
        puVar24 = auStackY_98;
        if (((*(uint *)(lVar25 + 0xc) & 0x20) != 0) ||
           (bVar12 = *(byte *)(lVar25 + 0xb), puVar24 = auStackY_98, puVar23 = auStackY_98,
           bVar12 == 0)) goto LAB_140012c29;
        goto LAB_1400127cc;
      }
      lVar25 = 0;
      iVar18 = 0;
      if ((int)local_58 == 2) {
        lVar25 = 2;
        goto LAB_140012783;
      }
      switch((int)local_58) {
      case 0:
        goto switchD_140012963_caseD_0;
      case 1:
        if ((uStack_60 & 0x100000000) != 0) {
          *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 2;
        }
        lVar25 = 1;
        break;
      default:
        goto switchD_140012963_caseD_2;
      case 3:
        lVar25 = 3;
        break;
      case 4:
        uVar21 = VhdmpiZeroCheckToken(puStack_40);
        if ((int)uVar21 == 0x117) {
          *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 0x10;
        }
      case 5:
        lVar25 = 4;
        *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 0x100;
        *(uint **)(p_Var6 + 0xe8) = puStack_40;
        *(undefined8 *)(p_Var6 + 0xf0) = local_38;
        if ((int)local_58 == 4) break;
        lVar25 = 5;
LAB_1400128d4:
        if ((int)lVar25 != 0) break;
        goto switchD_140012963_caseD_2;
      case 6:
        cVar16 = (**(code **)(**(longlong **)(p_Var6 + 8) + 0x1d8))(8);
        if (cVar16 != '\0') {
          if ((uStack_60 & 0x400000000) != 0) {
            *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 0x80;
          }
          lVar25 = 8;
        }
        goto LAB_1400128d4;
      case 7:
        if ((uStack_60 & 0x200000000) != 0) {
          *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 0x200;
        }
        lVar25 = 9;
        break;
      case 8:
        *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 0x800;
        lVar25 = 1;
        break;
      case 9:
        *(uint *)(p_Var6 + 0x40) = *(uint *)(p_Var6 + 0x40) | 0x1000;
        lVar25 = 1;
        break;
      case 10:
        lVar25 = 0xb;
      }
LAB_140012783:
      iVar18 = VhdmpiQueueIoRequest(*(char **)p_Var6,p_Var6,(uint)uStack_60,local_68,(int)lVar25);
      if (iVar18 == 0x103) {
switchD_140012963_caseD_0:
        _Var14 = (_VHD_SRB_EXTENSION)0x0;
        goto LAB_140012810;
      }
switchD_140012963_caseD_2:
      uVar22 = *(uint *)(p_Var6 + 0x38);
      local_58 = local_58 & 0xffffffff00000000;
      auStack_50[0] = auStack_50[0] & 0xffffffff00000000;
      iVar5 = *(int *)(p_Var6 + 0x198);
      if (iVar5 == 0) {
        if (iVar18 == 0) {
          _Var14 = (_VHD_SRB_EXTENSION)0x1;
        }
        else if (iVar18 == -0x3ffffff0) {
          _Var14 = (_VHD_SRB_EXTENSION)0x6;
        }
        else if (iVar18 == -0x3fffff81) {
          _Var14 = (_VHD_SRB_EXTENSION)0xa;
        }
        else if (iVar18 == -0x3ffffee0) {
          _Var14 = (_VHD_SRB_EXTENSION)0x2;
        }
        else {
          _Var14 = (_VHD_SRB_EXTENSION)0x23;
          if (iVar18 != -0x3ffffdd3) {
            _Var14 = (_VHD_SRB_EXTENSION)0x4;
          }
        }
      }
      else {
        if (iVar5 == 1) {
          _Var14 = (_VHD_SRB_EXTENSION)
                   VhdmpiUnmapNextBlock(pVVar2,pVVar1,(VHD_SCSI_ACTION *)&local_68);
        }
        else if (iVar5 == 2) {
          _Var14 = (_VHD_SRB_EXTENSION)
                   VhdmpiCompleteOffloadRequest
                             (pVVar2,pVVar1,iVar18,uVar22,_DAT_fffff78000000008,
                              (VHD_SCSI_ACTION *)&local_68);
        }
        else if (iVar5 == 3) {
          if ((iVar18 == -0x3fffffff) && (uVar22 < *(uint *)(p_Var6 + 0x1d0))) {
            p_Var6[0x1a5] = (_VHD_SRB_EXTENSION)0x2;
            _Var14 = (_VHD_SRB_EXTENSION)0x4;
            *(undefined8 *)(p_Var6 + 0x1aa) = 0;
            *(undefined8 *)(p_Var6 + 0x1b2) = 0;
            *(undefined2 *)(p_Var6 + 0x1ba) = 0;
            *(undefined2 *)(p_Var6 + 0x1a9) = 0x7001;
            p_Var6[0x1b1] = (_VHD_SRB_EXTENSION)0xa;
            *(undefined2 *)(p_Var6 + 0x1b6) = 0x1d;
            p_Var6[0x1ac] = (_VHD_SRB_EXTENSION)((byte)p_Var6[0x1ac] & 0xfe | 0xe);
            p_Var6[0x1aa] = (_VHD_SRB_EXTENSION)0xf0;
            *(uint *)(p_Var6 + 0x1ad) =
                 uVar22 >> 0x18 | (uVar22 & 0xff0000) >> 8 | (uVar22 & 0xff00) << 8 | uVar22 << 0x18
            ;
            goto LAB_140012913;
          }
          _Var14 = (_VHD_SRB_EXTENSION)VhdmpiMapNtStatusToSrbStatus(iVar18);
        }
        else {
          if (iVar5 != 4) goto LAB_140012c22;
          _Var14 = (_VHD_SRB_EXTENSION)VhdmpiMapNtStatusToSrbStatus(iVar18);
          if ((-1 < iVar18) && (p_Var6[0x1a5] != (_VHD_SRB_EXTENSION)0x0)) {
            _Var14 = (_VHD_SRB_EXTENSION)0x4;
          }
          local_58 = CONCAT44(local_58._4_4_,10);
          uStack_60 = CONCAT44(uStack_60._4_4_,*(undefined4 *)(p_Var6 + 400));
        }
        if (_Var14 == (_VHD_SRB_EXTENSION)0x0) {
          bVar26 = false;
          goto LAB_14001275a;
        }
      }
LAB_140012913:
      p_Var6[0x1a6] = _Var14;
      if (p_Var6[0x1a9] == (_VHD_SRB_EXTENSION)0x0) {
        _Var13 = (_VHD_SRB_EXTENSION)0x0;
        if (1 < (byte)_Var14) {
          _Var13 = (_VHD_SRB_EXTENSION)0x2;
        }
        p_Var6[0x1a5] = _Var13;
        if (p_Var7[0x2d8] != (_VHD_SURFACE)0x0) {
          p_Var7[0x2d8] = (_VHD_SURFACE)0x0;
        }
      }
      else {
        uVar15 = KeAcquireSpinLockRaiseToDpc(p_Var7 + 0x2e0);
        p_Var7[0x2d8] = (_VHD_SURFACE)0x1;
        uVar3 = *(undefined4 *)(p_Var6 + 0x1ae);
        uVar4 = *(undefined4 *)(p_Var6 + 0x1b2);
        uVar9 = *(undefined4 *)(p_Var6 + 0x1b6);
        *(undefined4 *)(p_Var7 + 0x2e8) = *(undefined4 *)(p_Var6 + 0x1aa);
        *(undefined4 *)(p_Var7 + 0x2ec) = uVar3;
        *(undefined4 *)(p_Var7 + 0x2f0) = uVar4;
        *(undefined4 *)(p_Var7 + 0x2f4) = uVar9;
        *(undefined2 *)(p_Var7 + 0x2f8) = *(undefined2 *)(p_Var6 + 0x1ba);
        KeReleaseSpinLock(p_Var7 + 0x2e0,uVar15);
      }
      if (iVar18 == -0x7e8ffe3a) {
        p_Var6[0x1a5] = (_VHD_SRB_EXTENSION)0x18;
      }
      bVar26 = true;
    } while( true );
  }
  lVar20 = VhdmpiAddRundownRefSurfaceByVirtualDisk(*(longlong *)(param_1 + 0x38));
  if (lVar20 != 0) {
    if (((lVar20 == *(longlong *)(param_1 + 0x50)) && ((*(uint *)(lVar20 + 0x38) & 0x200) != 0)) &&
       (cVar16 = ExAcquireRundownProtection(param_1 + 0x110), cVar16 != '\0')) goto LAB_1400125dc;
    VhdmpiReleaseRundownRefVirtualDiskSurface(lVar20,'\0');
  }
  _Var14 = (_VHD_SRB_EXTENSION)0x8;
  goto LAB_140012884;
LAB_140012c22:
  pcVar8 = (code *)swi(0x29);
  (*pcVar8)(5);
  puVar24 = auStackY_90;
LAB_140012c29:
  bVar12 = 0;
  puVar23 = puVar24;
LAB_1400127cc:
  _Dst_00 = *(void **)(lVar25 + 0x20);
  if (p_Var6[0x1a9] == (_VHD_SRB_EXTENSION)0x0) {
    bVar12 = 0;
  }
  else {
    if (0x11 < bVar12) {
      bVar12 = 0x12;
    }
    *(undefined8 *)(puVar23 + -8) = 0x140012c4f;
    memmove(_Dst_00,p_Var6 + 0x1aa,(ulonglong)bVar12);
  }
  *(byte *)(lVar25 + 0xb) = bVar12;
  *(_VHD_SRB_EXTENSION *)(lVar25 + 4) = p_Var6[0x1a5];
  *(undefined4 *)(lVar25 + 0x10) = *(undefined4 *)(p_Var6 + 400);
  _Var14 = (_VHD_SRB_EXTENSION)((byte)p_Var6[0x1a6] | 0x80);
  if (bVar12 == 0) {
    _Var14 = p_Var6[0x1a6];
  }
LAB_140012810:
  puVar24 = puVar23;
  if (_Var14 == (_VHD_SRB_EXTENSION)0x0) {
    return 0x103;
  }
LAB_140012884:
  if (5 < DAT_140088708) {
    *(undefined8 *)(puVar24 + -8) = 0x140012c65;
    cVar16 = _tlgKeywordOn(0x140088708,0x20);
    if (cVar16 != '\0') {
      *(uint *)(puVar24 + 0x28) = (uint)(byte)_Var14;
      *(char **)(puVar24 + 0x20) = "SRB Status 0x%08x";
      *(undefined8 *)(puVar24 + -8) = 0x140012c9c;
      TraceEvents("VhdmpParserStartIo",0xa2d,5,0x20,*(char **)(puVar24 + 0x20));
    }
  }
  *(undefined8 *)(puVar24 + -8) = 0x14001289d;
  VhdmpiCompleteScsiRequest(_Dst,(byte)_Var14);
  return (int)_Dst[6];
}


////////// VhdmpFirstLevelIrpHandler @ 14001a180 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* long __cdecl VhdmpFirstLevelIrpHandler(struct _DEVICE_OBJECT * __ptr64,struct _IRP * __ptr64) */

long __cdecl VhdmpFirstLevelIrpHandler(_DEVICE_OBJECT *param_1,_IRP *param_2)

{
  byte bVar1;
  byte *pbVar2;
  bool bVar3;
  char cVar4;
  long lVar5;
  code *pcVar6;
  
  pbVar2 = *(byte **)(param_2 + 0xb8);
  if ((VhdmpControlExtension == (longlong *)0x0) ||
     ((_DEVICE_OBJECT *)*VhdmpControlExtension != param_1)) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if ((5 < DAT_140088708) && (cVar4 = _tlgKeywordOn(0x140088708,0x400), cVar4 != '\0')) {
    TraceEvents("VhdmpFirstLevelIrpHandler",0x648,5,0x400,
                "VhdmpFirstLevelIrpHandler: Entered... DO 0x%p IRP 0x%p [0x%x,0x%x] %s");
  }
  if (bVar3) {
    lVar5 = VhdmpiControlObjectIrpHandler(param_2,*pbVar2);
  }
  else if ((*(ushort *)(param_1 + 2) < 400) ||
          (*(longlong *)(param_1 + 0x150) != 0x6e646876706e706f)) {
    bVar1 = *pbVar2;
    if (bVar1 == 0xe) {
      lVar5 = VhdmpiDiskDeviceControlHandler(param_1,param_2);
      pcVar6 = DAT_14008e2b0;
      if (lVar5 != -0x3fffffea) goto LAB_14001a224;
    }
    else {
      if (bVar1 == 0x1b) {
        lVar5 = VhdmpiPnpHandler(param_1,param_2);
        goto LAB_14001a224;
      }
      pcVar6 = *(code **)(&StorportIrpHandler + (ulonglong)bVar1 * 8);
    }
    lVar5 = (*pcVar6)(param_1,param_2);
  }
  else {
    lVar5 = VhdmpiNonPnpDeviceIrpHandler(param_1,param_2);
  }
LAB_14001a224:
  if ((5 < DAT_140088708) && (cVar4 = _tlgKeywordOn(0x140088708,0x400), cVar4 != '\0')) {
    TraceEvents("VhdmpFirstLevelIrpHandler",0x65a,5,0x400,
                "VhdmpFirstLevelIrpHandler: returning 0x%x");
  }
  return lVar5;
}


////////// VhdmpiControlObjectIrpHandler @ 14001a364 //////////

/* long __cdecl VhdmpiControlObjectIrpHandler(struct _IRP * __ptr64,unsigned char) */

long __cdecl VhdmpiControlObjectIrpHandler(_IRP *param_1,uchar param_2)

{
  _VHD_HANDLE_CONTEXT *p_Var1;
  _VHD_HANDLE_CONTEXT *p_Var2;
  code *pcVar3;
  char cVar4;
  long lVar5;
  int iVar6;
  uint uVar7;
  
  if (param_2 == '\0') {
    uVar7 = VhdmpiCreateHandler(param_1);
    return uVar7;
  }
  if (param_2 == '\x02') {
    lVar5 = VhdmpiCloseHandler(param_1);
    return lVar5;
  }
  if ((((param_2 == '\x03') || (param_2 == '\x04')) || (param_2 == '\t')) || (param_2 == '\x0e')) {
    p_Var2 = *(_VHD_HANDLE_CONTEXT **)(*(longlong *)(*(longlong *)(param_1 + 0xb8) + 0x30) + 0x20);
    if (p_Var2 == (_VHD_HANDLE_CONTEXT *)0x0) {
      if (param_2 == '\x0e') {
        if (param_1[0x40] == (_IRP)0x0) {
          lVar5 = VhdmpiRootControlObjectDeviceControlHandlerKernelMode(param_1);
          return lVar5;
        }
        lVar5 = VhdmpiRootControlObjectDeviceControlHandlerUserMode(param_1);
        return lVar5;
      }
    }
    else {
      p_Var1 = p_Var2 + 0x108;
      cVar4 = ExAcquireRundownProtection(p_Var1);
      if (cVar4 != '\0') {
        if (((param_2 == '\x03') || (param_2 == '\x04')) || (param_2 == '\t')) {
          if ((*(uint *)(p_Var2 + 4) & 0x800) != 0) {
            *(undefined8 *)(param_1 + 0x38) = 0;
            iVar6 = -0x3fffff45;
            *(undefined4 *)(param_1 + 0x30) = 0xc00000bb;
            IofCompleteRequest(param_1,0);
            goto LAB_14001a485;
          }
          iVar6 = VhdmpiRawIoHandler(p_Var2,param_1);
        }
        else {
          if (param_2 != '\x0e') {
            ExReleaseRundownProtection(p_Var1);
            *(undefined8 *)(param_1 + 0x38) = 0;
            *(undefined4 *)(param_1 + 0x30) = 0xc0000010;
            IofCompleteRequest(param_1,0);
            pcVar3 = (code *)swi(3);
            lVar5 = (*pcVar3)();
            return lVar5;
          }
          if ((*(longlong *)(p_Var2 + 0x130) == 0) &&
             ((undefined **)**(longlong **)(*(longlong *)(p_Var2 + 0x38) + 0x90) == &IsoParser)) {
            iVar6 = VhdmpiIsoControlObjectDeviceControlHandler(p_Var2,param_1);
          }
          else {
            iVar6 = VhdmpiVhdControlObjectDeviceControlHandler(p_Var2,param_1);
          }
        }
        if (iVar6 == 0x103) {
          return 0x103;
        }
LAB_14001a485:
        ExReleaseRundownProtection(p_Var1);
        return iVar6;
      }
    }
    *(undefined4 *)(param_1 + 0x30) = 0xc0000128;
    lVar5 = -0x3ffffed8;
  }
  else {
    if (param_2 == '\x12') {
      lVar5 = VhdmpiCleanupHandler(param_1);
      return lVar5;
    }
    lVar5 = -0x3fffff45;
    *(undefined4 *)(param_1 + 0x30) = 0xc00000bb;
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  IofCompleteRequest(param_1,0);
  return lVar5;
}


////////// VhdmpiDiskDeviceControlHandler @ 14001a56c //////////

long VhdmpiDiskDeviceControlHandler(_DEVICE_OBJECT *param_1,_IRP *param_2)

{
  uint uVar1;
  char cVar2;
  long lVar3;
  char *pcVar4;
  __uint64 _Var5;
  int iVar6;
  
  uVar1 = *(uint *)(*(longlong *)(param_2 + 0xb8) + 0x18);
  if (uVar1 < 0x2d518d) {
    if (uVar1 == 0x2d518c) {
LAB_14001a726:
      lVar3 = VhdmpiQueryDependentDisk(param_1,(longlong)param_2);
      *(long *)(param_2 + 0x30) = lVar3;
      if ((((lVar3 + 0x80000000U & 0x80000000) != 0) || (lVar3 == -0x7ffffffb)) ||
         ((DAT_140088708 < 3 || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))))
      goto LAB_14001a963;
      _Var5 = 0x135c;
      pcVar4 = 
      "VhdmpiDiskAndAdapterObjectDeviceControlHandler: query dependent disk request failed (0x%08x)"
      ;
    }
    else if (uVar1 == 0x7c220) {
      lVar3 = VhdmpiDiskVolumesAreReady(param_1,param_2);
      *(long *)(param_2 + 0x30) = lVar3;
      if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
         (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
      _Var5 = 0x13af;
      pcVar4 = 
      "VhdmpiDiskAndAdapterObjectDeviceControlHandler: disk volumes ready request failed (0x%08x)";
    }
    else {
      if (uVar1 == 0x2d118c) goto LAB_14001a726;
      if (uVar1 == 0x2d1190) goto LAB_14001a90f;
      if (uVar1 == 0x2d1400) {
        lVar3 = VhdmpiQueryProperty(param_1,param_2);
        if (lVar3 == -0x3fffff45) {
          return -0x3fffffea;
        }
        *(long *)(param_2 + 0x30) = lVar3;
        if ((((lVar3 + 0x80000000U & 0x80000000) != 0) || (lVar3 == -0x3fffffdd)) ||
           ((DAT_140088708 < 3 || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))))
        goto LAB_14001a963;
        _Var5 = 0x13e8;
        pcVar4 = 
        "VhdmpiDiskAndAdapterObjectDeviceControlHandler: storage query property request failed (0x%08x)"
        ;
      }
      else if (uVar1 == 0x2d19f0) {
        lVar3 = VhdmpiQueryPmemInfo(param_1,param_2);
        *(long *)(param_2 + 0x30) = lVar3;
        if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
           (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
        _Var5 = 0x13bf;
        pcVar4 = 
        "VhdmpiDiskAndAdapterObjectDeviceControlHandler: get pmem info request failed (0x%08x)";
      }
      else {
        if (uVar1 != 0x2d19f4) {
          return -0x3fffffea;
        }
        lVar3 = VhdmpiQueryVirtualDiskProperty(param_1,param_2);
        *(long *)(param_2 + 0x30) = lVar3;
        if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
           (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
        _Var5 = 0x13cf;
        pcVar4 = 
        "VhdmpiDiskAndAdapterObjectDeviceControlHandler: storage query virtual disk property request failed (0x%08x)"
        ;
      }
    }
LAB_14001a945:
    iVar6 = 2;
  }
  else {
    if (uVar1 == 0x2d5190) {
LAB_14001a90f:
      lVar3 = VhdmpiQueryDependentDiskQos(param_1,(longlong)param_2);
      *(long *)(param_2 + 0x30) = lVar3;
      if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
         (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
      _Var5 = 0x136f;
      pcVar4 = 
      "VhdmpiDiskAndAdapterObjectDeviceControlHandler: query dependent disk QOS request failed (0x%08x)"
      ;
      goto LAB_14001a945;
    }
    if (uVar1 != 0x2d5928) {
      if (uVar1 == 0x2d593c) {
        lVar3 = VhdmpiQueryVhdInstanceId(param_1,param_2);
        *(long *)(param_2 + 0x30) = lVar3;
        if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
           (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
        _Var5 = 0x139f;
        pcVar4 = 
        "VhdmpiDiskAndAdapterObjectDeviceControlHandler: query virtual disk instance request failed (0x%08x)"
        ;
      }
      else if (uVar1 == 0x2d9194) {
        lVar3 = VhdmpiDependencyRemoval(param_1,(longlong)param_2,0);
        *(long *)(param_2 + 0x30) = lVar3;
        if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
           (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
        _Var5 = 0x137f;
        pcVar4 = 
        "VhdmpiDiskAndAdapterObjectDeviceControlHandler: dependency removal request failed (0x%08x)"
        ;
      }
      else {
        if (uVar1 != 0x2d9198) {
          return -0x3fffffea;
        }
        lVar3 = VhdmpiDependencyUpdate(param_1,(longlong)param_2);
        *(long *)(param_2 + 0x30) = lVar3;
        if (((-1 < lVar3) || (DAT_140088708 < 3)) ||
           (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0')) goto LAB_14001a963;
        _Var5 = 0x138f;
        pcVar4 = 
        "VhdmpiDiskAndAdapterObjectDeviceControlHandler: dependency update request failed (0x%08x)";
      }
      goto LAB_14001a945;
    }
    lVar3 = VhdmpiQueryVhdFileName(param_1,param_2);
    *(long *)(param_2 + 0x30) = lVar3;
    if (-1 < lVar3) goto LAB_14001a963;
    if (lVar3 != -0x3fffffdd) {
      if ((DAT_140088708 < 3) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
      goto LAB_14001a963;
      _Var5 = 0x1348;
      pcVar4 = 
      "VhdmpiDiskAndAdapterObjectDeviceControlHandler: query VHD file name request failed (0x%08x)";
      goto LAB_14001a945;
    }
    if ((DAT_140088708 < 6) || (cVar2 = _tlgKeywordOn(0x140088708,4), cVar2 == '\0'))
    goto LAB_14001a963;
    _Var5 = 0x1341;
    pcVar4 = 
    "VhdmpiDiskAndAdapterObjectDeviceControlHandler: query VHD file name request failed (0x%08x)";
    iVar6 = 5;
  }
  TraceEvents("VhdmpiDiskDeviceControlHandler",_Var5,iVar6,4,pcVar4);
LAB_14001a963:
  IofCompleteRequest(param_2,0);
  return lVar3;
}


////////// VhdmpiVhdControlObjectDeviceControlHandler @ 14001a990 //////////

/* long __cdecl VhdmpiVhdControlObjectDeviceControlHandler(struct _VHD_HANDLE_CONTEXT *
   __ptr64,struct _IRP * __ptr64) */

long __cdecl VhdmpiVhdControlObjectDeviceControlHandler(_VHD_HANDLE_CONTEXT *param_1,_IRP *param_2)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  _IRP *p_Var6;
  __uint64 _Var7;
  int iVar8;
  _IRP *p_Var9;
  _GUID *p_Var10;
  uint uVar11;
  
  uVar11 = DAT_140088708;
  if (5 < DAT_140088708) {
    uVar2 = 0x10;
    cVar1 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpiVhdControlObjectDeviceControlHandler",0x10a0,uVar2 - 0xb,uVar2,
                  "VhdmpiVhdControlObjectDeviceControlHandler: enter... VirtualDisk %p");
      uVar11 = DAT_140088708;
    }
  }
  p_Var10 = *(_GUID **)(param_2 + 0xb8);
  p_Var6 = (_IRP *)(ulonglong)*(uint *)(p_Var10 + 0x18);
  p_Var9 = p_Var6;
  uVar2 = VhdmpiVhdControlObjectFilter(param_1,*(uint *)(p_Var10 + 0x18));
  if (-1 < (int)uVar2) {
    uVar2 = (uint)p_Var9;
    if (uVar2 < 0x2d19c3) {
      if (uVar2 == 0x2d19c2) {
        uVar2 = VhdmpiEnumerateUserMetadataHandler(param_1,param_2);
      }
      else if (uVar2 < 0x2d1961) {
        if (uVar2 == 0x2d1960) {
          uVar5 = Feature_998134073__private_IsEnabledDeviceUsageNoInline();
          if (((int)uVar5 == 0) || (DAT_14008f3c0 != '\0')) {
            VhdmpiEnableSingleStepAsyncOp((longlong)param_1);
LAB_14001ad8f:
            uVar2 = 0;
            goto LAB_14001b30f;
          }
          goto LAB_14001ad7d;
        }
        if (uVar2 < 0x2d1945) {
          if (uVar2 == 0x2d1944) goto LAB_14001ad25;
          if (uVar2 != 0x41018) {
            if (uVar2 == 0x2d191c) {
              uVar2 = VhdmpiSurfaceVirtualDisk(param_1,param_2);
              if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
                 (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
                _Var7 = 0x10b3;
                pcVar3 = 
                "VhdmpiVhdControlObjectDeviceControlHandler: surface request failed (0x%08x)";
                goto LAB_14001ac57;
              }
            }
            else if (uVar2 == 0x2d1920) {
              uVar2 = VhdmpiUnsurfaceVirtualDisk(param_1,p_Var6,0);
              if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
                 (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
                _Var7 = 0x10c1;
                pcVar3 = 
                "VhdmpiVhdControlObjectDeviceControlHandler: unsurface request failed (0x%08x)";
                goto LAB_14001ac57;
              }
            }
            else {
              if (uVar2 == 0x2d1924) goto LAB_14001ad25;
              if (uVar2 == 0x2d1930) {
                uVar2 = VhdmpiGetOperationProgress(param_1,param_2);
                if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
                   (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
                  _Var7 = 0x10de;
                  pcVar3 = 
                  "VhdmpiVhdControlObjectDeviceControlHandler: query operation progress request failed (0x%08x)"
                  ;
                  goto LAB_14001ac57;
                }
              }
              else if (uVar2 == 0x2d1934) {
                uVar2 = VhdmpiQueryVirtualDiskName(param_1,param_2);
                if ((int)uVar2 < 0) {
                  if (uVar2 == 0x80000005) {
                    if ((DAT_140088708 < 6) || (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 == '\0')
                       ) goto LAB_14001b30f;
                    _Var7 = 0x110a;
                    pcVar3 = 
                    "VhdmpiVhdControlObjectDeviceControlHandler: query virtual disk name request failed (0x%08x)"
                    ;
                    iVar8 = 5;
                    goto LAB_14001ab4a;
                  }
                  if ((2 < DAT_140088708) && (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0'))
                  {
                    _Var7 = 0x1111;
                    pcVar3 = 
                    "VhdmpiVhdControlObjectDeviceControlHandler: query virtual disk name request failed (0x%08x)"
                    ;
                    goto LAB_14001ac57;
                  }
                }
              }
              else {
                if (uVar2 != 0x2d1940) goto LAB_14001b382;
                uVar2 = VhdmpiGetMetaInformation(param_1,param_2);
                if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
                   (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
                  _Var7 = 0x10fb;
                  pcVar3 = 
                  "VhdmpiVhdControlObjectDeviceControlHandler: query virtual disk metadata request failed (0x%08x)"
                  ;
                  goto LAB_14001ac57;
                }
              }
            }
            goto LAB_14001b307;
          }
          uVar4 = VhdmpiGetInternalScsiAddress((longlong)param_1,(longlong)param_2);
          uVar2 = (uint)uVar4;
          if (((-1 < (int)uVar2) || (DAT_140088708 < 3)) ||
             (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 == '\0')) goto LAB_14001b307;
          _Var7 = 0x117d;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: SCSI get address request failed (0x%08x)";
        }
        else {
          if (((uVar2 != 0x2d1948) && (uVar2 != 0x2d194c)) &&
             ((uVar2 != 0x2d1950 && ((uVar2 != 0x2d1954 && (iVar8 = uVar2 - 0x2d1958, iVar8 != 0))))
             )) {
LAB_14001acd6:
            if (iVar8 != 4) goto LAB_14001b382;
            uVar2 = VhdmpiCompleteOperation(param_1,param_2);
            if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
               (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
              _Var7 = 0x10ed;
              pcVar3 = 
              "VhdmpiControlObjectDeviceControlHandler: query operation progress request failed (0x%08x)"
              ;
              goto LAB_14001ac57;
            }
            goto LAB_14001b307;
          }
LAB_14001ad25:
          uVar2 = VhdmpiStartVirtualDiskAsyncOp(param_1,param_2);
          if (((-1 < (int)uVar2) || (DAT_140088708 < 3)) ||
             (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 == '\0')) goto LAB_14001b307;
          _Var7 = 0x1126;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: async meta operation request failed (0x%08x)"
          ;
        }
LAB_14001ac57:
        TraceEvents("VhdmpiVhdControlObjectDeviceControlHandler",_Var7,2,4,pcVar3);
      }
      else if (uVar2 < 0x2d197d) {
        if (uVar2 == 0x2d197c) {
          uVar2 = VhdmpiEnableTracking(param_1,(longlong)param_2);
          if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
             (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
            _Var7 = 0x118d;
            pcVar3 = 
            "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_CTLOG_ENABLE_TRACKING failed (0x%08x). Context = %p. VirtualDisk = %p."
            ;
            goto LAB_14001ae98;
          }
        }
        else {
          if (uVar2 == 0x2d1964) {
            uVar5 = Feature_998134073__private_IsEnabledDeviceUsageNoInline();
            if (((int)uVar5 == 0) || (DAT_14008f3c0 != '\0')) {
              VhdmpiDisableSingleStepAsyncOp((longlong)param_1);
              goto LAB_14001ad8f;
            }
LAB_14001ad7d:
            uVar2 = 0xc0000010;
            goto LAB_14001b30f;
          }
          if (uVar2 == 0x2d1968) {
            uVar5 = Feature_998134073__private_IsEnabledDeviceUsageNoInline();
            if (((int)uVar5 != 0) && (DAT_14008f3c0 == '\0')) goto LAB_14001ad7d;
            uVar4 = VhdmpiSingleStepAsyncOp((longlong)param_1);
            uVar2 = (uint)uVar4;
          }
          else if (uVar2 == 0x2d196c) {
            uVar5 = Feature_998134073__private_IsEnabledDeviceUsageNoInline();
            if (((int)uVar5 != 0) && (DAT_14008f3c0 == '\0')) goto LAB_14001ad7d;
            uVar4 = VhdmpiGetSingleStepAsyncOpParameters((longlong)param_1,(longlong)param_2);
            uVar2 = (uint)uVar4;
          }
          else {
            if (uVar2 == 0x2d1970) {
              cVar1 = '\x01';
            }
            else {
              iVar8 = uVar2 - 0x2d1974;
              cVar1 = '\0';
              if (iVar8 != 0) goto LAB_14001acd6;
            }
            uVar4 = VhdmpiLockUnlockVirtualDiskTopology((longlong)param_1,p_Var6,cVar1);
            uVar2 = (uint)uVar4;
          }
        }
      }
      else if (uVar2 == 0x2d1980) {
        uVar5 = VhdmpiDisableTracking((longlong)param_1,(longlong)param_2,0,p_Var10);
        uVar2 = (uint)uVar5;
        if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
           (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
          _Var7 = 0x119c;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_CTLOG_DISABLE_TRACKING failed (0x%08x). Context = %p. VirtualDisk = %p."
          ;
LAB_14001ae98:
          TraceEvents("VhdmpiVhdControlObjectDeviceControlHandler",_Var7,2,4,pcVar3);
        }
      }
      else if (uVar2 == 0x2d1988) {
        uVar2 = VhdmpiGetCTLogInformation((longlong)param_1,(longlong)param_2);
        if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
           (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
          _Var7 = 0x11ba;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_CTLOG_QUERY_INFO failed (0x%08x). Context = %p. VirtualDisk = %p."
          ;
          goto LAB_14001ae98;
        }
      }
      else if (uVar2 == 0x2d198c) {
        uVar4 = VhdmpiCTlogSetVirtualDiskParameters((longlong)param_1,(longlong)param_2);
        uVar2 = (uint)uVar4;
        if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
           (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
          _Var7 = 0x11c9;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_SET_CTLOG_VIRTUAL_DISK_PARAMETERS failed (0x%08x). Context = %p. VirtualDisk = %p."
          ;
          goto LAB_14001ae98;
        }
      }
      else if (uVar2 == 0x2d1990) {
        uVar2 = VhdmpiMultiStageSwitchLogFile(param_1,(longlong)param_2);
        if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
           (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
          _Var7 = 0x11ab;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_CTLOG_MS_CHANGE_FILE failed (0x%08x). Context = %p. VirtualDisk = %p."
          ;
          goto LAB_14001ae98;
        }
      }
      else if (uVar2 == 0x2d1994) {
        uVar2 = VhdmpiVhdSetStartAsyncOp(param_1,param_2);
        if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
           (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
          _Var7 = 0x11d8;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_CTLOG_EXTRACT_SNAPSHOTS_VHDSET failed (0x%08x). Context = %p. VirtualDisk = %p."
          ;
          goto LAB_14001ae98;
        }
      }
      else {
        if (uVar2 != 0x2d1998) goto LAB_14001b382;
        uVar2 = VhdmpiAbortMultiStageSwitchLogFile((longlong)param_1,(longlong)param_2);
        if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
           (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
          _Var7 = 0x11e7;
          pcVar3 = 
          "VhdmpiVhdControlObjectDeviceControlHandler: IOCTL_STORAGE_CTLOG_ABORT_MS_CHANGE_FILE failed (0x%08x). Context = %p. VirtualDisk = %p."
          ;
          goto LAB_14001ae98;
        }
      }
    }
    else if (uVar2 < 0x2d1a29) {
      if (uVar2 == 0x2d1a28) {
        uVar4 = VhdmpiVirtualDiskCancelIo((longlong)param_1,p_Var6,(ulonglong)p_Var9,p_Var10);
        uVar2 = (uint)uVar4;
      }
      else if (uVar2 < 0x2d1a01) {
        if (uVar2 == 0x2d1a00) {
          uVar5 = VhdmpiValidateVirtualDiskSurface((longlong)param_1,(longlong)param_2);
          uVar2 = (uint)uVar5;
          if ((((int)uVar2 < 0) && (2 < DAT_140088708)) &&
             (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 != '\0')) {
            _Var7 = 0x10cf;
            pcVar3 = "VhdmpiVhdControlObjectDeviceControlHandler: validate request failed (0x%08x)";
            goto LAB_14001ac57;
          }
        }
        else if (uVar2 == 0x2d19c6) {
          uVar2 = VhdmpiGetUserMetadataHandler(param_1,param_2);
        }
        else if (uVar2 == 0x2d19c9) {
          uVar2 = VhdmpiSetUserMetadataHandler(param_1,param_2);
        }
        else if (uVar2 == 0x2d19cc) {
          uVar2 = VhdmpiDeleteUserMetadataHandler(param_1,param_2);
        }
        else if (uVar2 == 0x2d19d2) {
          uVar2 = VhdmpiReadVirtualDiskData(param_1,param_2);
        }
        else if (uVar2 == 0x2d19d4) {
          uVar2 = VhdmpiAddVirtualDiskParent(param_1,param_2);
        }
        else if (uVar2 == 0x2d19e8) {
          uVar2 = VhdmpiRctQueryChanges(param_1,param_2);
        }
        else {
          if (uVar2 != 0x2d19ec) goto LAB_14001b382;
          uVar2 = VhdmpiSetVirtualDiskOptimizations(param_1,param_2);
        }
      }
      else if (uVar2 == 0x2d1a04) {
        if (*(int *)(p_Var10 + 0x10) == 1) {
          uVar5 = 0;
          uVar2 = VhdmpiValidateMetadataAccessForHandle(param_1,'\0');
          if (-1 < (int)uVar2) {
            param_1[0x118] = (_VHD_HANDLE_CONTEXT)(**(char **)(param_2 + 0x18) != (char)uVar5);
            *(ulonglong *)(param_2 + 0x38) = *(ulonglong *)(param_2 + 0x38) & uVar5;
            uVar2 = 0;
          }
        }
        else {
          uVar2 = 0xc000000d;
        }
      }
      else if (uVar2 == 0x2d1a08) {
        uVar2 = VhdmpiProcessRawScsiCommand(param_1,param_2);
      }
      else if (uVar2 == 0x2d1a10) {
        uVar2 = VhdmpiSetSurfaceCachePolicy(param_1,param_2);
      }
      else if (uVar2 == 0x2d1a14) {
        uVar2 = VhdmpiSetVirtualDiskQoSPolicy((longlong)param_1,(longlong)param_2,(void **)0x0);
      }
      else if (uVar2 == 0x2d1a18) {
        uVar2 = VhdmpiGetVirtualDiskQoSStatus(param_1,param_2);
      }
      else {
        if (uVar2 != 0x2d1a24) goto LAB_14001b382;
        uVar2 = VhdmpiEnableResiliency(param_1,p_Var6);
      }
    }
    else if (uVar2 < 0x2d1a59) {
      if (uVar2 == 0x2d1a58) {
LAB_14001b2fa:
        uVar2 = VhdmpiVhdSetStartAsyncOp(param_1,param_2);
      }
      else if (uVar2 == 0x2d1a2c) {
        uVar4 = VhdmpiVirtualDiskResumeIo((longlong)param_1,p_Var6,0,p_Var10);
        uVar2 = (uint)uVar4;
      }
      else {
        if (uVar2 != 0x2d1a40) {
          if ((((uVar2 != 0x2d1a44) && (uVar2 != 0x2d1a48)) && (uVar2 != 0x2d1a4c)) &&
             (uVar2 != 0x2d1a54)) {
LAB_14001b382:
            uVar2 = 0xc00000bb;
            if ((uVar11 < 3) || (cVar1 = _tlgKeywordOn(0x140088708,4), cVar1 == '\0'))
            goto LAB_14001b30f;
            _Var7 = 0x123e;
            pcVar3 = 
            "VhdmpiVhdControlObjectDeviceControlHandler: unknown ioctl request failed (0x%08x)";
            iVar8 = 2;
LAB_14001ab4a:
            TraceEvents("VhdmpiVhdControlObjectDeviceControlHandler",_Var7,iVar8,4,pcVar3);
            goto LAB_14001b30f;
          }
          goto LAB_14001b2fa;
        }
        uVar2 = VhdmpiQueryVhdSet(param_1,(longlong)param_2);
      }
    }
    else {
      if ((uVar2 == 0x2d1a5c) || (uVar2 == 0x2d1a60)) goto LAB_14001b2fa;
      if (uVar2 == 0x2d1a64) {
        uVar2 = VhdmpiVhdSetTestCdp((longlong)param_1,(longlong)param_2);
      }
      else {
        if (uVar2 == 0x2d1a68) goto LAB_14001b2fa;
        if (uVar2 == 0x2d1a80) {
          uVar2 = VhdmpiRecoverVirtualDiskV2(param_1,param_2);
        }
        else {
          if (uVar2 != 0x2d5a0c) goto LAB_14001b382;
          uVar2 = VhdmpiLoadBAT(param_1,param_2);
        }
      }
    }
  }
LAB_14001b307:
  if (uVar2 == 0x103) {
    return 0x103;
  }
LAB_14001b30f:
  *(uint *)(param_2 + 0x30) = uVar2;
  IofCompleteRequest(param_2,0);
  return uVar2;
}


////////// VhdmpiNonPnpDeviceIrpHandler @ 14001b3f4 //////////

/* long __cdecl VhdmpiNonPnpDeviceIrpHandler(struct _DEVICE_OBJECT * __ptr64,struct _IRP * __ptr64)
    */

long __cdecl VhdmpiNonPnpDeviceIrpHandler(_DEVICE_OBJECT *param_1,_IRP *param_2)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  uint uVar4;
  char local_res8 [8];
  
  local_res8[0] = '\x01';
  cVar1 = **(char **)(param_2 + 0xb8);
  if ((cVar1 == '\0') || (cVar1 == '\x02')) {
LAB_14001b4db:
    iVar2 = 0;
  }
  else if (cVar1 == '\x03') {
    uVar3 = VhdmpiNonPnpRead((longlong)param_1,(longlong)param_2);
    iVar2 = (int)uVar3;
  }
  else if (cVar1 == '\x04') {
    uVar3 = VhdmpiNonPnpWrite((longlong)param_1,(longlong)param_2);
    iVar2 = (int)uVar3;
  }
  else if (cVar1 == '\t') {
    iVar2 = VhdmpiNonPnpFlushBuffers((longlong)param_1,(longlong)param_2);
  }
  else if (cVar1 == '\x0e') {
    uVar3 = VhdmpiNonPnpDeviceControl(param_1,param_2,local_res8);
    iVar2 = (int)uVar3;
  }
  else {
    if (cVar1 == '\x12') goto LAB_14001b4db;
    iVar2 = -0x3ffffff0;
    if (DAT_140088708 < 3) goto LAB_14001b4ec;
    uVar4 = 0x80000;
    cVar1 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar1 == '\0') goto LAB_14001b4ec;
    TraceEvents("VhdmpiNonPnpDeviceIrpHandler",0x42b,2,uVar4,"Log status 0x%08X: major %d minor %d")
    ;
    iVar2 = -0x3ffffff0;
  }
  if (local_res8[0] == '\0') {
    return iVar2;
  }
  if (iVar2 == 0x103) {
    return 0x103;
  }
LAB_14001b4ec:
  *(int *)(param_2 + 0x30) = iVar2;
  IofCompleteRequest(param_2,0);
  return iVar2;
}


////////// VhdmpiNonPnpDeviceControl @ 140019710 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong VhdmpiNonPnpDeviceControl(_DEVICE_OBJECT *param_1,_IRP *param_2,undefined1 *param_3)

{
  int iVar1;
  undefined4 *puVar2;
  int *_Dst;
  ulonglong *puVar3;
  undefined1 auVar4 [16];
  undefined8 uVar5;
  undefined8 uVar6;
  char cVar7;
  long lVar8;
  uint uVar9;
  uint uVar10;
  undefined4 extraout_var;
  char *pcVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint *puVar14;
  undefined8 *puVar15;
  undefined4 uVar16;
  ushort *_Src;
  longlong lVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  uint uVar20;
  undefined1 auStackY_108 [32];
  undefined8 in_stack_ffffffffffffff30;
  undefined8 local_b8;
  ushort local_b0;
  undefined2 uStack_ae;
  undefined4 uStack_ac;
  undefined8 uStack_a8;
  uint local_a0;
  ulonglong local_98;
  ulonglong local_90;
  undefined1 local_88;
  undefined6 uStack_87;
  undefined1 uStack_81;
  undefined1 uStack_80;
  undefined7 uStack_7f;
  undefined8 local_78;
  ulonglong uStack_70;
  ushort local_68 [4];
  undefined8 local_60;
  undefined4 local_58;
  int local_54;
  undefined4 local_50;
  ulonglong local_48;
  
  local_48 = __security_cookie ^ (ulonglong)auStackY_108;
  lVar8 = VhdmpiDiskDeviceControlHandler(param_1,param_2);
  if (lVar8 != -0x3fffffea) {
    *param_3 = 0;
    return CONCAT44(extraout_var,lVar8);
  }
  *param_3 = 1;
  cVar7 = ExAcquireRundownProtection(param_1 + 0x158);
  uVar18 = -(ulonglong)(cVar7 != '\0') & (ulonglong)(param_1 + 0x158);
  if (uVar18 == 0) {
    if (2 < DAT_140088708) {
      uVar20 = 0x80000;
      cVar7 = _tlgKeywordOn(0x140088708,0x80000);
      if (cVar7 != '\0') {
        TraceEvents("VhdmpiNonPnpDeviceControl",0x285,2,uVar20,"Return with status 0x%08X");
      }
    }
    return 0xc00000c0;
  }
  lVar17 = *(longlong *)(param_2 + 0xb8);
  puVar14 = (uint *)(lVar17 + 8);
  iVar1 = *(int *)(lVar17 + 0x18);
  if (iVar1 == 0x70000) {
    if (0x17 < *puVar14) {
      uVar16 = *(undefined4 *)(*(longlong *)(param_1 + 0x168) + 0x48);
      uVar13 = VhdmpiNonPnpGetEffectiveDiskSize((longlong)param_1);
      puVar3 = *(ulonglong **)(param_2 + 0x18);
      uVar13 = uVar13 >> ((byte)*(undefined4 *)(*(longlong *)(param_1 + 0x168) + 0x4c) & 0x3f);
      auVar4._8_8_ = 0;
      auVar4._0_8_ = uVar13;
      lVar17 = SUB168(ZEXT816(0x515565a6aabafc1) * auVar4,8);
      *puVar3 = (uVar13 - lVar17 >> 1) + lVar17 >> 0xd;
      *(undefined4 *)(puVar3 + 1) = 0xc;
      *(undefined4 *)((longlong)puVar3 + 0xc) = 0xff;
      *(undefined4 *)(puVar3 + 2) = 0x3f;
      *(undefined4 *)((longlong)puVar3 + 0x14) = uVar16;
      *(undefined8 *)(param_2 + 0x38) = 0x18;
      goto LAB_14001a0ec;
    }
    if (2 < DAT_140088708) {
      uVar20 = 0x80000;
      cVar7 = _tlgKeywordOn(0x140088708,0x80000);
      if (cVar7 != '\0') {
        uVar9 = 0x2d8;
        goto LAB_14001a041;
      }
    }
    goto LAB_14001a06c;
  }
  if (iVar1 == 0x70024) {
    uVar20 = -(uint)((*(uint *)(*(longlong *)(param_1 + 0x160) + 0x38) & 0x100) != 0) & 0xc00000a2;
LAB_14001a003:
    ExReleaseRundownProtection(uVar18);
    uVar18 = (ulonglong)uVar20;
  }
  else {
    if (iVar1 == 0x7405c) {
      if (7 < *puVar14) {
        uVar13 = VhdmpiNonPnpGetEffectiveDiskSize((longlong)param_1);
        **(ulonglong **)(param_2 + 0x18) = uVar13;
        *(undefined8 *)(param_2 + 0x38) = 8;
        goto LAB_14001a0ec;
      }
      if (2 < DAT_140088708) {
        uVar20 = 0x80000;
        cVar7 = _tlgKeywordOn(0x140088708,0x80000);
        if (cVar7 != '\0') {
          uVar9 = 0x2ed;
          goto LAB_14001a041;
        }
      }
    }
    else {
      if (iVar1 == 0x2d1400) {
        if (*(uint *)(lVar17 + 0x10) < 8) {
          if (DAT_140088708 < 3) goto LAB_140019d87;
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 == '\0') goto LAB_140019d87;
          uVar9 = 0x2f9;
          goto LAB_140019d5c;
        }
        _Dst = *(int **)(param_2 + 0x18);
        iVar1 = *_Dst;
        if (((iVar1 != 4) && (iVar1 != 6)) && ((iVar1 == 7 || (iVar1 != 8)))) {
          if (DAT_140088708 < 3) goto LAB_140019e5a;
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 == '\0') goto LAB_140019e5a;
          uVar9 = 0x30b;
          pcVar11 = "Return with status 0x%08X: prop id %d";
LAB_140019e36:
          TraceEvents("VhdmpiNonPnpDeviceControl",(ulonglong)uVar9,2,uVar20,pcVar11);
LAB_140019e5a:
          ExReleaseRundownProtection(uVar18);
          return 0xc00000bb;
        }
        if (_Dst[1] == 1) goto LAB_14001a0ec;
        uVar13 = 0;
        if (_Dst[1] != 0) {
          if (DAT_140088708 < 3) goto LAB_140019e5a;
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 == '\0') goto LAB_140019e5a;
          uVar9 = 0x313;
          pcVar11 = "Return with status 0x%08X: qt %d";
          goto LAB_140019e36;
        }
        uVar20 = *puVar14;
        if (uVar20 < 8) {
          if (2 < DAT_140088708) {
            uVar20 = 0x80000;
            cVar7 = _tlgKeywordOn(0x140088708,0x80000);
            if (cVar7 != '\0') {
              uVar9 = 0x317;
              goto LAB_14001a041;
            }
          }
          goto LAB_14001a06c;
        }
        uVar9 = 0;
        if (iVar1 == 4) {
          local_50 = 1;
          local_58 = 1;
          local_60 = CONCAT44((*(char *)(*(longlong *)(param_1 + 0x160) + 0x2ad) != '\0') + 1,2);
          local_54 = (*(char *)(*(longlong *)(param_1 + 0x160) + 0x2ae) != '\0') + 1;
LAB_140019f65:
          _Src = local_68;
          uVar9 = 0x1c;
          local_68[0] = 0x1c;
          local_68[1] = 0;
          local_68[2] = 0x1c;
          local_68[3] = 0;
          uVar10 = 0x1c;
          if (uVar20 < 0x1c) {
            uVar10 = uVar20;
          }
LAB_140019f84:
          uVar13 = (ulonglong)uVar10;
          memmove(_Dst,_Src,uVar13);
        }
        else {
          if (iVar1 == 6) {
            local_60 = 0;
            local_50 = 0;
            local_58 = *(undefined4 *)(*(longlong *)(param_1 + 0x160) + 0x2a0);
            local_54 = *(int *)(*(longlong *)(param_1 + 0x160) + 0x2a4);
            goto LAB_140019f65;
          }
          if (iVar1 == 8) {
            uStack_ac = 0xc;
            uVar9 = 0xc;
            local_b0 = 0xc;
            uStack_ae = 0;
            uVar10 = uVar9;
            if (uVar20 < 0xc) {
              uVar10 = uVar20;
            }
            uStack_a8._0_4_ = (uint)*(byte *)(*(longlong *)(param_1 + 0x160) + 0x2aa);
            _Src = &local_b0;
            goto LAB_140019f84;
          }
        }
        *(ulonglong *)(param_2 + 0x38) = uVar13;
        uVar20 = -(uint)((uint)uVar13 < uVar9) & 0x80000005;
        goto LAB_14001a003;
      }
      if (iVar1 == 0x2d9404) {
        uVar20 = *(uint *)(lVar17 + 0x10);
        lVar17 = *(longlong *)(param_2 + 0x18);
        if (((0x1b < uVar20) && (*(uint *)(lVar17 + 0xc) <= uVar20)) &&
           (*(uint *)(lVar17 + 0x10) <= uVar20 - *(uint *)(lVar17 + 0xc))) {
          uVar9 = *(uint *)(lVar17 + 0x14);
          if ((uVar9 <= uVar20) && (*(uint *)(lVar17 + 0x18) <= uVar20 - uVar9)) {
            if (*(int *)(lVar17 + 4) == 1) {
              local_78 = 0;
              uStack_70 = 0;
              if ((*(uint *)(lVar17 + 8) & 1) == 0) {
                puVar15 = (undefined8 *)((ulonglong)uVar9 + lVar17);
                uVar20 = *(uint *)(lVar17 + 0x18) >> 4;
              }
              else {
                uStack_70 = VhdmpiNonPnpGetEffectiveDiskSize((longlong)param_1);
                puVar15 = &local_78;
                uVar20 = 1;
              }
              uVar13 = 0;
              local_b0 = (ushort)puVar15;
              uStack_ae = (undefined2)((ulonglong)puVar15 >> 0x10);
              uStack_ac = (undefined4)((ulonglong)puVar15 >> 0x20);
              while( true ) {
                local_a0 = (uint)uVar13;
                if (uVar20 <= local_a0) break;
                local_b8 = 0;
                local_98 = 0;
                uVar12 = VhdmpiNonPnpTranslateRange
                                   ((longlong)param_1,puVar15[uVar13 * 2],puVar15[uVar13 * 2 + 1],
                                    &local_b8,&local_98);
                uVar19 = uVar12 & 0xffffffff;
                uVar13 = local_98;
                if ((int)uVar12 < 0) {
                  if (2 < DAT_140088708) {
                    uVar20 = 0x80000;
                    cVar7 = _tlgKeywordOn(0x140088708,0x80000);
                    if (cVar7 != '\0') {
                      uVar9 = 0x376;
                      pcVar11 = 
                      "Return with status 0x%08X [VhdmpiNonPnpTranslateRange( Device, Range.StartingOffset, Range.LengthInBytes, &Lba, &RemainingSectorCount)]"
                      ;
LAB_140019cd6:
                      TraceEvents("VhdmpiNonPnpDeviceControl",(ulonglong)uVar9,2,uVar20,pcVar11);
                    }
                  }
                  goto LAB_140019cf7;
                }
                while (local_90 = uVar13, uVar13 != 0) {
                  uVar16 = (undefined4)uVar13;
                  local_68[0] = 0x1600;
                  local_68[1] = 0x1000;
                  local_68[2] = 0;
                  local_68[3] = 0;
                  local_54 = 0;
                  if (0xffffffff < uVar13) {
                    uVar16 = 0xffffffff;
                  }
                  local_60 = CONCAT71(CONCAT61(CONCAT51(CONCAT41(CONCAT31(CONCAT21(CONCAT11((char)
                                                  local_b8,local_b8._1_1_),local_b8._2_1_),
                                                  local_b8._3_1_),local_b8._4_1_),local_b8._5_1_),
                                               local_b8._6_1_),local_b8._7_1_);
                  uStack_87 = 0;
                  uStack_7f = 0;
                  local_98 = CONCAT44(local_98._4_4_,uVar16);
                  local_58 = CONCAT13((char)uVar16,
                                      (int3)CONCAT31(CONCAT21((short)((uint)uVar16 >> 8),
                                                              (char)((uint)uVar16 >> 0x10)),
                                                     (char)((uint)uVar16 >> 0x18)));
                  local_88 = 0x42;
                  uStack_81 = 0;
                  uStack_80 = 0x18;
                  uVar9 = VhdmpiNonPnpIo((longlong)param_1,(longlong)param_2,0,local_68,0x18,
                                         (undefined4 *)&local_88,10,in_stack_ffffffffffffff30,'\x01'
                                        );
                  uVar19 = (ulonglong)uVar9;
                  if ((int)uVar9 < 0) {
                    if (DAT_140088708 < 3) goto LAB_140019cf7;
                    uVar20 = 0x80000;
                    cVar7 = _tlgKeywordOn(0x140088708,0x80000);
                    if (cVar7 == '\0') goto LAB_140019cf7;
                    uVar9 = 0x397;
                    pcVar11 = 
                    "Return with status 0x%08X [VhdmpiNonPnpIo( Device, Irp, nullptr, Buffer, sizeof(Buffer), Cdb, 10, SrbFlags, true)]"
                    ;
                    goto LAB_140019cd6;
                  }
                  uVar13 = local_90 - (local_98 & 0xffffffff);
                }
                puVar15 = (undefined8 *)CONCAT44(uStack_ac,CONCAT22(uStack_ae,local_b0));
                uVar13 = (ulonglong)(local_a0 + 1);
              }
              goto LAB_14001a0ec;
            }
            if (DAT_140088708 < 3) goto LAB_140019e5a;
            uVar20 = 0x80000;
            cVar7 = _tlgKeywordOn(0x140088708,0x80000);
            if (cVar7 == '\0') goto LAB_140019e5a;
            uVar9 = 0x3a1;
            pcVar11 = "Return with status 0x%08X: action %d";
            goto LAB_140019e36;
          }
        }
        if (DAT_140088708 < 3) goto LAB_140019d87;
        uVar20 = 0x80000;
        cVar7 = _tlgKeywordOn(0x140088708,0x80000);
        if (cVar7 == '\0') goto LAB_140019d87;
        uVar9 = 0x352;
LAB_140019d5c:
        TraceEvents("VhdmpiNonPnpDeviceControl",(ulonglong)uVar9,2,uVar20,
                    "Return with status 0x%08X");
LAB_140019d87:
        ExReleaseRundownProtection(uVar18);
        return 0xc000000d;
      }
      if (iVar1 == 0x4d0000) {
        uVar5 = *(undefined8 *)(*(longlong *)(param_1 + 0x168) + 0x970);
        uVar6 = *(undefined8 *)(*(longlong *)(param_1 + 0x168) + 0x978);
        if (1 < *puVar14) {
          **(undefined2 **)(param_2 + 0x18) = 0x10;
          *(undefined8 *)(param_2 + 0x38) = 2;
          if (0xf < (ulonglong)*puVar14 - 2) {
            lVar17 = *(longlong *)(param_2 + 0x18);
            *(undefined8 *)(lVar17 + 2) = uVar5;
            *(undefined8 *)(lVar17 + 10) = uVar6;
            *(longlong *)(param_2 + 0x38) = *(longlong *)(param_2 + 0x38) + 0x10;
            uStack_a8 = CONCAT44(uStack_a8._4_4_,(uint)uStack_a8);
            goto LAB_14001a0ec;
          }
          if (DAT_140088708 < 3) goto LAB_140019a77;
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 == '\0') goto LAB_140019a77;
          uVar9 = 0x2b1;
LAB_140019a4c:
          TraceEvents("VhdmpiNonPnpDeviceControl",(ulonglong)uVar9,2,uVar20,
                      "Return with status 0x%08X");
LAB_140019a77:
          ExReleaseRundownProtection(uVar18);
          return 0x80000005;
        }
        if (2 < DAT_140088708) {
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 != '\0') {
            uVar9 = 0x2ab;
            goto LAB_14001a041;
          }
        }
      }
      else if (iVar1 == 0x4d0008) {
        if (1 < *puVar14) {
          **(undefined2 **)(param_2 + 0x18) = 0x72;
          *(undefined8 *)(param_2 + 0x38) = 2;
          if (0x71 < (ulonglong)*puVar14 - 2) {
            local_b0 = 0;
            uStack_ac = 0;
            uStack_ae = 0x72;
            uStack_a8 = *(longlong *)(param_2 + 0x18) + 2;
            VhdmpiNonPnpBuildPath
                      ((_UNICODE_STRING *)&local_b0,L"Device",
                       (uint *)(*(longlong *)(param_1 + 0x168) + 0x970));
            *(ulonglong *)(param_2 + 0x38) = *(longlong *)(param_2 + 0x38) + (ulonglong)local_b0;
            goto LAB_14001a0ec;
          }
          if (DAT_140088708 < 3) goto LAB_140019a77;
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 == '\0') goto LAB_140019a77;
          uVar9 = 0x296;
          goto LAB_140019a4c;
        }
        if (2 < DAT_140088708) {
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 != '\0') {
            uVar9 = 0x28f;
            goto LAB_14001a041;
          }
        }
      }
      else if (iVar1 == 0x4d000c) {
        if (5 < *puVar14) {
          puVar2 = *(undefined4 **)(param_2 + 0x18);
          *puVar2 = 0;
          *(undefined2 *)(puVar2 + 1) = 0;
          *(undefined8 *)(param_2 + 0x38) = 6;
          uStack_a8 = CONCAT44(uStack_a8._4_4_,(uint)uStack_a8);
          goto LAB_14001a0ec;
        }
        if (2 < DAT_140088708) {
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 != '\0') {
            uVar9 = 700;
            goto LAB_14001a041;
          }
        }
      }
      else {
        if (iVar1 != 0x4d0018) {
          uVar19 = 0xc0000010;
          if (2 < DAT_140088708) {
            uVar20 = 0x80000;
            cVar7 = _tlgKeywordOn(0x140088708,0x80000);
            if (cVar7 != '\0') {
              TraceEvents("VhdmpiNonPnpDeviceControl",0x3a6,2,uVar20,
                          "Return with status 0x%08X: ioctl %#x");
            }
          }
LAB_140019cf7:
          ExReleaseRundownProtection(uVar18);
          return uVar19;
        }
        uVar5 = *(undefined8 *)(*(longlong *)(param_1 + 0x168) + 0x978);
        if (0xf < *puVar14) {
          puVar15 = *(undefined8 **)(param_2 + 0x18);
          *puVar15 = *(undefined8 *)(*(longlong *)(param_1 + 0x168) + 0x970);
          puVar15[1] = uVar5;
          *(undefined8 *)(param_2 + 0x38) = 0x10;
          uStack_a8 = CONCAT44(uStack_a8._4_4_,(uint)uStack_a8);
LAB_14001a0ec:
          ExReleaseRundownProtection(uVar18);
          return 0;
        }
        if (2 < DAT_140088708) {
          uVar20 = 0x80000;
          cVar7 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar7 != '\0') {
            uVar9 = 0x2c9;
LAB_14001a041:
            TraceEvents("VhdmpiNonPnpDeviceControl",(ulonglong)uVar9,2,uVar20,
                        "Return with status 0x%08X");
          }
        }
      }
    }
LAB_14001a06c:
    ExReleaseRundownProtection(uVar18);
    uVar18 = 0xc0000023;
  }
  return uVar18;
}


////////// VhdmpAdapterControl @ 140045d10 //////////

/* enum _SCSI_ADAPTER_CONTROL_STATUS __cdecl VhdmpAdapterControl(void * __ptr64,enum
   _SCSI_ADAPTER_CONTROL_TYPE,void * __ptr64) */

_SCSI_ADAPTER_CONTROL_STATUS __cdecl
VhdmpAdapterControl(void *param_1,_SCSI_ADAPTER_CONTROL_TYPE param_2,void *param_3)

{
  _SCSI_ADAPTER_CONTROL_STATUS _Var1;
  
  if (param_2 == 0) {
    *(undefined2 *)((longlong)param_3 + 5) = 0x101;
    *(undefined1 *)((longlong)param_3 + 4) = 1;
    _Var1 = 0;
  }
  else {
    _Var1 = 0;
    if ((param_2 != 1) && (_Var1 = 0, param_2 != 2)) {
      _Var1 = 1;
    }
  }
  return _Var1;
}


////////// VhdmpResetBus @ 140045d40 //////////

/* unsigned char __cdecl VhdmpResetBus(void * __ptr64,unsigned long) */

uchar __cdecl VhdmpResetBus(void *param_1,ulong param_2)

{
  char cVar1;
  
  if (4 < DAT_140088708) {
    cVar1 = _tlgKeywordOn(0x140088708,1);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpResetBus",0x87d,4,1,"VhdmpResetBus");
    }
  }
  return '\x01';
}


////////// VhdmpInitialize @ 140048e50 //////////

bool VhdmpInitialize(undefined8 param_1)

{
  int iVar1;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined8 local_2c;
  undefined8 uStack_24;
  undefined8 local_1c;
  undefined4 local_14;
  
  local_1c = 0;
  local_14 = 0;
  local_38 = 8;
  local_34 = 0x28;
  local_2c = 0;
  uStack_24 = 0;
  local_30 = 0x21;
  iVar1 = StorPortExtendedFunction(0xe,param_1,0,&local_38);
  return iVar1 == 0;
}


////////// VhdmpFindAdapter @ 1400b4d10 //////////

undefined4 VhdmpFindAdapter(_VHD_ADAPTER_EXTENSION *param_1)

{
  _VHD_ADAPTER_EXTENSION *p_Var1;
  undefined8 *puVar2;
  longlong lVar3;
  _DEVICE_OBJECT *p_Var4;
  int iVar5;
  long lVar6;
  uint uVar7;
  ushort *puVar8;
  longlong lVar9;
  ushort *puVar10;
  undefined4 uVar11;
  ushort *puVar12;
  _VHD_ADAPTER_EXTENSION *p_Var13;
  bool bVar14;
  char *in_stack_00000028;
  longlong in_stack_00000030;
  _DEVICE_OBJECT *local_68;
  undefined8 local_60;
  ushort local_58 [4];
  undefined *local_50;
  undefined4 local_48;
  _VHD_ADAPTER_EXTENSION *local_40;
  undefined8 local_38;
  
  local_60 = 0;
  local_68 = (_DEVICE_OBJECT *)0x0;
  if ((in_stack_00000028 == (char *)0x0) ||
     (iVar5 = _strnicmp(in_stack_00000028,"dump=1",6), iVar5 != 0)) {
    memset(param_1,0,0x70);
    LOCK();
    bVar14 = VhdNumberOfDevices == 0;
    if (bVar14) {
      VhdNumberOfDevices = 1;
    }
    UNLOCK();
    if (bVar14) {
      p_Var13 = param_1 + 8;
      VhdmpAdapterExtension = param_1;
      iVar5 = StorPortExtendedFunction(8,param_1,param_1 + 0x10,p_Var13,&local_60);
      if (iVar5 == 0) {
        KeInitializeSpinLock(param_1 + 0x30);
        p_Var1 = param_1 + 0x20;
        *(_VHD_ADAPTER_EXTENSION **)(param_1 + 0x28) = p_Var1;
        *(_VHD_ADAPTER_EXTENSION **)p_Var1 = p_Var1;
        param_1[0x18] = (_VHD_ADAPTER_EXTENSION)0x1;
        memset(local_58,0,0x48);
        local_38 = 0;
        local_50 = &GUID_VDRV_REGISTRATION_INTERFACE;
        uVar11 = 2;
        local_40 = param_1 + 0x40;
        local_58[0] = 0x81b;
        local_48 = 0x20030;
        puVar8 = *(ushort **)(param_1 + 8);
        puVar10 = local_58;
        puVar12 = (ushort *)0x0;
        iVar5 = VhdmpiSendPnpIrp(puVar8,(longlong)puVar10,(undefined8 *)0x0);
        if ((-1 < iVar5) &&
           (lVar6 = VhdmpCreateControlObject(puVar8,puVar10,puVar12,(_GUID *)p_Var13,&local_68),
           p_Var4 = local_68, -1 < lVar6)) {
          lVar3 = *(longlong *)(local_68 + 0x40);
          VhdmpControlExtension = lVar3;
          *(undefined4 *)(lVar3 + 0x188) = 0;
          KeInitializeTimer(lVar3 + 0x120);
          KeInitializeDpc(VhdmpControlExtension + 0xe0,VhdmpiIoPerfTimerHandler,0);
          lVar3 = VhdmpControlExtension;
          puVar2 = (undefined8 *)(VhdmpControlExtension + 0x160);
          lVar9 = VhdmpControlExtension + 400;
          *(undefined4 *)(VhdmpControlExtension + 0x180) = 1;
          *puVar2 = 0;
          *(code **)(lVar3 + 0x170) = VhdmpiCheckpointDiskWorker;
          *(undefined8 **)(lVar3 + 0x178) = puVar2;
          ExInitializeRundownProtection(lVar9);
          KeSetCoalescableTimer
                    (VhdmpControlExtension + 0x120,0xfffffffffa0a1f00,10000,1000,
                     VhdmpControlExtension + 0xe0);
          uVar11 = VhdmpiMaximumTransferLength;
          *(undefined4 *)(in_stack_00000030 + 0x1c) = 0xffffffff;
          *(undefined4 *)(in_stack_00000030 + 0x18) = uVar11;
          *(undefined1 *)(in_stack_00000030 + 0x48) = 1;
          *(undefined1 *)(in_stack_00000030 + 0x61) = 0xff;
          *(undefined2 *)(in_stack_00000030 + 0x91) = 0xff01;
          *(undefined4 *)(in_stack_00000030 + 0x51) = 0x10101;
          *(undefined2 *)(in_stack_00000030 + 0x59) = 0x102;
          *(undefined4 *)(in_stack_00000030 + 0x30) = 1;
          *(undefined1 *)(in_stack_00000030 + 0x5b) = 1;
          *(undefined4 *)(in_stack_00000030 + 0x94) = 1;
          *(undefined4 *)(in_stack_00000030 + 0x84) = 0x70;
          *(undefined4 *)(in_stack_00000030 + 0x88) = 0x18;
          uVar7 = VhdmpiSrbExtensionSize(0);
          *(uint *)(in_stack_00000030 + 0x8c) = uVar7;
          *(undefined1 *)(in_stack_00000030 + 0x93) = 0;
          *(undefined1 *)(in_stack_00000030 + 0xc4) = 1;
          *(undefined4 *)(in_stack_00000030 + 0xcc) = 0xfe0100;
          *(undefined1 *)(in_stack_00000030 + 0x90) = 3;
          *(uint *)(p_Var4 + 0x30) = *(uint *)(p_Var4 + 0x30) & 0xffffff7f;
          *param_1 = (_VHD_ADAPTER_EXTENSION)0x1;
          VhdmpiRegisterWithRootEnumerator(param_1);
          return 1;
        }
        goto LAB_1400b4e41;
      }
    }
    uVar11 = 2;
  }
  else {
    uVar11 = 3;
  }
LAB_1400b4e41:
  VhdmpFreeAdapterResources(param_1);
  return uVar11;
}


////////// VhdmpiInitializeVhdScsiParser @ 140045a58 //////////

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void VhdmpiInitializeVhdScsiParser(void)

{
  memset(&VhdScsiDispatchTable,0,0x800);
  _DAT_14008d090 = VhdmpiScsiCommandInquiry;
  _DAT_14008d128 = VhdmpiScsiCommandReadCapacity;
  _DAT_14008d4f0 = VhdmpiScsiCommandReadCapacity16;
  _DAT_14008d040 = VhdmpiScsiCommandRead6;
  _DAT_14008d540 = VhdmpiScsiCommandRead12;
  _DAT_14008d440 = VhdmpiScsiCommandRead16;
  _DAT_14008d140 = VhdmpiScsiCommandRead;
  _DAT_14008d050 = VhdmpiScsiCommandWrite6;
  _DAT_14008d550 = VhdmpiScsiCommandWrite12;
  _DAT_14008d450 = VhdmpiScsiCommandWrite16;
  _DAT_14008d150 = VhdmpiScsiCommandWrite;
  _DAT_14008d208 = VhdmpiScsiCommandWriteSame;
  _DAT_14008d498 = VhdmpiScsiCommandWriteSame16;
  _DAT_14008d448 = VhdmpiScsiCommandCompareAndWrite;
  _DAT_14008d0d8 = VhdmpiScsiCommandStartStopUnit;
  _DAT_14008d1a8 = VhdmpiScsiCommandSynchronizeCache;
  _DAT_14008d488 = VhdmpiScsiCommandSynchronizeCache;
  _DAT_14008d0d0 = VhdmpiScsiCommandModeSense;
  _DAT_14008d2d0 = VhdmpiScsiCommandModeSense;
  _DAT_14008d0a8 = VhdmpiScsiCommandModeSelect;
  _DAT_14008d2a8 = VhdmpiScsiCommandModeSelect;
  _DAT_14008d018 = VhdmpiScsiCommandRequestSense;
  _DAT_14008d0e8 = VhdmpiValidateSendDiagnosticCommand;
  _DAT_14008d178 = VhdmpiValidateVerifyCommands;
  _DAT_14008d478 = VhdmpiValidateVerifyCommands;
  _DAT_14008d170 = VhdmpiValidateVerifyCommands;
  VhdScsiDispatchTable = (_VHDMP_SCSI_DISPATCH_ENTRY *)VhdmpiIsoIsFullyAllocated;
  _DAT_14008d020 = VhdmpiIsoIsFullyAllocated;
  _DAT_14008d0b0 = VhdmpiIsoIsFullyAllocated;
  _DAT_14008d0b8 = VhdmpiIsoIsFullyAllocated;
  _DAT_14008d0f0 = VhdmpiIsoIsFullyAllocated;
  _DAT_14008d210 = VhdmpiScsiCommandUnmap;
  _DAT_14008d418 = VhdmpiScsiCommandCopyOperations;
  _DAT_14008d420 = VhdmpiScsiCommandReceiveRodTokenInformation;
  _DAT_14008d2f0 = VhdmpiScsiCommandPassthrough;
  _DAT_14008d2f8 = VhdmpiScsiCommandPassthrough;
  return;
}


////////// VhdmpiInitializeIsoScsiParser @ 1400314ec //////////

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void VhdmpiInitializeIsoScsiParser(void)

{
  memset(&IsoScsiDispatchTable,0,0x800);
  _DAT_14008a230 = VhdmpiIsoScsiCommandGetConfiguration;
  _DAT_14008a250 = VhdmpiIsoScsiCommandGetEventStatus;
  _DAT_14008a560 = VhdmpiIsoScsiCommandGetPerformance;
  _DAT_14008a090 = VhdmpiIsoScsiCommandInquiry;
  _DAT_14008a5e8 = VhdmpiIsoScsiCommandMechanismStatus;
  _DAT_14008a2a8 = VhdmpiIsoScsiCommandModeSelect;
  _DAT_14008a2d0 = VhdmpiIsoScsiCommandModeSense;
  _DAT_14008a0f0 = VhdmpiIsoScsiCommandMediumRemoval;
  _DAT_14008a140 = VhdmpiIsoScsiCommandRead;
  _DAT_14008a540 = VhdmpiIsoScsiCommandRead12;
  _DAT_14008a440 = VhdmpiIsoScsiCommandRead16;
  _DAT_14008a2e0 = VhdmpiIsoScsiCommandReadBufferCapacity;
  _DAT_14008a128 = VhdmpiIsoScsiCommandReadCapacity;
  _DAT_14008a568 = VhdmpiIsoScsiCommandReadDvdStructure;
  _DAT_14008a218 = VhdmpiIsoScsiCommandReadToc;
  _DAT_14008a018 = VhdmpiIsoScsiCommandRequestSense;
  _DAT_14008a5b0 = VhdmpiIsoScsiCommandSetStreaming;
  _DAT_14008a0d8 = VhdmpiIsoScsiCommandStartStopUnit;
  IsoScsiDispatchTable = (_VHDMP_SCSI_DISPATCH_ENTRY *)VhdmpiIsoScsiCommandTestUnitReady;
  _DAT_14008a288 = VhdmpiIsoScsiCommandReadDiscInformation;
  _DAT_14008a290 = VhdmpiIsoScsiCommandReadTrackInformation;
  return;
}


////////// VhdmpiPrepareIrp @ 14000c130 //////////

/* void __cdecl VhdmpiPrepareIrp(struct _IRP * __ptr64,struct _VHD_SRB_EXTENSION * __ptr64,long
   (__cdecl*)(struct _DEVICE_OBJECT * __ptr64,struct _IRP * __ptr64,void * __ptr64),void * __ptr64)
    */

void __cdecl
VhdmpiPrepareIrp(_IRP *param_1,_VHD_SRB_EXTENSION *param_2,
                _func_long__DEVICE_OBJECT_ptr__IRP_ptr_void_ptr *param_3,void *param_4)

{
  byte *pbVar1;
  longlong lVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  __uint64 _Var6;
  
  lVar2 = *(longlong *)(param_1 + 0xb8);
  *(_func_long__DEVICE_OBJECT_ptr__IRP_ptr_void_ptr **)(lVar2 + -0x10) = param_3;
  *(void **)(lVar2 + -8) = param_4;
  *(undefined1 *)(lVar2 + -0x45) = 0xe0;
  *(undefined8 *)(param_1 + 0x98) = VhdmpLockBackingFileThread;
  param_1[0x40] = (_IRP)0x0;
  if (param_2 == (_VHD_SRB_EXTENSION *)0x0) {
    return;
  }
  if (*(int *)(param_2 + 0x44) == 0) {
    if ((((*(longlong *)(param_2 + 0x18) == 0) ||
         (iVar4 = StorPortExtendedFunction
                            (0x47,VhdmpAdapterExtension,*(longlong *)(param_2 + 0x18),param_1,8),
         iVar4 == 0)) || (DAT_140088708 < 4)) ||
       (cVar3 = _tlgKeywordOn(0x140088708,2), cVar3 == '\0')) goto LAB_14000c190;
    _Var6 = 0x18fb;
    pcVar5 = "StorPortPropagateIrpExtension failed: StorStatus = %u, Srb = %p, Irp = %p";
  }
  else {
    if (*(int *)(param_2 + 0x44) != 1) goto LAB_14000c190;
    if ((*(longlong *)(param_2 + 0x10) == 0) ||
       (lVar2 = *(longlong *)(*(longlong *)(param_2 + 0x10) + 0x60), lVar2 == 0)) {
      if (((*(longlong *)(param_2 + 0x60) == 0) ||
          ((iVar4 = IoPropagateIrpExtension(*(longlong *)(param_2 + 0x60),param_1,8), -1 < iVar4 ||
           (DAT_140088708 < 4)))) || (cVar3 = _tlgKeywordOn(0x140088708,2), cVar3 == '\0'))
      goto LAB_14000c190;
      _Var6 = 0x196a;
      pcVar5 = "IoPropagateIrpExtension failed: Status = 0x%08x, SourceIrp = %p, Irp = %p";
    }
    else {
      iVar4 = IoSetIoAttributionIrp(param_1,lVar2,2);
      if (((((iVar4 + 0x80000000U & 0x80000000) != 0) || (iVar4 == -0x3ffffddb)) ||
          (DAT_140088708 < 4)) || (cVar3 = _tlgKeywordOn(0x140088708,2), cVar3 == '\0'))
      goto LAB_14000c190;
      _Var6 = 0x1916;
      pcVar5 = "IoSetIoAttributionIrp failed: Status = 0x%08x, Srb = %p, Irp = %p";
    }
  }
  TraceEvents("VhdmpiPrepareIrp",_Var6,3,2,pcVar5);
LAB_14000c190:
  if (param_2[0x110] != (_VHD_SRB_EXTENSION)0x0) {
    IoSetActivityIdIrp(param_1,param_2 + 0x100);
  }
  if (param_2[0x112] != (_VHD_SRB_EXTENSION)0x0) {
    *(ulonglong *)(*(longlong *)(param_1 + 0xb8) + -0x18) =
         *(ulonglong *)(*(longlong *)(param_1 + 0xb8) + -0x18) | 8;
  }
  if (((DAT_14008f3a5 != '\0') && ((*(uint *)(param_2 + 0x40) & 0x20000) != 0)) &&
     ((byte)(*(char *)(*(longlong *)(param_1 + 0xb8) + -0x48) - 3U) < 2)) {
    pbVar1 = (byte *)(*(longlong *)(param_1 + 0xb8) + -0x46);
    *pbVar1 = *pbVar1 | 0x20;
  }
  return;
}


////////// VhdmpiSrbExtensionSize @ 1400218bc //////////

uint VhdmpiSrbExtensionSize(longlong param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = VhdmpiMaximumSrbContextSize;
  if (param_1 != 0) {
    iVar2 = *(int *)(*(longlong *)(param_1 + 0x20) + 0x30);
  }
  uVar1 = iVar2 + 0x260;
  if (uVar1 < 0x300) {
    uVar1 = 0x300;
  }
  return uVar1;
}

