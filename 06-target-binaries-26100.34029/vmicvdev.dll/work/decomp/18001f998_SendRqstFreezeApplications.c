
/* public: long __cdecl ICVssParent::SendRqstFreezeApplications(unsigned int,unsigned int,unsigned
   int,struct _IC_VSS_LUN_INFO * __ptr64) __ptr64 */

long __thiscall
ICVssParent::SendRqstFreezeApplications
          (ICVssParent *this,uint param_1,uint param_2,uint param_3,_IC_VSS_LUN_INFO *param_4)

{
  longlong lVar1;
  undefined8 *puVar2;
  longlong lVar3;
  uchar uVar4;
  long lVar5;
  long lVar6;
  undefined7 extraout_var;
  longlong lVar7;
  undefined4 in_register_00000084;
  undefined8 uVar8;
  ulonglong uVar9;
  undefined4 in_register_0000008c;
  undefined8 uVar10;
  uint local_res8 [2];
  
  uVar10 = CONCAT44(in_register_0000008c,param_3);
  uVar8 = CONCAT44(in_register_00000084,param_2);
  uVar9 = (ulonglong)param_3;
  lVar7 = 0;
  local_res8[0] = 0;
  ICEndpoint::GetNegotiatedMessageVersion(*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)local_res8);
  if ((ushort)local_res8[0] < 5) {
    uVar4 = VmlIsDebugTraceEnabled(0x4105);
    if ((int)CONCAT71(extraout_var,uVar4) != 0) {
      VmlDebugTrace(0x4105,
                    L"[ICVssParent::SendRqstFreezeApplications] ICVssOperationFreezeApplications is not supported by a guest with message version < 5.0\n\n"
                    ,uVar8,uVar10);
    }
    lVar6 = -0x7ff8ffce;
  }
  else {
    memset(*(void **)(this + 0x80),0,0x1874);
    **(undefined1 **)(this + 0x80) = 5;
    *(uint *)(*(longlong *)(this + 0x80) + 8) = param_1;
    *(uint *)(*(longlong *)(this + 0x80) + 0xc) = param_2;
    *(uint *)(*(longlong *)(this + 0x80) + 0x10) = param_3;
    if (param_3 != 0) {
      do {
        lVar3 = *(longlong *)(this + 0x80);
        uVar8 = *(undefined8 *)(param_4 + lVar7 + 8);
        lVar1 = lVar7 + 0x18;
        puVar2 = (undefined8 *)(lVar3 + -4 + lVar1);
        *puVar2 = *(undefined8 *)(param_4 + lVar7);
        puVar2[1] = uVar8;
        *(undefined8 *)(lVar3 + 0xc + lVar1) = *(undefined8 *)(param_4 + lVar7 + 0x10);
        uVar9 = uVar9 - 1;
        lVar7 = lVar1;
      } while (uVar9 != 0);
    }
    local_res8[0] = 0;
    lVar5 = ICEndpoint::MsgTransactRequest
                      (*(ICEndpoint **)(this + 0x18),5,*(void **)(this + 0x80),0x1874,(void *)0x0,
                       local_res8,1,1200000);
    lVar6 = 0;
    if (lVar5 < 0) {
      lVar6 = lVar5;
    }
  }
  return lVar6;
}

