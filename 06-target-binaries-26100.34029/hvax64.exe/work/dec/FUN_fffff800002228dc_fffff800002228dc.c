
void FUN_fffff800002228dc(longlong *param_1)

{
  ulonglong *puVar1;
  longlong *plVar2;
  ushort uVar3;
  longlong lVar4;
  code *pcVar5;
  uint uVar6;
  char cVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  longlong lVar10;
  undefined7 uVar12;
  ulonglong uVar11;
  ulonglong uVar13;
  undefined4 uVar14;
  uint local_res8 [2];
  ulonglong in_stack_ffffffffffffffc8;
  undefined8 in_stack_ffffffffffffffd0;
  
  uVar6 = (uint)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  plVar2 = param_1 + -0x1d8;
  lVar4 = param_1[-0x160];
  local_res8[0] = 0;
  lVar10 = **(longlong **)(lVar4 + 0x13c0);
  uVar8 = *(ulonglong *)(lVar10 + 0x70);
  uVar11 = *(ulonglong *)(lVar10 + 0x78);
  uVar13 = *(ulonglong *)(lVar10 + 0x80);
  if (uVar8 < 0x20) {
LAB_fffff80000223389:
    FUN_fffff800002288d8();
    return;
  }
  if (uVar8 - 0x20 < 0x20) {
    if (*(int *)(lVar4 + 0x1498) != 2) {
LAB_fffff8000022337f:
      FUN_fffff80000229264(plVar2);
      return;
    }
    lVar4 = *(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8);
    if (uVar8 < 0x30) {
      uVar6 = (int)uVar8 + 0xe0;
      uVar3 = *(ushort *)(lVar4 + 4);
    }
    else {
      uVar6 = (int)uVar8 + 0xd0;
      uVar3 = *(ushort *)(lVar4 + 6);
    }
    if ((uVar3 >> (uVar6 & 0x1f) & 1) == 0) goto LAB_fffff8000022337f;
    *(undefined4 *)(param_1[-0x1b0] + 0x278) = 0x6c;
    goto LAB_fffff8000022336f;
  }
  if (uVar8 - 0x40 < 0x20) {
    FUN_fffff80000354a84();
    return;
  }
  if (uVar8 == 0x61) {
    return;
  }
  if (uVar8 == 0x62) {
    *(undefined4 *)plVar2 = 0x21;
    return;
  }
  if (uVar8 == 99) {
    FUN_fffff800002d87b8();
    pcVar5 = (code *)swi(3);
    (*pcVar5)();
    return;
  }
  if (uVar8 == 0x65) goto LAB_fffff80000223389;
  uVar9 = 7;
  if (uVar8 - 0x66 < 8) {
    if ((*(int *)(lVar4 + 0x1498) != 2) ||
       (cVar7 = FUN_fffff80000244880(lVar4,uVar8), cVar7 == '\0')) {
      if (uVar8 == 0x66) {
        uVar9 = 5;
      }
      else if (uVar8 != 0x67) {
        if (uVar8 == 0x68) {
          uVar9 = 9;
        }
        else if (uVar8 == 0x69) {
          uVar9 = 0xb;
        }
        else if (uVar8 == 0x6a) {
          uVar9 = 4;
        }
        else if (uVar8 == 0x6b) {
          uVar9 = 6;
        }
        else if (uVar8 == 0x6c) {
          uVar9 = 8;
        }
        else {
          uVar9 = 10;
        }
      }
LAB_fffff80000223307:
      FUN_fffff80000228fd0(plVar2,uVar9);
      return;
    }
LAB_fffff80000223214:
    *(undefined4 *)(param_1[-0x1b0] + 0x278) = 0x6a;
  }
  else {
    if (uVar8 == 0x6e) {
      if ((*(int *)(lVar4 + 0x1498) != 2) ||
         ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x4000) == 0)) {
        if (((byte)DAT_fffff800000af2e0 & 4) != 0) {
          cVar7 = *(char *)(lVar10 + 200) - *(char *)(lVar10 + 0x578);
          uVar9 = 0;
LAB_fffff80000222d4f:
          *(char *)(param_1 + -0x1d7) = cVar7;
          FUN_fffff800002d6de8(plVar2,uVar9);
          return;
        }
        uVar9 = 0x12;
        goto LAB_fffff80000223307;
      }
      goto LAB_fffff80000223214;
    }
    uVar12 = (undefined7)(uVar11 >> 8);
    if (uVar8 == 0x6f) {
      if ((*(int *)(lVar4 + 0x1498) != 2) ||
         ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x8000) == 0)) {
        FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,2));
        FUN_fffff800002d6afc();
        return;
      }
      goto LAB_fffff80000223214;
    }
    if (uVar8 - 0x70 < 2) {
      if (*(int *)(lVar4 + 0x1498) != 2) goto LAB_fffff800002231d4;
      goto LAB_fffff80000223214;
    }
    if (uVar8 == 0x72) {
      if ((*(int *)(lVar4 + 0x1498) != 2) ||
         ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x40000) == 0)) {
        FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,2));
        FUN_fffff80000224a94();
        return;
      }
      *(undefined4 *)(param_1[-0x1b0] + 0x278) = 0x60;
    }
    else {
      if (uVar8 == 0x73) {
        uVar9 = 0x14;
        goto LAB_fffff80000223307;
      }
      if (uVar8 == 0x74) {
        if ((*(int *)(lVar4 + 0x1498) != 2) ||
           ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x100000) == 0)) {
          FUN_fffff800002d87e0(plVar2);
          return;
        }
      }
      else {
        if (uVar8 == 0x75) {
          if ((*(int *)(lVar4 + 0x1498) != 2) ||
             ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) >> 0x15 & 1) == 0))
          {
            if ((*(uint *)(lVar10 + 0xc) >> 0x15 & 1) == 0) {
              return;
            }
            if (((byte)DAT_fffff800000af2e0 & 4) != 0) {
              *(char *)(param_1 + -0x1d7) = *(char *)(lVar10 + 200) - *(char *)(lVar10 + 0x578);
              if (((byte)DAT_fffff800000af2e0 & 2) == 0) {
                cVar7 = FUN_fffff800002df454(plVar2,local_res8);
                if (cVar7 == '\0') {
                  return;
                }
                uVar11 = (ulonglong)local_res8[0];
              }
              else {
                uVar11 = uVar11 & 0xff;
              }
              FUN_fffff800002c7c8c
                        (plVar2,1,4,uVar11,in_stack_ffffffffffffffc8 & 0xffffffffffffff00,
                         (ulonglong)uVar6 << 0x20,(char)param_1[-0x1d7],0);
              return;
            }
            FUN_fffff800002d8994(plVar2);
            return;
          }
LAB_fffff8000022336f:
          uVar13 = 0;
          goto LAB_fffff80000223375;
        }
        if (uVar8 == 0x76) {
          if (*(int *)(lVar4 + 0x1498) != 2) goto LAB_fffff8000022308f;
          uVar6 = *(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x400000;
LAB_fffff80000223089:
          if (uVar6 == 0) {
LAB_fffff8000022308f:
            FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,2));
            FUN_fffff800002d9478();
            return;
          }
        }
        else {
          if (uVar8 != 0x77) {
            if (uVar8 != 0x79) {
              if (uVar8 == 0x7a) {
                uVar14 = FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                FUN_fffff8000037f35c
                          (uVar14,*(undefined8 *)(lVar10 + 0x5f8),*(undefined4 *)(*param_1 + 8));
                return;
              }
              if (uVar8 == 0x7d) {
                if ((*(int *)(lVar4 + 0x1498) != 2) ||
                   ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x20000000)
                    == 0)) {
                  param_1[-0x1d6] = 0;
                  param_1[-0x1d5] = 0;
                  *(short *)((longlong)param_1 + -0xeac) = (short)uVar11;
                  *(undefined1 *)((longlong)param_1 + -0xea3) = 1;
                  if ((uVar13 >> 0x20 & 0x10) == 0) {
                    if ((uVar13 >> 0x20 & 0x40) == 0) {
                      if ((*(ulonglong *)(lVar10 + 0x88) >> 0x1f & 1) == 0) {
                        *(undefined4 *)(param_1 + -0x1d6) = 0;
                      }
                      else {
                        *(undefined4 *)(param_1 + -0x1d6) = 3;
                        if (*(int *)(lVar10 + 0xa8) < 0) {
                          *(undefined1 *)((longlong)param_1 + -0xea3) = 0;
                          *(byte *)(param_1 + -0x1d7) = (byte)(*(uint *)(lVar4 + 0x13d8) >> 5) & 0xf
                          ;
                          if (((uint)(uVar13 >> 0x2c) & 1) != 0) {
                            *(undefined1 *)((longlong)param_1 + -0xea4) = 1;
                            *(int *)(param_1 + -0x1d5) = (int)uVar13;
                          }
                        }
                      }
                    }
                    else {
                      *(undefined4 *)(param_1 + -0x1d6) = 2;
                    }
                  }
                  else {
                    *(undefined4 *)(param_1 + -0x1d6) = 1;
                  }
                  FUN_fffff800002dcae4(plVar2);
                  return;
                }
                goto LAB_fffff80000223375;
              }
              if (uVar8 == 0x7f) {
                if (*(int *)(lVar4 + 0x1498) == 2) {
                  FUN_fffff8000037bd1c();
                  return;
                }
                FUN_fffff800002d7084(plVar2);
                return;
              }
              if (uVar8 == 0x80) {
                uVar14 = FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                FUN_fffff8000037fb2c(uVar14,*(undefined8 *)(lVar10 + 0x5f8));
                return;
              }
              if (uVar8 - 0x82 < 2) {
                uVar14 = FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                FUN_fffff8000037fe48(uVar14,*(undefined8 *)(lVar10 + 0x5f8),uVar8);
                return;
              }
              if (uVar8 == 0x84) {
                FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                FUN_fffff8000037fa18();
                return;
              }
              if (uVar8 == 0x85) {
                FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                FUN_fffff8000037f248();
                return;
              }
              if (uVar8 == 0x86) goto LAB_fffff80000222cfc;
              if (uVar8 == 0x87) {
                if ((*(ulonglong *)(param_1[-0x157] + 0x6080) >> 0x26 & 1) == 0)
                goto LAB_fffff80000222cfc;
                if ((*(int *)(lVar4 + 0x1498) != 2) ||
                   (-1 < *(char *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10))) {
                  if (((byte)DAT_fffff800000af2e0 & 4) != 0) {
                    cVar7 = *(char *)(lVar10 + 200) - *(char *)(lVar10 + 0x578);
                    uVar9 = CONCAT71((int7)((ulonglong)lVar10 >> 8),1);
                    goto LAB_fffff80000222d4f;
                  }
                  uVar9 = 0x13;
                  goto LAB_fffff80000223307;
                }
              }
              else {
                if (uVar8 != 0x88) {
                  if (uVar8 == 0x89) {
                    if (*(int *)(lVar4 + 0x1498) != 2) goto LAB_fffff8000022308f;
                    uVar6 = *(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10) &
                            0x200;
                    goto LAB_fffff80000223089;
                  }
                  if (uVar8 == 0x8a) {
                    if (*(int *)(lVar4 + 0x1498) == 2) {
                      uVar6 = *(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10) &
                              0x400;
LAB_fffff80000222c31:
                      if (uVar6 != 0) {
                        *(undefined4 *)(param_1[-0x1b0] + 0x278) = 0x5e;
                        goto LAB_fffff80000223225;
                      }
                    }
                  }
                  else {
                    if (uVar8 != 0x8b) {
                      if (uVar8 == 0x8d) {
                        if ((*(int *)(lVar4 + 0x1498) != 2) ||
                           ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10) &
                            0x2000) == 0)) {
                          FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                          FUN_fffff800002d711c();
                          return;
                        }
                      }
                      else {
                        if (uVar8 != 0x8e) {
                          if (0x10 < uVar8 - 0x8f) {
                            if (uVar8 - 0xa0 < 2) {
                              FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                              FUN_fffff8000037f4e0();
                              return;
                            }
                            if (uVar8 == 0x400) {
                              FUN_fffff80000354fec(plVar2,lVar4,uVar11,uVar13);
                              return;
                            }
                            if (uVar8 == 0x401) {
                              FUN_fffff80000354ebc();
                              return;
                            }
                            if (uVar8 == 0x402) {
                              FUN_fffff80000355268();
                              return;
                            }
                            if (uVar8 == 0xf0000000) {
                              if (uVar11 == 1) {
                                FUN_fffff800002e76d8(plVar2);
                                return;
                              }
                            }
                            else if (uVar8 == 0xffffffffffffffff) {
                              *(byte *)(lVar4 + 0x149d) = *(byte *)(lVar4 + 0x149d) >> 1;
                              if ((*(int *)(lVar4 + 0x1498) != 2) ||
                                 ((*(byte *)(param_1[-0x160] + 0x149d) & 1) == 0)) {
                                FUN_fffff800002d4f80(plVar2);
                                return;
                              }
                              uVar13 = 0;
                              uVar11 = 0;
                              uVar8 = 0xffffffffffffffff;
                              goto LAB_fffff80000223375;
                            }
                          }
LAB_fffff800002231d4:
                          if ((char)param_1[-0x1ac] == '\0') {
                            FUN_fffff800002d50bc(plVar2,1,uVar8);
                            return;
                          }
                    /* WARNING: Subroutine does not return */
                          FUN_fffff8000024b394(0x14,0,uVar8,uVar11,uVar13);
                        }
                        if ((*(int *)(lVar4 + 0x1498) != 2) ||
                           ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10) &
                            0x4000) == 0)) {
                          FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,3));
                          FUN_fffff800002d6c68();
                          return;
                        }
                      }
                      goto LAB_fffff80000223214;
                    }
                    if (*(int *)(lVar4 + 0x1498) == 2) {
                      uVar6 = *(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10) &
                              0x800;
                      goto LAB_fffff80000222c31;
                    }
                  }
                  *(undefined4 *)(param_1[-0x1b0] + 0x278) = 0x11;
LAB_fffff80000222cfc:
                  *(undefined8 *)((longlong)param_1 + -0xeac) = 6;
                  *(undefined1 *)(param_1 + -0x1d6) = 0;
                  param_1[-0x1d4] = 0;
                  *(undefined4 *)plVar2 = 7;
                  return;
                }
                if ((*(int *)(lVar4 + 0x1498) != 2) ||
                   ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0x10) & 0x100) ==
                    0)) {
                  if (((byte)DAT_fffff800000af2e0 & 4) != 0) {
                    *(char *)(param_1 + -0x1d7) =
                         *(char *)(lVar10 + 200) - *(char *)(lVar10 + 0x578);
                    *(undefined8 *)((longlong)param_1 + -0xeac) = 1;
                    *(undefined1 *)(param_1 + -0x1d6) = 2;
                    param_1[-0x1d4] = 0;
                    FUN_fffff800002d8b4c(plVar2);
                    return;
                  }
                  uVar9 = 0x15;
                  goto LAB_fffff80000223307;
                }
              }
              goto LAB_fffff80000223214;
            }
            if ((*(int *)(lVar4 + 0x1498) != 2) ||
               ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x2000000) == 0
               )) {
              if (((byte)DAT_fffff800000af2e0 & 2) != 0) {
                *(char *)(param_1 + -0x1d7) = *(char *)(lVar10 + 200) - *(char *)(lVar10 + 0x578);
                param_1[-0x1d6] = uVar11;
                FUN_fffff800002d69ac(plVar2);
                return;
              }
              uVar9 = 0x11;
              goto LAB_fffff80000223307;
            }
            *(undefined4 *)(param_1[-0x1b0] + 0x278) = 0x56;
            goto LAB_fffff8000022336f;
          }
          if ((*(int *)(lVar4 + 0x1498) != 2) ||
             ((*(uint *)(*(longlong *)(*(longlong *)(lVar4 + 0x14b8) + 8) + 0xc) & 0x800000) == 0))
          {
            FUN_fffff8000023c468(plVar2,lVar10,CONCAT71(uVar12,2));
            lVar4 = param_1[-0x157];
            if ((DAT_fffff800000785e0 != '\0') && ((DAT_fffff800000785c4 & 0x10000000) != 0)) {
              FUN_fffff8000023922c
                        (0x1d3c,*(undefined8 *)(**(longlong **)(param_1[-0x160] + 0x13c0) + 0x578));
            }
            if ((ulonglong)(*(uint *)(param_1[-0x157] + 0x1a8) & 0xf) - 2 < 2) {
              *(undefined4 *)plVar2 = 0x21;
            }
            else {
              lVar10 = **(longlong **)(param_1[-0x160] + 0x13c0);
              uVar8 = (ulonglong)*(byte *)(param_1 + -0x1d7) + *(longlong *)(lVar10 + 0x578);
              cVar7 = FUN_fffff8000021d1c0(plVar2);
              if (cVar7 == '\0') {
                uVar8 = uVar8 & 0xffffffff;
              }
              *(ulonglong *)(lVar10 + 0x578) = uVar8;
              *(undefined4 *)plVar2 = 0x21;
              puVar1 = (ulonglong *)(**(longlong **)(param_1[-0x160] + 0x13c0) + 0x68);
              *puVar1 = *puVar1 & 0xfffffffffffffffe;
            }
            if (*(char *)(lVar4 + 0x6217) == '\0') {
              lVar4 = **(longlong **)(param_1[-0x160] + 0x13c0);
              *(uint *)(lVar4 + 0xc) = *(uint *)(lVar4 + 0xc) & 0xff7fffff;
              *(uint *)(lVar4 + 0xc0) = *(uint *)(lVar4 + 0xc0) & 0x80001ffe;
              *(undefined4 *)(lVar4 + 0x3c) = 0;
              return;
            }
            plVar2 = (longlong *)(*(longlong *)(param_1[-0x1b0] + 0x2538) + 0x200);
            *plVar2 = *plVar2 + 1;
            if (*(uint *)(lVar4 + 0x1d0) < 2) {
              return;
            }
            FUN_fffff80000219340(ExceptionList,2);
            return;
          }
        }
      }
    }
  }
LAB_fffff80000223225:
  uVar13 = 0;
  uVar11 = 0;
LAB_fffff80000223375:
  FUN_fffff800002443d8(plVar2,uVar8,uVar11,uVar13);
  return;
}

