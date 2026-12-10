
void FUN_fffff8000037c464(undefined8 *param_1)

{
  undefined1 uVar1;
  int iVar2;
  int *piVar3;
  ulonglong uVar4;
  char cVar5;
  short sVar6;
  ushort uVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined1 *puVar11;
  uint uVar12;
  undefined1 auStack_88 [32];
  undefined8 local_68;
  ulonglong *local_60;
  undefined1 local_58 [8];
  undefined8 local_50;
  ulonglong local_48 [4];
  
  local_48[2] = DAT_fffff800000235e0 ^ (ulonglong)auStack_88;
  piVar3 = (int *)*param_1;
  local_50 = 0;
  local_48[0] = 0;
  FUN_fffff80000340298(piVar3,&local_50);
  uVar10 = local_50;
  if (*(char *)(*(longlong *)(piVar3 + 0x102) + 0x1a0) < '\0') {
    FUN_fffff8000037c140(param_1,local_50);
    goto LAB_fffff8000037ca21;
  }
  uVar12 = (uint)local_50 & 0xfff;
  if ((local_50 & 0xfff) == 0) {
    cVar5 = FUN_fffff80000340254(piVar3,local_48);
    uVar9 = local_50;
    if ((cVar5 == '\0') || (((uVar10 & 0xffffffffff000 ^ local_48[0]) & 0xfffffffffffff000) != 0)) {
LAB_fffff8000037ca07:
      uVar9 = uVar10;
      sVar6 = 5;
    }
    else {
      puVar11 = (undefined1 *)param_1[0x2da];
      iVar2 = *(int *)(puVar11 + 0xffc);
      if (iVar2 == 0) {
        FUN_fffff8000037d1b0(param_1);
        goto LAB_fffff8000037ca21;
      }
      if (iVar2 == 1) {
        uVar4 = *(ulonglong *)(puVar11 + 0xff0);
        local_48[0] = uVar4;
        if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
          FUN_fffff800002356b4(0x1d3f,local_50,1,uVar4);
        }
        uVar10 = uVar9;
        if ((local_48[0] & 0x10000) == 0) {
          uVar8 = FUN_fffff80000292cbc(piVar3,uVar4,*(undefined8 *)(puVar11 + 0xfe8));
          if (*piVar3 != 0x20) {
            *(undefined8 *)(puVar11 + 0xff0) = uVar8;
          }
          goto LAB_fffff8000037ca21;
        }
        goto LAB_fffff8000037ca07;
      }
      if (iVar2 == 2) {
        uVar1 = *puVar11;
        if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
          FUN_fffff800002356b4(0x1d3f,local_50,2,uVar1);
        }
        if (*(char *)((longlong)param_1 + 0x14) == '\x02') {
          sVar6 = FUN_fffff80000289ba8(piVar3,uVar1);
          if (sVar6 == 0) {
            local_48[0] = 0x12;
            FUN_fffff80000292cbc(piVar3,0x12,0);
            goto LAB_fffff8000037ca21;
          }
        }
        else {
          sVar6 = 6;
        }
      }
      else {
        if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
          FUN_fffff8000022ed9c(0x1d3f,local_50,iVar2);
        }
        sVar6 = 0x100a;
      }
    }
LAB_fffff8000037ca0c:
    FUN_fffff8000037cafc(piVar3,0,uVar9,sVar6 != 0x100a);
    goto LAB_fffff8000037ca21;
  }
  if (uVar12 == 2) {
    if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
      FUN_fffff8000023922c(0x1d3f,local_50);
    }
    local_50 = 0x2000100000000;
    uVar10 = 0x2000100000001;
LAB_fffff8000037c69e:
    puVar11 = (undefined1 *)0x0;
  }
  else {
    if (uVar12 == 4) {
      if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
        FUN_fffff8000023922c(0x1d3f,local_50);
      }
      local_48[0] = 0;
      local_48[1] = 0;
      if (uVar10 >> 0x20 != 0xd) {
        local_60 = local_48;
        local_68 = 0;
        FUN_fffff80000223b48(piVar3,uVar10 >> 0x20,0,0);
      }
      uVar10 = (ulonglong)
               *(uint *)((longlong)local_48 + (ulonglong)((uint)(uVar10 >> 0x1e) & 3) * 4) << 0x20 |
               uVar10 & 0xc0000000 | 5;
      goto LAB_fffff8000037c69e;
    }
    if (uVar12 == 0x10) {
      if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
        FUN_fffff8000023922c(0x1d3f,local_50);
      }
      puVar11 = (undefined1 *)0x0;
      uVar10 = 0xffffffffff011;
    }
    else {
      if (uVar12 != 0x12) {
        if (uVar12 == 0x14) {
          if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
            FUN_fffff8000023922c(0x1d3f,local_50);
          }
          uVar9 = uVar10 >> 0x34;
          if (uVar9 == 1 || uVar9 == 2) {
            uVar7 = FUN_fffff8000037d148(piVar3,uVar10 >> 0xc & 0xffffffffff,uVar9);
            uVar9 = (ulonglong)uVar7 << 0x20;
            uVar10 = uVar10 & 0xffffffff;
          }
          else {
            uVar9 = uVar10 & 0xffffffff;
            uVar10 = 0x500000000;
          }
          if ((uVar9 | uVar10) >> 0x20 == 0x2007) goto LAB_fffff8000037ca21;
          uVar10 = (uVar9 | uVar10) & 0xffffffff00000015 | 0x15;
        }
        else {
          if (uVar12 != 0x80) {
            if (uVar12 == 0x100) {
              if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
                FUN_fffff8000023922c(0x1d3f,local_50);
              }
              FUN_fffff800002d9554(piVar3);
              goto LAB_fffff8000037ca21;
            }
            if ((uVar12 != 0xf00) && (uVar12 != 0xf01)) {
              if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
                FUN_fffff8000023922c(0x1d3f,local_50);
              }
              sVar6 = 0x100a;
              uVar9 = uVar10;
              goto LAB_fffff8000037ca0c;
            }
            if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
              FUN_fffff8000023922c(0x1d3f,local_50);
            }
            local_48[0] = uVar10 >> 0x34;
            if (uVar12 == 0xf01) {
              local_48[0]._0_4_ = (uint)(uVar10 >> 0x34);
              local_48[0] = (ulonglong)((uint)local_48[0] | 0x10000);
              uVar10 = uVar10 >> 0xc & 0xffffffffff;
            }
            else {
              uVar10 = uVar10 & 0xffffffffff000;
            }
            local_58[0] = *(undefined1 *)(*(longlong *)(DAT_ff00000358 + 0x3c0) + 0x14);
            sVar6 = FUN_fffff80000292d8c(piVar3,0,local_48[0],uVar10);
            if ((sVar6 == 0x2007) || (*piVar3 == 0x20)) goto LAB_fffff8000037ca21;
            puVar11 = local_58;
            local_50 = (ulonglong)CONCAT22(sVar6,0xf02);
            uVar10 = local_50;
            goto LAB_fffff8000037c621;
          }
          if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
            FUN_fffff8000023922c(0x1d3f,local_50);
          }
          uVar10 = 0x5081;
          if (*(int *)(param_1 + 0x2fe) != 1) {
            uVar10 = 0x1081;
          }
        }
        goto LAB_fffff8000037c69e;
      }
      if ((DAT_fffff800000785e0 != '\0') && (DAT_fffff800000785c4 < 0)) {
        FUN_fffff8000023922c(0x1d3f,local_50);
      }
      sVar6 = FUN_fffff8000033fd54(piVar3,uVar10,0,0);
      if (sVar6 != 0) {
        uVar10 = uVar10 | 0xffffffffff000;
      }
      uVar10 = uVar10 & 0xfffffffffffff013 | 0x13;
      puVar11 = (undefined1 *)0x0;
    }
  }
LAB_fffff8000037c621:
  FUN_fffff8000033fd54(piVar3,uVar10,0,puVar11);
LAB_fffff8000037ca21:
  FUN_fffff80000392900(local_48[2] ^ (ulonglong)auStack_88);
  return;
}

