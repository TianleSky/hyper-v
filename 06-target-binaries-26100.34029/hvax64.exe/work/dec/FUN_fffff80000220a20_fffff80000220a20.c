
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_fffff80000220a20(undefined4 *param_1,char param_2,int param_3,longlong *param_4)

{
  ulonglong *puVar1;
  longlong *plVar2;
  uint *puVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong lVar6;
  bool bVar7;
  void *pvVar8;
  ushort uVar9;
  short sVar10;
  uint uVar11;
  undefined4 *puVar12;
  undefined8 uVar13;
  char cVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  undefined7 uVar20;
  ulonglong uVar18;
  code **ppcVar19;
  uint uVar21;
  undefined4 local_res8 [2];
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar22;
  ulonglong local_58;
  code *local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  
  pvVar8 = ExceptionList;
  uVar22 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  local_40 = 0;
  local_res8[0] = 0;
  local_50 = (code *)0x0;
  uStack_48 = 0;
  puVar3 = *(uint **)(*param_4 + 0xec0);
  if (param_3 == 0) {
    local_58 = *(longlong *)(puVar3 + 4) << 0x20 | (ulonglong)*puVar3;
  }
  else {
    local_58 = *(ulonglong *)(puVar3 + 2);
  }
  if ((DAT_fffff800000785e0 != '\0') && ((_DAT_fffff800000785c0 & 0x4000000) != 0)) {
    uVar4 = *(undefined8 *)
             (*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x2538) + 8 +
             (longlong)*(int *)(*(longlong *)(param_1 + 0x50) + 0x278) * 8);
    uVar5 = *(undefined8 *)(**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x578);
    puVar12 = (undefined4 *)FUN_fffff8000020e850(ExceptionList,0x18);
    if (puVar12 != (undefined4 *)0x0) {
      *puVar12 = 0xc0110000;
      *(undefined2 *)((longlong)puVar12 + 6) = 0x1d1a;
      uVar13 = FUN_fffff80000232404(&DAT_fffff80000078500);
      *(undefined8 *)(puVar12 + 2) = uVar13;
      *(undefined8 *)(puVar12 + 4) = uVar5;
      *(ulonglong *)(puVar12 + 6) = local_58;
      *(undefined8 *)(puVar12 + 8) = uVar4;
    }
    *(int *)((longlong)pvVar8 + 0x474) = *(int *)((longlong)pvVar8 + 0x474) + -1;
  }
  uVar16 = 0;
  uVar18 = *(ulonglong *)(param_1 + 0x102);
  lVar6 = *(longlong *)
           (*(longlong *)
             (uVar18 + 0x6388 +
             (ulonglong)*(byte *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x14) * 8) + 0x120);
  uVar21 = (uint)local_58;
  if (*(byte *)(param_1 + 6) == 0) {
LAB_fffff80000220bc9:
    if (((param_3 == 2) && (uVar11 = uVar21 & 0x3fff, uVar11 != 8)) && (uVar11 != 0xb)) {
      if (uVar11 == 0xc) {
LAB_fffff80000220d64:
        if ((*(byte *)(uVar18 + 0x1a8) >> 4 & 1) == 0) goto LAB_fffff80000220c8f;
      }
      else if ((((uVar11 != 0xd) && (uVar11 != 0xf)) && (uVar11 != 0x12)) &&
              (((uVar11 != 0x15 && (uVar11 != 0x4d)) &&
               ((((uVar11 != 0x50 && ((uVar11 != 0x51 && (uVar11 != 0x5c)))) && (uVar11 != 0x5d)) &&
                ((uVar11 != 0x7e && (uVar11 != 0x99)))))))) {
        if (uVar11 == 0xd4) goto LAB_fffff80000220d64;
        if ((((uVar11 != 0xd9) && (uVar11 != 0xda)) && (uVar11 != 0xdb)) &&
           ((uVar11 != 0x106 && (uVar11 != 0x107)))) goto LAB_fffff80000220c8f;
      }
    }
    uVar20 = (undefined7)(uVar18 >> 8);
    uVar17 = uVar16;
    if (param_2 == '\0') {
LAB_fffff80000220e74:
      if ((lVar6 != 0) ||
         (((local_58 & 0xf000f000fc00c000) == 0 &&
          (((uVar11 = uVar21 & 0x3fff, uVar11 == 0x69 || (uVar11 == 0x6a)) || (uVar11 == 0x6b))))))
      {
        if ((byte)(uVar21 >> 0x1f) != *(byte *)(param_1 + 6)) {
          uVar18 = CONCAT71(uVar20,1);
          goto LAB_fffff80000220c92;
        }
        if ((local_58 & 0xf000f0007c000000) != 0) {
          if (((*(ulonglong *)(uVar18 + 0x1a0) & 1) == 0) &&
             ((*(ulonglong *)(uVar18 + 0x1a0) >> 0x16 & 1) == 0)) goto LAB_fffff80000220e6c;
          if ((local_58 & 0xf000f0003c000000) != 0) {
            uVar18 = CONCAT71(uVar20,1);
            goto LAB_fffff80000220c92;
          }
        }
        uVar11 = uVar21 & 0x3fff;
        if ((uVar11 < 0x132) || ((uVar21 >> 0xf & 1) != 0)) {
          uVar18 = 0;
          if (((uVar21 >> 0xe & 1) != 0) && ((uVar21 >> 0xf & 1) == 0)) {
            uVar18 = 1;
            goto LAB_fffff80000220c92;
          }
          cVar14 = (char)*(undefined8 *)(*(longlong *)(param_1 + 0x102) + 0x1a0);
          if ((uVar21 >> 0xf & 1) == 0) {
            if (cVar14 < '\0') {
              uVar18 = 0;
              if ((uVar11 == 2) || (uVar11 == 3)) {
LAB_fffff80000220ff0:
                uVar15 = uVar16 | 0x2000000;
                uVar18 = uVar16;
              }
              else if (uVar11 == 8) {
                uVar15 = 0x8000000;
              }
              else {
                if (uVar11 != 0xb) {
                  if ((uVar11 == 0x13) || (uVar11 == 0x14)) {
                    uVar16 = 0x1000000;
                    goto LAB_fffff80000220ff0;
                  }
                  if (uVar11 != 0x15) {
                    if ((uVar11 == 0x50) || (uVar11 == 0x51)) {
                      uVar15 = 0x4000000000;
                    }
                    else if (uVar11 == 0x5d) {
                      uVar15 = 0x20000000;
                    }
                    else if (uVar11 == 0x78) {
                      uVar15 = 0x10000000;
                    }
                    else if (uVar11 == 0x7e) {
                      uVar15 = 0x40000000;
                      uVar18 = uVar16;
                    }
                    else if (uVar11 == 0x99) {
                      uVar15 = 0x100000;
                      uVar18 = uVar16;
                    }
                    else {
                      if (uVar11 != 0x114) goto LAB_fffff80000220c8f;
                      uVar15 = 0x2000000000;
                      uVar18 = uVar16;
                    }
                    goto LAB_fffff80000220ff8;
                  }
                  uVar16 = 0x1000000;
                }
                uVar15 = uVar16 | 0x4000000;
              }
LAB_fffff80000220ff8:
              if ((uVar15 & ~*(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x6090)) != 0)
              goto LAB_fffff80000220c8f;
            }
            uVar18 = (ulonglong)((uint)local_58 & 0x3fff);
            ppcVar19 = (code **)(&PTR_FUN_fffff80000002000 + uVar18 * 3);
            plVar2 = (longlong *)
                     (*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x2538) +
                     (ulonglong)*(ushort *)(&DAT_fffff80000002014 + uVar18 * 0x18) * 8);
            *plVar2 = *plVar2 + 1;
LAB_fffff800002210ae:
            if ((*(ushort *)((longlong)ppcVar19 + 10) & 0xc) == 0) {
              *(undefined8 *)(param_1 + 0x126) = 0;
              param_1[0x129] = 0;
              *(ulonglong *)(param_1 + 0x124) = local_58;
              param_1[0x128] = param_3;
              *(undefined2 *)(param_1 + 0x12a) = 0;
              *(ulonglong *)(param_1 + 300) = uVar17;
              if ((uVar21 >> 0x10 & 1) == 0) {
                puVar12 = local_res8;
                sVar10 = FUN_fffff80000221414(param_3,param_4,local_58,ppcVar19,puVar12);
                uVar22 = (undefined4)((ulonglong)puVar12 >> 0x20);
              }
              else if (((*(short *)((longlong)ppcVar19 + 0x12) == 0) &&
                       (*(short *)(ppcVar19 + 2) == 0)) ||
                      (sVar10 = FUN_fffff80000212c40(0x8000000000000), sVar10 == 0)) {
                uVar22 = (undefined4)((ulonglong)local_res8 >> 0x20);
                sVar10 = FUN_fffff8000021d330(param_3,param_4,local_58);
              }
              puVar1 = (ulonglong *)(**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x68)
              ;
              *puVar1 = *puVar1 & 0xfffffffffffffffe;
              FUN_fffff8000021d8d0
                        (param_1,local_58,*(undefined1 *)(param_1 + 2),sVar10,
                         CONCAT44(uVar22,local_res8[0]),(short)param_4[1],param_3,param_4);
              return 0;
            }
            if ((*(ushort *)((longlong)ppcVar19 + 10) & 4) == 0) {
              if ((((local_58 & 0xfffffffffffec000) == 0) && (param_3 == 1)) &&
                 (sVar10 = (**ppcVar19)(param_1), sVar10 == 0)) {
                plVar2 = (longlong *)
                         (**(longlong **)(*(longlong *)(param_1 + 0xf0) + 0x13c0) + 0x578);
                *plVar2 = *plVar2 + (ulonglong)*(byte *)(param_1 + 2);
                return 0;
              }
            }
            else {
              if (param_3 == 0) {
                uVar18 = (ulonglong)(uint)(*(ulonglong **)(*param_4 + 0xec0))[1];
              }
              else {
                uVar18 = **(ulonglong **)(*param_4 + 0xec0);
              }
              if (((local_58 & 0xffffffffffffc000) == 0) &&
                 (sVar10 = (**ppcVar19)(param_1,param_3,uVar18), sVar10 == 0)) {
                return 0;
              }
            }
            *(undefined8 *)(param_1 + 5) = 6;
            *(undefined1 *)(param_1 + 4) = 0;
            *(undefined8 *)(param_1 + 8) = 0;
            *param_1 = 7;
            return 0;
          }
          if (-1 < cVar14) {
            plVar2 = (longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x2538) + 0x260);
            *plVar2 = *plVar2 + 1;
            if ((uVar21 >> 0xe & 1) == 0) {
              if ((*(ulonglong *)(*(longlong *)(param_1 + 0x102) + 0x1b0) >> 0x34 & 1) == 0) {
                FUN_fffff80000220748(*(undefined1 *)(param_1 + 2),2,0,param_3,param_4);
                return 0;
              }
              goto LAB_fffff800002212d0;
            }
            if ((uVar21 >> 0x10 & 1) == 0) {
              local_40 = 0;
              uStack_48 = 0;
              local_50 = FUN_fffff8000029d670;
              uVar9 = FUN_fffff80000240284(param_3,param_4);
              ppcVar19 = &local_50;
              uStack_48._0_6_ = CONCAT24(0x1000 - (uVar9 & 0xfff),(undefined4)uStack_48);
              goto LAB_fffff800002210ae;
            }
          }
        }
      }
      goto LAB_fffff80000220c8f;
    }
    uVar11 = uVar21 & 0x3fff;
    if (uVar11 == 0x50) {
      uVar17 = 0x80;
    }
    else if (uVar11 == 0x51) {
      uVar17 = 0x100;
    }
    else if (uVar11 == 0x53) {
      uVar17 = 8;
    }
    else if (uVar11 == 0x54) {
      uVar17 = 0x10;
    }
    else if (uVar11 == 0x7e) {
      uVar17 = 0x400;
    }
    else if (uVar11 == 0x80) {
      uVar17 = 0x200;
    }
    else if (uVar11 == 0x92) {
      uVar17 = 0x20;
    }
    else if (uVar11 == 0x94) {
      uVar17 = 2;
    }
    else if (uVar11 == 0xac) {
      uVar17 = 0x40;
    }
    else if (uVar11 == 0xc0) {
      uVar17 = 4;
    }
    else if (uVar11 == 0xc1) {
      uVar17 = 0x800;
    }
    else if (uVar11 == 0xc2) {
      uVar17 = 1;
    }
    else if (uVar11 == 0xe5) {
      uVar17 = 0x2000;
    }
    else if (uVar11 == 0xf4) {
      uVar17 = 0x1000;
    }
    if ((((local_58 & 0xf000f000bc00c000) == 0) && ((uVar21 & 0x40010000) != 0)) && (uVar17 != 0))
    goto LAB_fffff80000220e74;
LAB_fffff80000220e6c:
    uVar18 = CONCAT71(uVar20,1);
  }
  else {
    if ((uVar21 >> 0xf & 1) == 0) {
      uVar11 = uVar21 & 0x3fff;
      if ((((uVar11 == 2) || (uVar11 == 3)) || (uVar11 == 0x13)) || (uVar11 == 0x14)) {
        if ((*(uint *)(*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0xf0) + 0x14b8) + 8) +
                      0x3e0) & 1) != 0) {
          uVar21 = uVar21 | 0x80000000;
          local_58 = local_58 | 0x80000000;
          goto LAB_fffff80000220bc9;
        }
      }
      else if ((uVar11 == 0x5c) || (uVar11 == 0x5d)) {
        if (((int)uVar21 < 0) && ((param_1[5] & 1) != 0)) {
          bVar7 = true;
        }
        else {
          bVar7 = false;
        }
        if (bVar7) goto LAB_fffff80000220bc9;
      }
    }
LAB_fffff80000220c8f:
    uVar18 = uVar18 & 0xffffffffffffff00;
  }
LAB_fffff80000220c92:
  if (*(char *)(param_1 + 6) != '\0') {
    if ((*(byte *)(*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0xf0) + 0x14b8) + 8) + 0x10)
        & 2) != 0) {
      *(undefined4 *)(*(longlong *)(param_1 + 0x50) + 0x278) = 0x54;
      lVar6 = *(longlong *)(*(longlong *)(param_1 + 0xf0) + 0x14b8);
      *(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x70) = 0x81;
      *(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x78) = 0;
      *(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x80) = 0;
      if (*(int *)(*(longlong *)(param_1 + 0x50) + 0x278) == 0x17) {
        *(undefined4 *)(*(longlong *)(param_1 + 0x50) + 0x278) = 100;
      }
      *(undefined2 *)(*(longlong *)(param_1 + 0xf0) + 0x149d) = 0x100;
      *param_1 = 0x17;
      return 0;
    }
    *(undefined8 *)(param_1 + 5) = 6;
    *(undefined1 *)(param_1 + 4) = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *param_1 = 7;
    return 0;
  }
  if ((-1 < *(char *)(*(longlong *)(param_1 + 0x102) + 0x1a0)) ||
     (*(char *)(*(longlong *)(param_1 + 0x102) + 0x6646) == '\0')) {
    FUN_fffff8000029b524
              (param_1,lVar6,
               (ulonglong)(*(uint *)(*(longlong *)(param_1 + 0x102) + 0x1a8) & 0xf) - 2 < 2,uVar18,
               CONCAT44(uVar22,param_3),param_4);
    return 0;
  }
LAB_fffff800002212d0:
  FUN_fffff800002d4e18(param_1,0,0);
  return 0;
}

