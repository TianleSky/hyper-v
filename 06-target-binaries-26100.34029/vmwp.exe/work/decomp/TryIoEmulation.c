////////// TryIoEmulation  full-scope: EmulatorVp @ 14000bd00 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: int __cdecl EmulatorVp::TryIoEmulation(unsigned int,struct
   _VID_MSG_DATA_EXECUTE_IO_INSTRUCTION * __ptr64,struct _HV_VP_REGISTER_PAGE * __ptr64) __ptr64 */

int __thiscall
EmulatorVp::TryIoEmulation
          (EmulatorVp *this,uint param_1,_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION *param_2,
          _HV_VP_REGISTER_PAGE *param_3)

{
  _VID_MSG_DATA_EXECUTE_IO_INSTRUCTION _Var1;
  ushort uVar2;
  longlong *plVar3;
  byte bVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined8 uVar9;
  longlong lVar10;
  undefined8 *puVar11;
  EmulatorVp *pEVar12;
  byte bVar13;
  undefined1 auStackY_1c8 [32];
  undefined8 *local_160;
  ulonglong local_158;
  longlong local_150;
  PARSED_INSTRUCTION local_148 [8];
  undefined1 local_140;
  _VID_MSG_DATA_EXECUTE_IO_INSTRUCTION local_130;
  undefined8 local_128;
  uint local_11c;
  undefined1 local_f0;
  undefined8 local_e8;
  longlong *local_78;
  longlong *local_70;
  ulonglong local_68;
  undefined8 local_60;
  undefined8 *local_58;
  undefined8 local_50;
  undefined4 local_48;
  undefined4 local_44;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStackY_1c8;
  local_150 = 0x40;
  iVar8 = 0;
  if (((byte)*param_2 & 0x40) != 0) {
    *(undefined4 *)(this + 0x230) = 2;
    *(wchar_t **)(this + 0x238) = L"Fault/interrupt caused intercept (vector table in mmio space?)";
    *(undefined4 *)(this + 0x240) = 0;
    this[0x244] = (EmulatorVp)0x1;
    return 0;
  }
  *(undefined8 *)(this + 0x230) = 0;
  *(undefined8 *)(this + 0x238) = 0;
  *(undefined8 *)(this + 0x240) = 0;
  uVar2 = *(ushort *)param_2;
  *(uint *)(this + 8) = param_1;
  this[0x248] = (EmulatorVp)((byte)(uVar2 >> 7) & 0xf);
  LOCK();
  *(undefined4 *)(this + 0x24c) = 0;
  UNLOCK();
  this[0x260] = (EmulatorVp)0x0;
  _Var1 = param_2[4];
  uVar2 = *(ushort *)(param_2 + 2);
  if (*(int *)(this + 0x24c) == 0) {
    local_78 = (longlong *)0x0;
    bVar13 = (param_2[5] != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) + 1;
    if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x1) {
      bVar13 = bVar13 | 4;
    }
    else if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x2) {
      bVar13 = bVar13 | 8;
    }
    else if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x4) {
      bVar13 = bVar13 | 0x10;
    }
    local_158 = (ulonglong)(uVar2 & 0x3f);
    for (local_160 = *(undefined8 **)(this + local_158 * 8 + 0xe70); local_160 != (undefined8 *)0x0;
        local_160 = (undefined8 *)local_160[1]) {
      plVar3 = (longlong *)*local_160;
      bVar4 = (**(code **)(*plVar3 + 0x20))(plVar3);
      if ((((bVar4 & bVar13) == bVar13) &&
          (uVar5 = (**(code **)(*plVar3 + 0x28))(plVar3), uVar5 <= uVar2)) &&
         (uVar5 = (**(code **)(*plVar3 + 0x30))(plVar3), uVar2 <= uVar5)) goto LAB_14000bed6;
    }
    if (((*(int *)(this + 0x1470) != 0x40) &&
        (iVar6 = (**(code **)(**(longlong **)this + 0x18))(), -1 < iVar6)) &&
       (local_78 != (longlong *)0x0)) {
      pEVar12 = this + ((ulonglong)*(uint *)(this + 0x1470) + 0x107) * 0x10;
      *(uint *)(this + 0x1470) = *(uint *)(this + 0x1470) + 1;
      *(longlong **)pEVar12 = local_78;
      *(undefined8 *)(pEVar12 + 8) = *(undefined8 *)(this + local_158 * 8 + 0xe70);
      *(EmulatorVp **)(this + local_158 * 8 + 0xe70) = pEVar12;
    }
  }
LAB_14000bed6:
  if (param_2[6] != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) {
    iVar8 = ActuallyAttemptEmulation
                      (this,param_1,(uchar *)(param_2 + 8),(uchar)param_2[0x18],'\0','\0','\0','\0',
                       0,0,param_3);
    goto LAB_14000c1c1;
  }
  memset(local_148,0,200);
  this[0x228] = (EmulatorVp)0x1;
  *(undefined4 *)(this + 0x250) = 0;
  local_128 = *(undefined8 *)(param_2 + 0x18);
  _Var1 = param_2[5];
  local_130 = param_2[4];
  local_f0 = _Var1 != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0;
  uVar2 = *(ushort *)(param_2 + 2);
  local_11c = (uint)(byte)param_2[8];
  local_58 = *(undefined8 **)(param_2 + 0x10);
  local_68 = 0;
  local_60 = 0;
  local_50 = 0;
  local_48 = 0x20010;
  local_44 = 0x20000;
  local_e8 = 0;
  local_140 = 0;
  if (*(int *)(this + 0x24c) == 0) {
    local_70 = (longlong *)0x0;
    bVar13 = (_Var1 != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) + 1;
    if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x1) {
      bVar13 = bVar13 | 4;
    }
    else if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x2) {
      bVar13 = bVar13 | 8;
    }
    else if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x4) {
      bVar13 = bVar13 | 0x10;
    }
    local_158 = (ulonglong)(uVar2 & 0x3f);
    for (puVar11 = *(undefined8 **)(this + local_158 * 8 + 0xe70); puVar11 != (undefined8 *)0x0;
        puVar11 = (undefined8 *)puVar11[1]) {
      local_78 = (longlong *)*puVar11;
      bVar4 = (**(code **)(*local_78 + 0x20))();
      if ((((bVar4 & bVar13) == bVar13) &&
          (uVar5 = (**(code **)(*local_78 + 0x28))(), uVar5 <= uVar2)) &&
         (uVar5 = (**(code **)(*local_78 + 0x30))(), uVar2 <= uVar5)) {
        local_70 = (longlong *)*puVar11;
        goto LAB_14000c0a4;
      }
    }
    if (*(int *)(this + 0x1470) == 0x40) goto LAB_14000c137;
    iVar6 = (**(code **)(**(longlong **)this + 0x18))(*(longlong **)this,*(undefined4 *)(this + 8));
    if (iVar6 < 0) {
      iVar6 = 2;
      goto LAB_14000c13c;
    }
    if (local_70 == (longlong *)0x0) {
LAB_14000c379:
      if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) {
        local_160 = (undefined8 *)0xffffffff;
        ExecuteMovOp(this,local_148,1,&local_160,&local_58);
      }
    }
    else {
      pEVar12 = this + ((ulonglong)*(uint *)(this + 0x1470) + 0x107) * 0x10;
      *(uint *)(this + 0x1470) = *(uint *)(this + 0x1470) + 1;
      *(longlong **)pEVar12 = local_70;
      *(undefined8 *)(pEVar12 + 8) = *(undefined8 *)(this + local_158 * 8 + 0xe70);
      *(EmulatorVp **)(this + local_158 * 8 + 0xe70) = pEVar12;
LAB_14000c0a4:
      plVar3 = local_70;
      if (local_70 == (longlong *)0x0) goto LAB_14000c379;
      if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) {
        lVar10 = *local_70;
        uVar9 = (**(code **)(lVar10 + 0x10))(local_70);
        uVar7 = (**(code **)(lVar10 + 0x38))(plVar3,uVar9);
        if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x1) {
          local_58 = (undefined8 *)CONCAT71(local_58._1_7_,(char)uVar7);
        }
        else if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x2) {
          local_58 = (undefined8 *)CONCAT62(local_58._2_6_,(short)uVar7);
        }
        else if ((local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x4) ||
                (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x8)) {
          local_58 = (undefined8 *)(ulonglong)uVar7;
        }
      }
      else {
        local_160 = (undefined8 *)0x0;
        if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x1) {
          local_160 = (undefined8 *)((ulonglong)local_58 & 0xff);
LAB_14000c24b:
          puVar11 = local_160;
        }
        else {
          if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x2) {
            local_160 = (undefined8 *)((ulonglong)local_58 & 0xffff);
            goto LAB_14000c24b;
          }
          if (local_130 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x4) {
            puVar11 = (undefined8 *)((ulonglong)local_58 & 0xffffffff);
          }
          else {
            puVar11 = local_58;
            if (local_130 != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x8) goto LAB_14000c24b;
          }
        }
        lVar10 = *local_70;
        local_160 = puVar11;
        uVar9 = (**(code **)(lVar10 + 0x10))(local_70);
        (**(code **)(lVar10 + 0x40))(plVar3,uVar9);
      }
      if ((*(int *)(this + 0x250) == 0) &&
         (iVar6 = (**(code **)(*plVar3 + 0x18))(plVar3), iVar6 != 0)) {
        this[0x260] = (EmulatorVp)0x1;
      }
    }
LAB_14000c144:
    local_68 = (ulonglong)(byte)param_2[8] + *(longlong *)(param_2 + 0x18);
    if ((((byte)*param_2 & 0x10) == 0) || ((*(ushort *)(param_2 + 0x2e) & 0x2000) == 0)) {
      local_68 = local_68 & 0xffffffff;
    }
    if (param_3 == (_HV_VP_REGISTER_PAGE *)0x0) {
      iVar6 = (**(code **)(**(longlong **)this + 0x40))(*(longlong **)this,param_1);
      if (iVar6 == 0) goto LAB_14000c1ab;
    }
    else {
      if (local_68 != *(ulonglong *)(param_3 + 0x88)) {
        *(uint *)(param_3 + 4) = *(uint *)(param_3 + 4) | 2;
        *(ulonglong *)(param_3 + 0x88) = local_68;
      }
      if (local_58 != *(undefined8 **)(param_3 + 8)) {
        *(uint *)(param_3 + 4) = *(uint *)(param_3 + 4) | 1;
        *(undefined8 **)(param_3 + 8) = local_58;
      }
    }
    iVar8 = 1;
  }
  else {
LAB_14000c137:
    iVar6 = 1;
LAB_14000c13c:
    if (iVar6 == 0) goto LAB_14000c144;
  }
LAB_14000c1ab:
  if ((*(int *)(this + 0x1480) != 1) && (this[0x260] != (EmulatorVp)0x0)) {
    ActuallyAttemptEmulation(this,param_1,(uchar *)0x0,'\0','\x01','\x01','\0','\0',0,0,param_3);
  }
LAB_14000c1c1:
  pEVar12 = this + 0xe70;
  lVar10 = 0x40;
  do {
    for (puVar11 = *(undefined8 **)pEVar12; puVar11 != (undefined8 *)0x0;
        puVar11 = (undefined8 *)puVar11[1]) {
      (**(code **)(*(longlong *)*puVar11 + 8))();
      lVar10 = local_150;
    }
    *(undefined8 *)pEVar12 = 0;
    pEVar12 = pEVar12 + 8;
    lVar10 = lVar10 + -1;
    local_150 = lVar10;
  } while (lVar10 != 0);
  *(undefined4 *)(this + 0x1470) = 0;
  return iVar8;
}

