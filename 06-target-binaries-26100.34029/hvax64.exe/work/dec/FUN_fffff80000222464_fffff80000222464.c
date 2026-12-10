
/* WARNING: Removing unreachable block (ram,0xfffff800002226b8) */

void FUN_fffff80000222464
               (longlong param_1,longlong param_2,uint param_3,uint param_4,undefined8 param_5,
               undefined8 param_6,ulonglong *param_7)

{
  ulonglong *puVar1;
  uint uVar2;
  undefined1 auStack_78 [32];
  ulonglong *local_58;
  ulonglong local_48;
  undefined8 uStack_40;
  ulonglong local_38;
  
  local_38 = DAT_fffff800000235e0 ^ (ulonglong)auStack_78;
  local_48 = 0;
  uStack_40 = 0;
  if (param_3 < 0x80000000) {
    if (0x3fffffff < param_3) {
      FUN_fffff800002bc420(0,param_3,0x80000000,param_7);
      goto LAB_fffff800002224b6;
    }
    uVar2 = *(uint *)(param_1 + 0x48ec);
  }
  else {
    uVar2 = *(uint *)(param_1 + 0x48f0);
  }
  if (param_3 <= uVar2) {
    if (param_3 == 0) {
LAB_fffff8000022261a:
      FUN_fffff80000332b54(param_1 + 0x48e8,param_3,param_4,&local_48);
    }
    else if (param_3 == 1) {
      FUN_fffff800002227ec(param_1,param_2,&local_48);
    }
    else {
      if ((param_3 == 2) || (param_3 == 3)) goto LAB_fffff8000022261a;
      if (param_3 == 4) {
        FUN_fffff800002bdd8c(param_1,param_4,&local_48);
      }
      else {
        if (param_3 == 5) goto LAB_fffff8000022261a;
        if (param_3 == 6) {
          FUN_fffff800002bdf5c(param_1,&local_48);
        }
        else if (param_3 == 7) {
          FUN_fffff80000332b54(param_1 + 0x48e8,7,param_4,&local_48);
          if (param_4 == 0) {
            local_48 = local_48 & 0xfdffffffffffffff;
          }
        }
        else {
          if ((param_3 == 9) || (param_3 == 10)) goto LAB_fffff8000022261a;
          if (param_3 == 0xb) {
            FUN_fffff800002be0b4(param_1,param_2,param_4,&local_48);
          }
          else if (param_3 == 0xd) {
            local_58 = &local_48;
            FUN_fffff800002bddf0(param_1,param_4,param_5,param_6);
          }
          else if (param_3 != 0x10) {
            if (param_3 == 0x12) {
              FUN_fffff800002bdfe8(param_1,param_4,&local_48);
            }
            else if (param_3 != 0x14) {
              if (param_3 == 0x15) goto LAB_fffff8000022261a;
              if (param_3 == 0x1a) {
                FUN_fffff800002be114(param_1,param_4,&local_48);
              }
              else {
                if (((param_3 == 0x1c) || (param_3 == 0x1d)) || (param_3 == 0x1e))
                goto LAB_fffff8000022261a;
                if (param_3 == 0x1f) {
                  FUN_fffff80000332b54(param_1 + 0x48e8,0x1f,param_4,&local_48);
                  if (((*(char *)(param_1 + 0x612c) != '\0') && (param_2 != 0)) &&
                     (((*(byte *)(param_1 + 0x1a0) & 1) != 0 || (*(int *)(param_1 + 0x6448) != 0))))
                  {
                    uStack_40 = CONCAT44(*(undefined4 *)(param_2 + 0x750),(undefined4)uStack_40);
                  }
                }
                else {
                  if (((param_3 == 0x20) || (param_3 == 0x80000000)) ||
                     ((param_3 == 0x80000001 ||
                      ((((param_3 == 0x80000002 || (param_3 == 0x80000003)) ||
                        (param_3 == 0x80000004)) ||
                       ((param_3 == 0x80000005 || (param_3 == 0x80000006))))))))
                  goto LAB_fffff8000022261a;
                  if (param_3 == 0x80000007) {
                    FUN_fffff800002be054(param_1,&local_48);
                  }
                  else {
                    if (((param_3 == 0x80000008) || (param_3 == 0x8000000a)) ||
                       ((param_3 == 0x80000019 ||
                        (((param_3 == 0x8000001a || (param_3 == 0x8000001b)) ||
                         (param_3 == 0x8000001c)))))) goto LAB_fffff8000022261a;
                    if (param_3 == 0x8000001d) {
                      FUN_fffff800002bdc50(param_1,param_4,&local_48);
                    }
                    else if (param_3 == 0x8000001e) {
                      FUN_fffff800002be16c(param_1,param_2,&local_48);
                    }
                    else {
                      if (param_3 != 0x80000026) goto LAB_fffff8000022261a;
                      if (((*(byte *)(param_1 + 0x1a0) & 1) != 0) &&
                         (param_4 < *(uint *)(param_1 + 0x6020))) {
                        puVar1 = (ulonglong *)cpuid(0x80000026);
                        local_48 = *puVar1;
                        uStack_40 = CONCAT44((int)puVar1[1],*(undefined4 *)((longlong)puVar1 + 0xc))
                        ;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  *param_7 = local_48;
  param_7[1] = uStack_40;
LAB_fffff800002224b6:
  FUN_fffff80000392900(local_38 ^ (ulonglong)auStack_78);
  return;
}

