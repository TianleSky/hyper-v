////////// HandleExecutionRequest  full-scope: VndIce @ 14000c470 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: void __cdecl VndIce::HandleExecutionRequest(struct _VID_MSG_DATA * __ptr64 const,struct
   _VID_MSG_RETURN_DATA * __ptr64) __ptr64 */

void __thiscall
VndIce::HandleExecutionRequest(VndIce *this,_VID_MSG_DATA *param_1,_VID_MSG_RETURN_DATA *param_2)

{
  _VID_MSG_DATA_EXECUTE_INSTRUCTION *p_Var1;
  EmulatorVp *pEVar2;
  _VID_MSG_DATA _Var3;
  ushort uVar4;
  longlong *plVar5;
  byte bVar6;
  ushort uVar7;
  uint uVar8;
  int iVar9;
  undefined8 uVar10;
  longlong lVar11;
  ulonglong uVar12;
  VmSharableObject *this_00;
  EmulatorVp *pEVar13;
  byte bVar14;
  undefined8 *puVar15;
  _HV_VP_REGISTER_PAGE *p_Var16;
  uint uVar17;
  VndIce *pVVar18;
  uchar uVar19;
  int iVar20;
  bool bVar21;
  undefined1 auStackY_208 [32];
  ulonglong local_1a0;
  int local_198;
  longlong *local_190;
  uint local_188;
  _HV_VP_REGISTER_PAGE *local_180;
  ulonglong local_178;
  undefined8 local_170;
  wchar_t *pwStack_168;
  undefined8 local_160;
  longlong *local_158;
  longlong local_150;
  PARSED_INSTRUCTION local_148 [8];
  undefined1 local_140;
  _VID_MSG_DATA local_130;
  undefined8 local_128;
  uint local_11c;
  undefined1 local_f0;
  undefined8 local_e8;
  longlong *local_78;
  longlong local_70;
  ulonglong local_68;
  undefined8 local_60;
  ulonglong local_58;
  undefined8 local_50;
  undefined4 local_48;
  undefined4 local_44;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStackY_208;
  local_198 = *(int *)param_1;
  local_160 = 0;
  uVar17 = *(uint *)(param_1 + 0x10);
  uVar12 = (ulonglong)uVar17;
  p_Var1 = (_VID_MSG_DATA_EXECUTE_INSTRUCTION *)(param_1 + 0x20);
  local_170 = 0;
  pwStack_168 = (wchar_t *)0x0;
  local_188 = uVar17;
  if (this[0x1512] == (VndIce)0x0) {
    if (local_198 == 0x1000010) {
LAB_14000c5c2:
      if (param_1[0x27] != (_VID_MSG_DATA)0x0) {
        HandlePendedIoPortExecution
                  (this,uVar17,(_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION *)p_Var1,param_2);
        return;
      }
    }
    if ((local_198 == 0x1000005) && (this[0x1512] != (VndIce)0x0)) {
LAB_14000cd16:
      this_00 = *(VmSharableObject **)(param_1 + 8);
      bVar21 = false;
      if (this_00 == (VmSharableObject *)0x0) {
        this_00 = (VmSharableObject *)
                  VidNotificationDispatcher::FindMmioHandler
                            (*(VidNotificationDispatcher **)this,
                             *(ulonglong *)(param_1 + 0x28) >> 0xc);
        if (this_00 == (VmSharableObject *)0x0) {
          if (param_1[0x23] != (_VID_MSG_DATA)0x0) {
            return;
          }
          memset(param_2 + 8,0xff,0x40);
          return;
        }
        bVar21 = true;
      }
      if (param_1[0x23] == (_VID_MSG_DATA)0x0) {
        memset(param_2 + 8,0,0x40);
        VND_HANDLER_CONTEXT::NotifyMmioRead
                  ((VND_HANDLER_CONTEXT *)(this_00 + 0x60),*(void **)(this_00 + 0x78),
                   *(__uint64 *)(param_1 + 0x28),(ulonglong)(byte)param_1[0x22],param_2 + 8);
      }
      else {
        VND_HANDLER_CONTEXT::NotifyMmioWrite
                  ((VND_HANDLER_CONTEXT *)(this_00 + 0x60),*(void **)(this_00 + 0x78),
                   *(__uint64 *)(param_1 + 0x28),(ulonglong)(byte)param_1[0x22],param_1 + 0x30);
      }
      if (!bVar21) {
        return;
      }
      Vml::VmSharableObject::DecrementUserCount(this_00);
      return;
    }
    iVar20 = 1;
    LOCK();
    bVar21 = *(int *)(this + 0x14e0) == 0;
    if (bVar21) {
      *(int *)(this + 0x14e0) = 1;
    }
    UNLOCK();
    uVar19 = '\x01';
    if (bVar21) {
      iVar9 = 0;
      if (this[0x1511] == (VndIce)0x0) {
        CheckFullEmulationEnabledRegistryValue(this);
        this[0x1511] = (VndIce)0x1;
      }
      pEVar2 = (EmulatorVp *)(this + 0x10);
      p_Var16 = *(_HV_VP_REGISTER_PAGE **)(*(longlong *)(this + 0x14f0) + uVar12 * 8);
      local_180 = p_Var16;
      if (local_198 == 0x1000010) {
        local_150 = 0x40;
        if (((byte)*p_Var1 & 0x40) == 0) {
          *(undefined8 *)(this + 0x240) = 0;
          *(undefined8 *)(this + 0x248) = 0;
          *(undefined8 *)(this + 0x250) = 0;
          uVar4 = *(ushort *)p_Var1;
          *(uint *)(this + 0x18) = uVar17;
          this[600] = (VndIce)((byte)(uVar4 >> 7) & 0xf);
          LOCK();
          *(undefined4 *)(this + 0x25c) = 0;
          UNLOCK();
          this[0x270] = (VndIce)0x0;
          uVar4 = *(ushort *)(param_1 + 0x22);
          _Var3 = param_1[0x24];
          if (*(int *)(this + 0x25c) == 0) {
            local_70 = 0;
            bVar14 = (param_1[0x25] != (_VID_MSG_DATA)0x0) + 1;
            if (_Var3 == (_VID_MSG_DATA)0x1) {
              bVar14 = bVar14 | 4;
            }
            else if (_Var3 == (_VID_MSG_DATA)0x2) {
              bVar14 = bVar14 | 8;
            }
            else if (_Var3 == (_VID_MSG_DATA)0x4) {
              bVar14 = bVar14 | 0x10;
            }
            local_178 = (ulonglong)(uVar4 & 0x3f);
            for (local_190 = *(longlong **)(this + local_178 * 8 + 0xe80);
                local_190 != (longlong *)0x0; local_190 = (longlong *)local_190[1]) {
              local_158 = (longlong *)*local_190;
              bVar6 = (**(code **)(*local_158 + 0x20))();
              if ((((bVar6 & bVar14) == bVar14) &&
                  (uVar7 = (**(code **)(*local_158 + 0x28))(), uVar7 <= uVar4)) &&
                 (uVar7 = (**(code **)(*local_158 + 0x30))(), uVar4 <= uVar7)) goto LAB_14000c6e7;
            }
            if (((*(int *)(this + 0x1480) != 0x40) &&
                (iVar9 = (**(code **)(**(longlong **)pEVar2 + 0x18))(), -1 < iVar9)) &&
               (local_70 != 0)) {
              pEVar13 = pEVar2 + ((ulonglong)*(uint *)(this + 0x1480) + 0x107) * 0x10;
              *(uint *)(this + 0x1480) = *(uint *)(this + 0x1480) + 1;
              *(longlong *)pEVar13 = local_70;
              *(undefined8 *)(pEVar13 + 8) = *(undefined8 *)(this + local_178 * 8 + 0xe80);
              *(EmulatorVp **)(this + local_178 * 8 + 0xe80) = pEVar13;
            }
          }
LAB_14000c6e7:
          if (param_1[0x26] == (_VID_MSG_DATA)0x0) {
            memset(local_148,0,200);
            this[0x238] = (VndIce)0x1;
            *(undefined4 *)(this + 0x260) = 0;
            local_128 = *(undefined8 *)(param_1 + 0x38);
            _Var3 = param_1[0x25];
            local_130 = param_1[0x24];
            local_f0 = _Var3 != (_VID_MSG_DATA)0x0;
            uVar4 = *(ushort *)(param_1 + 0x22);
            local_11c = (uint)(byte)param_1[0x28];
            local_58 = *(ulonglong *)(param_1 + 0x30);
            local_68 = 0;
            local_60 = 0;
            local_50 = 0;
            local_48 = 0x20010;
            local_44 = 0x20000;
            local_e8 = 0;
            local_140 = 0;
            if (*(int *)(this + 0x25c) == 0) {
              local_78 = (longlong *)0x0;
              bVar14 = (_Var3 != (_VID_MSG_DATA)0x0) + 1;
              if (local_130 == (_VID_MSG_DATA)0x1) {
                bVar14 = bVar14 | 4;
              }
              else if (local_130 == (_VID_MSG_DATA)0x2) {
                bVar14 = bVar14 | 8;
              }
              else if (local_130 == (_VID_MSG_DATA)0x4) {
                bVar14 = bVar14 | 0x10;
              }
              local_178 = (ulonglong)(uVar4 & 0x3f);
              for (puVar15 = *(undefined8 **)(this + local_178 * 8 + 0xe80);
                  puVar15 != (undefined8 *)0x0; puVar15 = (undefined8 *)puVar15[1]) {
                local_190 = (longlong *)*puVar15;
                bVar6 = (**(code **)(*local_190 + 0x20))();
                if ((((bVar6 & bVar14) == bVar14) &&
                    (uVar7 = (**(code **)(*local_190 + 0x28))(), uVar7 <= uVar4)) &&
                   (uVar7 = (**(code **)(*local_190 + 0x30))(), uVar4 <= uVar7)) {
                  local_78 = (longlong *)*puVar15;
                  goto LAB_14000c8c9;
                }
              }
              p_Var16 = local_180;
              if (*(int *)(this + 0x1480) == 0x40) goto LAB_14000c99a;
              iVar20 = (**(code **)(**(longlong **)pEVar2 + 0x18))
                                 (*(longlong **)pEVar2,*(undefined4 *)(this + 0x18));
              if (iVar20 < 0) {
                iVar20 = 2;
                p_Var16 = local_180;
                goto LAB_14000c99a;
              }
              if (local_78 == (longlong *)0x0) {
LAB_14000cc3d:
                if (_Var3 == (_VID_MSG_DATA)0x0) {
                  local_1a0 = 0xffffffff;
                  EmulatorVp::ExecuteMovOp(pEVar2,local_148,1,&local_1a0,&local_58);
                }
              }
              else {
                pEVar13 = pEVar2 + ((ulonglong)*(uint *)(this + 0x1480) + 0x107) * 0x10;
                *(uint *)(this + 0x1480) = *(uint *)(this + 0x1480) + 1;
                *(longlong **)pEVar13 = local_78;
                *(undefined8 *)(pEVar13 + 8) = *(undefined8 *)(this + local_178 * 8 + 0xe80);
                *(EmulatorVp **)(this + local_178 * 8 + 0xe80) = pEVar13;
LAB_14000c8c9:
                plVar5 = local_78;
                if (local_78 == (longlong *)0x0) goto LAB_14000cc3d;
                if (_Var3 == (_VID_MSG_DATA)0x0) {
                  lVar11 = *local_78;
                  uVar10 = (**(code **)(lVar11 + 0x10))(local_78);
                  uVar8 = (**(code **)(lVar11 + 0x38))(plVar5,uVar10);
                  local_1a0 = (ulonglong)uVar8;
                  if (local_130 == (_VID_MSG_DATA)0x1) {
                    local_58 = CONCAT71(local_58._1_7_,(char)uVar8);
                  }
                  else if (local_130 == (_VID_MSG_DATA)0x2) {
                    local_58 = CONCAT62(local_58._2_6_,(short)uVar8);
                  }
                  else if ((local_130 == (_VID_MSG_DATA)0x4) || (local_130 == (_VID_MSG_DATA)0x8)) {
                    local_58 = local_1a0;
                  }
                }
                else {
                  local_1a0 = 0;
                  if (local_130 == (_VID_MSG_DATA)0x1) {
                    local_1a0 = local_58 & 0xff;
                  }
                  else if (local_130 == (_VID_MSG_DATA)0x2) {
                    local_1a0 = local_58 & 0xffff;
                  }
                  else {
                    if (local_130 == (_VID_MSG_DATA)0x4) {
                      uVar12 = local_58 & 0xffffffff;
                    }
                    else {
                      if (local_130 != (_VID_MSG_DATA)0x8) goto LAB_14000cb0c;
                      local_1a0 = local_58;
                      uVar12 = local_58;
                    }
                    local_1a0 = CONCAT44(local_1a0._4_4_,(int)uVar12);
                  }
LAB_14000cb0c:
                  lVar11 = *local_78;
                  uVar10 = (**(code **)(lVar11 + 0x10))(local_78);
                  (**(code **)(lVar11 + 0x40))(plVar5,uVar10);
                }
                if ((*(int *)(this + 0x260) == 0) &&
                   (iVar20 = (**(code **)(*plVar5 + 0x18))(plVar5), iVar20 != 0)) {
                  this[0x270] = (VndIce)0x1;
                }
              }
LAB_14000c9a2:
              p_Var16 = local_180;
              iVar9 = 0;
              local_68 = (ulonglong)(byte)param_1[0x28] + *(longlong *)(param_1 + 0x38);
              if ((((byte)*p_Var1 & 0x10) == 0) || ((*(ushort *)(param_1 + 0x4e) & 0x2000) == 0)) {
                local_68 = local_68 & 0xffffffff;
              }
              if (local_180 == (_HV_VP_REGISTER_PAGE *)0x0) {
                iVar20 = (**(code **)(**(longlong **)pEVar2 + 0x40))(*(longlong **)pEVar2,uVar17);
                if (iVar20 == 0) goto LAB_14000ca0f;
              }
              else {
                if (local_68 != *(ulonglong *)(local_180 + 0x88)) {
                  *(uint *)(local_180 + 4) = *(uint *)(local_180 + 4) | 2;
                  *(ulonglong *)(local_180 + 0x88) = local_68;
                }
                if (local_58 != *(ulonglong *)(local_180 + 8)) {
                  *(uint *)(local_180 + 4) = *(uint *)(local_180 + 4) | 1;
                  *(ulonglong *)(local_180 + 8) = local_58;
                }
              }
              iVar9 = 1;
            }
            else {
LAB_14000c99a:
              iVar9 = 0;
              if (iVar20 == 0) goto LAB_14000c9a2;
            }
LAB_14000ca0f:
            if ((*(int *)(this + 0x1490) != 1) && (this[0x270] != (VndIce)0x0)) {
              EmulatorVp::ActuallyAttemptEmulation
                        (pEVar2,uVar17,(uchar *)0x0,'\0','\x01','\x01','\0','\0',0,0,p_Var16);
            }
          }
          else {
            iVar9 = EmulatorVp::ActuallyAttemptEmulation
                              (pEVar2,uVar17,(uchar *)(param_1 + 0x28),(uchar)param_1[0x38],'\0',
                               '\0','\0','\0',0,0,p_Var16);
          }
          pVVar18 = this + 0xe80;
          lVar11 = 0x40;
          do {
            for (puVar15 = *(undefined8 **)pVVar18; puVar15 != (undefined8 *)0x0;
                puVar15 = (undefined8 *)puVar15[1]) {
              (**(code **)(*(longlong *)*puVar15 + 8))();
              lVar11 = local_150;
            }
            *(undefined8 *)pVVar18 = 0;
            pVVar18 = pVVar18 + 8;
            lVar11 = lVar11 + -1;
            local_150 = lVar11;
          } while (lVar11 != 0);
          *(undefined4 *)(this + 0x1480) = 0;
          uVar12 = (ulonglong)local_188;
          local_150 = 0;
        }
        else {
          *(undefined4 *)(this + 0x240) = 2;
          *(wchar_t **)(this + 0x248) =
               L"Fault/interrupt caused intercept (vector table in mmio space?)";
          *(undefined4 *)(this + 0x250) = 0;
          this[0x254] = (VndIce)0x1;
        }
      }
      else {
        *(undefined8 *)(this + 0x240) = 0;
        *(undefined8 *)(this + 0x248) = 0;
        *(undefined8 *)(this + 0x250) = 0;
        this[600] = (VndIce)((byte)(*(ushort *)p_Var1 >> 7) & 0xf);
        iVar9 = EmulatorVp::ActuallyAttemptEmulation
                          (pEVar2,uVar17,(uchar *)(param_1 + 0x22),(uchar)param_1[0x32],
                           (uchar)param_1[0x33],'\0',(uchar)param_1[0x34],(uchar)param_1[0x35],
                           *(__uint64 *)(param_1 + 0x38),*(__uint64 *)(param_1 + 0x40),p_Var16);
      }
      LOCK();
      *(undefined4 *)(this + 0x14e0) = 0;
      UNLOCK();
      if (iVar9 != 0) {
        return;
      }
    }
    uVar17 = (uint)uVar12;
    if (*(uint *)(this + 0x1508) <= uVar17) {
      return;
    }
    pEVar2 = *(EmulatorVp **)(*(longlong *)(this + 0x14e8) + uVar12 * 8);
    p_Var16 = *(_HV_VP_REGISTER_PAGE **)(*(longlong *)(this + 0x14f0) + uVar12 * 8);
    if (local_198 == 0x1000010) {
      iVar20 = EmulatorVp::TryIoEmulation
                         (pEVar2,uVar17,(_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION *)p_Var1,p_Var16);
      if (iVar20 != 0) {
        return;
      }
      lVar11 = *(longlong *)(*(longlong *)(this + 0x14e8) + uVar12 * 8);
      local_170 = *(undefined8 *)(lVar11 + 0x230);
      pwStack_168 = *(wchar_t **)(lVar11 + 0x238);
      local_160 = *(undefined8 *)(lVar11 + 0x240);
      goto LAB_14000ceeb;
    }
    iVar20 = EmulatorVp::TryEmulation(pEVar2,uVar17,p_Var1,p_Var16);
    if (iVar20 != 0) {
      return;
    }
    lVar11 = *(longlong *)(*(longlong *)(this + 0x14e8) + uVar12 * 8);
    local_170 = *(undefined8 *)(lVar11 + 0x230);
    pwStack_168 = *(wchar_t **)(lVar11 + 0x238);
    local_160 = *(undefined8 *)(lVar11 + 0x240);
  }
  else {
    if (local_198 == 0x1000010) goto LAB_14000c5c2;
    if (local_198 == 0x1000005) goto LAB_14000cd16;
    pwStack_168 = L"VM is isolated";
    local_160 = 0x100000000;
    this[0x1510] = (VndIce)0x0;
  }
  uVar19 = '\0';
LAB_14000ceeb:
  DealWithEmulationFailure
            (this,uVar17,uVar19,p_Var1,(_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION *)p_Var1,
             (EMULATOR_FAILURE *)&local_170);
  return;
}

