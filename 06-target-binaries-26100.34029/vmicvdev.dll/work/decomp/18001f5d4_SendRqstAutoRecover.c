
/* public: long __cdecl ICVssParent::SendRqstAutoRecover(unsigned int,struct _IC_VSS_LUN_INFO *
   __ptr64,struct _IC_VSS_LUN_INFO * __ptr64) __ptr64 */

long __thiscall
ICVssParent::SendRqstAutoRecover
          (ICVssParent *this,uint param_1,_IC_VSS_LUN_INFO *param_2,_IC_VSS_LUN_INFO *param_3)

{
  undefined8 *puVar1;
  longlong lVar2;
  uchar uVar3;
  int iVar4;
  long lVar5;
  long lVar6;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar7;
  ulonglong uVar8;
  _IC_VSS_LUN_INFO *p_Var9;
  undefined8 uVar10;
  _IC_VSS_LUN_INFO *p_Var11;
  uint uVar12;
  uint local_res8 [2];
  
  uVar8 = (ulonglong)param_1;
  lVar7 = 0;
  local_res8[0] = 0;
  p_Var9 = param_2;
  p_Var11 = param_3;
  ICEndpoint::GetNegotiatedMessageVersion(*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)local_res8);
  if ((ushort)local_res8[0] < 5) {
    uVar3 = VmlIsDebugTraceEnabled(0x4105);
    if ((int)CONCAT71(extraout_var,uVar3) != 0) {
      VmlDebugTrace(0x4105,
                    L"[ICVssParent::SendRqstAutoRecover] ICVssOperationAutoRecover is not supported by a guest with message version < 5.0\n\n"
                    ,p_Var9,p_Var11);
    }
    lVar6 = -0x7ff8ffce;
  }
  else {
    uVar12 = 0x30d4;
    uVar10 = 0x30d4;
    memset(*(void **)(this + 0x80),0,0x30d4);
    **(undefined1 **)(this + 0x80) = 7;
    *(uint *)(*(longlong *)(this + 0x80) + 0x10) = param_1;
    uVar3 = VmlIsDebugTraceEnabled(0xc105);
    iVar4 = (int)CONCAT71(extraout_var_00,uVar3);
    if ((ushort)local_res8[0] == 5) {
      if (iVar4 != 0) {
        VmlDebugTrace(0xc105,
                      L"[ICVssParent::SendRqstAutoRecover] Sending ICVssOperationAutoRecover to a Blue guest\n\n"
                      ,uVar10,p_Var11);
      }
      if (param_1 != 0) {
        do {
          lVar2 = *(longlong *)(this + 0x80);
          uVar10 = *(undefined8 *)(param_3 + lVar7 + 8);
          puVar1 = (undefined8 *)(lVar7 + 0x14 + lVar2);
          *puVar1 = *(undefined8 *)(param_3 + lVar7);
          puVar1[1] = uVar10;
          *(undefined8 *)(lVar7 + 0x24 + lVar2) = *(undefined8 *)(param_3 + lVar7 + 0x10);
          uVar8 = uVar8 - 1;
          lVar7 = lVar7 + 0x18;
        } while (uVar8 != 0);
      }
      uVar12 = 0x1874;
    }
    else {
      if (iVar4 != 0) {
        VmlDebugTrace(0xc105,
                      L"[ICVssParent::SendRqstAutoRecover] Sending ICVssOperationAutoRecover to a Threshold guest\n\n"
                      ,uVar10,p_Var11);
      }
      if (param_1 != 0) {
        do {
          lVar2 = *(longlong *)(this + 0x80);
          p_Var9 = param_3 + lVar7;
          uVar10 = *(undefined8 *)(p_Var9 + ((longlong)param_2 - (longlong)param_3) + 8);
          puVar1 = (undefined8 *)(lVar7 + 0x14 + lVar2);
          *puVar1 = *(undefined8 *)(p_Var9 + ((longlong)param_2 - (longlong)param_3));
          puVar1[1] = uVar10;
          *(undefined8 *)(lVar7 + 0x24 + lVar2) =
               *(undefined8 *)(p_Var9 + ((longlong)param_2 - (longlong)param_3) + 0x10);
          lVar2 = *(longlong *)(this + 0x80);
          uVar10 = *(undefined8 *)(p_Var9 + 8);
          puVar1 = (undefined8 *)(lVar7 + 0x1874 + lVar2);
          *puVar1 = *(undefined8 *)p_Var9;
          puVar1[1] = uVar10;
          *(undefined8 *)(lVar7 + 0x1884 + lVar2) = *(undefined8 *)(p_Var9 + 0x10);
          uVar8 = uVar8 - 1;
          lVar7 = lVar7 + 0x18;
        } while (uVar8 != 0);
      }
    }
    local_res8[0] = 0;
    lVar5 = ICEndpoint::MsgTransactRequest
                      (*(ICEndpoint **)(this + 0x18),5,*(void **)(this + 0x80),uVar12,(void *)0x0,
                       local_res8,1,600000);
    lVar6 = 0;
    if (lVar5 < 0) {
      lVar6 = lVar5;
    }
  }
  return lVar6;
}

