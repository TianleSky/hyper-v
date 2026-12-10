////////// DispatchIoPortOperation  full-scope: EmulatorVp @ 1400145d4 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: enum EmulatorVp::EmuStatus __cdecl EmulatorVp::DispatchIoPortOperation(struct
   EmulatorVp::PARSED_INSTRUCTION * __ptr64 const,unsigned short,int,unsigned __int64 *
   __ptr64,struct IIoPortHandlerContext * __ptr64 * __ptr64 const) __ptr64 */

EmuStatus __thiscall
EmulatorVp::DispatchIoPortOperation
          (EmulatorVp *this,PARSED_INSTRUCTION *param_1,ushort param_2,int param_3,__uint64 *param_4
          ,IIoPortHandlerContext **param_5)

{
  PARSED_INSTRUCTION PVar1;
  longlong *plVar2;
  longlong lVar3;
  byte bVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  EmuStatus EVar8;
  undefined8 uVar9;
  EmulatorVp *pEVar10;
  byte bVar11;
  undefined8 *puVar12;
  IIoPortHandlerContext *pIVar13;
  ulonglong uVar14;
  undefined1 auStackY_a8 [32];
  ulonglong local_60;
  PARSED_INSTRUCTION *local_58;
  IIoPortHandlerContext **local_50;
  IIoPortHandlerContext *local_48;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStackY_a8;
  local_50 = param_5;
  local_60 = CONCAT44(local_60._4_4_,param_3);
  if (this[0x228] == (EmulatorVp)0x0) {
    EVar8 = 2;
  }
  else {
    PVar1 = param_1[0x18];
    EVar8 = 1;
    if (*(int *)(this + 0x24c) == 0) {
      local_48 = (IIoPortHandlerContext *)0x0;
      bVar11 = (param_3 != 0) + 1;
      if (PVar1 == (PARSED_INSTRUCTION)0x1) {
        bVar11 = bVar11 | 4;
      }
      else if (PVar1 == (PARSED_INSTRUCTION)0x2) {
        bVar11 = bVar11 | 8;
      }
      else if (PVar1 == (PARSED_INSTRUCTION)0x4) {
        bVar11 = bVar11 | 0x10;
      }
      local_58 = param_1;
      if ((((*param_5 == (IIoPortHandlerContext *)0x0) ||
           (bVar4 = (**(code **)(*(longlong *)*param_5 + 0x20))(), (bVar4 & bVar11) != bVar11)) ||
          (uVar5 = (**(code **)(*(longlong *)*param_5 + 0x28))(), param_2 < uVar5)) ||
         (uVar5 = (**(code **)(*(longlong *)*param_5 + 0x30))(), uVar5 < param_2)) {
        uVar14 = (ulonglong)(param_2 & 0x3f);
        for (puVar12 = *(undefined8 **)(this + uVar14 * 8 + 0xe70); puVar12 != (undefined8 *)0x0;
            puVar12 = (undefined8 *)puVar12[1]) {
          plVar2 = (longlong *)*puVar12;
          bVar4 = (**(code **)(*plVar2 + 0x20))(plVar2);
          if ((((bVar4 & bVar11) == bVar11) &&
              (uVar5 = (**(code **)(*plVar2 + 0x28))(plVar2), uVar5 <= param_2)) &&
             (uVar5 = (**(code **)(*plVar2 + 0x30))(plVar2), param_2 <= uVar5)) {
            pIVar13 = (IIoPortHandlerContext *)*puVar12;
            param_5 = local_50;
            goto LAB_140014774;
          }
        }
        if (*(int *)(this + 0x1470) == 0x40) {
          return 1;
        }
        iVar6 = (**(code **)(**(longlong **)this + 0x18))
                          (*(longlong **)this,*(undefined4 *)(this + 8),param_2,bVar11);
        if (iVar6 < 0) {
          return 2;
        }
        pIVar13 = local_48;
        param_5 = local_50;
        if (local_48 != (IIoPortHandlerContext *)0x0) {
          pEVar10 = this + ((ulonglong)*(uint *)(this + 0x1470) + 0x107) * 0x10;
          *(uint *)(this + 0x1470) = *(uint *)(this + 0x1470) + 1;
          *(IIoPortHandlerContext **)pEVar10 = local_48;
          *(undefined8 *)(pEVar10 + 8) = *(undefined8 *)(this + uVar14 * 8 + 0xe70);
          *(EmulatorVp **)(this + uVar14 * 8 + 0xe70) = pEVar10;
        }
      }
      else {
        pIVar13 = *param_5;
      }
LAB_140014774:
      *param_5 = pIVar13;
      if (pIVar13 == (IIoPortHandlerContext *)0x0) {
        if ((int)local_60 == 0) {
          local_60 = 0xffffffff;
          ExecuteMovOp(this,local_58,1,&local_60,param_4);
        }
      }
      else {
        if ((int)local_60 == 0) {
          lVar3 = *(longlong *)pIVar13;
          PVar1 = local_58[0x18];
          uVar9 = (**(code **)(lVar3 + 0x10))(pIVar13);
          uVar7 = (**(code **)(lVar3 + 0x38))(pIVar13,uVar9,param_2,PVar1);
          PVar1 = local_58[0x18];
          if (PVar1 == (PARSED_INSTRUCTION)0x1) {
            *(char *)param_4 = (char)uVar7;
          }
          else if (PVar1 == (PARSED_INSTRUCTION)0x2) {
            *(short *)param_4 = (short)uVar7;
          }
          else if ((PVar1 == (PARSED_INSTRUCTION)0x4) || (PVar1 == (PARSED_INSTRUCTION)0x8)) {
            *param_4 = (ulonglong)uVar7;
          }
        }
        else {
          PVar1 = local_58[0x18];
          local_60 = 0;
          if (PVar1 == (PARSED_INSTRUCTION)0x1) {
            local_60 = (ulonglong)(byte)*param_4;
          }
          else if (PVar1 == (PARSED_INSTRUCTION)0x2) {
            local_60 = (ulonglong)(ushort)*param_4;
          }
          lVar3 = *(longlong *)pIVar13;
          uVar9 = (**(code **)(lVar3 + 0x10))(pIVar13);
          (**(code **)(lVar3 + 0x40))(pIVar13,uVar9,param_2,PVar1);
        }
        if ((*(int *)(this + 0x250) == 0) &&
           (iVar6 = (**(code **)(*(longlong *)pIVar13 + 0x18))(pIVar13), iVar6 != 0)) {
          this[0x260] = (EmulatorVp)0x1;
        }
      }
      EVar8 = 0;
    }
  }
  return EVar8;
}

