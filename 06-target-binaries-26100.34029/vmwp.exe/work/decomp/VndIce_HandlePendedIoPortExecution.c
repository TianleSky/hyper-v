////////// HandlePendedIoPortExecution  full-scope: VndIce @ 14000bbb0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: void __cdecl VndIce::HandlePendedIoPortExecution(unsigned int,struct
   _VID_MSG_DATA_EXECUTE_IO_INSTRUCTION * __ptr64,struct _VID_MSG_RETURN_DATA * __ptr64) __ptr64 */

void __thiscall
VndIce::HandlePendedIoPortExecution
          (VndIce *this,uint param_1,_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION *param_2,
          _VID_MSG_RETURN_DATA *param_3)

{
  _VID_MSG_DATA_EXECUTE_IO_INSTRUCTION _Var1;
  undefined2 uVar2;
  longlong lVar3;
  IIoPortHandlerContext *pIVar4;
  long lVar5;
  uint uVar6;
  undefined8 uVar7;
  EMU_IO_PORT_HANDLER_FLAGS EVar8;
  uint uVar9;
  IIoPortHandlerContext *local_res8;
  
  uVar9 = 0;
  if (param_2[5] != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) {
    uVar9 = *(uint *)(param_2 + 0x10);
  }
  _Var1 = param_2[4];
  EVar8 = (param_2[5] != (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) + 1;
  if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x1) {
    EVar8 = EVar8 | 4;
    uVar9 = uVar9 & 0xff;
  }
  else if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x2) {
    EVar8 = EVar8 | 8;
    uVar9 = uVar9 & 0xffff;
  }
  else if (_Var1 == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x4) {
    EVar8 = EVar8 | 0x10;
  }
  local_res8 = (IIoPortHandlerContext *)0x0;
  lVar5 = VidNotificationDispatcher::TranslateIoPort
                    (*(VidNotificationDispatcher **)this,param_1,*(ushort *)(param_2 + 2),EVar8,0,
                     &local_res8);
  pIVar4 = local_res8;
  uVar6 = 0xffffffff;
  if ((-1 < lVar5) && (uVar6 = 0xffffffff, local_res8 != (IIoPortHandlerContext *)0x0)) {
    lVar3 = *(longlong *)local_res8;
    _Var1 = param_2[4];
    uVar2 = *(undefined2 *)(param_2 + 2);
    if (param_2[5] == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) {
      uVar7 = (**(code **)(lVar3 + 0x10))(local_res8);
      uVar6 = (**(code **)(lVar3 + 0x38))(pIVar4,uVar7,uVar2,_Var1);
    }
    else {
      uVar7 = (**(code **)(lVar3 + 0x10))(local_res8);
      (**(code **)(lVar3 + 0x40))(pIVar4,uVar7,uVar2,_Var1,uVar9);
      uVar6 = 0xffffffff;
    }
    (**(code **)(*(longlong *)pIVar4 + 8))(pIVar4);
  }
  if (param_2[5] == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x0) {
    if (param_2[4] == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x1) {
      uVar6 = uVar6 & 0xff;
    }
    else if (param_2[4] == (_VID_MSG_DATA_EXECUTE_IO_INSTRUCTION)0x2) {
      uVar6 = uVar6 & 0xffff;
    }
    *(uint *)(param_3 + 8) = uVar6;
  }
  return;
}

