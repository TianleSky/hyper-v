
void FUN_fffff80000336e78(longlong *param_1,longlong param_2,uint param_3,int param_4)

{
  char cVar1;
  longlong lVar2;
  longlong lVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  char cVar8;
  char cVar9;
  undefined1 uVar10;
  short sVar11;
  ushort uVar12;
  undefined2 uVar13;
  uint uVar14;
  undefined4 uVar15;
  longlong lVar16;
  undefined8 uVar17;
  byte bVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  int iVar21;
  ulonglong uVar22;
  undefined8 *puVar23;
  ulonglong uVar25;
  longlong *plVar26;
  undefined1 auStack_1e8 [32];
  undefined8 local_1c8;
  char local_1b8;
  char local_1b7 [7];
  undefined8 *local_1b0;
  undefined1 local_1a8;
  longlong local_1a0;
  longlong *local_198;
  uint local_190;
  uint local_18c;
  ulonglong local_188;
  longlong local_180;
  int local_178;
  longlong *local_170;
  undefined1 local_168 [272];
  longlong local_58;
  undefined8 uStack_50;
  ulonglong local_48;
  undefined8 *puVar24;
  
  local_48 = DAT_fffff800000235e0 ^ (ulonglong)auStack_1e8;
  uStack_50 = 0;
  local_58 = 0;
  local_18c = 0;
  local_1a0 = param_2;
  local_190 = param_3;
  local_178 = param_4;
  local_170 = param_1;
  memset(local_168,0,0x108);
  uVar20 = 0;
  local_198 = param_1 + -0x1d8;
  local_1b0 = (undefined8 *)0x0;
  local_1b8 = '\0';
  uVar22 = 1;
  local_1a8 = param_4 - 1U < 2;
  plVar26 = local_198;
  uVar25 = uVar20;
  cVar8 = '\0';
LAB_fffff80000336f2a:
  do {
    lVar2 = *(longlong *)(plVar26[0x78] + 0x1560);
    uVar14 = (int)uVar22 << (*(byte *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x14) & 0x1f);
    if ((local_190 & uVar14) != 0) {
      local_190 = local_190 & ~uVar14;
      *(ulonglong *)(lVar2 + 0x68) = *(ulonglong *)(lVar2 + 0x68) & 0xfffffffffffffffe;
      *(ulonglong *)(lVar2 + 0xa8) = 0x80000202;
    }
    clgi();
    if ((DAT_fffff800000a854c != '\0') && (local_190 == 0)) {
      stgi();
      FUN_fffff80000392900(local_48 ^ (ulonglong)auStack_1e8);
      return;
    }
    uVar19 = *(ulonglong *)(lVar2 + 0xa8);
    if ((uVar19 & 0x80000000) != 0) {
      uVar14 = *(uint *)(lVar2 + 8);
      param_2 = local_1a0;
      if ((uVar14 & (int)uVar22 << ((byte)uVar19 & 0x1f)) != 0) {
        *(undefined4 *)(lVar2 + 8) = 0xffffffff;
        *(uint *)(lVar2 + 0xc0) = *(uint *)(lVar2 + 0xc0) & 0x80001ffe;
        local_58 = *(longlong *)(lVar2 + 0x578);
        if (cVar8 == '\0') {
          if (((uVar19 & 0xff) - 3 <= uVar22) && (((byte)DAT_fffff800000af2e0 & 4) == 0))
          goto LAB_fffff80000336ff3;
        }
        else {
          if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
LAB_fffff80000336ff3:
            lVar16 = local_58 + 1;
          }
          else {
            lVar16 = *(longlong *)(lVar2 + 200);
          }
          *(longlong *)(lVar2 + 0x578) = lVar16;
        }
        local_18c = uVar14;
        (*DAT_fffff800000d6de0)(0xfe);
        param_2 = local_1a0;
        uVar20 = uVar19;
      }
    }
    FUN_fffff80000394520(param_1,local_168);
    stgi();
    lVar16 = *(longlong *)(lVar2 + 0x70);
    local_180 = lVar16;
    if ((uVar20 & 0x80000000) != 0) {
      *(uint *)(lVar2 + 0xc0) = *(uint *)(lVar2 + 0xc0) & 0x80001ffe;
      uVar20 = uVar20 & 0xffffffff7fffffff;
      *(uint *)(lVar2 + 8) = local_18c;
      if (((*(uint *)(lVar2 + 0xa8) & 0x80000000) == 0) &&
         ((*(uint *)(lVar2 + 0x88) & 0x80000000) == 0)) {
        lVar3 = *(longlong *)(plVar26[0x2a] + 0x38);
        *(undefined8 *)(lVar3 + 0x70) = 0;
        *(undefined8 *)(lVar3 + 0x78) = 0;
        *(undefined8 *)(lVar3 + 0x80) = 0;
        *(undefined4 *)(lVar3 + 0x70) = 0x80010012;
        *(undefined8 *)(lVar3 + 0x78) = *(undefined8 *)(lVar2 + 0x578);
        bVar18 = 0;
        *(ushort *)(lVar3 + 0x80) = (ushort)uVar20 & 0xff;
        if (((local_1b8 != '\0') || ((char)uVar20 == '\x03')) || ((char)uVar20 == '\x04')) {
          bVar18 = 1;
        }
        *(byte *)(lVar3 + 0x82) = *(byte *)(lVar3 + 0x82) & 0xfe | bVar18;
        FUN_fffff80000214bf0(plVar26,1);
        FUN_fffff800002155d0(plVar26,1,3);
      }
      else {
        *(longlong *)(lVar2 + 0x578) = local_58;
      }
    }
    if ((((((lVar16 != 0x40) && (lVar16 != 0x41)) &&
          ((lVar16 != 0x42 && ((lVar16 != 0x43 && (lVar16 != 0x44)))))) &&
         ((lVar16 != 0x45 &&
          (((((lVar16 != 0x46 && (lVar16 != 0x47)) && (lVar16 != 0x48)) &&
            ((lVar16 != 0x49 && (lVar16 != 0x4a)))) && (lVar16 != 0x4b)))))) &&
        ((((lVar16 != 0x4c && (lVar16 != 0x4d)) &&
          ((lVar16 != 0x4e && (((lVar16 != 0x4f && (lVar16 != 0x50)) && (lVar16 != 0x51)))))) &&
         (((((lVar16 != 0x52 && (lVar16 != 0x53)) && (lVar16 != 0x54)) &&
           ((lVar16 != 0x55 && (lVar16 != 0x56)))) &&
          ((((lVar16 != 0x57 && (((lVar16 != 0x58 && (lVar16 != 0x59)) && (lVar16 != 0x5a)))) &&
            ((lVar16 != 0x5b && (lVar16 != 0x5c)))) && (lVar16 != 0x5d)))))))) &&
       ((lVar16 != 0x5e && (lVar16 != 0x5f)))) {
      if ((lVar16 != 0x60) && (lVar16 != 0x61)) {
        if (lVar16 == 0x72) {
          iVar21 = *(int *)(**(longlong **)(plVar26[0x78] + 0x13c0) + 0x5f8);
          if (iVar21 == 0) {
            puVar4 = (uint *)cpuid_basic_info(0);
          }
          else if (iVar21 == 1) {
            puVar4 = (uint *)cpuid_Version_info(1);
          }
          else if (iVar21 == 2) {
            puVar4 = (uint *)cpuid_cache_tlb_info(2);
          }
          else if (iVar21 == 3) {
            puVar4 = (uint *)cpuid_serial_info(3);
          }
          else if (iVar21 == 4) {
            puVar4 = (uint *)cpuid_Deterministic_Cache_Parameters_info(4);
          }
          else if (iVar21 == 5) {
            puVar4 = (uint *)cpuid_MONITOR_MWAIT_Features_info(5);
          }
          else if (iVar21 == 6) {
            puVar4 = (uint *)cpuid_Thermal_Power_Management_info(6);
          }
          else if (iVar21 == 7) {
            puVar4 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
          }
          else if (iVar21 == 9) {
            puVar4 = (uint *)cpuid_Direct_Cache_Access_info(9);
          }
          else if (iVar21 == 10) {
            puVar4 = (uint *)cpuid_Architectural_Performance_Monitoring_info(10);
          }
          else if (iVar21 == 0xb) {
            puVar4 = (uint *)cpuid_Extended_Topology_info(0xb);
          }
          else if (iVar21 == 0xd) {
            puVar4 = (uint *)cpuid_Processor_Extended_States_info(0xd);
          }
          else if (iVar21 == 0xf) {
            puVar4 = (uint *)cpuid_Quality_of_Service_info(0xf);
          }
          else if (iVar21 == -0x7ffffffe) {
            puVar4 = (uint *)cpuid_brand_part1_info(0x80000002);
          }
          else if (iVar21 == -0x7ffffffd) {
            puVar4 = (uint *)cpuid_brand_part2_info(0x80000003);
          }
          else if (iVar21 == -0x7ffffffc) {
            puVar4 = (uint *)cpuid_brand_part3_info(0x80000004);
          }
          else {
            puVar4 = (uint *)cpuid(iVar21);
          }
          uVar14 = *puVar4;
          uVar5 = puVar4[1];
          uVar6 = puVar4[2];
          uVar7 = puVar4[3];
          if (iVar21 == 0x40000004) {
            uVar14 = ((uint)DAT_fffff800000b1e20 & 1) << 0xc | uVar14 & 0xffffefff;
          }
          *(ulonglong *)(**(longlong **)(plVar26[0x78] + 0x13c0) + 0x5f8) = (ulonglong)uVar14;
          *(ulonglong *)*param_1 = (ulonglong)uVar14;
          *(ulonglong *)(*param_1 + 0x18) = (ulonglong)uVar5;
          *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 0x80;
          *(ulonglong *)(*param_1 + 8) = (ulonglong)uVar7;
          *(ulonglong *)(*param_1 + 0x10) = (ulonglong)uVar6;
          plVar26 = local_198;
        }
        else {
          if (lVar16 == 0x7b) {
            uVar14 = *(uint *)(lVar2 + 0x78);
            cVar8 = *(char *)(lVar2 + 0x80);
            cVar1 = *(char *)(lVar2 + 0x578);
            if (((uVar14 & 4) != 0) || ((uVar14 & 8) != 0)) {
              FUN_fffff80000263e4c
                        ("[%d] MinimalLoop EXITCODE_IOIO unsupported access ioAccessInfo %x\n",
                         *(undefined4 *)(local_1a0 + 0xa0),uVar14);
              uVar14 = 0xc9f;
              lVar16 = local_180;
              goto LAB_fffff80000337a80;
            }
            if ((uVar14 & 0x40) == 0) {
              if ((uVar14 & 0x20) == 0) {
                uVar17 = 0;
                if ((uVar14 & 0x10) != 0) {
                  uVar17 = 1;
                }
              }
              else {
                uVar17 = 2;
              }
            }
            else {
              uVar17 = 4;
            }
            local_1c8 = 0;
            cVar9 = FUN_fffff800002d3574
                              (local_170[-0x157],
                               *(undefined1 *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x14),
                               uVar14 >> 0x10,uVar17);
            if (cVar9 != '\0') {
              FUN_fffff80000263e4c
                        ("[%d] MinimalLoop accessing port restricted by higher vtl, ioAccessInfo %x\n"
                         ,*(undefined4 *)(local_1a0 + 0xa0),uVar14);
              uVar14 = 0xcc2;
              lVar16 = local_180;
              goto LAB_fffff80000337a80;
            }
            uVar22 = 1;
            local_188 = *(ulonglong *)(**(longlong **)(local_170[-0x160] + 0x13c0) + 0x5f8);
            sVar11 = (short)(uVar14 >> 0x10);
            if ((uVar14 & 1) == 0) {
              if (((sVar11 == 100) && ((uVar14 & 0x10) != 0)) && ((char)local_188 == -2)) {
                FUN_fffff80000263e4c
                          ("[%d] MinimalLoop EXITCODE_IOIO - the root is writing a keyboard reset command %I64x\n"
                           ,*(undefined4 *)(local_1a0 + 0xa0),0xfe);
                uVar14 = 0xcf5;
                lVar16 = local_180;
                goto LAB_fffff80000337a80;
              }
            }
            else {
              if ((uVar14 & 0x40) == 0) {
                if ((uVar14 & 0x20) == 0) {
                  if ((uVar14 & 0x10) == 0) {
                    FUN_fffff80000263e4c
                              ("[%d] MinimalLoop EXITCODE_IOIO inconsistent ioAccessInfo %x\n",
                               *(undefined4 *)(local_1a0 + 0xa0),uVar14);
                    uVar14 = 0xcdf;
                    lVar16 = local_180;
                    goto LAB_fffff80000337a80;
                  }
                  uVar10 = in(sVar11);
                  uVar19 = local_188 >> 8;
                  local_188 = CONCAT71((int7)uVar19,uVar10);
                  uVar19 = local_188;
                }
                else {
                  uVar13 = in(sVar11);
                  uVar19 = local_188 >> 0x10;
                  local_188 = CONCAT62((int6)uVar19,uVar13);
                  uVar19 = local_188;
                }
              }
              else {
                uVar14 = in(sVar11);
                uVar19 = (ulonglong)uVar14;
              }
              *(ulonglong *)(**(longlong **)(local_198[0x78] + 0x13c0) + 0x5f8) = uVar19;
              *(ulonglong *)*local_170 = uVar19;
            }
            *(longlong *)(lVar2 + 0x578) =
                 *(longlong *)(lVar2 + 0x578) + (ulonglong)(byte)(cVar8 - cVar1);
            param_2 = local_1a0;
            plVar26 = local_198;
            param_1 = local_170;
            cVar8 = local_1b8;
            goto LAB_fffff80000336f2a;
          }
          if (lVar16 != 0x7c) {
            if (lVar16 == 0x81) {
              local_1b7[0] = '\x01';
              sVar11 = FUN_fffff80000391ad8(plVar26,local_1b7);
              if (sVar11 == 2) {
                uVar14 = 0xb0a;
                goto LAB_fffff80000337a80;
              }
              uVar22 = 1;
              cVar8 = local_1b8;
              if (local_1b7[0] != '\0') {
                if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
                  *(longlong *)(lVar2 + 0x578) = *(longlong *)(lVar2 + 0x578) + 3;
                }
                else {
                  *(undefined8 *)(lVar2 + 0x578) = *(undefined8 *)(lVar2 + 200);
                }
              }
            }
            else if (lVar16 == 0x88) {
              *(ulonglong *)(lVar2 + 0x560) = *(ulonglong *)(lVar2 + 0x560) & 0xffffffffffffdfff;
              uVar22 = 1;
              local_1b8 = '\x01';
              *(undefined8 *)(lVar2 + 0xa8) = 0x80000300;
              *(undefined1 *)(lVar2 + 0xa8) = 1;
              cVar8 = '\x01';
            }
            else {
              if (lVar16 != 0x400) {
                FUN_fffff80000263e4c
                          ("[%d] MinimalLoop root Vp vmexit: %x!\n",*(undefined4 *)(param_2 + 0xa0),
                           lVar16);
                uVar14 = 0xd17;
                goto LAB_fffff80000337a7a;
              }
              cVar8 = FUN_fffff800003365b4(plVar26,lVar2,CONCAT71(0x800000,local_1a8));
              if (cVar8 == '\0') {
                uVar14 = 0xd09;
                goto LAB_fffff80000337a80;
              }
              uVar22 = 1;
              cVar8 = local_1b8;
            }
            goto LAB_fffff80000336f2a;
          }
          puVar24 = (undefined8 *)0x0;
          puVar23 = (undefined8 *)0x0;
          uVar14 = *(uint *)(*param_1 + 8);
          uVar25 = (ulonglong)uVar14;
          if (*(longlong *)(lVar2 + 0x78) == 0) {
            if (uVar14 == 0x1b) {
              uVar15 = 0x1b;
LAB_fffff800003374c7:
              local_1b0 = (undefined8 *)rdmsr(uVar15);
            }
            else if (uVar14 - 0x48 < 2) {
              sVar11 = FUN_fffff800002c81d4((uVar14 != 0x48) + 0x80084,&local_1b0);
LAB_fffff800003374b7:
              puVar23 = (undefined8 *)0x0;
LAB_fffff800003374ba:
              if (sVar11 != 0) goto LAB_fffff8000033741e;
            }
            else {
              if (uVar14 == 0x277) {
                uVar17 = 0x80004;
              }
              else {
                if (uVar14 != 0x40000002) {
                  if (uVar14 == 0x40000020) {
                    local_1b0 = (undefined8 *)FUN_fffff80000211fe0(plVar26[0x81]);
                  }
                  else {
                    if (uVar14 + 0xbfffff00 < 6) {
                      if (((uint)DAT_fffff800000b1e20 & 0x100000) != 0) {
                        uVar15 = FUN_fffff80000324914(uVar14 + 0xc0000110);
                        goto LAB_fffff800003374c7;
                      }
                    }
                    else {
                      puVar23 = puVar24;
                      if (2 < uVar14 + 0xbffffef0) {
                        if (uVar14 == 0x40001002) {
                          if (((uint)DAT_fffff800000b1e20 & 4) != 0) {
                            local_1b0 = (undefined8 *)
                                        (ulonglong)
                                        *(ushort *)
                                         (&DAT_fffff8000009c870 +
                                         (ulonglong)*(uint *)(param_2 + 8) * 2);
                            goto LAB_fffff800003374d5;
                          }
                        }
                        else {
                          if ((uVar14 + 0xbfffef80 < 5) || (uVar14 + 0xbfffef70 < 0x10)) {
                            sVar11 = FUN_fffff80000245360(plVar26,uVar14,0x80000000,&local_1b0);
                            puVar23 = puVar24;
                            goto LAB_fffff800003374ba;
                          }
                          if (uVar14 == 0xc0000080) {
                            uVar17 = 0x80001;
                            goto LAB_fffff8000033748a;
                          }
                          uVar12 = FUN_fffff80000221f88(uVar25);
                          if ((uVar12 & 0x3000) != 0x1000) {
                            sVar11 = FUN_fffff80000221ec4(uVar25,&local_1b0);
                            goto LAB_fffff800003374b7;
                          }
                          puVar23 = (undefined8 *)0x0;
                        }
                      }
                    }
LAB_fffff8000033741e:
                    local_1b0 = puVar23;
                  }
                  goto LAB_fffff800003374d5;
                }
                uVar17 = 0x90003;
              }
LAB_fffff8000033748a:
              FUN_fffff80000214484(uVar17,&local_1b0);
            }
LAB_fffff800003374d5:
            *(ulonglong *)(**(longlong **)(plVar26[0x78] + 0x13c0) + 0x5f8) =
                 (ulonglong)local_1b0 & 0xffffffff;
            *(ulonglong *)*param_1 = (ulonglong)local_1b0 & 0xffffffff;
            *(ulonglong *)(*param_1 + 0x10) = (ulonglong)local_1b0 >> 0x20;
          }
          else {
            local_1b0 = (undefined8 *)
                        ((ulonglong)*(uint *)(**(longlong **)(plVar26[0x78] + 0x13c0) + 0x5f8) |
                        *(longlong *)(*param_1 + 0x10) << 0x20);
            if (uVar14 == 0x40000003) {
              if ((local_1b0 == (undefined8 *)0x1) && ((char)plVar26[0x2c] != '\0')) {
                    /* WARNING: Subroutine does not return */
                FUN_fffff8000024beb8(0);
              }
            }
            else if (((((uVar14 == 0x40000100) || (uVar14 == 0x40000101)) || (uVar14 == 0x40000102))
                     || ((uVar14 == 0x40000103 || (uVar14 == 0x40000104)))) ||
                    (uVar14 == 0x40000105)) {
              if (((uint)DAT_fffff800000b1e20 & 0x100000) != 0) {
                FUN_fffff80000324b7c(uVar14 + 0xc0000110,local_1b0,0x80000001);
              }
            }
            else {
              if (uVar14 != 0x40000116) {
                if ((((((uVar14 != 0x40001080) && (uVar14 != 0x40001081)) &&
                      ((uVar14 != 0x40001082 &&
                       (((uVar14 != 0x40001083 && (uVar14 != 0x40001084)) && (uVar14 != 0x40001090))
                       )))) && (((((uVar14 != 0x40001091 && (uVar14 != 0x40001092)) &&
                                  ((uVar14 != 0x40001093 &&
                                   (((uVar14 != 0x40001094 && (uVar14 != 0x40001095)) &&
                                    ((uVar14 != 0x40001096 &&
                                     (((uVar14 != 0x40001097 && (uVar14 != 0x40001098)) &&
                                      (uVar14 != 0x40001099)))))))))) &&
                                 ((uVar14 != 0x4000109a && (uVar14 != 0x4000109b)))) &&
                                (uVar14 != 0x4000109c)))) &&
                    (((uVar14 != 0x4000109d && (uVar14 != 0x4000109e)) && (uVar14 != 0x4000109f))))
                   || (sVar11 = FUN_fffff800002f9ba8(plVar26,uVar25,0x80000000,local_1b0),
                      sVar11 == 0)) goto LAB_fffff8000033750f;
                goto LAB_fffff80000337a83;
              }
              FUN_fffff800002cf630
                        (plVar26[0x81],
                         CONCAT71((int7)((ulonglong)*(longlong *)(DAT_ff00000358 + 0x3c0) >> 8),
                                  *(undefined1 *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x14)),
                         local_1b0);
            }
          }
        }
LAB_fffff8000033750f:
        uVar22 = 1;
        cVar8 = local_1b8;
        if (((byte)DAT_fffff800000af2e0 & 4) == 0) {
          *(longlong *)(lVar2 + 0x578) = *(longlong *)(lVar2 + 0x578) + 2;
          param_2 = local_1a0;
        }
        else {
          *(undefined8 *)(lVar2 + 0x578) = *(undefined8 *)(lVar2 + 200);
          param_2 = local_1a0;
        }
        goto LAB_fffff80000336f2a;
      }
      uVar22 = 1;
      cVar8 = local_1b8;
      goto LAB_fffff80000336f2a;
    }
    *(undefined8 *)(lVar2 + 0xa8) = 0x300;
    local_1b8 = '\0';
    *(char *)(lVar2 + 0xa8) = (char)lVar16 + -0x40;
    uVar22 = 1;
    uVar14 = 1 << ((byte)*(ulonglong *)(lVar2 + 0xa8) & 0x1f) & *(uint *)(plVar26[0x81] + 0x60c8);
    uVar19 = *(ulonglong *)(lVar2 + 0xa8) & 0xfffffffffffff7ff;
    *(ulonglong *)(lVar2 + 0xa8) = -(uint)(uVar14 != 0) & 0x800 | uVar19;
    if ((uVar14 != 0) && ((char)uVar19 != '\b')) {
      *(undefined4 *)(lVar2 + 0xac) = *(undefined4 *)(lVar2 + 0x78);
    }
    if (*(char *)(lVar2 + 0xa8) == '\x0e') {
      *(undefined8 *)(lVar2 + 0x640) = *(undefined8 *)(lVar2 + 0x80);
    }
    param_2 = local_1a0;
    cVar8 = '\0';
    if ((*(ulonglong *)(lVar2 + 0x88) & 0x80000000) != 0) {
      iVar21 = 0;
      uVar14 = FUN_fffff800002d8734
                         (*(uint *)(lVar2 + 0xa8) & 0xff,*(ulonglong *)(lVar2 + 0x88) & 0xff);
      uVar22 = (ulonglong)(iVar21 + 1U);
      if (uVar14 == iVar21 + 1U) {
        *(undefined8 *)(lVar2 + 0xa8) = 0x300;
        *(undefined1 *)(lVar2 + 0xa8) = 8;
        *(ulonglong *)(lVar2 + 0xa8) = *(ulonglong *)(lVar2 + 0xa8) | 0x800;
      }
      else if (uVar14 == 2) {
        uVar14 = 0xc79;
LAB_fffff80000337a7a:
        if (lVar16 != 0x7c) {
LAB_fffff80000337a80:
          uVar25 = (ulonglong)uVar14;
        }
LAB_fffff80000337a83:
        FUN_fffff8000024f178(lVar16,uVar25,local_178 == 2);
                    /* WARNING: Subroutine does not return */
        FUN_fffff80000339234();
      }
      cVar8 = (char)iVar21;
    }
  } while( true );
}

