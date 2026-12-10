
ulonglong FUN_fffff800002db10c(undefined4 *param_1,ulonglong param_2,ulonglong param_3)

{
  uint uVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  short sVar9;
  int iVar10;
  ulonglong uVar11;
  int local_res10 [2];
  ulonglong local_res20;
  
  local_res10[0] = -1;
  uVar1 = (uint)param_2;
  uVar8 = param_2 & 0xffffffff;
  if (uVar1 + 0xbfffff90 < 2) {
LAB_fffff800002db939:
    uVar3 = FUN_fffff80000233404(param_1,param_2,1,param_3);
    goto LAB_fffff800002db944;
  }
  local_res20 = param_3;
  if (uVar1 == 0x10) {
    cVar2 = FUN_fffff8000021478c(param_1,1,0x80000,&local_res20);
    if (cVar2 == '\0') {
      uVar3 = FUN_fffff800002c8d2c(0x80000,param_3);
      uVar11 = (ulonglong)uVar3;
      if (uVar3 == 0) {
        FUN_fffff800002cebe0(*(undefined8 *)(param_1 + 0x102));
        goto LAB_fffff800002db9a9;
      }
      goto LAB_fffff800002db947;
    }
LAB_fffff800002db73c:
    uVar11 = 0x1017;
    goto LAB_fffff800002db9a9;
  }
  if (uVar1 == 0x17) goto LAB_fffff800002db604;
  if (uVar1 == 0x1b) {
    cVar2 = FUN_fffff8000021478c(param_1,1,0x80003,&local_res20);
    param_2 = uVar8;
    if (cVar2 == '\0') goto LAB_fffff800002db939;
    goto LAB_fffff800002db73c;
  }
  if (uVar1 == 0x3a) goto LAB_fffff800002db672;
  if (uVar1 == 0x3b) goto LAB_fffff800002db94d;
  if (uVar1 == 0x48) {
    iVar10 = 0x80084;
LAB_fffff800002db65c:
    uVar3 = FUN_fffff800002c8d2c(iVar10,param_3);
LAB_fffff800002db944:
    uVar11 = (ulonglong)uVar3;
LAB_fffff800002db947:
    if ((short)uVar11 == 6) {
LAB_fffff800002db94d:
      uVar3 = FUN_fffff800002d9ecc(param_1,1,uVar8,0);
      uVar11 = (ulonglong)uVar3;
    }
LAB_fffff800002db960:
    sVar9 = (short)uVar11;
    if (((sVar9 == 0) || (sVar9 == 0x1017)) || (sVar9 == 0x1007)) goto LAB_fffff800002db9a9;
  }
  else {
    if (uVar1 == 0x49) {
      iVar10 = 0x80085;
      goto LAB_fffff800002db65c;
    }
    if (uVar1 == 0x8b) {
      if (*(char *)(param_1 + 0x58) != '\0') {
LAB_fffff800002dba54:
        uVar3 = FUN_fffff80000255ad8(uVar8,param_3);
        goto LAB_fffff800002db944;
      }
LAB_fffff800002dbc32:
      uVar11 = 0;
      goto LAB_fffff800002db947;
    }
    if (uVar1 - 0x8c < 4) {
      if ((*(byte *)(*(longlong *)(param_1 + 0x102) + 0x6740) & 2) == 0) goto LAB_fffff800002db672;
      cVar2 = FUN_fffff8000021478c(param_1,1,uVar1 + 0x7fff4,0);
      if (cVar2 != '\0') goto LAB_fffff800002db73c;
LAB_fffff800002db798:
      uVar11 = 0;
      goto LAB_fffff800002db9a9;
    }
    if (uVar1 == 0xce) {
      uVar11 = (ulonglong)((-(ushort)(*(char *)(param_1 + 0x58) != '\0') & 0x7a) + 6);
      goto LAB_fffff800002db947;
    }
    if (uVar1 == 0xe1) goto LAB_fffff800002dbb00;
    if (uVar1 - 0xe7 < 2) {
      if ((*(char *)(param_1 + 0x58) != '\0') ||
         ((*(byte *)(*(longlong *)(param_1 + 0x102) + 0x6088) & 1) != 0)) {
        iVar10 = (uVar1 != 0xe7) + 0x8007e;
        goto LAB_fffff800002db65c;
      }
      goto LAB_fffff800002db94d;
    }
    if (uVar1 == 0xfe) {
LAB_fffff800002dbba3:
      uVar3 = FUN_fffff80000229a10(uVar8,param_3);
      goto LAB_fffff800002db944;
    }
    if (uVar1 == 0x102) {
      if (*(char *)(param_1 + 0x58) == '\0') goto LAB_fffff800002db94d;
      uVar4 = FUN_fffff80000221f88(uVar8);
      uVar3 = FUN_fffff8000033ee5c(param_1,uVar8,uVar4,param_3);
      uVar11 = (ulonglong)uVar3;
      if (uVar3 == 6) {
        FUN_fffff8000032de34(param_1,uVar8,1,param_3,6);
        goto LAB_fffff800002db94d;
      }
      goto LAB_fffff800002db960;
    }
    if (uVar1 == 0x10a) goto LAB_fffff800002db672;
    if (uVar1 == 0x10b) {
      if (((*(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x6080) >> 0x32 & 1) != 0) &&
         ((param_3 & 0xfffffffffffffffe) == 0)) goto LAB_fffff800002dba54;
      uVar11 = 0x80;
      goto LAB_fffff800002db947;
    }
    if (uVar1 == 0x122) {
      iVar10 = 0x80088;
      goto LAB_fffff800002db65c;
    }
    if (uVar1 == 0x123) goto LAB_fffff800002db94d;
    if (uVar1 == 0x150) {
      if (*(char *)(param_1 + 0x58) == '\0') {
        uVar11 = 6;
      }
      else {
        uVar4 = FUN_fffff80000221f88(uVar8);
        uVar3 = FUN_fffff8000033ee5c(param_1,uVar8,uVar4,param_3);
        uVar11 = (ulonglong)uVar3;
        if (uVar3 == 0x80) {
          FUN_fffff8000032de34(param_1,uVar8,1,param_3,6);
          goto LAB_fffff800002dbc32;
        }
      }
      goto LAB_fffff800002db947;
    }
    if (uVar1 == 0x174) {
      iVar10 = 0x80005;
LAB_fffff800002db716:
      cVar2 = FUN_fffff8000021478c(param_1,1,iVar10,&local_res20);
      if (cVar2 != '\0') goto LAB_fffff800002db73c;
      goto LAB_fffff800002db65c;
    }
    if (uVar1 == 0x175) {
      iVar10 = 0x80007;
      goto LAB_fffff800002db716;
    }
    if (uVar1 == 0x176) {
      iVar10 = 0x80006;
      goto LAB_fffff800002db716;
    }
    if (uVar1 != 0x179) {
      if (uVar1 == 0x17a) {
        uVar3 = FUN_fffff800002ca2a0(param_1,param_3);
        goto LAB_fffff800002db944;
      }
      if (uVar1 == 0x1a0) goto LAB_fffff800002db672;
      if (uVar1 - 0x1c4 < 2) {
LAB_fffff800002dbb00:
        if (*(char *)(param_1 + 0x58) != '\0') {
LAB_fffff800002db604:
          uVar11 = *(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x1a0);
          if (((uVar11 & 0x80) == 0) ||
             (cVar2 = FUN_fffff800002452a8(*(longlong *)(param_1 + 0x102)), cVar2 != '\0')) {
            if (uVar1 - 0x800 < 0x100) {
              if ((uVar11 >> 0xf & 1) != 0) goto LAB_fffff800002db94d;
              uVar3 = FUN_fffff80000306070(param_1,uVar8,param_3);
            }
            else {
              cVar2 = FUN_fffff800002239d8(param_1,uVar8);
              if (cVar2 == '\0') {
                uVar3 = FUN_fffff80000221f88(uVar8);
                if ((uVar3 & 0x3000) == 0x2000) {
                  uVar3 = FUN_fffff8000033bef8(param_1,uVar8,param_3);
                }
                else {
LAB_fffff800002db6af:
                  uVar3 = FUN_fffff8000033ee5c(param_1,uVar8,uVar3,param_3);
                }
              }
              else {
                uVar3 = FUN_fffff800002ca380(param_1);
              }
            }
LAB_fffff800002db689:
            uVar11 = (ulonglong)uVar3;
            if (uVar3 == 0) goto LAB_fffff800002db9a9;
            goto LAB_fffff800002db947;
          }
        }
        goto LAB_fffff800002db94d;
      }
      if (uVar1 == 0x1d9) {
        iVar10 = 0x8007d;
        goto LAB_fffff800002db65c;
      }
      if (((uVar1 - 0x200 < 0x20) ||
          (((uVar1 - 0x250 < 0x20 && ((0xff000301U >> (uVar1 - 0x250 & 0x1f) & 1) != 0)) ||
           (uVar1 == 0x277)))) || (uVar1 == 0x2ff)) goto LAB_fffff800002dbba3;
      if (((uVar1 == 0x329) || (uVar1 == 0x345)) || ((uVar1 - 0x480 < 0x11 || (uVar1 == 0x492))))
      goto LAB_fffff800002db672;
      if (uVar1 == 0x4d0) goto LAB_fffff800002db798;
      if (uVar1 == 0x6a0) {
LAB_fffff800002dbb84:
        if ((*(uint *)(*(longlong *)(param_1 + 0x102) + 0x6088) & 0x300) == 0)
        goto LAB_fffff800002db94d;
LAB_fffff800002dbad3:
        FUN_fffff8000022c070(uVar8,local_res10);
        iVar10 = local_res10[0];
LAB_fffff800002db681:
        uVar3 = FUN_fffff800002c8d2c(iVar10,param_3);
        goto LAB_fffff800002db689;
      }
      if (uVar1 == 0x6a2) {
        if ((*(uint *)(*(longlong *)(param_1 + 0x102) + 0x6088) & 0x300) != 0) {
          iVar10 = 0x8008d;
LAB_fffff800002dba92:
          cVar2 = FUN_fffff8000021478c(param_1,1,iVar10,0);
          if (cVar2 == '\0') goto LAB_fffff800002db681;
          goto LAB_fffff800002db73c;
        }
        goto LAB_fffff800002db94d;
      }
      if (uVar1 - 0x6a4 < 3) {
LAB_fffff800002dbb12:
        if ((*(uint *)(*(longlong *)(param_1 + 0x102) + 0x6088) >> 8 & 1) == 0)
        goto LAB_fffff800002db94d;
        FUN_fffff8000022c070(uVar8,local_res10);
        cVar2 = FUN_fffff8000021478c(param_1,1,local_res10[0],0);
        iVar10 = local_res10[0];
        if (cVar2 != '\0') goto LAB_fffff800002db73c;
        goto LAB_fffff800002db681;
      }
      if (uVar1 == 0x6a7) goto LAB_fffff800002dbb84;
      if (uVar1 == 0x6a8) goto LAB_fffff800002dbb12;
      if (uVar1 == 0x6e0) goto LAB_fffff800002db94d;
      if (uVar1 == 0xd90) {
        if ((*(byte *)(*(longlong *)(param_1 + 0x102) + 0x6098) & 0x20) != 0) {
          iVar10 = 0x8007c;
          goto LAB_fffff800002db681;
        }
        goto LAB_fffff800002dbb00;
      }
      if (uVar1 == 0xd93) {
        if ((DAT_fffff800000b74c8 & 0x800) == 0) goto LAB_fffff800002db604;
        goto LAB_fffff800002dbad3;
      }
      if (uVar1 == 0xda0) {
        if ((*(uint *)(*(longlong *)(param_1 + 0x102) + 0x6098) >> 0xc & 1) != 0) {
          iVar10 = 0x8008b;
          goto LAB_fffff800002dba92;
        }
        goto LAB_fffff800002db94d;
      }
      if (uVar1 == 0x17d0) goto LAB_fffff800002db94d;
      if (uVar1 == 0x17d4) {
        if ((*(char *)(param_1 + 0x58) != '\0') && (DAT_fffff80000023e88 == 2))
        goto LAB_fffff800002dba54;
        uVar11 = (ulonglong)((-(ushort)(*(char *)(param_1 + 0x58) != '\0') & 0x7a) + 6);
        goto LAB_fffff800002db947;
      }
      if (uVar1 == 0x40000000) {
        uVar7 = 0x90002;
LAB_fffff800002db8a9:
        uVar3 = FUN_fffff800002cee18
                          (*(undefined8 *)(param_1 + 0x102),uVar7,
                           *(undefined1 *)(*(longlong *)(param_1 + 0xf0) + 0x14),1,param_3);
      }
      else {
        if (uVar1 == 0x40000001) {
          uVar7 = 0x90001;
          goto LAB_fffff800002db8a9;
        }
        if (uVar1 == 0x40000002) goto LAB_fffff800002db672;
        if (uVar1 == 0x40000003) {
          uVar6 = 0x80;
          uVar3 = FUN_fffff80000212c40();
          uVar11 = (ulonglong)uVar3;
          if (uVar3 == 0) {
            uVar11 = 0;
            if (param_3 < 2) {
              if ((param_3 & 1) != 0) {
                if (*(char *)(param_1 + 0x58) != '\0') {
                    /* WARNING: Subroutine does not return */
                  FUN_fffff8000024beb8(0);
                }
LAB_fffff800002db88c:
                uVar11 = uVar6 & 0xffff;
              }
            }
            else {
              uVar11 = uVar6 & 0xffffffff;
            }
          }
          goto LAB_fffff800002db947;
        }
        if (uVar1 == 0x40000004) {
          uVar7 = 0x90007;
          goto LAB_fffff800002db8a9;
        }
        if ((uVar1 == 0x4000000f) || ((uVar1 + 0xbffffff0 & 0xffffffef) == 0))
        goto LAB_fffff800002db672;
        if (uVar1 == 0x40000021) {
          uVar7 = 0x90017;
          goto LAB_fffff800002db8a9;
        }
        if (uVar1 + 0xbfffffde < 2) goto LAB_fffff800002db672;
        if (uVar1 == 0x40000040) {
          uVar3 = FUN_fffff800002c7180(param_1,param_3);
        }
        else {
          if (uVar1 == 0x40000072) goto LAB_fffff800002db939;
          if (uVar1 == 0x40000073) {
            uVar3 = FUN_fffff800002c6958(param_1,1);
          }
          else if ((uVar1 + 0xbfffff80 < 0x38) &&
                  ((0xff0000ffff003fU >> ((ulonglong)(uVar1 + 0xbfffff80) & 0x3f) & 1) != 0)) {
LAB_fffff800002db4db:
            uVar3 = FUN_fffff80000212780(param_1,param_2,1,param_3);
          }
          else if (uVar1 == 0x400000c2) {
            uVar3 = FUN_fffff800002c5bb0(0,param_3);
          }
          else if ((uVar1 + 0xbfffff20 & 0xfffffffd) == 0) {
            uVar3 = FUN_fffff8000025b004(0,1);
          }
          else {
            if (uVar1 == 0x400000ff) goto LAB_fffff800002db672;
            if (5 < uVar1 + 0xbfffff00) {
              if (uVar1 == 0x40000106) {
                uVar7 = 0x10000009;
              }
              else if (uVar1 == 0x40000107) {
                uVar7 = 0x1000000a;
              }
              else if (uVar1 == 0x40000108) {
                uVar7 = 0x1000000b;
              }
              else {
                if (((uVar1 != 0x40000113) && (0x4000010f < uVar1)) && (uVar1 < 0x40000116))
                goto LAB_fffff800002db4db;
                if (uVar1 == 0x40000116) {
                  uVar7 = 0x270;
                }
                else {
                  if (uVar1 != 0x40000118) {
                    if ((uVar1 == 0x40000200) || (uVar1 == 0x40001002)) goto LAB_fffff800002db672;
                    if ((uVar1 + 0xbfffef80 < 5) || (uVar1 + 0xbfffef70 < 0x10)) {
                      uVar3 = FUN_fffff800002f9ba8(param_1,param_2,param_3,param_3);
                      goto LAB_fffff800002db944;
                    }
                    if (uVar1 == 0xc0000080) {
                      cVar2 = FUN_fffff8000021478c(param_1,1,0x80001,&local_res20);
                      if (cVar2 == '\0') {
                        uVar11 = *(ulonglong *)
                                  (*(longlong *)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x150);
                        if ((((uVar11 >> 5 ^ param_3) >> 8 & 1) == 0) || ((uVar11 & 8) == 0)) {
                          uVar3 = FUN_fffff800002c8d2c(0x80001,param_3);
                          uVar6 = (ulonglong)uVar3;
                        }
                        else {
                          uVar6 = 0x80;
                        }
                        goto LAB_fffff800002db88c;
                      }
                    }
                    else {
                      if (2 < uVar1 + 0x3fffff7f) {
                        if (uVar1 == 0xc0000084) {
                          iVar10 = 0x8000b;
                          goto LAB_fffff800002db716;
                        }
                        if (uVar1 == 0xc0000100) {
                          cVar2 = FUN_fffff800002c9790(param_1,param_3,0);
                          if (cVar2 != '\0') {
                            lVar5 = **(longlong **)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x13c0);
                            *(ulonglong *)(lVar5 + 0x448) = param_3;
LAB_fffff800002db78e:
                            *(uint *)(lVar5 + 0xc0) = *(uint *)(lVar5 + 0xc0) & 0x80001fff;
                            goto LAB_fffff800002db798;
                          }
                        }
                        else {
                          if (uVar1 != 0xc0000101) {
                            if (uVar1 == 0xc0000102) {
                              iVar10 = 0x80002;
                              goto LAB_fffff800002db65c;
                            }
                            if (uVar1 == 0xc0000103) {
                              iVar10 = 0x8007b;
                              goto LAB_fffff800002db716;
                            }
                            if (uVar1 != 0xc0000104) {
                              if (uVar1 == 0xc000010f) {
                                cVar2 = FUN_fffff8000033b5e8(*(undefined8 *)(param_1 + 0x102));
                                if (cVar2 == '\0') goto LAB_fffff800002db672;
                                iVar10 = 0x8009b;
                              }
                              else if (uVar1 == 0xc0010010) {
LAB_fffff800002db6c4:
                                if (*(char *)(param_1 + 0x58) != '\0') {
LAB_fffff800002db6a5:
                                  uVar3 = FUN_fffff80000221f88(uVar8);
                                  goto LAB_fffff800002db6af;
                                }
                                FUN_fffff8000022c070(uVar8,local_res10);
                                iVar10 = local_res10[0];
                              }
                              else if (uVar1 == 0xc0010114) {
                                if (*(char *)(param_1 + 0x58) != '\0') goto LAB_fffff800002db6a5;
                                iVar10 = 0x800b4;
                              }
                              else {
                                if (uVar1 == 0xc0010117) {
                                  if (*(char *)(param_1 + 0x58) == '\0') {
                                    iVar10 = 0x800b3;
                                    goto LAB_fffff800002db681;
                                  }
                                  goto LAB_fffff800002db672;
                                }
                                if (uVar1 != 0xc001011f) {
                                  if (1 < uVar1 + 0x3ffefed0) {
                                    if (uVar1 + 0x3ffefece < 2) goto LAB_fffff800002db6c4;
                                    if (1 < uVar1 + 0x3ffe0fff) goto LAB_fffff800002db604;
                                  }
                                  goto LAB_fffff800002db94d;
                                }
                                iVar10 = 0x80086;
                              }
                              goto LAB_fffff800002db65c;
                            }
                            if (*(char *)(param_1 + 0x58) != '\0') goto LAB_fffff800002db672;
                            iVar10 = 0x80094;
                            goto LAB_fffff800002db681;
                          }
                          cVar2 = FUN_fffff800002c9790(param_1,param_3,0);
                          if (cVar2 != '\0') {
                            lVar5 = **(longlong **)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x13c0);
                            *(ulonglong *)(lVar5 + 0x458) = param_3;
                            goto LAB_fffff800002db78e;
                          }
                        }
                        goto LAB_fffff800002db672;
                      }
                      FUN_fffff8000022c070(uVar8,local_res10);
                      cVar2 = FUN_fffff8000021478c(param_1,1,local_res10[0],&local_res20);
                      iVar10 = local_res10[0];
                      if (cVar2 == '\0') goto LAB_fffff800002db65c;
                    }
                    goto LAB_fffff800002db73c;
                  }
                  uVar7 = 0x1000000d;
                }
              }
              goto LAB_fffff800002db8a9;
            }
            if ((*(char *)(param_1 + 0x58) == '\0') || ((DAT_fffff800000b1e20 & 0x100000) == 0))
            goto LAB_fffff800002db604;
            uVar3 = FUN_fffff80000324b7c(uVar1 + 0xc0000110,param_3,1);
          }
        }
      }
      goto LAB_fffff800002db944;
    }
LAB_fffff800002db672:
    uVar11 = 0x80;
  }
  if (1 < (ulonglong)(*(uint *)(*(longlong *)(param_1 + 0x102) + 0x1a8) & 0xf) - 2) {
    *(undefined8 *)(param_1 + 5) = 0xd;
    *(undefined1 *)(param_1 + 4) = 1;
    *(undefined8 *)(param_1 + 8) = 0;
    *param_1 = 7;
  }
LAB_fffff800002db9a9:
  return uVar11 & 0xffff;
}

