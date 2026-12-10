// ===== TpmApiCallbackTpmCall @ 18001c518 (TpmApiCallbackTpmCall) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */

int TpmApiCallbackTpmCall
              (undefined8 param_1,uint param_2,undefined1 *param_3,uint *param_4,undefined1 *param_5
              )

{
  byte bVar1;
  uint uVar2;
  bool bVar3;
  bool bVar4;
  undefined1 *puVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  byte *pbVar10;
  ulonglong _Size;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  undefined1 *local_30;
  
  local_30 = (undefined1 *)0x0;
  bVar3 = false;
  bVar4 = false;
  uVar2 = *param_4;
  _Size = (ulonglong)param_2;
  uVar9 = 300;
  if (DAT_180035ac8 == (code *)0x0) {
LAB_18001c566:
    iVar6 = -0x7fd6fef6;
  }
  else {
    if (param_5 < param_3) {
      puVar5 = param_3;
      if (param_3 < param_5 + uVar2) goto LAB_18001c627;
    }
    else {
      puVar5 = param_3;
      if (param_5 < param_3 + _Size) {
LAB_18001c627:
        if (DAT_180035ac0 == (code *)0x0) goto LAB_18001c566;
        iVar6 = (*DAT_180035ac0)(param_1,_Size,&local_30);
        if (iVar6 < 0) {
          return iVar6;
        }
        memcpy(local_30,param_3,_Size);
        bVar4 = true;
        puVar5 = local_30;
      }
    }
    local_30 = puVar5;
    uVar11 = 0;
    do {
      lVar13 = 4;
      if (uVar11 != 0) {
        Sleep(100);
      }
      *param_4 = uVar2;
      iVar6 = (*DAT_180035ac8)(param_1,_Size,local_30,param_4,param_5);
      if (iVar6 < 0) break;
      uVar8 = 0;
      if (*param_4 < 10) {
        iVar6 = -0x7fd6feff;
        break;
      }
      pbVar10 = param_5 + 6;
      lVar12 = lVar13;
      do {
        bVar1 = *pbVar10;
        pbVar10 = pbVar10 + 1;
        uVar8 = uVar8 << 8 | (uint)bVar1;
        lVar12 = lVar12 + -1;
      } while (lVar12 != 0);
      if (uVar8 == 0x800) {
        uVar9 = 300;
      }
      else if (uVar8 == 0x802) {
        uVar9 = 0;
        if (param_2 < 10) {
          iVar6 = 0;
          break;
        }
        pbVar10 = local_30 + 6;
        do {
          bVar1 = *pbVar10;
          pbVar10 = pbVar10 + 1;
          uVar9 = uVar9 << 8 | (uint)bVar1;
          lVar13 = lVar13 + -1;
        } while (lVar13 != 0);
        iVar6 = 0;
        if (((uVar9 == 0x50) || (uVar9 == 0x53)) || (iVar6 = 0, uVar9 - 0x142 < 2)) break;
        uVar9 = 18000;
      }
      else {
        iVar6 = 0;
        if (((uVar8 != 0x801) || (bVar3)) || (uVar8 = 0, param_2 < 10)) break;
        pbVar10 = local_30 + 6;
        do {
          bVar1 = *pbVar10;
          pbVar10 = pbVar10 + 1;
          uVar8 = uVar8 << 8 | (uint)bVar1;
          lVar13 = lVar13 + -1;
        } while (lVar13 != 0);
        if (((uVar8 == 0x50) || (uVar8 == 0x53)) ||
           ((uVar8 - 0x142 < 2 ||
            ((DAT_180035ad0 != 1 || (iVar7 = TpmApipSelfTest(param_1), iVar7 < 0)))))) break;
        bVar3 = true;
      }
      uVar11 = uVar11 + 1;
      iVar6 = 0;
    } while (uVar11 < uVar9);
    if (bVar4) {
      TpmApiCallbackFree(param_1,_Size,local_30);
    }
  }
  return iVar6;
}

