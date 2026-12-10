
short FUN_fffff800002da424(undefined4 *param_1,ulonglong param_2,ulonglong *param_3)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined4 uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  int iVar8;
  uint uVar9;
  undefined8 uVar10;
  undefined4 local_res10 [2];
  
  local_res10[0] = 0xffffffff;
  uVar9 = (uint)param_2;
  uVar6 = param_2 & 0xffffffff;
  if (uVar9 == 0x10) {
    cVar1 = FUN_fffff8000021478c(0,0,0x80000,0);
    if (cVar1 != '\0') {
      return 0x1017;
    }
    uVar5 = 0x80000;
    goto LAB_fffff800002db0dd;
  }
  if (uVar9 == 0x17) goto LAB_fffff800002da92c;
  if (uVar9 == 0x1b) {
    cVar1 = FUN_fffff8000021478c(0,0,0x80003,0);
    param_2 = uVar6;
    if (cVar1 != '\0') {
      return 0x1017;
    }
LAB_fffff800002dafcc:
    sVar2 = FUN_fffff800002f9630(param_1,param_2,1,param_3);
LAB_fffff800002da9c0:
    if (sVar2 == 0) {
      return 0;
    }
LAB_fffff800002db04c:
    if (sVar2 == 6) goto LAB_fffff800002db051;
  }
  else {
    if (uVar9 == 0x3a) {
      uVar7 = *(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x6130);
      if (uVar7 != 0) {
LAB_fffff800002dae58:
        *param_3 = uVar7;
        return 0;
      }
      goto LAB_fffff800002da9a9;
    }
    uVar7 = uVar6;
    if (uVar9 == 0x3b) {
LAB_fffff800002daeb8:
      if (*(char *)(param_1 + 0x58) == '\0') goto LAB_fffff800002db051;
LAB_fffff800002da9e1:
      sVar2 = FUN_fffff80000221ec4(uVar7,param_3);
      goto LAB_fffff800002da9c0;
    }
    if (uVar9 == 0x48) {
      iVar8 = 0x80084;
LAB_fffff800002da992:
      sVar2 = FUN_fffff800002c81d4(iVar8,param_3);
      goto LAB_fffff800002db04c;
    }
    if (uVar9 == 0x49) {
      iVar8 = 0x80085;
      goto LAB_fffff800002da992;
    }
    if (uVar9 == 0x8b) {
      cVar1 = FUN_fffff8000021478c(0,0,0x80089,0);
      if (cVar1 != '\0') {
        return 0x1017;
      }
      if (*(char *)(param_1 + 0x58) == '\0') {
        uVar7 = 0xffffffff;
        goto LAB_fffff800002dab67;
      }
      uVar7 = 0x8b;
      goto LAB_fffff800002da9e1;
    }
    if (uVar9 - 0x8c < 4) {
      *param_3 = 0;
      goto LAB_fffff800002da9a9;
    }
    if (uVar9 == 0xce) {
      uVar7 = *(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x68c0);
      if (uVar7 != 0) goto LAB_fffff800002dae58;
    }
    else if (uVar9 == 0xe1) {
LAB_fffff800002dae1a:
      cVar1 = *(char *)(param_1 + 0x58);
LAB_fffff800002dadf5:
      if (cVar1 != '\0') goto LAB_fffff800002da92c;
    }
    else {
      if (1 < uVar9 - 0xe7) {
        if (uVar9 == 0xfe) {
LAB_fffff800002dae00:
          sVar2 = FUN_fffff800002d0864(uVar6,param_3);
          goto LAB_fffff800002da9c0;
        }
        if (uVar9 == 0x102) goto LAB_fffff800002daeb8;
        if (uVar9 == 0x10a) {
          if ((*(uint *)(*(longlong *)(param_1 + 0x102) + 0x6118) & 0x1000) != 0) {
            uVar6 = *(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x6898);
            goto LAB_fffff800002daa85;
          }
        }
        else if (uVar9 != 0x10b) {
          if (uVar9 == 0x122) {
            iVar8 = 0x80088;
            goto LAB_fffff800002da992;
          }
          if (uVar9 == 0x123) goto LAB_fffff800002db051;
          if (uVar9 == 0x174) {
            uVar5 = 0x80005;
LAB_fffff800002db0dd:
            FUN_fffff80000214484(uVar5,param_3);
            return 0;
          }
          if (uVar9 == 0x175) {
            uVar5 = 0x80007;
            goto LAB_fffff800002db0dd;
          }
          if (uVar9 == 0x176) {
            uVar5 = 0x80006;
            goto LAB_fffff800002db0dd;
          }
          if (uVar9 == 0x179) {
            sVar2 = FUN_fffff800002ca238(0,param_3);
            goto LAB_fffff800002db04c;
          }
          if (uVar9 == 0x17a) {
            if (*(char *)((longlong)param_1 + 0x771) == '\0') {
              if ((*(char *)(param_1 + 0x58) == '\0') ||
                 (uVar7 = 5, *(char *)((longlong)ExceptionList + 0x291c0) == '\0')) {
                uVar7 = 0;
              }
            }
            else {
              uVar7 = *(ulonglong *)(param_1 + 0x1de);
            }
            goto LAB_fffff800002dae58;
          }
          if (uVar9 == 0x1a0) goto LAB_fffff800002da9a9;
          if (uVar9 - 0x1c4 < 2) goto LAB_fffff800002dae1a;
          if (uVar9 == 0x1d9) {
            uVar5 = 0x8007d;
            goto LAB_fffff800002db0dd;
          }
          if ((uVar9 - 0x200 < 0x20) ||
             ((((uVar9 - 0x250 < 0x20 && ((0xff000301U >> (uVar9 - 0x250 & 0x1f) & 1) != 0)) ||
               (uVar9 == 0x277)) || (uVar9 == 0x2ff)))) goto LAB_fffff800002dae00;
          if (((uVar9 == 0x329) || (uVar9 == 0x345)) || ((uVar9 - 0x480 < 0x11 || (uVar9 == 0x492)))
             ) goto LAB_fffff800002da9a9;
          if (uVar9 == 0x4d0) {
LAB_fffff800002da985:
            *param_3 = 0;
            return 0;
          }
          if ((uVar9 - 0x6a0 < 9) && ((0x1f5U >> (uVar9 - 0x6a0 & 0x1f) & 1) != 0)) {
LAB_fffff800002dad90:
            if ((*(uint *)(*(longlong *)(param_1 + 0x102) + 0x6088) & 0x300) != 0) {
LAB_fffff800002dadc1:
              FUN_fffff8000022c070(uVar6,local_res10);
              uVar5 = local_res10[0];
LAB_fffff800002da9bb:
              sVar2 = FUN_fffff800002c81d4(uVar5,param_3);
              goto LAB_fffff800002da9c0;
            }
          }
          else if ((uVar9 != 0x6e0) && (uVar9 != 0x9f1)) {
            if (uVar9 == 0xd90) {
              if ((*(byte *)(*(longlong *)(param_1 + 0x102) + 0x6098) & 0x20) != 0) {
                uVar5 = 0x8007c;
                goto LAB_fffff800002db0dd;
              }
              cVar1 = *(char *)(param_1 + 0x58);
              goto LAB_fffff800002dadf5;
            }
            if (uVar9 == 0xd93) {
              if ((DAT_fffff800000b74c8 & 0x800) != 0) goto LAB_fffff800002dadc1;
LAB_fffff800002da92c:
              uVar7 = *(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x1a0);
              if (((uVar7 & 0x80) == 0) || (cVar1 = FUN_fffff800002452a8(), cVar1 != '\0')) {
                if (uVar9 - 0x800 < 0x100) {
                  if ((uVar7 >> 0xf & 1) == 0) {
                    sVar2 = FUN_fffff800002435d8(param_1,uVar6,param_3);
                  }
                  else {
                    sVar2 = 6;
                  }
                }
                else {
                  cVar1 = FUN_fffff800002239d8(param_1,uVar6);
                  if (cVar1 == '\0') {
                    uVar4 = FUN_fffff80000221f88(uVar6);
                    if ((uVar4 & 0x3000) == 0x2000) {
                      sVar2 = FUN_fffff8000033b45c(param_1,uVar6,param_3);
                    }
                    else {
                      sVar2 = FUN_fffff80000221d50(param_1,uVar6,uVar4,param_3);
                    }
                  }
                  else {
                    sVar2 = FUN_fffff80000223a30(param_1);
                  }
                }
                goto LAB_fffff800002db04c;
              }
              goto LAB_fffff800002db051;
            }
            if (uVar9 == 0xda0) goto LAB_fffff800002dad90;
            if (uVar9 == 0x17d0) goto LAB_fffff800002db051;
            if (uVar9 == 0x17d2) goto LAB_fffff800002da92c;
            if (uVar9 == 0x17d4) {
              if ((*(char *)(param_1 + 0x58) == '\0') || (DAT_fffff80000023e88 != 2)) {
                sVar2 = (-(ushort)(*(char *)(param_1 + 0x58) != '\0') & 0x7a) + 6;
              }
              else {
                sVar2 = FUN_fffff80000221ec4(uVar6,param_3);
              }
              goto LAB_fffff800002db04c;
            }
            if (uVar9 == 0x40000000) {
              uVar10 = 0x90002;
LAB_fffff800002dab74:
              sVar2 = FUN_fffff800002438a8
                                (*(undefined8 *)(param_1 + 0x102),uVar10,
                                 *(undefined1 *)(*(longlong *)(param_1 + 0xf0) + 0x14),
                                 CONCAT71((int7)((ulonglong)*(undefined8 *)(DAT_ff00000358 + 0x3c0)
                                                >> 8),1),param_3);
              goto LAB_fffff800002da9c0;
            }
            if (uVar9 == 0x40000001) {
              uVar10 = 0x90001;
              goto LAB_fffff800002dab74;
            }
            if (uVar9 == 0x40000002) {
              sVar2 = FUN_fffff80000212c40(0x40);
              if (sVar2 == 0) {
                uVar5 = 0x90003;
                goto LAB_fffff800002db0dd;
              }
            }
            else if (uVar9 == 0x40000003) {
              sVar2 = FUN_fffff80000212c40(0x80);
              if (sVar2 == 0) {
LAB_fffff800002dac37:
                *param_3 = 0;
                return 0;
              }
            }
            else {
              if (uVar9 == 0x40000004) {
                uVar10 = 0x90007;
                goto LAB_fffff800002dab74;
              }
              if (uVar9 == 0x4000000f) goto LAB_fffff800002da9a9;
              if (uVar9 == 0x40000010) {
                sVar2 = FUN_fffff80000212c40(1);
                if (sVar2 == 0) {
                  uVar5 = 0x90000;
                  goto LAB_fffff800002db0dd;
                }
              }
              else if (uVar9 == 0x40000020) {
                sVar2 = FUN_fffff80000212c40(2);
                if (sVar2 == 0) {
                  uVar7 = FUN_fffff80000211fe0(*(undefined8 *)(param_1 + 0x102));
                  goto LAB_fffff800002dab67;
                }
              }
              else {
                if (uVar9 == 0x40000021) {
                  uVar10 = 0x90017;
                  goto LAB_fffff800002dab74;
                }
                if (uVar9 == 0x40000022) {
                  sVar2 = FUN_fffff80000212c40(0x800);
                  if (sVar2 == 0) {
                    *param_3 = *(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x63d8);
                    return 0;
                  }
                }
                else {
                  if (uVar9 == 0x40000023) goto LAB_fffff800002dafcc;
                  if (uVar9 == 0x40000040) {
                    sVar2 = FUN_fffff800002c7140(param_1,param_3);
                  }
                  else if (uVar9 + 0xbfffff90 < 3) {
                    sVar2 = FUN_fffff800002f9630(param_1,param_2,1,param_3);
                  }
                  else if (uVar9 == 0x40000073) {
                    sVar2 = FUN_fffff800002c5b08(param_1,1);
                  }
                  else if ((uVar9 + 0xbfffff80 < 0x38) &&
                          ((0xff0000ffff003fU >> ((ulonglong)(uVar9 + 0xbfffff80) & 0x3f) & 1) != 0)
                          ) {
LAB_fffff800002da808:
                    sVar2 = FUN_fffff800002f98d8(param_1,param_2,1,param_3);
                  }
                  else if ((uVar9 + 0xbfffff20 & 0xfffffffd) == 0) {
                    sVar2 = FUN_fffff8000025af9c(0,1);
                  }
                  else if (uVar9 == 0x400000f0) {
                    sVar2 = FUN_fffff80000212c40(0x400);
                    if (sVar2 == 0) {
                      FUN_fffff8000023c48c(param_1);
                      goto LAB_fffff800002dac37;
                    }
                  }
                  else {
                    if (uVar9 != 0x400000ff) {
                      if (uVar9 + 0xbfffff00 < 6) {
                        if ((*(char *)(param_1 + 0x58) != '\0') &&
                           ((DAT_fffff800000b1e20._1_7_ & 0x1000) != 0)) {
                          uVar5 = FUN_fffff80000324914(uVar9 + 0xc0000110);
                          uVar6 = rdmsr(uVar5);
                          goto LAB_fffff800002daa85;
                        }
                        goto LAB_fffff800002da92c;
                      }
                      if (uVar9 == 0x40000106) {
                        uVar10 = 0x10000009;
                      }
                      else if (uVar9 == 0x40000107) {
                        uVar10 = 0x1000000a;
                      }
                      else if (uVar9 == 0x40000108) {
                        uVar10 = 0x1000000b;
                      }
                      else {
                        if (((uVar9 != 0x40000113) && (0x4000010f < uVar9)) && (uVar9 < 0x40000116))
                        goto LAB_fffff800002da808;
                        if (uVar9 == 0x40000116) {
                          uVar10 = 0x270;
                        }
                        else {
                          if (uVar9 != 0x40000118) {
                            if (uVar9 == 0x40000200) {
                              sVar2 = FUN_fffff80000212c40(0x100000000000);
                              uVar7 = DAT_fffff800000d6a70;
                              if (sVar2 == 0) goto LAB_fffff800002dab67;
                            }
                            else {
                              if (uVar9 == 0x40001002) {
                                if ((*(char *)(param_1 + 0x58) != '\0') &&
                                   (((byte)DAT_fffff800000b1e20 & 4) != 0)) {
                                  uVar6 = (ulonglong)
                                          *(ushort *)
                                           (&DAT_fffff8000009c870 +
                                           (ulonglong)*(uint *)((longlong)ExceptionList + 8) * 2);
                                  goto LAB_fffff800002daa85;
                                }
                                goto LAB_fffff800002db051;
                              }
                              if ((4 < uVar9 + 0xbfffef80) && (0xf < uVar9 + 0xbfffef70)) {
                                if (uVar9 + 0x3fffff80 < 4) {
                                  FUN_fffff8000022c070(uVar6,local_res10);
                                  cVar1 = FUN_fffff8000021478c(param_1,0,local_res10[0],0);
                                  uVar5 = local_res10[0];
                                  if (cVar1 != '\0') {
                                    return 0x1017;
                                  }
                                  goto LAB_fffff800002db0dd;
                                }
                                if (uVar9 == 0xc0000084) {
                                  uVar5 = 0x8000b;
                                  goto LAB_fffff800002db0dd;
                                }
                                if (uVar9 == 0xc0000100) {
                                  uVar6 = *(ulonglong *)
                                           (**(longlong **)
                                              (*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x13c0) +
                                           0x448);
LAB_fffff800002daa85:
                                  *param_3 = uVar6;
                                  return 0;
                                }
                                if (uVar9 == 0xc0000101) {
                                  uVar6 = *(ulonglong *)
                                           (**(longlong **)
                                              (*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x13c0) +
                                           0x458);
                                  goto LAB_fffff800002daa85;
                                }
                                if (uVar9 == 0xc0000102) {
                                  uVar5 = 0x80002;
                                  goto LAB_fffff800002db0dd;
                                }
                                if (uVar9 == 0xc0000103) {
                                  iVar8 = 0x8007b;
                                  goto LAB_fffff800002da992;
                                }
                                if (uVar9 == 0xc0000104) {
                                  if (*(char *)(param_1 + 0x58) != '\0') goto LAB_fffff800002da9a9;
                                  uVar5 = 0x80094;
                                  goto LAB_fffff800002da9bb;
                                }
                                if (uVar9 == 0xc000010f) {
                                  cVar1 = FUN_fffff8000033b5e8(*(undefined8 *)(param_1 + 0x102));
                                  if (cVar1 != '\0') {
                                    uVar5 = 0x8009b;
                                    goto LAB_fffff800002db0dd;
                                  }
                                  goto LAB_fffff800002db051;
                                }
                                if (uVar9 == 0xc0010010) {
LAB_fffff800002da9ef:
                                  if (*(char *)(param_1 + 0x58) != '\0') {
                                    uVar3 = FUN_fffff80000221f88();
                                    sVar2 = FUN_fffff80000221d50(param_1,uVar6,uVar3,param_3);
                                    goto LAB_fffff800002da9c0;
                                  }
                                  goto LAB_fffff800002dadc1;
                                }
                                if (uVar9 == 0xc0010114) {
                                  if (*(char *)(param_1 + 0x58) != '\0') goto LAB_fffff800002da9e1;
                                  uVar5 = 0x800b4;
                                }
                                else {
                                  if (uVar9 != 0xc0010117) {
                                    if (uVar9 == 0xc001011f) {
                                      iVar8 = 0x80086;
                                      goto LAB_fffff800002da992;
                                    }
                                    if (uVar9 == 0xc0010130) goto LAB_fffff800002db051;
                                    if (uVar9 == 0xc0010131) goto LAB_fffff800002da985;
                                    if (1 < uVar9 + 0x3ffefece) goto LAB_fffff800002da92c;
                                    goto LAB_fffff800002da9ef;
                                  }
                                  if (*(char *)(param_1 + 0x58) != '\0') goto LAB_fffff800002da9a9;
                                  uVar5 = 0x800b3;
                                }
                                goto LAB_fffff800002da9bb;
                              }
                              sVar2 = FUN_fffff80000245360(param_1,param_2,param_3,param_3);
                            }
                            goto LAB_fffff800002db04c;
                          }
                          uVar10 = 0x1000000d;
                        }
                      }
                      goto LAB_fffff800002dab74;
                    }
                    sVar2 = FUN_fffff80000212c40(0x1000);
                    if (sVar2 == 0) {
                      uVar7 = FUN_fffff80000268fd4(DAT_ff00000360);
LAB_fffff800002dab67:
                      *param_3 = uVar7;
                      return 0;
                    }
                  }
                }
              }
            }
            goto LAB_fffff800002db04c;
          }
          goto LAB_fffff800002db051;
        }
LAB_fffff800002da9a9:
        sVar2 = 0x80;
        goto LAB_fffff800002db076;
      }
      if ((*(char *)(param_1 + 0x58) != '\0') ||
         ((*(byte *)(*(longlong *)(param_1 + 0x102) + 0x6088) & 1) != 0)) {
        iVar8 = (uVar9 != 0xe7) + 0x8007e;
        goto LAB_fffff800002da992;
      }
    }
LAB_fffff800002db051:
    sVar2 = FUN_fffff800002d9ecc(param_1,0,uVar6,param_3);
  }
  if (sVar2 == 0) {
    return 0;
  }
  if (sVar2 == 0x1017) {
    return 0x1017;
  }
LAB_fffff800002db076:
  if (1 < (ulonglong)(*(uint *)(*(longlong *)(param_1 + 0x102) + 0x1a8) & 0xf) - 2) {
    *(undefined8 *)(param_1 + 5) = 0xd;
    *(undefined1 *)(param_1 + 4) = 1;
    *(undefined8 *)(param_1 + 8) = 0;
    *param_1 = 7;
  }
  return sVar2;
}

