
void FUN_fffff8000020ec10(longlong param_1,longlong *param_2)

{
  uint *puVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  byte *pbVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  undefined1 auVar21 [16];
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  void *pvVar25;
  char cVar26;
  undefined1 uVar27;
  short sVar28;
  int iVar29;
  undefined4 *puVar30;
  undefined8 uVar31;
  ulonglong uVar32;
  undefined8 uVar33;
  undefined4 extraout_var;
  longlong lVar34;
  uint uVar35;
  longlong lVar36;
  longlong lVar37;
  ulonglong *puVar38;
  longlong lVar39;
  longlong lVar40;
  longlong lVar41;
  longlong *plVar42;
  ulonglong uVar43;
  undefined8 uVar44;
  ulonglong uVar45;
  uint uVar46;
  void *pvVar47;
  bool bVar48;
  undefined4 uVar49;
  undefined1 local_158 [32];
  undefined8 *local_138;
  undefined8 *local_130;
  char local_128;
  char local_127;
  char local_126;
  char local_125;
  undefined8 local_120;
  uint local_118;
  undefined4 local_114;
  uint local_110;
  ulonglong local_108;
  uint local_100;
  uint local_fc;
  longlong local_f8 [3];
  uint uStack_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  longlong *local_c8;
  longlong local_c0;
  longlong *local_b8;
  longlong *local_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined4 local_98;
  undefined4 local_94;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  ulonglong local_40;
  
  pvVar47 = ExceptionList;
  local_40 = DAT_fffff800000235e0 ^ (ulonglong)local_158;
  plVar2 = param_2 + -0x1d8;
  local_48 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_128 = '\0';
  uVar32 = param_2[-0x160];
  local_58 = 0;
  uStack_50 = 0;
  local_108 = 0;
  puVar3 = (undefined8 *)(uVar32 + 0x13c0);
  local_f8[2] = 0;
  uStack_e0 = 0;
  uStack_dc = 0;
  local_d8 = 0;
  uStack_d4 = 0;
  uStack_d0 = 0;
  uStack_cc = 0;
  *(undefined4 *)(*(longlong *)*puVar3 + 0xc0) = 0xffffffff;
  plVar42 = (longlong *)*puVar3;
  lVar34 = *plVar42;
  *(undefined1 *)(lVar34 + 0x5c) = 0;
  local_120 = uVar32;
  if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
    lVar36 = FUN_fffff8000026e488(param_1);
    uVar49 = (undefined4)((ulonglong)lVar36 >> 0x20);
  }
  else {
    uVar45 = rdtsc();
    auVar7._8_8_ = 0;
    auVar7._0_8_ = *(ulonglong *)(param_1 + 0x28);
    auVar16._8_8_ = 0;
    auVar16._0_8_ =
         CONCAT44((int)((ulonglong)plVar42 >> 0x20),(int)uVar45) | uVar45 & 0xffffffff00000000;
    uVar49 = SUB164(auVar7 * auVar16,4);
    lVar36 = SUB168(auVar7 * auVar16,8);
  }
  lVar39 = *(longlong *)(param_1 + 0x2e9c0);
  uVar43 = lVar36 - *(longlong *)(lVar39 + 8);
  uVar45 = rdtsc();
  lVar41 = *(longlong *)(lVar39 + 0xa8);
  lVar37 = (uVar45 & 0xffffffff00000000 | CONCAT44(uVar49,(int)uVar45)) +
           *(longlong *)(param_1 + 0x70);
  *(longlong *)(lVar39 + 8) = lVar36;
  plVar42 = (longlong *)(*(longlong *)(param_1 + 0x2e9c0) + 0x10);
  *plVar42 = *plVar42 + uVar43;
  *(longlong *)(*(longlong *)(param_1 + 0x2e9c0) + 0xa8) = lVar37;
  plVar42 = (longlong *)(*(longlong *)(param_1 + 0x2e9c0) + 0xb0);
  *plVar42 = *plVar42 + (lVar37 - lVar41);
  uVar45 = *(ulonglong *)(param_1 + 0x58);
  if (uVar43 <= *(ulonglong *)(param_1 + 0x58)) {
    uVar45 = uVar43;
  }
  plVar42 = (longlong *)(*(longlong *)(param_1 + 0x2e9c0) + 0x18);
  *plVar42 = *plVar42 + uVar45;
  plVar5 = *(longlong **)(param_1 + 0x38);
  plVar5[0x1e] = plVar5[0x1e] + uVar45;
  plVar42 = (longlong *)(plVar5[0x4a7] + 8 + (longlong)(int)plVar5[0x4f] * 8);
  *plVar42 = *plVar42 + uVar45;
  if ((*plVar5 != 0) && (lVar39 = *(longlong *)(*plVar5 + 0x3c0), *(char *)(lVar39 + 0x14) != '\0'))
  {
    plVar42 = (longlong *)(lVar39 + 0x1270);
    *plVar42 = *plVar42 + uVar43;
    plVar42 = (longlong *)(*(longlong *)(*plVar5 + 0x3c0) + 0x1278);
    *plVar42 = *plVar42 + uVar43;
  }
  *(longlong *)(param_1 + 0x60) = lVar36 + 1000;
  *(undefined4 *)(*(longlong *)(param_1 + 0x38) + 0x278) = 0x17;
  if (*(longlong *)((longlong)pvVar47 + 0x48) != 0) {
    local_f8[2] = *(longlong *)(lVar34 + 0x70);
    uStack_cc = 0;
    uStack_dc = 0;
    local_d8 = 0;
    uStack_d4 = 0;
    uStack_d0 = 0;
    if (local_f8[2] == 0x81) {
      local_98 = FUN_fffff8000023cee8(plVar2);
      local_94 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      local_b0 = plVar2;
      uStack_e0 = FUN_fffff800002213e8(local_98,&local_b0);
      uStack_e0 = uStack_e0 & 0x3fff;
    }
    else {
      uStack_e0 = (uint)*(undefined8 *)(lVar34 + 0x78);
      uStack_dc = (undefined4)((ulonglong)*(undefined8 *)(lVar34 + 0x78) >> 0x20);
      local_d8 = (undefined4)*(undefined8 *)(lVar34 + 0x80);
      uStack_d4 = (undefined4)((ulonglong)*(undefined8 *)(lVar34 + 0x80) >> 0x20);
      uStack_d0 = (undefined4)*(undefined8 *)(lVar34 + 0x88);
      uStack_cc = (undefined4)((ulonglong)*(undefined8 *)(lVar34 + 0x88) >> 0x20);
      if (local_f8[2] == 0x60) goto LAB_fffff8000020ee37;
    }
    FUN_fffff8000024e1f0(pvVar47,plVar2,1);
  }
LAB_fffff8000020ee37:
  if (DAT_fffff80000023e88 == 3) {
    LOCK();
    pbVar4 = (byte *)(*(longlong *)(param_1 + 0x480) + 0xc4);
    *pbVar4 = *pbVar4 | 1;
    UNLOCK();
  }
  if (((*(longlong *)(lVar34 + 0x70) == 0x52) && (cVar26 = FUN_fffff800003554cc(), cVar26 != '\0'))
     && (cVar26 = FUN_fffff800003549bc(plVar2), cVar26 != '\0')) {
    *(undefined1 *)((longlong)param_2 + 0x1a) = 1;
  }
  *(undefined4 *)((longlong)param_2 + -0xebc) = 0x22;
  *(undefined1 *)(param_2 + -0x1d7) = 0;
  *(char *)(uVar32 + 0x149d) = *(char *)(uVar32 + 0x149d) << 1;
  if (((*(int *)(uVar32 + 0x13e0) == 0) ||
      (cVar26 = FUN_fffff80000242f60(plVar2,puVar3,lVar34), cVar26 != '\0')) &&
     ((*(ulonglong *)(lVar34 + 0x88) >> 0x1f & 1) != 0)) {
    FUN_fffff8000035554c(puVar3,lVar34);
  }
  lVar36 = *(longlong *)(lVar34 + 0x70);
  if (lVar36 == 0x403) {
    if (*(longlong *)(uVar32 + 0x16d0) != 0) {
      FUN_fffff8000037c464(local_120);
      goto LAB_fffff8000020f5fa;
    }
    *(undefined8 *)(lVar34 + 0x70) = 0x81;
    local_f8[2] = 0x81;
  }
  else {
    uVar32 = *(ulonglong *)(lVar34 + 0x78);
    uVar33 = *(undefined8 *)(lVar34 + 0x80);
    if (lVar36 == 0x7c) {
      if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
        cVar26 = '\x02';
      }
      else {
        cVar26 = *(char *)(lVar34 + 200) - *(char *)(lVar34 + 0x578);
      }
      *(char *)(param_2 + -0x1d7) = cVar26;
      lVar36 = param_2[-0x160];
      local_90 = 0;
      uStack_88 = 0;
      sVar28 = 0;
      uVar35 = *(uint *)(*param_2 + 8);
      local_70 = 0;
      local_126 = '\0';
      local_127 = '\0';
      local_125 = '\0';
      local_80 = 0;
      uStack_78 = 0;
      iVar29 = *(int *)(lVar36 + 0x1498);
      local_f8[0] = 0;
      local_f8[1] = 0;
      plVar42 = local_f8;
      for (lVar39 = 2; lVar39 != 0; lVar39 = lVar39 + -1) {
        *plVar42 = -1;
        plVar42 = plVar42 + 1;
      }
      if (iVar29 == 2) {
        lVar36 = *(longlong *)(lVar36 + 0x14b8);
        if ((*(char *)(lVar36 + 0x28) == '\0') ||
           (sVar28 = FUN_fffff800003451e4(plVar2), sVar28 == 0)) {
          lVar39 = 0;
          if ((*(uint *)(*(longlong *)(lVar36 + 8) + 0xc) & 0x10000000) == 0) {
            local_128 = '\0';
          }
          else if (((uVar35 + 0x40000000 < 0x2000) || (uVar35 < 0x2000)) ||
                  (uVar35 + 0x3fff0000 < 0x2000)) {
            FUN_fffff80000221a4c(plVar2);
            local_125 = '\x01';
            uVar45 = *(ulonglong *)(*(longlong *)(lVar36 + 8) + 0x48) & 0xfffffffffffff000;
            if (0xc0001fff < uVar35) {
              lVar39 = 8;
            }
            local_138 = (undefined8 *)((longlong)local_f8 + lVar39);
            local_130 = &local_90;
            uVar43 = uVar45 + 0x1000;
            if (uVar35 < 0xc0002000) {
              uVar43 = uVar45;
            }
            sVar28 = FUN_fffff800002e7a30(plVar2,uVar43,1);
            if (sVar28 == 0x1007) {
              FUN_fffff800002e61dc(plVar2,&local_90);
            }
            else if ((sVar28 == 0) &&
                    (FUN_fffff8000033ea80(local_f8,uVar35,&local_126,&local_127),
                    local_128 = local_127, uVar32 == 0)) {
              local_128 = local_126;
            }
          }
          else {
            local_128 = '\x01';
          }
        }
      }
      else {
        local_128 = '\0';
      }
      pvVar47 = ExceptionList;
      if (local_f8[0] != -1) {
        FUN_fffff80000240ad4(ExceptionList,local_f8[0],0);
        *(undefined1 *)((longlong)pvVar47 + 0x380) = 1;
      }
      pvVar47 = ExceptionList;
      if (local_f8[1] != -1) {
        FUN_fffff80000240ad4(ExceptionList,local_f8[1],0);
        *(undefined1 *)((longlong)pvVar47 + 0x380) = 1;
      }
      if (local_125 != '\0') {
        FUN_fffff80000223990(plVar2);
      }
      if (sVar28 == 0) {
        if (local_128 == '\0') {
          if (uVar32 == 0) {
            *(undefined4 *)(param_2[-0x1b0] + 0x278) = 0x15;
            sVar28 = FUN_fffff800002da424(plVar2,uVar35,&local_108);
            if ((DAT_fffff800000785e0 != '\0') && ((DAT_fffff800000785c4 & 2) != 0)) {
              local_130 = (undefined8 *)0x0;
              uVar32 = 0;
              if (sVar28 == 0) {
                uVar32 = local_108;
              }
              local_138 = *(undefined8 **)
                           (*(longlong *)(param_2[-0x1b0] + 0x2538) + 8 +
                           (longlong)*(int *)(param_2[-0x1b0] + 0x278) * 8);
              FUN_fffff80000237dac
                        (0x1d21,*(undefined8 *)(**(longlong **)(param_2[-0x160] + 0x13c0) + 0x578),
                         uVar35,uVar32);
            }
            if (sVar28 != 0) goto LAB_fffff8000020f5fa;
            *(ulonglong *)(*param_2 + 0x10) = local_108 >> 0x20;
            *(ulonglong *)(lVar34 + 0x5f8) = local_108 & 0xffffffff;
          }
          else {
            local_108 = (ulonglong)*(uint *)(lVar34 + 0x5f8) |
                        *(longlong *)(*param_2 + 0x10) << 0x20;
            sVar28 = FUN_fffff8000021f0e0(plVar2,uVar35);
            if (sVar28 != 0) goto LAB_fffff8000020f5fa;
          }
          iVar29 = (int)*plVar2;
          if ((ulonglong)(*(uint *)(param_2[-0x157] + 0x1a8) & 0xf) - 2 < 2) {
            *(int *)plVar2 = 0x21;
          }
          else {
            lVar34 = **(longlong **)(param_2[-0x160] + 0x13c0);
            uVar32 = (ulonglong)*(byte *)(param_2 + -0x1d7) + *(longlong *)(lVar34 + 0x578);
            cVar26 = FUN_fffff8000021d1c0(plVar2);
            if (cVar26 == '\0') {
              uVar32 = uVar32 & 0xffffffff;
            }
            *(ulonglong *)(lVar34 + 0x578) = uVar32;
            *(int *)plVar2 = 0x21;
            puVar38 = (ulonglong *)(**(longlong **)(param_2[-0x160] + 0x13c0) + 0x68);
            *puVar38 = *puVar38 & 0xfffffffffffffffe;
          }
          if ((iVar29 == 0x19) || (iVar29 - 0x1bU < 3)) {
            *(int *)plVar2 = iVar29;
          }
        }
        else {
          *(undefined4 *)(param_2[-0x1b0] + 0x278) = 0x62;
          FUN_fffff800002443d8(plVar2,0x7c,uVar32);
        }
      }
      goto LAB_fffff8000020f5fa;
    }
    if (lVar36 == 0x60) {
      iVar29 = FUN_fffff8000021fcd0(param_1);
      *(int *)(param_2 + -0x1d6) = iVar29;
      if (iVar29 == -1) {
        if (*(longlong *)((longlong)pvVar47 + 0x48) != 0) {
          uStack_d0 = 0;
          uStack_cc = 0;
          uStack_dc = 0;
          local_d8 = 0;
          uStack_d4 = 0;
          uStack_e0 = 0xffffffff;
          FUN_fffff8000024e1f0(pvVar47,plVar2,2,local_f8 + 2);
        }
        *(undefined4 *)(param_2[-0x1b0] + 0x278) = 0x19;
      }
      else {
        FUN_fffff800002188d0(param_1,plVar2);
      }
      goto LAB_fffff8000020f5fa;
    }
    if (lVar36 != 0x81) {
      if (lVar36 == 0x78) {
        if ((*(int *)(local_120 + 0x1498) == 2) &&
           ((*(uint *)(*(longlong *)(*(longlong *)(local_120 + 0x14b8) + 8) + 0xc) & 0x1000000) != 0
           )) {
          *(undefined4 *)(param_2[-0x1b0] + 0x278) = 0x5c;
          FUN_fffff800002443d8(plVar2,0x78,0,0);
        }
        else if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
          *(undefined1 *)(param_2 + -0x1d7) = 1;
          FUN_fffff80000220594(plVar2);
        }
        else {
          *(char *)(param_2 + -0x1d7) = *(char *)(lVar34 + 200) - *(char *)(lVar34 + 0x578);
          FUN_fffff80000220594(plVar2);
        }
      }
      else if (lVar36 == 100) {
        FUN_fffff8000023c0ec(plVar2);
        *(ulonglong *)(lVar34 + 0x68) = *(ulonglong *)(lVar34 + 0x68) & 0xfffffffffffffffe;
        *(undefined4 *)(param_2[-0x1b0] + 0x278) = 0x1b;
        pvVar47 = ExceptionList;
        if ((DAT_fffff800000785e0 != '\0') && ((DAT_fffff800000785c4 & 0x800) != 0)) {
          uVar33 = *(undefined8 *)
                    (*(longlong *)(param_2[-0x1b0] + 0x2538) + 8 +
                    (longlong)*(int *)(param_2[-0x1b0] + 0x278) * 8);
          uVar44 = *(undefined8 *)(**(longlong **)(param_2[-0x160] + 0x13c0) + 0x578);
          puVar30 = (undefined4 *)FUN_fffff8000020e850(ExceptionList,0x10);
          if (puVar30 != (undefined4 *)0x0) {
            *puVar30 = 0xc0110000;
            *(undefined2 *)((longlong)puVar30 + 6) = 0x1d2b;
            uVar31 = FUN_fffff80000232404(&DAT_fffff80000078500);
            *(undefined8 *)(puVar30 + 2) = uVar31;
            *(undefined8 *)(puVar30 + 4) = uVar44;
            *(undefined8 *)(puVar30 + 6) = uVar33;
          }
          *(int *)((longlong)pvVar47 + 0x474) = *(int *)((longlong)pvVar47 + 0x474) + -1;
        }
        lVar34 = param_2[-0x160];
        *(int *)plVar2 = 0x21;
        if ((*(uint *)(param_2[-0x157] + 0x1a0) >> 0xf & 1) == 0) {
          *(byte *)(lVar34 + 0x1c) = *(byte *)(lVar34 + 0x1c) | *(byte *)(lVar34 + 0x1f);
        }
        else {
          *(byte *)(lVar34 + 0x1c) = *(byte *)(lVar34 + 0x1c) | 2;
        }
      }
      else if (lVar36 == 0x7b) {
        uVar49 = FUN_fffff8000023c468(plVar2,lVar34,(char)uVar33 - *(char *)(lVar34 + 0x578));
        *(short *)((longlong)param_2 + -0xeac) = (short)(uVar32 >> 0x10);
        *(byte *)((longlong)param_2 + -0xeaf) = ~(byte)uVar32 & 1;
        *(undefined1 *)((longlong)param_2 + -0xeae) = 0;
        if ((uVar32 & 0x40) == 0) {
          if ((uVar32 & 0x20) == 0) {
            uVar44 = 0;
            if ((uVar32 & 0x10) != 0) {
              *(undefined1 *)((longlong)param_2 + -0xeae) = 1;
              uVar44 = 1;
            }
          }
          else {
            *(undefined1 *)((longlong)param_2 + -0xeae) = 2;
            uVar44 = 2;
          }
        }
        else {
          *(undefined1 *)((longlong)param_2 + -0xeae) = 4;
          uVar44 = 4;
        }
        local_138 = &local_68;
        sVar28 = FUN_fffff8000022a7f4(uVar49,uVar32 >> 0x10 & 0xffff,uVar44,&local_128);
        if (sVar28 == 0) {
          if (local_128 == '\0') {
            *(undefined1 *)((longlong)param_2 + -0xead) = 0;
            if (((uVar32 & 4) != 0) &&
               (*(undefined1 *)((longlong)param_2 + -0xead) = 1, (uVar32 & 8) != 0)) {
              *(undefined1 *)((longlong)param_2 + -0xead) = 3;
            }
            *(undefined4 *)((longlong)param_2 + -0xebc) = 0x10;
            if ((char)param_2[-0x1ac] == '\0') {
              FUN_fffff800002294f0(plVar2);
            }
            else {
              FUN_fffff800002d3284();
            }
          }
          else {
            *(undefined4 *)(param_2[-0x1b0] + 0x278) = 0x5a;
            FUN_fffff800002443d8(plVar2,0x7b,uVar32,uVar33);
          }
        }
        else {
          FUN_fffff800002e61dc(plVar2,&local_68);
        }
      }
      else {
        FUN_fffff800002228dc(param_2);
      }
      goto LAB_fffff8000020f5fa;
    }
  }
  if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
    cVar26 = '\x03';
  }
  else {
    cVar26 = *(char *)(lVar34 + 200) - *(char *)(lVar34 + 0x578);
  }
  *(char *)(param_2 + -0x1d7) = cVar26;
  if ((*(byte *)((longlong)ExceptionList + 0x85) & 0x10) == 0) {
    FUN_fffff80000393110((undefined8 *)*param_2);
  }
  else {
    *(undefined8 *)*param_2 = *(undefined8 *)(lVar34 + 0x5f8);
  }
  FUN_fffff800002208cc(plVar2);
  *(undefined8 *)*param_2 = 0;
LAB_fffff8000020f5fa:
  if ((int)*plVar2 != 0x21) {
    FUN_fffff8000022bcc8(plVar2);
  }
  local_110 = 0;
LAB_fffff8000020f60c:
  do {
LAB_fffff8000020f620:
    pvVar47 = ExceptionList;
    if (DAT_fffff80000023e88 == 2) {
      lVar34 = *(longlong *)((longlong)ExceptionList + 0x480);
      if (*(char *)(lVar34 + 0x39) == '\0') {
        if (*(char *)(lVar34 + 0x3a) == '\0') goto LAB_fffff8000020f685;
        *(undefined1 *)(lVar34 + 0x3a) = 0;
      }
      else {
        *(undefined1 *)(lVar34 + 0x39) = 0;
      }
      local_120 = 0x40;
      FUN_fffff80000205720
                (*(longlong *)(*(longlong *)((longlong)pvVar47 + 0x368) + 0x140) + 0x180,0x40,0,0);
    }
LAB_fffff8000020f685:
    if (DAT_fffff80000023e88 == 1) {
      lVar34 = *(longlong *)((longlong)pvVar47 + 0x38);
      if ((*(short *)((longlong)pvVar47 + 0xc) == 0) &&
         (*(longlong *)((longlong)pvVar47 + 0x480) == 0)) {
        if (*(char *)(lVar34 + 0x4d) != '\0') {
          plVar42 = (longlong *)(&DAT_fffff800000a3b80)[*(uint *)(lVar34 + 0x80)];
          puVar1 = (uint *)((longlong)plVar42 + 4);
          uVar35 = 0;
          if (*puVar1 != 0) {
            do {
              plVar42 = plVar42 + 1;
              if (*plVar42 != 0) {
                if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
                  uVar32 = FUN_fffff8000026e488(pvVar47);
                }
                else {
                  uVar32 = rdtsc();
                  auVar8._8_8_ = 0;
                  auVar8._0_8_ = *(ulonglong *)((longlong)pvVar47 + 0x28);
                  auVar17._8_8_ = 0;
                  auVar17._0_8_ =
                       CONCAT44((int)((ulonglong)*plVar42 >> 0x20),(int)uVar32) |
                       uVar32 & 0xffffffff00000000;
                  uVar32 = SUB168(auVar8 * auVar17,8);
                }
                if (*(ulonglong *)(lVar34 + 0x148) < uVar32) {
                  FUN_fffff80000385860(pvVar47,lVar34);
                  *(undefined1 *)(lVar34 + 0x50) = 3;
                  FUN_fffff80000383d8c(pvVar47,lVar34);
                }
                break;
              }
              uVar35 = uVar35 + 1;
            } while (uVar35 < *puVar1);
          }
        }
      }
      else {
        FUN_fffff80000383844(pvVar47,lVar34);
      }
    }
    else if (DAT_fffff80000023e88 == 2) {
      plVar42 = *(longlong **)((longlong)pvVar47 + 0x480);
      plVar5 = *(longlong **)((longlong)pvVar47 + 0x38);
      if ((((char)plVar42[7] != '\0') || (plVar42[3] != 0)) || (plVar5[0x21] != 0)) {
        FUN_fffff80000243478(plVar42,plVar5);
        plVar42 = *(longlong **)((longlong)ExceptionList + 0x480);
        pvVar47 = ExceptionList;
      }
      uVar35 = *(uint *)(plVar42 + 5);
      while (((1 < uVar35 && (*plVar5 != 0)) && ((*(uint *)(*plVar5 + 0x188) & 0x800) == 0))) {
        if ((char)plVar5[1] == '\0') {
          if (plVar5[0x19] != 0) {
            FUN_fffff8000021c670(*plVar42 + 0x700);
          }
          LOCK();
          puVar38 = (ulonglong *)(plVar5 + 0x11);
          uVar32 = *puVar38;
          *puVar38 = *puVar38 | 1;
          UNLOCK();
          if ((uVar32 & 1) != 0) {
            FUN_fffff80000204564(plVar5 + 0x11);
          }
          *(undefined4 *)(plVar5 + 0x12) = 2;
          FUN_fffff800003901fc(plVar42,plVar5);
          LOCK();
          plVar5[0x11] = 0;
          UNLOCK();
        }
        else {
          FUN_fffff800003907f4(plVar42,plVar5);
          if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
            FUN_fffff8000026e488(pvVar47);
            FUN_fffff80000243538(plVar42,plVar5);
          }
          else {
            rdtsc();
            FUN_fffff80000243538(plVar42,plVar5);
          }
        }
        uVar35 = *(uint *)(plVar42 + 5);
      }
    }
    else {
      lVar34 = *(longlong *)((longlong)pvVar47 + 0x480);
      plVar42 = *(longlong **)((longlong)pvVar47 + 0x38);
      lVar36 = plVar42[0x44];
      if (((*(char *)(lVar34 + 0xc5) == '\0') &&
          (*(longlong *)(**(longlong **)(lVar34 + 8) + 0x10) == 0)) &&
         (*(char *)(**(longlong **)(lVar34 + 8) + 0x3c) == '\0')) {
        if (*(char *)(lVar36 + 0x4b) != '\0') {
          local_114 = 0;
          lVar39 = *(longlong *)(DAT_fffff800000a2138 + (ulonglong)*(uint *)(lVar36 + 0x10c) * 8);
          uVar35 = *(uint *)(lVar39 + 0x1c4);
          if (((uVar35 & 0x3ffffff) != 0) && (uVar35 != 0)) {
            puVar38 = (ulonglong *)(lVar39 + 0x1c8);
            uVar46 = 0;
            do {
              uVar32 = *puVar38;
              lVar39 = 0;
              if (uVar32 != 0) {
                for (; (uVar32 >> lVar39 & 1) == 0; lVar39 = lVar39 + 1) {
                }
              }
              local_114 = (undefined4)lVar39;
              if (uVar32 != 0) {
                if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
                  uVar32 = FUN_fffff8000026e488();
                }
                else {
                  uVar45 = rdtsc();
                  auVar9._8_8_ = 0;
                  auVar9._0_8_ = *(ulonglong *)((longlong)ExceptionList + 0x28);
                  auVar18._8_8_ = 0;
                  auVar18._0_8_ =
                       CONCAT44((int)(uVar32 >> 0x20),(int)uVar45) | uVar45 & 0xffffffff00000000;
                  uVar32 = SUB168(auVar9 * auVar18,8);
                }
                if ((*(ulonglong *)(lVar36 + 0xf8) < uVar32) &&
                   (((*plVar42 == 0 ||
                     ((((*(uint *)(*(longlong *)(*plVar42 + 0x408) + 0x1a0) >> 0xf & 1) != 0 ||
                       (cVar26 = FUN_fffff8000023cbd4(), cVar26 == '\0')) &&
                      ((*(uint *)(plVar42[0x43] + 0x14) < 2 ||
                       (uVar32 = FUN_fffff8000023d508(plVar42), uVar32 < 2)))))) &&
                    (*(longlong *)(lVar36 + 0x50) != 0)))) {
                  *(undefined1 *)(plVar42 + 10) = 3;
                  goto LAB_fffff8000020f9c8;
                }
                break;
              }
              uVar46 = uVar46 + 1;
              local_114 = 0;
              puVar38 = puVar38 + 1;
            } while (uVar46 < uVar35);
          }
        }
      }
      else {
LAB_fffff8000020f9c8:
        FUN_fffff80000207ff4(lVar34);
      }
    }
    if (*(longlong *)(param_2[-0x1b0] + 0x180) != 0) {
      LOCK();
      plVar42 = (longlong *)(param_2[-0x1b0] + 0x180);
      lVar34 = *plVar42;
      *plVar42 = 0;
      UNLOCK();
      if ((lVar34 != 0) && (iVar29 = FUN_fffff8000020a070(plVar2), iVar29 != 0)) {
                    /* WARNING: Subroutine does not return */
        FUN_fffff80000395000(plVar2,iVar29);
      }
    }
    if (1 < DAT_fffff80000023e88 - 1U) {
      lVar34 = *(longlong *)((longlong)ExceptionList + 0x480);
      if (*(char *)(lVar34 + 0xc5) != '\0') goto LAB_fffff8000020f620;
      LOCK();
      *(undefined1 *)(lVar34 + 0xc4) = 0;
      UNLOCK();
      if (*(char *)(lVar34 + 0xc5) != '\0') {
        LOCK();
        *(byte *)(lVar34 + 0xc4) = *(byte *)(lVar34 + 0xc4) | 1;
        UNLOCK();
        goto LAB_fffff8000020f60c;
      }
    }
    pvVar47 = ExceptionList;
    if (((((DAT_fffff800000a8548 & 0x7fffffff) != 0) || (DAT_fffff800000a8540 != 0)) ||
        ((char)param_2[-0xed] != '\0')) || ((char)param_2[-0xea] != '\0')) {
      FUN_fffff800002d2ea8(plVar2,ExceptionList);
    }
    uVar35 = ((uint)*(byte *)(param_2[-0x157] + 0x6679) << 0x11 ^ *(uint *)(param_2 + -0x1a7)) &
             0x20000 ^ *(uint *)(param_2 + -0x1a7);
    *(uint *)(param_2 + -0x1a7) = uVar35;
    if (uVar35 == 0) {
      if (*(int *)((longlong)pvVar47 + 0x350) != 0) {
        FUN_fffff8000021b580(pvVar47);
      }
      if (((DAT_fffff80000023e88 == 2) && ((char)param_2[-0x1ac] != '\0')) &&
         (*(char *)((longlong)pvVar47 + 0x4d0) != '\0')) {
        FUN_fffff8000030284c(plVar2,0);
      }
      do {
        bVar48 = false;
        uVar32 = 0;
        do {
          lVar34 = param_2[(uVar32 & 0xff) - 0x1af];
          if (((bVar48) && ((*(uint *)(param_2 + -0x15f) >> ((uint)uVar32 & 0x1f) & 1) != 0)) &&
             (((*(uint *)(lVar34 + 0x760) >> 8 & 1) != 0 &&
              ((*(byte *)(*(longlong *)(lVar34 + 0x38) + 0xc) & 1) == 0)))) {
            FUN_fffff80000214bf0(plVar2,uVar32 & 0xff);
            FUN_fffff800002fcfa8(lVar34);
          }
          if (*(int *)(lVar34 + 0xcf8) != 0) {
            bVar48 = true;
          }
          if (*(char *)(lVar34 + 0x1c) != '\0') {
            FUN_fffff80000214bf0(plVar2,uVar32 & 0xff);
            FUN_fffff80000211790(lVar34);
            if (((*(uint *)(param_2[-0x157] + 0x1a0) >> 0xf & 1) == 0) &&
               (cVar26 = FUN_fffff8000023b300(plVar2,lVar34), cVar26 != '\0')) {
              bVar48 = true;
              *(uint *)((longlong)param_2 + -0xd0c) =
                   *(uint *)((longlong)param_2 + -0xd0c) | 1 << ((byte)uVar32 & 0x1f);
            }
          }
          uVar35 = 1 << ((byte)uVar32 & 0x1f);
          uVar35 = ~(uVar35 - 1 | uVar35) & *(uint *)(param_2 + -0x1a2);
          local_100 = 0;
          if (uVar35 != 0) {
            for (; (uVar35 >> local_100 & 1) == 0; local_100 = local_100 + 1) {
            }
          }
          uVar32 = (ulonglong)local_100;
        } while (uVar35 != 0);
        cVar26 = FUN_fffff800002148a0(plVar2);
        if (cVar26 == '\0') goto LAB_fffff800002100a7;
        lVar34 = param_2[-0x160];
        if (*(char *)(lVar34 + 0x11e9) != '\0') {
          FUN_fffff8000037b9c8(lVar34);
          FUN_fffff8000022bcc8(plVar2);
          goto LAB_fffff8000020fed0;
        }
        if ((*(char *)(lVar34 + 0x2d) != '\0') &&
           (cVar26 = FUN_fffff800002d25c0(plVar2), cVar26 != '\0')) goto LAB_fffff8000020fed0;
        cVar26 = FUN_fffff8000023a360(plVar2);
      } while (cVar26 != '\0');
      if (*(char *)(*(longlong *)(lVar34 + 8) + 0x13) == '\0') {
        uVar32 = FUN_fffff8000021c250();
        if (param_2[-0x15b] + 10000000U <= uVar32) {
          param_2[-0x15b] = uVar32;
        }
        if (*(int *)((longlong)pvVar47 + 0x29b78) != 0) {
          if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
            uVar32 = FUN_fffff8000026e488(pvVar47);
          }
          else {
            uVar45 = rdtsc();
            auVar10._8_8_ = 0;
            auVar10._0_8_ = *(ulonglong *)((longlong)pvVar47 + 0x28);
            auVar19._8_8_ = 0;
            auVar19._0_8_ =
                 CONCAT44((int)(uVar32 >> 0x20),(int)uVar45) | uVar45 & 0xffffffff00000000;
            uVar32 = SUB168(auVar10 * auVar19,8);
          }
          if (*(longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x118) + 300000U <= uVar32)
          {
            FUN_fffff8000023a6b0(pvVar47);
          }
        }
        pvVar25 = ExceptionList;
        if ((((char)param_2[-0x1ac] != '\0') && (*(char *)((longlong)pvVar47 + 0x2e8) != '\0')) &&
           (*(longlong *)((longlong)pvVar47 + 0x2d8) != *(longlong *)((longlong)pvVar47 + 0x2e0))) {
          lVar36 = *(longlong *)(param_2[-0x157] + 0x68d0);
          if (DAT_fffff8000002a7c4 == 1) {
            uVar49 = (undefined4)((ulonglong)param_2[-0x157] >> 0x20);
            if (lVar36 == 0) {
              if ((char)param_2[-0x1ac] != '\0') {
                if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
                  uVar32 = FUN_fffff8000026e488(ExceptionList);
                }
                else {
                  uVar32 = rdtsc();
                  auVar12._8_8_ = 0;
                  auVar12._0_8_ = *(ulonglong *)((longlong)ExceptionList + 0x28);
                  auVar21._8_8_ = 0;
                  auVar21._0_8_ = CONCAT44(uVar49,(int)uVar32) | uVar32 & 0xffffffff00000000;
                  uVar32 = SUB168(auVar12 * auVar21,8);
                }
                if (uVar32 < *(longlong *)((longlong)pvVar25 + 0x2f0) + 50000000U)
                goto LAB_fffff8000020fdde;
              }
LAB_fffff8000020fd93:
              lVar36 = *(longlong *)((longlong)pvVar25 + 0x2e0);
            }
            else if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
              uVar33 = FUN_fffff8000026e488(ExceptionList);
              *(undefined8 *)((longlong)pvVar25 + 0x2f0) = uVar33;
            }
            else {
              uVar32 = rdtsc();
              auVar11._8_8_ = 0;
              auVar11._0_8_ = *(ulonglong *)((longlong)ExceptionList + 0x28);
              auVar20._8_8_ = 0;
              auVar20._0_8_ = CONCAT44(uVar49,(int)uVar32) | uVar32 & 0xffffffff00000000;
              *(longlong *)((longlong)ExceptionList + 0x2f0) = SUB168(auVar11 * auVar20,8);
            }
          }
          else if (lVar36 == 0) goto LAB_fffff8000020fd93;
          if (lVar36 != *(longlong *)((longlong)pvVar25 + 0x2d8)) {
            wrmsr(0xc00102b3,lVar36);
            *(longlong *)((longlong)pvVar25 + 0x2d8) = lVar36;
            plVar42 = (longlong *)(*(longlong *)((longlong)pvVar25 + 0x2e9c0) + 0x130);
            *plVar42 = *plVar42 + 1;
            plVar42 = (longlong *)(*(longlong *)(param_2[-0x1b0] + 0x2538) + 0x4b0);
            *plVar42 = *plVar42 + 1;
          }
        }
LAB_fffff8000020fdde:
        FUN_fffff8000023bc9c();
        FUN_fffff80000235d68(lVar34);
        if ((int)*plVar2 != 0x21) {
LAB_fffff8000020fdf0:
          FUN_fffff8000022bcc8(plVar2);
          goto LAB_fffff8000020fdf8;
        }
        if ((*(uint *)(param_2[-0x157] + 0x1a0) >> 0xf & 1) == 0) {
          FUN_fffff8000023c39c(plVar2,lVar34);
        }
        if (*(char *)((longlong)pvVar47 + 0xe) != '\0') {
          FUN_fffff8000023b01c(pvVar47);
          *(undefined1 *)((longlong)pvVar47 + 0xe) = 0;
        }
        FUN_fffff8000021f080(plVar2);
        if ((*(char *)(*(longlong *)(param_2[-0x160] + 0x13c0) + 0x160) == '\0') ||
           (sVar28 = FUN_fffff800002d52a8(plVar2), sVar28 == 0)) {
          pvVar47 = ExceptionList;
          lVar34 = param_2[-0x160];
          plVar42 = (longlong *)(lVar34 + 0x13c0);
          lVar36 = *(longlong *)*plVar42;
          *(undefined1 *)((longlong *)*plVar42 + 0x2c) = 0;
          local_c0 = lVar34;
          local_b8 = plVar42;
          if (*(char *)((longlong)param_2 + -0xb77) != '\0') {
            if ((*(byte *)(param_2[-0x157] + 0x1a8) & 0xf) == 2) {
              *(undefined1 *)((longlong)param_2 + -0xb77) = 0;
            }
            else {
              FUN_fffff8000023d040(pvVar47,plVar2,lVar34);
              if ((*(uint *)(param_2 + -0x192) >> (*(byte *)(lVar34 + 0x14) & 0x1f) & 1) == 0) {
                FUN_fffff80000330c28(plVar2,lVar34);
              }
            }
          }
          if (*(int *)(lVar34 + 0x13e0) != 0) {
            if ((*(ulonglong *)(lVar36 + 0xa8) >> 0x1f & 1) == 0) {
              *(undefined4 *)(lVar34 + 0x13e0) = 0;
            }
            else {
              *(ulonglong *)(lVar34 + 0x13e4) = *(ulonglong *)(lVar36 + 0xa8);
              *(undefined4 *)(lVar34 + 0x13f8) = *(undefined4 *)(lVar36 + 8);
              *(uint *)(lVar36 + 8) = *(uint *)(lVar36 + 8) | 0x267c00;
              *(uint *)(lVar36 + 0xc0) = *(uint *)(lVar36 + 0xc0) & 0x80001ffe;
              if ((*(uint *)(lVar34 + 0x13e0) & 1) == 0) {
                if ((((*(uint *)(lVar34 + 0x13e0) & 2) != 0) && (*(char *)(lVar34 + 0x13d2) != '\0')
                    ) && ((*(uint *)(*(longlong *)(lVar34 + 0x1558) + 0x100) & 0x100000) != 0)) {
                  *(undefined1 *)(lVar34 + 0x13fc) = 1;
                  *(undefined1 *)(param_2 + -0x18) = 1;
                }
              }
              else {
                *(byte *)(lVar34 + 0x13fd) = (byte)(*(uint *)(lVar36 + 0xc) >> 0x15) & 1;
                if (((byte)*(undefined4 *)(lVar34 + 0x13d8) & 0xe) == 8) {
                  *(uint *)(lVar36 + 0xc) = *(uint *)(lVar36 + 0xc) | 0x200000;
                }
                else {
                  *(uint *)(lVar36 + 8) =
                       *(uint *)(lVar36 + 8) |
                       1 << ((byte)((uint)*(undefined4 *)(lVar34 + 0x13d8) >> 0x10) & 0x1f);
                }
                uVar35 = *(uint *)(lVar34 + 0x13d8);
                if ((uVar35 >> 9 & 1) == 0) {
                  uVar32 = (ulonglong)(uVar35 >> 5 & 0xf) + *(longlong *)(lVar36 + 0x578);
                  if (((*(uint *)(*plVar42 + 0x150) >> 0xe & 1) == 0) ||
                     ((*(ushort *)(lVar36 + 0x412) >> 9 & 1) == 0)) {
                    uVar32 = uVar32 & 0xffffffff;
                  }
                  *(longlong *)(lVar34 + 0x13f0) = *(longlong *)(lVar36 + 0x578);
                  if ((((byte)DAT_fffff800000af2e0 & 4) == 0) || (((byte)uVar35 & 0xe) == 10)) {
                    *(ulonglong *)(lVar36 + 0x578) = uVar32;
                  }
                  else {
                    *(uint *)(lVar36 + 0xc0) = *(uint *)(lVar36 + 0xc0) & 0x80001fff;
                    *(ulonglong *)(lVar36 + 200) = uVar32;
                  }
                }
                else {
                  *(undefined8 *)(lVar34 + 0x13f0) = *(undefined8 *)(lVar36 + 200);
                }
              }
              if (((*(uint *)(lVar34 + 0x13e0) & 8) != 0) && (*(char *)(lVar34 + 0x13fc) == '\0')) {
                *(undefined1 *)(lVar34 + 0x13fc) = 1;
                *(undefined1 *)(param_2 + -0x18) = 1;
              }
            }
          }
          FUN_fffff8000033f22c(plVar2);
          FUN_fffff80000236834(pvVar47,plVar2);
          if (*(char *)((longlong)pvVar47 + 0x29bbc) != '\0') {
            *(undefined1 *)((longlong)pvVar47 + 0x29bbe) = 1;
          }
          if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
            lVar39 = FUN_fffff8000026e488(pvVar47);
            uVar49 = (undefined4)((ulonglong)lVar39 >> 0x20);
          }
          else {
            uVar32 = rdtsc();
            auVar13._8_8_ = 0;
            auVar13._0_8_ = *(ulonglong *)((longlong)pvVar47 + 0x28);
            auVar22._8_8_ = 0;
            auVar22._0_8_ = CONCAT44(extraout_var,(int)uVar32) | uVar32 & 0xffffffff00000000;
            uVar49 = SUB164(auVar13 * auVar22,4);
            lVar39 = SUB168(auVar13 * auVar22,8);
          }
          lVar41 = *(longlong *)((longlong)pvVar47 + 0x2e9c0);
          uVar45 = lVar39 - *(longlong *)(lVar41 + 8);
          uVar32 = rdtsc();
          lVar37 = *(longlong *)(lVar41 + 0xa8);
          lVar40 = (uVar32 & 0xffffffff00000000 | CONCAT44(uVar49,(int)uVar32)) +
                   *(longlong *)((longlong)pvVar47 + 0x70);
          *(longlong *)(lVar41 + 8) = lVar39;
          plVar5 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x10);
          *plVar5 = *plVar5 + uVar45;
          *(longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0xa8) = lVar40;
          plVar5 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0xb0);
          *plVar5 = *plVar5 + (lVar40 - lVar37);
          plVar5 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x18);
          *plVar5 = *plVar5 + uVar45;
          plVar6 = *(longlong **)((longlong)pvVar47 + 0x38);
          plVar6[0x1e] = plVar6[0x1e] + uVar45;
          plVar5 = (longlong *)(plVar6[0x4a7] + 8 + (longlong)(int)plVar6[0x4f] * 8);
          *plVar5 = *plVar5 + uVar45;
          if ((*plVar6 != 0) &&
             (lVar39 = *(longlong *)(*plVar6 + 0x3c0), *(char *)(lVar39 + 0x14) != '\0')) {
            plVar5 = (longlong *)(lVar39 + 0x1270);
            *plVar5 = *plVar5 + uVar45;
            plVar5 = (longlong *)(*(longlong *)(*plVar6 + 0x3c0) + 0x1278);
            *plVar5 = *plVar5 + uVar45;
          }
          plVar5 = (longlong *)
                   (*(longlong *)(*(longlong *)((longlong)pvVar47 + 0x38) + 0x2538) +
                   (longlong)*(int *)(*(longlong *)((longlong)pvVar47 + 0x38) + 0x278) * 8);
          *plVar5 = *plVar5 + 1;
          goto LAB_fffff800002103b0;
        }
        FUN_fffff800002d4f80(plVar2);
        if (DAT_fffff80000023e88 == 3) {
          LOCK();
          pbVar4 = (byte *)(*(longlong *)((longlong)pvVar47 + 0x480) + 0xc4);
          *pbVar4 = *pbVar4 | 1;
          UNLOCK();
          goto LAB_fffff8000020f60c;
        }
        goto LAB_fffff8000020f620;
      }
      FUN_fffff800002d4f80(plVar2);
LAB_fffff8000020fed0:
      if (DAT_fffff80000023e88 == 3) break;
      goto LAB_fffff8000020f620;
    }
    if (uVar35 == 0x200) {
      *(undefined4 *)(param_2 + -0x1a7) = 0;
      if (*(char *)((longlong)param_2 + -0x414) != '\0') {
        FUN_fffff800002c4dc4(plVar2);
      }
      if (*(char *)((longlong)param_2 + -0x3fc) != '\0') {
        FUN_fffff8000033b344(plVar2);
      }
      lVar34 = param_2[-0x160];
      if ((((*(uint *)(param_2 + -0x1a7) & 2) != 0) && (*(char *)(lVar34 + 0x11e9) != '\0')) &&
         (cVar26 = FUN_fffff8000037b9c8(lVar34), cVar26 != '\0')) {
        FUN_fffff8000022bcc8(plVar2);
      }
      if ((char)param_2[-0x82] != '\0') {
        *(undefined1 *)(param_2 + -0x82) = 0;
        FUN_fffff8000037c464(lVar34);
        goto LAB_fffff8000020fdf0;
      }
LAB_fffff8000020fdf8:
      if (DAT_fffff80000023e88 == 3) {
        LOCK();
        pbVar4 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
        *pbVar4 = *pbVar4 | 1;
        UNLOCK();
        goto LAB_fffff8000020f60c;
      }
      goto LAB_fffff8000020f620;
    }
    if ((uVar35 >> 0xc & 1) != 0) {
      *(uint *)(param_2 + -0x1a7) = uVar35 & 0xffffefff;
      goto LAB_fffff8000020fdf8;
    }
    if ((uVar35 & 0x10) != 0) {
      if (DAT_fffff80000023e88 == 3) {
        LOCK();
        pbVar4 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
        *pbVar4 = *pbVar4 | 1;
        UNLOCK();
      }
                    /* WARNING: Subroutine does not return */
      FUN_fffff800002d28e8();
    }
    if ((uVar35 & 0xfffff7bb) == 0) {
      bVar48 = false;
      uVar32 = 0;
      do {
        lVar34 = param_2[(uVar32 & 0xff) - 0x1af];
        if (((bVar48) && ((*(uint *)(param_2 + -0x15f) >> ((uint)uVar32 & 0x1f) & 1) != 0)) &&
           (((*(uint *)(lVar34 + 0x760) >> 8 & 1) != 0 &&
            ((*(byte *)(*(longlong *)(lVar34 + 0x38) + 0xc) & 1) == 0)))) {
          FUN_fffff80000214bf0(plVar2,uVar32 & 0xff);
          FUN_fffff800002fcfa8(lVar34);
        }
        if (*(int *)(lVar34 + 0xcf8) != 0) {
          bVar48 = true;
        }
        if (*(char *)(lVar34 + 0x1c) != '\0') {
          FUN_fffff80000214bf0(plVar2,uVar32 & 0xff);
          FUN_fffff80000211790(lVar34);
          if (((*(uint *)(param_2[-0x157] + 0x1a0) >> 0xf & 1) == 0) &&
             (cVar26 = FUN_fffff8000023b300(plVar2,lVar34), cVar26 != '\0')) {
            bVar48 = true;
            *(uint *)((longlong)param_2 + -0xd0c) =
                 *(uint *)((longlong)param_2 + -0xd0c) | 1 << ((byte)uVar32 & 0x1f);
          }
        }
        uVar35 = 1 << ((byte)uVar32 & 0x1f);
        uVar35 = ~(uVar35 - 1 | uVar35) & *(uint *)(param_2 + -0x1a2);
        local_fc = 0;
        if (uVar35 != 0) {
          for (; (uVar35 >> local_fc & 1) == 0; local_fc = local_fc + 1) {
          }
        }
        uVar32 = (ulonglong)local_fc;
      } while (uVar35 != 0);
      FUN_fffff8000023c5ac(plVar2);
      if ((int)*plVar2 != 0x21) {
        FUN_fffff8000022bcc8(plVar2);
      }
    }
LAB_fffff800002100a7:
    if (DAT_fffff80000023e88 == 3) {
      LOCK();
      pbVar4 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
      *pbVar4 = *pbVar4 | 1;
      UNLOCK();
    }
    iVar29 = FUN_fffff80000209ee0(plVar2);
    if (iVar29 != 0) {
                    /* WARNING: Subroutine does not return */
      FUN_fffff80000395000(plVar2,iVar29);
    }
  } while( true );
  LOCK();
  pbVar4 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
  *pbVar4 = *pbVar4 | 1;
  UNLOCK();
  goto LAB_fffff8000020f60c;
LAB_fffff800002103b0:
  *(undefined1 *)((longlong)param_2 + -0xabb) = 1;
  LOCK();
  UNLOCK();
  clgi();
  if (0 < *(int *)((longlong)pvVar47 + 0x340)) goto LAB_fffff8000021087b;
  if ((DAT_fffff800000af8d0 != 0) &&
     ((*(int *)(*(longlong *)(param_2[-0x157] + 0x6388 + (ulonglong)*(byte *)(lVar34 + 0x14) * 8) +
               0x500c) != 0 ||
      (((uVar32 = *(ulonglong *)(param_2[-0x157] + 0x1a8), (uVar32 & 0xf) != 0 ||
        ((uVar32 & 0x60) != 0)) && ((int)((ulonglong)DAT_fffff800000af8d0 >> 0x20) != 0)))))) {
    *(undefined1 *)((longlong)param_2 + -0xabb) = 0;
    stgi();
    goto LAB_fffff800002103b0;
  }
  if ((char)param_2[-0x18] != '\0') {
    (*DAT_fffff800000d6de0)(0xfe);
  }
  if (*(ulonglong *)(lVar34 + 0xdc0) == *(ulonglong *)((longlong)pvVar47 + 0x78))
  goto LAB_fffff800002105d5;
  uVar45 = uVar45 & 0xffffffffffffff00;
  lVar39 = *plVar42;
  local_118 = (uint)uVar45;
  local_c8 = plVar42 + (ulonglong)*(uint *)(lVar34 + 0xd90) * 4 + 10;
  if (*(ulonglong *)(lVar34 + 0xdc0) == (*(ulonglong *)((longlong)pvVar47 + 0x78) | 1)) {
    *(undefined1 *)(lVar34 + 0xdc0) = 0;
    LOCK();
    uVar32 = *(ulonglong *)(lVar39 + 0x10);
    *(ulonglong *)(lVar39 + 0x10) = 0;
    UNLOCK();
    if (((uVar32 & 0x1000000) != 0) && ((DAT_fffff800000b1e20 & 0x8000) != 0)) {
      bVar48 = *(char *)(lVar34 + 0x11d0) == '\0';
      uVar45 = (ulonglong)bVar48;
      local_118 = (uint)bVar48;
    }
    local_120 = uVar32;
    if (((uVar32 & 1) == 0) && (((uVar32 & 0x1000000) == 0 || ((char)uVar45 != '\0')))) {
      if ((((uint)uVar32 >> 0x10 & 1) != 0) && (*(char *)((longlong)param_2 + -0xaba) == '\0')) {
        local_138 = (undefined8 *)CONCAT44(local_138._4_4_,0x13);
        cVar26 = FUN_fffff800003325cc
                           (plVar2,*(longlong *)
                                    (param_2[-0x157] + 0x6388 +
                                    (ulonglong)*(byte *)(lVar34 + 0x14) * 8) + 0x3c0,local_c8 + 3,
                            (int)local_c8[1]);
        if (cVar26 == '\0') {
          uVar45 = (ulonglong)local_118;
          goto LAB_fffff80000210651;
        }
      }
      if (((uint)uVar32 >> 8 & 1) != 0) {
        *(undefined1 *)(lVar36 + 0x5c) = 7;
      }
      uVar35 = 0;
      bVar48 = local_120._4_4_ != 0;
      local_110 = uVar35;
      uVar46 = local_120._4_4_;
      lVar34 = local_c0;
      if (bVar48) {
        for (; local_110 = uVar35, (local_120._4_4_ >> uVar35 & 1) == 0; uVar35 = uVar35 + 1) {
        }
      }
      while (local_c0 = lVar34, bVar48) {
        uVar46 = uVar46 ^ 1 << ((byte)uVar35 & 0x1f);
        FUN_fffff80000228e8c
                  (*(undefined8 *)(lVar39 + 0x20 + (ulonglong)uVar35 * 8),
                   *(undefined4 *)(lVar36 + 0x58));
        uVar35 = 0;
        bVar48 = uVar46 != 0;
        plVar42 = local_b8;
        lVar34 = local_c0;
        if (bVar48) {
          for (; (uVar46 >> uVar35 & 1) == 0; uVar35 = uVar35 + 1) {
          }
        }
      }
LAB_fffff80000210568:
      local_110 = uVar35;
      if (local_120._4_4_ != 0) {
        LOCK();
        *(uint *)(lVar39 + 0x18) = *(uint *)(lVar39 + 0x18) | local_120._4_4_;
        UNLOCK();
      }
      uVar45 = 0;
      if (1 < *(uint *)(plVar42 + 9)) {
        do {
          if ((int)uVar45 != *(int *)(lVar34 + 0xd90)) {
            plVar42[(uVar45 + 3) * 4] = plVar42[(uVar45 + 3) * 4] | uVar32;
          }
          uVar35 = (int)uVar45 + 1;
          uVar45 = (ulonglong)uVar35;
        } while (uVar35 < *(uint *)(plVar42 + 9));
      }
      if ((char)local_118 != '\0') {
        FUN_fffff80000392324
                  ((ulonglong)*(uint *)(lVar34 + 0xd90) * 0x1b8 +
                   *(longlong *)(lVar34 + 0xd98) + 0x14d8);
        *(undefined1 *)((longlong)plVar42 + 0x15) = 0;
      }
LAB_fffff800002105d5:
      if (((*(byte *)(lVar36 + 0x90) & 4) != 0) && (*(char *)((longlong)plVar42 + 0x15) == '\0')) {
        lVar34 = FUN_fffff80000355758(plVar2,lVar34);
        if ((char)lVar34 == '\0') {
          *(undefined1 *)((longlong)param_2 + -0xabb) = 0;
          stgi();
          if (DAT_fffff80000023e88 == 3) {
            lVar34 = *(longlong *)((longlong)pvVar47 + 0x480);
            LOCK();
            *(byte *)(lVar34 + 0xc4) = *(byte *)(lVar34 + 0xc4) | 1;
            UNLOCK();
          }
          if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
            lVar34 = FUN_fffff8000026e488(pvVar47);
            uVar49 = (undefined4)((ulonglong)lVar34 >> 0x20);
          }
          else {
            uVar32 = rdtsc();
            auVar14._8_8_ = 0;
            auVar14._0_8_ = *(ulonglong *)((longlong)pvVar47 + 0x28);
            auVar23._8_8_ = 0;
            auVar23._0_8_ =
                 CONCAT44((int)((ulonglong)lVar34 >> 0x20),(int)uVar32) |
                 uVar32 & 0xffffffff00000000;
            uVar49 = SUB164(auVar14 * auVar23,4);
            lVar34 = SUB168(auVar14 * auVar23,8);
          }
          lVar36 = *(longlong *)((longlong)pvVar47 + 0x2e9c0);
          uVar45 = lVar34 - *(longlong *)(lVar36 + 8);
          uVar32 = rdtsc();
          lVar39 = *(longlong *)(lVar36 + 0xa8);
          lVar41 = (uVar32 & 0xffffffff00000000 | CONCAT44(uVar49,(int)uVar32)) +
                   *(longlong *)((longlong)pvVar47 + 0x70);
          *(longlong *)(lVar36 + 8) = lVar34;
          plVar42 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x10);
          *plVar42 = *plVar42 + uVar45;
          *(longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0xa8) = lVar41;
          plVar42 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0xb0);
          *plVar42 = *plVar42 + (lVar41 - lVar39);
          uVar32 = *(ulonglong *)((longlong)pvVar47 + 0x58);
          if (uVar45 <= *(ulonglong *)((longlong)pvVar47 + 0x58)) {
            uVar32 = uVar45;
          }
          plVar42 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x18);
          *plVar42 = *plVar42 + uVar32;
          plVar5 = *(longlong **)((longlong)pvVar47 + 0x38);
          plVar5[0x1e] = plVar5[0x1e] + uVar32;
          plVar42 = (longlong *)(plVar5[0x4a7] + 8 + (longlong)(int)plVar5[0x4f] * 8);
          *plVar42 = *plVar42 + uVar32;
          if ((*plVar5 != 0) &&
             (lVar36 = *(longlong *)(*plVar5 + 0x3c0), *(char *)(lVar36 + 0x14) != '\0')) {
            plVar42 = (longlong *)(lVar36 + 0x1270);
            *plVar42 = *plVar42 + uVar45;
            plVar42 = (longlong *)(*(longlong *)(*plVar5 + 0x3c0) + 0x1278);
            *plVar42 = *plVar42 + uVar45;
          }
          *(longlong *)((longlong)pvVar47 + 0x60) = lVar34 + 1000;
          *(undefined4 *)(*(longlong *)((longlong)pvVar47 + 0x38) + 0x278) = 0x17;
          goto LAB_fffff8000020f60c;
        }
        *(undefined1 *)((longlong)plVar42 + 0x15) = 1;
      }
      if (*(longlong *)((longlong)pvVar47 + 0x48) != 0) {
        FUN_fffff8000024e1f0(pvVar47,plVar2,3,local_f8 + 2);
      }
      FUN_fffff80000392900(local_40 ^ (ulonglong)local_158);
      return;
    }
LAB_fffff80000210651:
    uVar43 = uVar32;
    if (((byte)DAT_fffff800000af2e0 & 1) != 0) {
      *(undefined1 *)(lVar36 + 0x5c) = 3;
      FUN_fffff800003556d4(plVar2,lVar34);
      *(undefined1 *)(lVar34 + 0x13d5) = 0;
      uVar35 = local_110;
      if (*(char *)((longlong)param_2 + -0xaba) == '\0') {
        local_c8[3] = *(longlong *)(*(longlong *)(lVar34 + 0xd98) + 0x14c8);
      }
      goto LAB_fffff80000210568;
    }
  }
  else {
    uVar43 = 0;
    uVar32 = 0;
    local_120 = 0;
    if (*(char *)(lVar34 + 0x13d6) != '\0') {
      *(undefined8 *)(lVar39 + 0x10) = 0;
      *(undefined8 *)(lVar34 + 0xdc0) = *(undefined8 *)((longlong)pvVar47 + 0x78);
      *(undefined1 *)(lVar36 + 0x5c) = 3;
      *(undefined1 *)(lVar34 + 0x13d5) = 0;
      uVar35 = local_110;
      goto LAB_fffff80000210568;
    }
  }
  uVar35 = DAT_fffff800000af2a8;
  uVar46 = *(int *)((longlong)pvVar47 + 0x80) + 1;
  *(uint *)((longlong)pvVar47 + 0x80) = uVar46;
  if (uVar35 < uVar46) {
    uVar32 = *(ulonglong *)((longlong)pvVar47 + 0x78);
    *(undefined4 *)((longlong)pvVar47 + 0x80) = 1;
    *(ulonglong *)((longlong)pvVar47 + 0x78) =
         (uVar32 + 0x80000 ^ uVar32) & 0xfffffffffff80000 ^ uVar32;
    *(undefined1 *)(lVar36 + 0x5c) = 1;
  }
  *(undefined8 *)(lVar34 + 0xdc0) = *(undefined8 *)((longlong)pvVar47 + 0x78);
  LOCK();
  uVar32 = *(ulonglong *)(lVar39 + 0x10);
  *(ulonglong *)(lVar39 + 0x10) = 0;
  UNLOCK();
  uVar32 = uVar43 | uVar32;
  if ((((uint)uVar32 >> 0x18 & 1) != 0) && ((DAT_fffff800000b1e20 & 0x8000) != 0)) {
    uVar27 = (undefined1)uVar45;
    if (*(char *)(lVar34 + 0x11d0) == '\0') {
      uVar27 = 1;
    }
    local_118 = CONCAT31(local_118._1_3_,uVar27);
  }
  local_120 = uVar32;
  FUN_fffff800003556d4(plVar2,lVar34);
  uVar49 = *(undefined4 *)((longlong)pvVar47 + 0x80);
  *(uint *)(lVar36 + 0xc0) = *(uint *)(lVar36 + 0xc0) & 0x80001ffb;
  *(undefined4 *)(lVar36 + 0x58) = uVar49;
  uVar35 = local_110;
  if (*(char *)((longlong)param_2 + -0xaba) == '\0') {
    *(undefined4 *)(local_c8 + 1) = *(undefined4 *)((longlong)pvVar47 + 0x80);
    *local_c8 = *(longlong *)((longlong)pvVar47 + 0x78);
    local_c8[3] = *(longlong *)(*(longlong *)(lVar34 + 0xd98) + 0x14c8);
  }
  goto LAB_fffff80000210568;
LAB_fffff8000021087b:
  if (((*(uint *)(lVar36 + 0xa8) & 0x80000000) != 0) && (*(int *)(lVar34 + 0x13e0) != 0)) {
    *(undefined8 *)(lVar36 + 0x70) = 0xffffffffffffffff;
    FUN_fffff80000242f60(plVar2,plVar42,lVar36);
  }
  uVar35 = *(uint *)((longlong)pvVar47 + (longlong)*(int *)((longlong)pvVar47 + 0x340) * 4 + 0x304);
  lVar34 = 0;
  *(uint *)((longlong)pvVar47 + (longlong)*(int *)((longlong)pvVar47 + 0x340) * 4 + 0x304) =
       uVar35 | 0x80000000;
  *(uint *)((longlong)pvVar47 + 0x340) = *(uint *)((longlong)pvVar47 + 0x340) | 0x80000000;
  *(uint *)(param_2 + -0x1d6) = uVar35;
  *(undefined1 *)((longlong)param_2 + -0xabb) = 0;
  stgi();
  if (DAT_fffff80000023e88 == 3) {
    lVar34 = *(longlong *)((longlong)pvVar47 + 0x480);
    LOCK();
    *(byte *)(lVar34 + 0xc4) = *(byte *)(lVar34 + 0xc4) | 1;
    UNLOCK();
  }
  if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
    lVar34 = FUN_fffff8000026e488(pvVar47);
    uVar49 = (undefined4)((ulonglong)lVar34 >> 0x20);
  }
  else {
    uVar32 = rdtsc();
    auVar15._8_8_ = 0;
    auVar15._0_8_ = *(ulonglong *)((longlong)pvVar47 + 0x28);
    auVar24._8_8_ = 0;
    auVar24._0_8_ =
         CONCAT44((int)((ulonglong)lVar34 >> 0x20),(int)uVar32) | uVar32 & 0xffffffff00000000;
    uVar49 = SUB164(auVar15 * auVar24,4);
    lVar34 = SUB168(auVar15 * auVar24,8);
  }
  lVar36 = *(longlong *)((longlong)pvVar47 + 0x2e9c0);
  uVar45 = lVar34 - *(longlong *)(lVar36 + 8);
  uVar32 = rdtsc();
  lVar39 = *(longlong *)(lVar36 + 0xa8);
  lVar41 = (uVar32 & 0xffffffff00000000 | CONCAT44(uVar49,(int)uVar32)) +
           *(longlong *)((longlong)pvVar47 + 0x70);
  *(longlong *)(lVar36 + 8) = lVar34;
  plVar42 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x10);
  *plVar42 = *plVar42 + uVar45;
  *(longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0xa8) = lVar41;
  plVar42 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0xb0);
  *plVar42 = *plVar42 + (lVar41 - lVar39);
  uVar32 = *(ulonglong *)((longlong)pvVar47 + 0x58);
  if (uVar45 <= *(ulonglong *)((longlong)pvVar47 + 0x58)) {
    uVar32 = uVar45;
  }
  plVar42 = (longlong *)(*(longlong *)((longlong)pvVar47 + 0x2e9c0) + 0x18);
  *plVar42 = *plVar42 + uVar32;
  plVar5 = *(longlong **)((longlong)pvVar47 + 0x38);
  plVar5[0x1e] = plVar5[0x1e] + uVar32;
  plVar42 = (longlong *)(plVar5[0x4a7] + 8 + (longlong)(int)plVar5[0x4f] * 8);
  *plVar42 = *plVar42 + uVar32;
  if ((*plVar5 != 0) && (lVar36 = *(longlong *)(*plVar5 + 0x3c0), *(char *)(lVar36 + 0x14) != '\0'))
  {
    plVar42 = (longlong *)(lVar36 + 0x1270);
    *plVar42 = *plVar42 + uVar45;
    plVar42 = (longlong *)(*(longlong *)(*plVar5 + 0x3c0) + 0x1278);
    *plVar42 = *plVar42 + uVar45;
  }
  *(longlong *)((longlong)pvVar47 + 0x60) = lVar34 + 1000;
  *(undefined4 *)(*(longlong *)((longlong)pvVar47 + 0x38) + 0x278) = 0x17;
  FUN_fffff800002188d0(pvVar47,plVar2);
  goto LAB_fffff8000020f60c;
}

