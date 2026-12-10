
void FUN_fffff8000022ca40(longlong param_1)

{
  uint *puVar1;
  byte *pbVar2;
  longlong *plVar3;
  int *piVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong lVar7;
  ulonglong uVar8;
  code *pcVar9;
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
  undefined1 auVar25 [16];
  void *pvVar26;
  char cVar27;
  byte bVar28;
  char cVar29;
  undefined1 uVar30;
  short sVar31;
  int iVar32;
  uint uVar33;
  ulonglong uVar34;
  undefined4 uVar37;
  undefined8 uVar35;
  undefined4 extraout_var;
  longlong lVar36;
  uint uVar38;
  longlong *plVar39;
  ulonglong *puVar40;
  longlong lVar41;
  longlong lVar42;
  undefined1 *puVar43;
  undefined1 *puVar44;
  void *pvVar45;
  longlong lVar46;
  longlong *plVar47;
  longlong lVar48;
  byte bVar49;
  uint uVar50;
  ulonglong uVar51;
  bool bVar52;
  undefined1 local_a8 [8];
  undefined1 auStack_a0 [24];
  undefined1 local_88;
  uint local_68;
  undefined8 local_60;
  undefined4 local_58;
  uint local_54;
  int local_50;
  uint local_4c;
  uint local_48;
  undefined8 local_40 [2];
  ulonglong local_30;
  
  puVar43 = local_a8;
  local_30 = DAT_fffff800000235e0 ^ (ulonglong)local_a8;
  piVar4 = (int *)(param_1 + -0xec0);
  local_54 = 0;
LAB_fffff8000022ca7d:
  uVar50 = 0;
LAB_fffff8000022ca90:
  pvVar45 = ExceptionList;
  if (DAT_fffff80000023e88 == 2) {
    lVar36 = *(longlong *)((longlong)ExceptionList + 0x480);
    if (*(char *)(lVar36 + 0x39) == '\0') {
      if (*(char *)(lVar36 + 0x3a) == '\0') goto LAB_fffff8000022caf5;
      *(undefined1 *)(lVar36 + 0x3a) = 0;
    }
    else {
      *(undefined1 *)(lVar36 + 0x39) = 0;
    }
    local_60 = 0x40;
    FUN_fffff80000205720
              (*(longlong *)(*(longlong *)((longlong)pvVar45 + 0x368) + 0x140) + 0x180,0x40,0,0);
  }
LAB_fffff8000022caf5:
  if (DAT_fffff80000023e88 != 1) {
    if (DAT_fffff80000023e88 == 2) {
      plVar47 = *(longlong **)((longlong)pvVar45 + 0x480);
      plVar3 = *(longlong **)((longlong)pvVar45 + 0x38);
      if ((((char)plVar47[7] != '\0') || (plVar47[3] != 0)) || (plVar3[0x21] != 0)) {
        FUN_fffff80000243478(plVar47,plVar3);
        plVar47 = *(longlong **)((longlong)ExceptionList + 0x480);
        pvVar45 = ExceptionList;
      }
      uVar38 = *(uint *)(plVar47 + 5);
      pvVar26 = ExceptionList;
      while (((ExceptionList = pvVar26, 1 < uVar38 && (*plVar3 != 0)) &&
             ((*(uint *)(*plVar3 + 0x188) & 0x800) == 0))) {
        if ((char)plVar3[1] == '\0') {
          if (plVar3[0x19] != 0) {
            lVar36 = *plVar47;
            plVar39 = (longlong *)(lVar36 + 0x700);
            if (*(int *)(lVar36 + 0x720) == 1) {
              lVar46 = *plVar39;
              plVar5 = *(longlong **)((longlong)pvVar26 + 0x28ec0);
              if ((*(longlong **)(lVar46 + 8) != plVar39) ||
                 (plVar6 = *(longlong **)(lVar36 + 0x708), (longlong *)*plVar6 != plVar39))
              goto LAB_fffff8000022e1c7;
              *plVar6 = lVar46;
              *(longlong **)(lVar46 + 8) = plVar6;
              if (plVar5 == plVar39) {
                *(undefined8 *)((longlong)pvVar26 + 0x28ee8) =
                     *(undefined8 *)(*(longlong *)((longlong)pvVar26 + 0x28ec0) + 0x10);
                *(undefined1 *)((longlong)pvVar26 + 0xe) = 1;
              }
            }
            *(undefined4 *)(lVar36 + 0x720) = 0;
          }
          LOCK();
          puVar40 = (ulonglong *)(plVar3 + 0x11);
          uVar34 = *puVar40;
          *puVar40 = *puVar40 | 1;
          UNLOCK();
          if ((uVar34 & 1) != 0) {
            FUN_fffff80000204564(plVar3 + 0x11);
          }
          *(undefined4 *)(plVar3 + 0x12) = 2;
          FUN_fffff800003901fc(plVar47,plVar3);
          LOCK();
          plVar3[0x11] = 0;
          UNLOCK();
        }
        else {
          plVar39 = plVar3 + 0x41;
          lVar36 = *plVar39;
          if ((*(longlong **)(lVar36 + 8) != plVar39) ||
             (plVar5 = (longlong *)plVar3[0x42], (longlong *)*plVar5 != plVar39)) {
LAB_fffff8000022e1c7:
            pcVar9 = (code *)swi(0x29);
            (*pcVar9)(3);
            puVar43 = auStack_a0;
            goto LAB_fffff8000022e1ce;
          }
          *plVar5 = lVar36;
          *(longlong **)(lVar36 + 8) = plVar5;
          *(int *)(plVar47 + 5) = (int)plVar47[5] + -1;
          *(undefined1 *)((longlong)plVar3 + 0x4b) = 0;
          if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
            FUN_fffff8000026e488(pvVar45);
            FUN_fffff80000243538(plVar47,plVar3);
          }
          else {
            rdtsc();
            FUN_fffff80000243538(plVar47,plVar3);
          }
        }
        uVar38 = *(uint *)(plVar47 + 5);
        pvVar26 = ExceptionList;
      }
      goto LAB_fffff8000022d006;
    }
    lVar36 = *(longlong *)((longlong)pvVar45 + 0x480);
    plVar47 = *(longlong **)((longlong)pvVar45 + 0x38);
    lVar46 = plVar47[0x44];
    if (((*(char *)(lVar36 + 0xc5) == '\0') &&
        (*(longlong *)(**(longlong **)(lVar36 + 8) + 0x10) == 0)) &&
       (*(char *)(**(longlong **)(lVar36 + 8) + 0x3c) == '\0')) {
      if (*(char *)(lVar46 + 0x4b) != '\0') {
        local_58 = 0;
        lVar7 = *(longlong *)(DAT_fffff800000a2138 + (ulonglong)*(uint *)(lVar46 + 0x10c) * 8);
        uVar38 = *(uint *)(lVar7 + 0x1c4);
        if (((uVar38 & 0x3ffffff) != 0) && (uVar38 != 0)) {
          puVar40 = (ulonglong *)(lVar7 + 0x1c8);
          uVar33 = uVar50;
          do {
            uVar34 = *puVar40;
            lVar7 = 0;
            if (uVar34 != 0) {
              for (; (uVar34 >> lVar7 & 1) == 0; lVar7 = lVar7 + 1) {
              }
            }
            local_58 = (undefined4)lVar7;
            if (uVar34 != 0) {
              if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
                uVar34 = FUN_fffff8000026e488();
              }
              else {
                uVar51 = rdtsc();
                auVar11._8_8_ = 0;
                auVar11._0_8_ = *(ulonglong *)((longlong)ExceptionList + 0x28);
                auVar19._8_8_ = 0;
                auVar19._0_8_ =
                     CONCAT44((int)(uVar34 >> 0x20),(int)uVar51) | uVar51 & 0xffffffff00000000;
                uVar34 = SUB168(auVar11 * auVar19,8);
              }
              if (*(ulonglong *)(lVar46 + 0xf8) < uVar34) {
                lVar7 = *plVar47;
                if (lVar7 == 0) goto LAB_fffff8000022cff2;
                if ((*(uint *)(*(longlong *)(lVar7 + 0x408) + 0x1a0) >> 0xf & 1) != 0)
                goto LAB_fffff8000022cfd7;
                plVar3 = *(longlong **)(lVar7 + 0x3c0);
                if (((((uint)plVar3[0xb6] & 0xc00) - 0x800 & 0xfffffbff) != 0) ||
                   ((*(byte *)(*(longlong *)(lVar7 + 0x408) + 0x1a8) & 0xf) == 3))
                goto LAB_fffff8000022cfd1;
                if (*(char *)(*(longlong *)(lVar7 + 0x3c0) + 0x13d2) != '\0') {
                  uVar34 = 0x170;
                  uVar38 = uVar50;
                  goto LAB_fffff8000022cfb0;
                }
                bVar28 = *(byte *)(plVar3 + 0xcc);
                uVar38 = (uint)bVar28;
                bVar52 = bVar28 == 0;
                if (!bVar52) {
                  cVar29 = *(char *)((longlong)plVar3 + 0x5a2);
                  if ((int)plVar3[0xb5] < 0) {
                    lVar7 = *(longlong *)(*plVar3 + 0x3c0);
                    if (*(char *)(lVar7 + 0x13d2) == '\0') {
                      if (*(int *)(lVar7 + 0x17f0) == 1) {
                        cVar27 = **(char **)(lVar7 + 0x1760);
                        goto LAB_fffff8000022cf4c;
                      }
                      if (((*(int *)(lVar7 + 0x1498) == 2) ||
                          (lVar7 = **(longlong **)(lVar7 + 0x13c0),
                          (*(uint *)(lVar7 + 0x60) >> 8 & 1) == 0)) ||
                         ((*(byte *)(lVar7 + 0xc) & 0x10) != 0)) goto LAB_fffff8000022cf5a;
                    }
                    else {
                      cVar27 = FUN_fffff80000239ff4((undefined8 *)(lVar7 + 0x13c0));
LAB_fffff8000022cf4c:
                      if (cVar27 == '\0') goto LAB_fffff8000022cf5a;
                    }
                    if ((*(uint *)(plVar3 + 0xb5) & 0x100) != 0) goto LAB_fffff8000022cf5a;
LAB_fffff8000022cf80:
                    uVar38 = bVar28 - 1;
                  }
                  else {
LAB_fffff8000022cf5a:
                    if (cVar29 != '\0') {
                      if ((int)plVar3[0x2fe] == 1) {
                        uVar33 = (uint)*(byte *)(plVar3[0x2ec] + 2);
                      }
                      else {
                        uVar33 = *(uint *)plVar3[7];
                      }
                      if ((uVar33 & 1) == 0) goto LAB_fffff8000022cf80;
                    }
                  }
                  bVar52 = uVar38 == 0;
                }
                bVar52 = !bVar52;
                goto LAB_fffff8000022cfd3;
              }
              break;
            }
            uVar33 = uVar33 + 1;
            local_58 = 0;
            puVar40 = puVar40 + 1;
          } while (uVar33 < uVar38);
        }
      }
      goto LAB_fffff8000022d006;
    }
    goto LAB_fffff8000022cffe;
  }
  lVar36 = *(longlong *)((longlong)pvVar45 + 0x38);
  if ((*(short *)((longlong)pvVar45 + 0xc) == 0) && (*(longlong *)((longlong)pvVar45 + 0x480) == 0))
  {
    if (*(char *)(lVar36 + 0x4d) != '\0') {
      plVar47 = (longlong *)(&DAT_fffff800000a3b80)[*(uint *)(lVar36 + 0x80)];
      puVar1 = (uint *)((longlong)plVar47 + 4);
      uVar38 = uVar50;
      if (*puVar1 != 0) {
        do {
          plVar47 = plVar47 + 1;
          if (*plVar47 != 0) {
            if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
              uVar34 = FUN_fffff8000026e488(pvVar45);
            }
            else {
              uVar34 = rdtsc();
              auVar10._8_8_ = 0;
              auVar10._0_8_ = *(ulonglong *)((longlong)pvVar45 + 0x28);
              auVar18._8_8_ = 0;
              auVar18._0_8_ =
                   CONCAT44((int)((ulonglong)*plVar47 >> 0x20),(int)uVar34) |
                   uVar34 & 0xffffffff00000000;
              uVar34 = SUB168(auVar10 * auVar18,8);
            }
            if (*(ulonglong *)(lVar36 + 0x148) < uVar34) {
              FUN_fffff80000385860(pvVar45,lVar36);
              *(undefined1 *)(lVar36 + 0x50) = 3;
              FUN_fffff80000383d8c(pvVar45,lVar36);
            }
            break;
          }
          uVar38 = uVar38 + 1;
        } while (uVar38 < *puVar1);
      }
    }
  }
  else {
    FUN_fffff80000383844(pvVar45,lVar36);
  }
  goto LAB_fffff8000022d006;
  while( true ) {
    uVar38 = uVar38 + 1;
    uVar34 = (ulonglong)((int)uVar34 - 0x10);
    if (7 < uVar38) break;
LAB_fffff8000022cfb0:
    uVar33 = *(uint *)(uVar34 + *(longlong *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x1558));
    local_50 = 0x1f;
    if (uVar33 != 0) {
      for (; uVar33 >> local_50 == 0; local_50 = local_50 + -1) {
      }
    }
    if (uVar33 != 0) {
      if ((7 - uVar38) * 0x20 + local_50 != 0) {
        bVar52 = true;
        goto LAB_fffff8000022cfd3;
      }
      break;
    }
  }
LAB_fffff8000022cfd1:
  bVar52 = false;
LAB_fffff8000022cfd3:
  if (!bVar52) {
LAB_fffff8000022cfd7:
    if ((*(uint *)(plVar47[0x43] + 0x14) < 2) ||
       (uVar34 = FUN_fffff8000023d508(plVar47), uVar34 < 2)) {
LAB_fffff8000022cff2:
      if (*(longlong *)(lVar46 + 0x50) != 0) {
        *(undefined1 *)(plVar47 + 10) = 3;
LAB_fffff8000022cffe:
        FUN_fffff80000207ff4(lVar36);
      }
    }
  }
LAB_fffff8000022d006:
  if (*(longlong *)(*(longlong *)(param_1 + -0xd80) + 0x180) != 0) {
    LOCK();
    plVar47 = (longlong *)(*(longlong *)(param_1 + -0xd80) + 0x180);
    lVar36 = *plVar47;
    *plVar47 = 0;
    UNLOCK();
    if ((lVar36 != 0) && (iVar32 = FUN_fffff8000020a070(piVar4), iVar32 != 0)) {
                    /* WARNING: Subroutine does not return */
      FUN_fffff80000395000(piVar4,iVar32);
    }
  }
  if (1 < DAT_fffff80000023e88 - 1U) {
    lVar36 = *(longlong *)((longlong)ExceptionList + 0x480);
    if (*(char *)(lVar36 + 0xc5) != '\0') goto LAB_fffff8000022ca90;
    LOCK();
    *(undefined1 *)(lVar36 + 0xc4) = 0;
    UNLOCK();
    if (*(char *)(lVar36 + 0xc5) != '\0') {
      LOCK();
      *(byte *)(lVar36 + 0xc4) = *(byte *)(lVar36 + 0xc4) | 1;
      UNLOCK();
      goto LAB_fffff8000022ca7d;
    }
  }
  pvVar45 = ExceptionList;
  if (((((DAT_fffff800000a8548 & 0x7fffffff) != 0) || (DAT_fffff800000a8540 != 0)) ||
      (*(char *)(param_1 + -0x768) != '\0')) || (*(char *)(param_1 + -0x750) != '\0')) {
    FUN_fffff800002d2ea8(piVar4,ExceptionList);
  }
  uVar38 = ((uint)*(byte *)(*(longlong *)(param_1 + -0xab8) + 0x6679) << 0x11 ^
           *(uint *)(param_1 + -0xd38)) & 0x20000 ^ *(uint *)(param_1 + -0xd38);
  *(uint *)(param_1 + -0xd38) = uVar38;
  if (uVar38 != 0) {
    if (uVar38 == 0x200) {
      *(undefined4 *)(param_1 + -0xd38) = 0;
      if (*(char *)(param_1 + -0x414) != '\0') {
        FUN_fffff800002c4dc4(piVar4);
      }
      if (*(char *)(param_1 + -0x3fc) != '\0') {
        FUN_fffff8000033b344(piVar4);
      }
      lVar36 = *(longlong *)(param_1 + -0xb00);
      if ((((*(uint *)(param_1 + -0xd38) & 2) != 0) && (*(char *)(lVar36 + 0x11e9) != '\0')) &&
         (cVar29 = FUN_fffff8000037b9c8(lVar36), cVar29 != '\0')) {
        FUN_fffff8000022bcc8(piVar4);
      }
      if (*(char *)(param_1 + -0x410) != '\0') {
        *(undefined1 *)(param_1 + -0x410) = 0;
        FUN_fffff8000037c464(lVar36);
        FUN_fffff8000022bcc8(piVar4);
      }
    }
    else {
      if ((uVar38 >> 0xc & 1) == 0) {
        if ((uVar38 & 0x10) != 0) {
          if (DAT_fffff80000023e88 == 3) {
            LOCK();
            pbVar2 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
            *pbVar2 = *pbVar2 | 1;
            UNLOCK();
          }
                    /* WARNING: Subroutine does not return */
          FUN_fffff800002d28e8();
        }
        if ((uVar38 & 0xfffff7bb) == 0) {
          bVar52 = false;
          uVar34 = 0;
          do {
            lVar36 = *(longlong *)(param_1 + -0xd78 + (uVar34 & 0xff) * 8);
            if (((bVar52) && ((*(uint *)(param_1 + -0xaf8) >> ((uint)uVar34 & 0x1f) & 1) != 0)) &&
               (((*(uint *)(lVar36 + 0x760) >> 8 & 1) != 0 &&
                ((*(byte *)(*(longlong *)(lVar36 + 0x38) + 0xc) & 1) == 0)))) {
              FUN_fffff80000214bf0(piVar4,uVar34 & 0xff);
              local_88 = 1;
              bVar28 = FUN_fffff800002390a0(lVar36 + 0x80,*(ulonglong *)(lVar36 + 0x760) & 0xff);
              *(byte *)(lVar36 + 0x1c) = *(byte *)(lVar36 + 0x1c) | bVar28;
              pbVar2 = (byte *)(*(longlong *)(lVar36 + 0x38) + 0xc);
              *pbVar2 = *pbVar2 | 1;
            }
            if (*(int *)(lVar36 + 0xcf8) != 0) {
              bVar52 = true;
            }
            if (*(char *)(lVar36 + 0x1c) != '\0') {
              FUN_fffff80000214bf0(piVar4,uVar34 & 0xff);
              FUN_fffff80000211790(lVar36);
              cVar29 = FUN_fffff8000023aa88(piVar4,lVar36);
              if (cVar29 != '\0') {
                bVar52 = true;
                *(uint *)(param_1 + -0xd0c) =
                     *(uint *)(param_1 + -0xd0c) | 1 << ((byte)uVar34 & 0x1f);
              }
            }
            uVar50 = 1 << ((byte)uVar34 & 0x1f);
            uVar50 = ~(uVar50 - 1 | uVar50) & *(uint *)(param_1 + -0xd10);
            local_48 = 0;
            if (uVar50 != 0) {
              for (; (uVar50 >> local_48 & 1) == 0; local_48 = local_48 + 1) {
              }
            }
            uVar34 = (ulonglong)local_48;
          } while (uVar50 != 0);
          FUN_fffff8000023c5ac(piVar4);
          if (*piVar4 != 0x21) {
            FUN_fffff8000022bcc8(piVar4);
          }
        }
LAB_fffff8000022d81f:
        if (DAT_fffff80000023e88 == 3) {
          LOCK();
          pbVar2 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
          *pbVar2 = *pbVar2 | 1;
          UNLOCK();
        }
        iVar32 = FUN_fffff80000209ee0(piVar4);
        if (iVar32 != 0) {
                    /* WARNING: Subroutine does not return */
          FUN_fffff80000395000(piVar4,iVar32);
        }
        goto LAB_fffff8000022ca7d;
      }
      *(uint *)(param_1 + -0xd38) = uVar38 & 0xffffefff;
    }
    if (DAT_fffff80000023e88 == 3) goto code_r0xfffff8000022d6d6;
    goto LAB_fffff8000022ca90;
  }
  if (*(int *)((longlong)pvVar45 + 0x350) != 0) {
    FUN_fffff8000021b580(pvVar45);
  }
  if (((DAT_fffff80000023e88 == 2) && (*(char *)(param_1 + -0xd60) != '\0')) &&
     (*(char *)((longlong)pvVar45 + 0x4d0) != '\0')) {
    lVar36 = *(longlong *)(param_1 + -0xd78);
    local_40[0] = 0;
    sVar31 = FUN_fffff800003914f4(*(longlong *)((longlong)ExceptionList + 0x480) + 0x80,local_40);
    if (sVar31 == 0) {
      LOCK();
      puVar40 = (ulonglong *)(lVar36 + 0x2c8);
      uVar34 = *puVar40;
      *puVar40 = *puVar40 | 1;
      UNLOCK();
      if ((uVar34 & 1) != 0) {
        FUN_fffff80000204564(lVar36 + 0x2c8);
      }
      if ((*(int *)(lVar36 + 0x88) == 1) && ((*(byte *)(lVar36 + 0x98) & 1) != 0)) {
        FUN_fffff8000021eecc(lVar36 + 0x80,0);
      }
      else {
        LOCK();
        *(undefined8 *)(lVar36 + 0x2c8) = 0;
        UNLOCK();
      }
    }
  }
  do {
    bVar52 = false;
    uVar34 = 0;
    do {
      lVar36 = *(longlong *)(param_1 + -0xd78 + (uVar34 & 0xff) * 8);
      if (((bVar52) && ((*(uint *)(param_1 + -0xaf8) >> ((uint)uVar34 & 0x1f) & 1) != 0)) &&
         (((*(uint *)(lVar36 + 0x760) >> 8 & 1) != 0 &&
          ((*(byte *)(*(longlong *)(lVar36 + 0x38) + 0xc) & 1) == 0)))) {
        FUN_fffff80000214bf0(piVar4,uVar34 & 0xff);
        local_88 = 1;
        bVar28 = FUN_fffff800002390a0(lVar36 + 0x80,*(ulonglong *)(lVar36 + 0x760) & 0xff);
        *(byte *)(lVar36 + 0x1c) = *(byte *)(lVar36 + 0x1c) | bVar28;
        pbVar2 = (byte *)(*(longlong *)(lVar36 + 0x38) + 0xc);
        *pbVar2 = *pbVar2 | 1;
      }
      if (*(int *)(lVar36 + 0xcf8) != 0) {
        bVar52 = true;
      }
      if (*(char *)(lVar36 + 0x1c) != '\0') {
        FUN_fffff80000214bf0(piVar4,uVar34 & 0xff);
        FUN_fffff80000211790(lVar36);
        cVar29 = FUN_fffff8000023aa88(piVar4,lVar36);
        if (cVar29 != '\0') {
          bVar52 = true;
          *(uint *)(param_1 + -0xd0c) = *(uint *)(param_1 + -0xd0c) | 1 << ((byte)uVar34 & 0x1f);
        }
      }
      uVar38 = 1 << ((byte)uVar34 & 0x1f);
      uVar38 = ~(uVar38 - 1 | uVar38) & *(uint *)(param_1 + -0xd10);
      local_4c = 0;
      if (uVar38 != 0) {
        for (; (uVar38 >> local_4c & 1) == 0; local_4c = local_4c + 1) {
        }
      }
      uVar34 = (ulonglong)local_4c;
    } while (uVar38 != 0);
    cVar29 = FUN_fffff800002148a0(piVar4);
    if (cVar29 == '\0') goto LAB_fffff8000022d81f;
    lVar36 = *(longlong *)(param_1 + -0xb00);
    if (*(char *)(lVar36 + 0x11e9) != '\0') {
      FUN_fffff8000037b9c8(lVar36);
      goto LAB_fffff8000022d5f7;
    }
    if ((*(char *)(lVar36 + 0x2d) != '\0') &&
       (cVar29 = FUN_fffff800002d25c0(piVar4), cVar29 != '\0')) goto LAB_fffff8000022d5ff;
    cVar29 = FUN_fffff8000023a360(piVar4);
  } while (cVar29 != '\0');
  if (*(char *)(*(longlong *)(lVar36 + 8) + 0x13) != '\0') {
    FUN_fffff800002d4f80(piVar4);
    goto LAB_fffff8000022d5ff;
  }
  uVar34 = FUN_fffff8000021c250();
  if (*(longlong *)(param_1 + -0xad8) + 10000000U <= uVar34) {
    *(ulonglong *)(param_1 + -0xad8) = uVar34;
  }
  if (*(int *)((longlong)pvVar45 + 0x29b78) != 0) {
    if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
      uVar34 = FUN_fffff8000026e488(pvVar45);
    }
    else {
      uVar51 = rdtsc();
      auVar12._8_8_ = 0;
      auVar12._0_8_ = *(ulonglong *)((longlong)pvVar45 + 0x28);
      auVar20._8_8_ = 0;
      auVar20._0_8_ = CONCAT44((int)(uVar34 >> 0x20),(int)uVar51) | uVar51 & 0xffffffff00000000;
      uVar34 = SUB168(auVar12 * auVar20,8);
    }
    if ((*(longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x118) + 300000U <= uVar34) &&
       (FUN_fffff8000023a710(pvVar45,0), *(char *)((longlong)pvVar45 + 0x29b80) != '\0')) {
      if (**(longlong **)((longlong)pvVar45 + 0x40) != 0) {
        FUN_fffff8000023bb4c
                  (**(longlong **)((longlong)pvVar45 + 0x40),
                   *(undefined8 *)((longlong)pvVar45 + 0x29b88));
      }
      *(undefined1 *)((longlong)pvVar45 + 0x29b80) = 0;
    }
  }
  pvVar26 = ExceptionList;
  if (((*(char *)(param_1 + -0xd60) != '\0') && (*(char *)((longlong)pvVar45 + 0x2e8) != '\0')) &&
     (*(longlong *)((longlong)pvVar45 + 0x2d8) != *(longlong *)((longlong)pvVar45 + 0x2e0))) {
    lVar46 = *(longlong *)(*(longlong *)(param_1 + -0xab8) + 0x68d0);
    if (DAT_fffff8000002a7c4 == 1) {
      uVar37 = (undefined4)((ulonglong)*(longlong *)(param_1 + -0xab8) >> 0x20);
      if (lVar46 == 0) {
        if (*(char *)(param_1 + -0xd60) != '\0') {
          if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
            uVar34 = FUN_fffff8000026e488(ExceptionList);
          }
          else {
            uVar34 = rdtsc();
            auVar14._8_8_ = 0;
            auVar14._0_8_ = *(ulonglong *)((longlong)ExceptionList + 0x28);
            auVar22._8_8_ = 0;
            auVar22._0_8_ = CONCAT44(uVar37,(int)uVar34) | uVar34 & 0xffffffff00000000;
            uVar34 = SUB168(auVar14 * auVar22,8);
          }
          if (uVar34 < *(longlong *)((longlong)pvVar26 + 0x2f0) + 50000000U)
          goto LAB_fffff8000022d4ee;
        }
LAB_fffff8000022d4a3:
        lVar46 = *(longlong *)((longlong)pvVar26 + 0x2e0);
      }
      else if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
        uVar35 = FUN_fffff8000026e488(ExceptionList);
        *(undefined8 *)((longlong)pvVar26 + 0x2f0) = uVar35;
      }
      else {
        uVar34 = rdtsc();
        auVar13._8_8_ = 0;
        auVar13._0_8_ = *(ulonglong *)((longlong)ExceptionList + 0x28);
        auVar21._8_8_ = 0;
        auVar21._0_8_ = CONCAT44(uVar37,(int)uVar34) | uVar34 & 0xffffffff00000000;
        *(longlong *)((longlong)ExceptionList + 0x2f0) = SUB168(auVar13 * auVar21,8);
      }
    }
    else if (lVar46 == 0) goto LAB_fffff8000022d4a3;
    if (lVar46 != *(longlong *)((longlong)pvVar26 + 0x2d8)) {
      wrmsr(0xc00102b3,lVar46);
      *(longlong *)((longlong)pvVar26 + 0x2d8) = lVar46;
      plVar47 = (longlong *)(*(longlong *)((longlong)pvVar26 + 0x2e9c0) + 0x130);
      *plVar47 = *plVar47 + 1;
      plVar47 = (longlong *)(*(longlong *)(*(longlong *)(param_1 + -0xd80) + 0x2538) + 0x4b0);
      *plVar47 = *plVar47 + 1;
    }
  }
LAB_fffff8000022d4ee:
  FUN_fffff8000023bc9c();
  FUN_fffff80000235d68(lVar36);
  if (*piVar4 == 0x21) {
    if ((*(uint *)(*(longlong *)(param_1 + -0xab8) + 0x1a0) >> 0xf & 1) == 0) {
      *(undefined1 *)(param_1 + -0xc0) = 0;
      cVar29 = *(char *)(lVar36 + 0x149f);
      *(undefined1 *)(lVar36 + 0x149f) = 0;
      if (cVar29 != '\0') {
        *(undefined1 *)(param_1 + -0xc0) = 1;
        pbVar2 = (byte *)(*(longlong *)(param_1 + -0xb00) + 0x1c);
        *pbVar2 = *pbVar2 | *(byte *)(*(longlong *)(param_1 + -0xb00) + 0x1f);
      }
    }
    if (*(char *)((longlong)pvVar45 + 0xe) != '\0') {
      FUN_fffff8000023b01c(pvVar45);
      *(undefined1 *)((longlong)pvVar45 + 0xe) = 0;
    }
    if (*(char *)(param_1 + -0xd1e) != '\0') {
      if (*(char *)(param_1 + -0xd1d) != '\0') {
        if (DAT_fffff800000af7a0 != '\0') {
          *(undefined8 *)(*(longlong *)(param_1 + -0xd08) + 0x200) = 0;
        }
        FUN_fffff8000032fb0c(piVar4,1);
      }
      *(undefined1 *)(param_1 + -0xd1e) = 0;
    }
    if ((*(char *)(*(longlong *)(*(longlong *)(param_1 + -0xb00) + 0x13c0) + 0x160) == '\0') ||
       (sVar31 = FUN_fffff800002d2924(piVar4), sVar31 == 0)) {
      pvVar45 = ExceptionList;
      lVar36 = *(longlong *)(param_1 + -0xb00);
      plVar47 = (longlong *)(lVar36 + 0x13c0);
      lVar46 = *(longlong *)*plVar47;
      *(undefined1 *)((longlong *)*plVar47 + 0x2c) = 0;
      if (*(char *)(param_1 + -0xb77) != '\0') {
        if ((*(byte *)(*(longlong *)(param_1 + -0xab8) + 0x1a8) & 0xf) == 2) {
          *(undefined1 *)(param_1 + -0xb77) = 0;
        }
        else {
          FUN_fffff8000023d040(pvVar45,piVar4,lVar36);
          if ((*(uint *)(param_1 + -0xc90) >> (*(byte *)(lVar36 + 0x14) & 0x1f) & 1) == 0) {
            FUN_fffff80000330c28(piVar4,lVar36);
          }
        }
      }
      if (*(int *)(lVar36 + 0x13e0) != 0) {
        if ((*(ulonglong *)(lVar46 + 0xa8) & 0x80000000) == 0) {
          *(undefined4 *)(lVar36 + 0x13e0) = 0;
        }
        else {
          *(ulonglong *)(lVar36 + 0x13e4) = *(ulonglong *)(lVar46 + 0xa8);
          *(undefined4 *)(lVar36 + 0x13f8) = *(undefined4 *)(lVar46 + 8);
          *(uint *)(lVar46 + 8) = *(uint *)(lVar46 + 8) | 0x267c00;
          *(uint *)(lVar46 + 0xc0) = *(uint *)(lVar46 + 0xc0) & 0x80001ffe;
          if ((*(uint *)(lVar36 + 0x13e0) & 1) == 0) {
            if ((((*(uint *)(lVar36 + 0x13e0) & 2) != 0) && (*(char *)(lVar36 + 0x13d2) != '\0')) &&
               ((*(uint *)(*(longlong *)(lVar36 + 0x1558) + 0x100) & 0x100000) != 0)) {
              *(undefined1 *)(lVar36 + 0x13fc) = 1;
              *(undefined1 *)(param_1 + -0xc0) = 1;
            }
          }
          else {
            *(byte *)(lVar36 + 0x13fd) = (byte)(*(uint *)(lVar46 + 0xc) >> 0x15) & 1;
            if (((byte)*(undefined4 *)(lVar36 + 0x13d8) & 0xe) == 8) {
              *(uint *)(lVar46 + 0xc) = *(uint *)(lVar46 + 0xc) | 0x200000;
            }
            else {
              *(uint *)(lVar46 + 8) =
                   *(uint *)(lVar46 + 8) |
                   1 << ((byte)((uint)*(undefined4 *)(lVar36 + 0x13d8) >> 0x10) & 0x1f);
            }
            uVar50 = *(uint *)(lVar36 + 0x13d8);
            if ((uVar50 >> 9 & 1) == 0) {
              uVar34 = (ulonglong)(uVar50 >> 5 & 0xf) + *(longlong *)(lVar46 + 0x578);
              if (((*(uint *)(*plVar47 + 0x150) >> 0xe & 1) == 0) ||
                 ((*(ushort *)(lVar46 + 0x412) >> 9 & 1) == 0)) {
                uVar34 = uVar34 & 0xffffffff;
              }
              *(longlong *)(lVar36 + 0x13f0) = *(longlong *)(lVar46 + 0x578);
              if ((((byte)DAT_fffff800000af2e0 & 4) == 0) || (((byte)uVar50 & 0xe) == 10)) {
                *(ulonglong *)(lVar46 + 0x578) = uVar34;
              }
              else {
                *(uint *)(lVar46 + 0xc0) = *(uint *)(lVar46 + 0xc0) & 0x80001fff;
                *(ulonglong *)(lVar46 + 200) = uVar34;
              }
            }
            else {
              *(undefined8 *)(lVar36 + 0x13f0) = *(undefined8 *)(lVar46 + 200);
            }
          }
          if (((*(uint *)(lVar36 + 0x13e0) & 8) != 0) && (*(char *)(lVar36 + 0x13fc) == '\0')) {
            *(undefined1 *)(lVar36 + 0x13fc) = 1;
            *(undefined1 *)(param_1 + -0xc0) = 1;
          }
        }
      }
      if ((DAT_fffff800000af2e0._1_7_ & 0x2000) != 0) {
        bVar28 = *(byte *)(param_1 + -0x38);
        bVar49 = *(byte *)(*(longlong *)(param_1 + -0xb00) + 0x14);
        if (bVar49 != bVar28) {
          *(byte *)(param_1 + -0x38) = bVar49;
          FUN_fffff8000033f278(piVar4);
          if (bVar49 < bVar28) {
            FUN_fffff8000033f3a8();
          }
        }
      }
      FUN_fffff80000236834(pvVar45,piVar4);
      if (*(char *)((longlong)pvVar45 + 0x29bbc) != '\0') {
        *(undefined1 *)((longlong)pvVar45 + 0x29bbe) = 1;
      }
      if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
        uVar34 = FUN_fffff8000026e488(pvVar45);
        uVar37 = (undefined4)(uVar34 >> 0x20);
      }
      else {
        uVar34 = rdtsc();
        auVar15._8_8_ = 0;
        auVar15._0_8_ = *(ulonglong *)((longlong)pvVar45 + 0x28);
        auVar23._8_8_ = 0;
        auVar23._0_8_ = CONCAT44(extraout_var,(int)uVar34) | uVar34 & 0xffffffff00000000;
        uVar37 = SUB164(auVar15 * auVar23,4);
        uVar34 = SUB168(auVar15 * auVar23,8);
      }
      lVar7 = *(longlong *)((longlong)pvVar45 + 0x2e9c0);
      lVar48 = uVar34 - *(longlong *)(lVar7 + 8);
      uVar51 = rdtsc();
      lVar42 = *(longlong *)(lVar7 + 0xa8);
      lVar41 = (uVar51 & 0xffffffff00000000 | CONCAT44(uVar37,(int)uVar51)) +
               *(longlong *)((longlong)pvVar45 + 0x70);
      *(ulonglong *)(lVar7 + 8) = uVar34;
      plVar3 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x10);
      *plVar3 = *plVar3 + lVar48;
      *(longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0xa8) = lVar41;
      plVar3 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0xb0);
      *plVar3 = *plVar3 + (lVar41 - lVar42);
      plVar3 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x18);
      *plVar3 = *plVar3 + lVar48;
      plVar39 = *(longlong **)((longlong)pvVar45 + 0x38);
      plVar39[0x1e] = plVar39[0x1e] + lVar48;
      plVar3 = (longlong *)(plVar39[0x4a7] + 8 + (longlong)(int)plVar39[0x4f] * 8);
      *plVar3 = *plVar3 + lVar48;
      if ((*plVar39 != 0) &&
         (lVar7 = *(longlong *)(*plVar39 + 0x3c0), *(char *)(lVar7 + 0x14) != '\0')) {
        plVar3 = (longlong *)(lVar7 + 0x1270);
        *plVar3 = *plVar3 + lVar48;
        plVar3 = (longlong *)(*(longlong *)(*plVar39 + 0x3c0) + 0x1278);
        *plVar3 = *plVar3 + lVar48;
      }
      plVar3 = (longlong *)
               (*(longlong *)(*(longlong *)((longlong)pvVar45 + 0x38) + 0x2538) +
               (longlong)*(int *)(*(longlong *)((longlong)pvVar45 + 0x38) + 0x278) * 8);
      *plVar3 = *plVar3 + 1;
      goto LAB_fffff8000022db60;
    }
    if (DAT_fffff80000023e88 == 3) {
      LOCK();
      pbVar2 = (byte *)(*(longlong *)((longlong)pvVar45 + 0x480) + 0xc4);
      *pbVar2 = *pbVar2 | 1;
      UNLOCK();
      goto LAB_fffff8000022ca7d;
    }
    goto LAB_fffff8000022ca90;
  }
LAB_fffff8000022d5f7:
  FUN_fffff8000022bcc8(piVar4);
LAB_fffff8000022d5ff:
  if (DAT_fffff80000023e88 == 3) {
    LOCK();
    pbVar2 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
    *pbVar2 = *pbVar2 | 1;
    UNLOCK();
    goto LAB_fffff8000022ca7d;
  }
  goto LAB_fffff8000022ca90;
code_r0xfffff8000022d6d6:
  LOCK();
  pbVar2 = (byte *)(*(longlong *)((longlong)ExceptionList + 0x480) + 0xc4);
  *pbVar2 = *pbVar2 | 1;
  UNLOCK();
  goto LAB_fffff8000022ca7d;
LAB_fffff8000022db60:
  *(undefined1 *)(param_1 + -0xabb) = 1;
  LOCK();
  UNLOCK();
  clgi();
  if (0 < *(int *)((longlong)pvVar45 + 0x340)) goto LAB_fffff8000022e04a;
  if ((DAT_fffff800000af8d0 != 0) &&
     ((*(int *)(*(longlong *)
                 (*(longlong *)(param_1 + -0xab8) + 0x6388 + (ulonglong)*(byte *)(lVar36 + 0x14) * 8
                 ) + 0x500c) != 0 ||
      (((uVar51 = *(ulonglong *)(*(longlong *)(param_1 + -0xab8) + 0x1a8), (uVar51 & 0xf) != 0 ||
        ((uVar51 & 0x60) != 0)) && ((int)((ulonglong)DAT_fffff800000af8d0 >> 0x20) != 0)))))) {
    *(undefined1 *)(param_1 + -0xabb) = 0;
    stgi();
    goto LAB_fffff8000022db60;
  }
  if (*(char *)(param_1 + -0xc0) != '\0') {
    (*DAT_fffff800000d6de0)();
  }
  if (*(ulonglong *)(lVar36 + 0xdc0) == *(ulonglong *)((longlong)pvVar45 + 0x78))
  goto LAB_fffff8000022deff;
  uVar50 = *(uint *)(lVar36 + 0xd90);
  uVar34 = uVar34 & 0xffffffffffffff00;
  lVar7 = *plVar47;
  uVar51 = 0;
  local_68 = (uint)uVar34;
  if (*(ulonglong *)(lVar36 + 0xdc0) == (*(ulonglong *)((longlong)pvVar45 + 0x78) | 1)) {
    *(undefined1 *)(lVar36 + 0xdc0) = 0;
    LOCK();
    uVar51 = *(ulonglong *)(lVar7 + 0x10);
    *(ulonglong *)(lVar7 + 0x10) = 0;
    UNLOCK();
    if (((uVar51 & 0x1000000) != 0) && ((DAT_fffff800000b1e20 & 0x8000) != 0)) {
      bVar52 = *(char *)(lVar36 + 0x11d0) == '\0';
      uVar34 = (ulonglong)bVar52;
      local_68 = (uint)bVar52;
    }
    local_60 = uVar51;
    if (((uVar51 & 1) == 0) && (((uVar51 & 0x1000000) == 0 || ((char)uVar34 != '\0')))) {
      if ((((uint)uVar51 >> 0x10 & 1) == 0) ||
         ((*(char *)(param_1 + -0xaba) != '\0' ||
          (cVar29 = FUN_fffff800003325cc
                              (piVar4,*(longlong *)
                                       (*(longlong *)(param_1 + -0xab8) + 0x6388 +
                                       (ulonglong)*(byte *)(lVar36 + 0x14) * 8) + 0x3c0,
                               plVar47 + (ulonglong)uVar50 * 4 + 0xd,
                               (int)plVar47[(ulonglong)uVar50 * 4 + 0xb]), cVar29 != '\0')))) {
        if (((uint)uVar51 >> 8 & 1) != 0) {
          *(undefined1 *)(lVar46 + 0x5c) = 7;
        }
        local_54 = 0;
        bVar52 = local_60._4_4_ != 0;
        uVar50 = local_60._4_4_;
        if (bVar52) {
          for (; (local_60._4_4_ >> local_54 & 1) == 0; local_54 = local_54 + 1) {
          }
        }
        while (bVar52) {
          uVar50 = uVar50 ^ 1 << ((byte)local_54 & 0x1f);
          uVar34 = *(ulonglong *)(lVar7 + 0x20 + (ulonglong)local_54 * 8);
          uVar8 = uVar34 >> 8;
          invlpga(uVar34,*(undefined4 *)(lVar46 + 0x58));
          while ((uVar34 & 0x7ff) != 0) {
            uVar34 = uVar34 + (1L << ((byte)(0x1e0c150c >> ((byte)uVar8 & 0x18)) & 0x3f)) + -1;
            invlpga(uVar34,*(undefined4 *)(lVar46 + 0x58));
          }
          local_54 = 0;
          bVar52 = uVar50 != 0;
          if (bVar52) {
            for (; (uVar50 >> local_54 & 1) == 0; local_54 = local_54 + 1) {
            }
          }
        }
LAB_fffff8000022de95:
        uVar34 = (ulonglong)local_68;
LAB_fffff8000022de9a:
        if (local_60._4_4_ != 0) {
          LOCK();
          *(uint *)(lVar7 + 0x18) = *(uint *)(lVar7 + 0x18) | local_60._4_4_;
          UNLOCK();
        }
        if (1 < *(uint *)(lVar36 + 0x1408)) {
          uVar50 = 0;
          do {
            if (uVar50 != *(uint *)(lVar36 + 0xd90)) {
              plVar47[((ulonglong)uVar50 + 3) * 4] = plVar47[((ulonglong)uVar50 + 3) * 4] | uVar51;
            }
            uVar50 = uVar50 + 1;
          } while (uVar50 < *(uint *)(lVar36 + 0x1408));
        }
        if ((char)uVar34 != '\0') {
          FUN_fffff80000392324
                    ((ulonglong)*(uint *)(lVar36 + 0xd90) * 0x1b8 +
                     *(longlong *)(lVar36 + 0xd98) + 0x14d8);
          *(undefined1 *)(lVar36 + 0x13d5) = 0;
        }
LAB_fffff8000022deff:
        puVar44 = local_a8;
        if (((*(byte *)(lVar46 + 0x90) & 4) != 0) &&
           (puVar44 = local_a8, *(char *)(lVar36 + 0x13d5) == '\0')) {
          lVar36 = FUN_fffff80000355758(piVar4,lVar36);
          if ((char)lVar36 == '\0') {
            *(undefined1 *)(param_1 + -0xabb) = 0;
            stgi();
            if (DAT_fffff80000023e88 == 3) {
              lVar36 = *(longlong *)((longlong)pvVar45 + 0x480);
              LOCK();
              *(byte *)(lVar36 + 0xc4) = *(byte *)(lVar36 + 0xc4) | 1;
              UNLOCK();
            }
            if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
              lVar36 = FUN_fffff8000026e488(pvVar45);
              uVar37 = (undefined4)((ulonglong)lVar36 >> 0x20);
            }
            else {
              uVar34 = rdtsc();
              auVar16._8_8_ = 0;
              auVar16._0_8_ = *(ulonglong *)((longlong)pvVar45 + 0x28);
              auVar24._8_8_ = 0;
              auVar24._0_8_ =
                   CONCAT44((int)((ulonglong)lVar36 >> 0x20),(int)uVar34) |
                   uVar34 & 0xffffffff00000000;
              uVar37 = SUB164(auVar16 * auVar24,4);
              lVar36 = SUB168(auVar16 * auVar24,8);
            }
            lVar46 = *(longlong *)((longlong)pvVar45 + 0x2e9c0);
            uVar51 = lVar36 - *(longlong *)(lVar46 + 8);
            uVar34 = rdtsc();
            lVar7 = *(longlong *)(lVar46 + 0xa8);
            lVar42 = (uVar34 & 0xffffffff00000000 | CONCAT44(uVar37,(int)uVar34)) +
                     *(longlong *)((longlong)pvVar45 + 0x70);
            *(longlong *)(lVar46 + 8) = lVar36;
            plVar47 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x10);
            *plVar47 = *plVar47 + uVar51;
            *(longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0xa8) = lVar42;
            plVar47 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0xb0);
            *plVar47 = *plVar47 + (lVar42 - lVar7);
            uVar34 = *(ulonglong *)((longlong)pvVar45 + 0x58);
            if (uVar51 <= *(ulonglong *)((longlong)pvVar45 + 0x58)) {
              uVar34 = uVar51;
            }
            plVar47 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x18);
            *plVar47 = *plVar47 + uVar34;
            plVar3 = *(longlong **)((longlong)pvVar45 + 0x38);
            plVar3[0x1e] = plVar3[0x1e] + uVar34;
            plVar47 = (longlong *)(plVar3[0x4a7] + 8 + (longlong)(int)plVar3[0x4f] * 8);
            *plVar47 = *plVar47 + uVar34;
            if ((*plVar3 != 0) &&
               (lVar46 = *(longlong *)(*plVar3 + 0x3c0), *(char *)(lVar46 + 0x14) != '\0')) {
              plVar47 = (longlong *)(lVar46 + 0x1270);
              *plVar47 = *plVar47 + uVar51;
              plVar47 = (longlong *)(*(longlong *)(*plVar3 + 0x3c0) + 0x1278);
              *plVar47 = *plVar47 + uVar51;
            }
            *(longlong *)((longlong)pvVar45 + 0x60) = lVar36 + 1000;
            *(undefined4 *)(*(longlong *)((longlong)pvVar45 + 0x38) + 0x278) = 0x17;
            goto LAB_fffff8000022ca7d;
          }
LAB_fffff8000022e1ce:
          *(undefined1 *)((longlong)plVar47 + 0x15) = 1;
          puVar44 = puVar43;
        }
        *(undefined8 *)(puVar44 + -8) = 0xfffff8000022e1e2;
        FUN_fffff80000392900(*(ulonglong *)(puVar44 + 0x78) ^ (ulonglong)puVar44);
        return;
      }
      uVar34 = (ulonglong)local_68;
    }
    if (((byte)DAT_fffff800000af2e0 & 1) != 0) {
      *(undefined1 *)(lVar46 + 0x5c) = 3;
      FUN_fffff800003556d4(piVar4,lVar36);
      uVar34 = (ulonglong)local_68;
      *(undefined1 *)(lVar36 + 0x13d5) = 0;
      if (*(char *)(param_1 + -0xaba) == '\0') {
        plVar47[(ulonglong)uVar50 * 4 + 0xd] = *(longlong *)(*(longlong *)(lVar36 + 0xd98) + 0x14c8)
        ;
      }
      goto LAB_fffff8000022de9a;
    }
  }
  else {
    local_60 = 0;
    if (*(char *)(lVar36 + 0x13d6) != '\0') {
      *(undefined8 *)(lVar7 + 0x10) = 0;
      *(undefined8 *)(lVar36 + 0xdc0) = *(undefined8 *)((longlong)pvVar45 + 0x78);
      *(undefined1 *)(lVar46 + 0x5c) = 3;
      *(undefined1 *)(lVar36 + 0x13d5) = 0;
      goto LAB_fffff8000022de9a;
    }
  }
  uVar38 = DAT_fffff800000af2a8;
  uVar33 = *(int *)((longlong)pvVar45 + 0x80) + 1;
  *(uint *)((longlong)pvVar45 + 0x80) = uVar33;
  if (uVar38 < uVar33) {
    uVar8 = *(ulonglong *)((longlong)pvVar45 + 0x78);
    *(undefined4 *)((longlong)pvVar45 + 0x80) = 1;
    *(ulonglong *)((longlong)pvVar45 + 0x78) =
         (uVar8 + 0x80000 ^ uVar8) & 0xfffffffffff80000 ^ uVar8;
    *(undefined1 *)(lVar46 + 0x5c) = 1;
  }
  *(undefined8 *)(lVar36 + 0xdc0) = *(undefined8 *)((longlong)pvVar45 + 0x78);
  LOCK();
  uVar8 = *(ulonglong *)(lVar7 + 0x10);
  *(ulonglong *)(lVar7 + 0x10) = 0;
  UNLOCK();
  uVar51 = uVar51 | uVar8;
  if ((((uint)uVar51 >> 0x18 & 1) != 0) && ((DAT_fffff800000b1e20 & 0x8000) != 0)) {
    uVar30 = (undefined1)uVar34;
    if (*(char *)(lVar36 + 0x11d0) == '\0') {
      uVar30 = 1;
    }
    local_68 = CONCAT31(local_68._1_3_,uVar30);
  }
  local_60 = uVar51;
  FUN_fffff800003556d4(piVar4,lVar36);
  uVar37 = *(undefined4 *)((longlong)pvVar45 + 0x80);
  *(uint *)(lVar46 + 0xc0) = *(uint *)(lVar46 + 0xc0) & 0x80001ffb;
  *(undefined4 *)(lVar46 + 0x58) = uVar37;
  if (*(char *)(param_1 + -0xaba) == '\0') {
    *(undefined4 *)(plVar47 + (ulonglong)uVar50 * 4 + 0xb) =
         *(undefined4 *)((longlong)pvVar45 + 0x80);
    plVar47[(ulonglong)uVar50 * 4 + 10] = *(longlong *)((longlong)pvVar45 + 0x78);
    plVar47[(ulonglong)uVar50 * 4 + 0xd] = *(longlong *)(*(longlong *)(lVar36 + 0xd98) + 0x14c8);
  }
  goto LAB_fffff8000022de95;
LAB_fffff8000022e04a:
  if (((*(uint *)(lVar46 + 0xa8) & 0x80000000) != 0) && (*(int *)(lVar36 + 0x13e0) != 0)) {
    *(undefined8 *)(lVar46 + 0x70) = 0xffffffffffffffff;
    FUN_fffff80000242f60(piVar4,plVar47,lVar46);
  }
  uVar50 = *(uint *)((longlong)pvVar45 + (longlong)*(int *)((longlong)pvVar45 + 0x340) * 4 + 0x304);
  lVar36 = 0;
  *(uint *)((longlong)pvVar45 + (longlong)*(int *)((longlong)pvVar45 + 0x340) * 4 + 0x304) =
       uVar50 | 0x80000000;
  *(uint *)((longlong)pvVar45 + 0x340) = *(uint *)((longlong)pvVar45 + 0x340) | 0x80000000;
  *(uint *)(param_1 + -0xeb0) = uVar50;
  *(undefined1 *)(param_1 + -0xabb) = 0;
  stgi();
  if (DAT_fffff80000023e88 == 3) {
    lVar36 = *(longlong *)((longlong)pvVar45 + 0x480);
    LOCK();
    *(byte *)(lVar36 + 0xc4) = *(byte *)(lVar36 + 0xc4) | 1;
    UNLOCK();
  }
  if (((byte)DAT_fffff800000af2f0 & 8) == 0) {
    lVar36 = FUN_fffff8000026e488(pvVar45);
    uVar37 = (undefined4)((ulonglong)lVar36 >> 0x20);
  }
  else {
    uVar34 = rdtsc();
    auVar17._8_8_ = 0;
    auVar17._0_8_ = *(ulonglong *)((longlong)pvVar45 + 0x28);
    auVar25._8_8_ = 0;
    auVar25._0_8_ =
         CONCAT44((int)((ulonglong)lVar36 >> 0x20),(int)uVar34) | uVar34 & 0xffffffff00000000;
    uVar37 = SUB164(auVar17 * auVar25,4);
    lVar36 = SUB168(auVar17 * auVar25,8);
  }
  lVar46 = *(longlong *)((longlong)pvVar45 + 0x2e9c0);
  uVar51 = lVar36 - *(longlong *)(lVar46 + 8);
  uVar34 = rdtsc();
  lVar7 = *(longlong *)(lVar46 + 0xa8);
  lVar42 = (uVar34 & 0xffffffff00000000 | CONCAT44(uVar37,(int)uVar34)) +
           *(longlong *)((longlong)pvVar45 + 0x70);
  *(longlong *)(lVar46 + 8) = lVar36;
  plVar47 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x10);
  *plVar47 = *plVar47 + uVar51;
  *(longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0xa8) = lVar42;
  plVar47 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0xb0);
  *plVar47 = *plVar47 + (lVar42 - lVar7);
  uVar34 = *(ulonglong *)((longlong)pvVar45 + 0x58);
  if (uVar51 <= *(ulonglong *)((longlong)pvVar45 + 0x58)) {
    uVar34 = uVar51;
  }
  plVar47 = (longlong *)(*(longlong *)((longlong)pvVar45 + 0x2e9c0) + 0x18);
  *plVar47 = *plVar47 + uVar34;
  plVar3 = *(longlong **)((longlong)pvVar45 + 0x38);
  plVar3[0x1e] = plVar3[0x1e] + uVar34;
  plVar47 = (longlong *)(plVar3[0x4a7] + 8 + (longlong)(int)plVar3[0x4f] * 8);
  *plVar47 = *plVar47 + uVar34;
  if ((*plVar3 != 0) && (lVar46 = *(longlong *)(*plVar3 + 0x3c0), *(char *)(lVar46 + 0x14) != '\0'))
  {
    plVar47 = (longlong *)(lVar46 + 0x1270);
    *plVar47 = *plVar47 + uVar51;
    plVar47 = (longlong *)(*(longlong *)(*plVar3 + 0x3c0) + 0x1278);
    *plVar47 = *plVar47 + uVar51;
  }
  *(longlong *)((longlong)pvVar45 + 0x60) = lVar36 + 1000;
  *(undefined4 *)(*(longlong *)((longlong)pvVar45 + 0x38) + 0x278) = 0x17;
  FUN_fffff800002188d0(pvVar45,piVar4);
  goto LAB_fffff8000022ca7d;
}

