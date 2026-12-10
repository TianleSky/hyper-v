
/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl ICVssParent::SendRqstQueryGuestClusterInformation(struct
   _IC_VSS_GUEST_CLUSTER_INFO * __ptr64) __ptr64 */

long __thiscall
ICVssParent::SendRqstQueryGuestClusterInformation
          (ICVssParent *this,_IC_VSS_GUEST_CLUSTER_INFO *param_1)

{
  uchar uVar1;
  long lVar2;
  undefined8 uVar3;
  undefined7 extraout_var;
  uint uVar4;
  ulonglong uVar5;
  undefined8 in_R9;
  undefined1 auStackY_39b8 [32];
  ushort local_3978 [2];
  uint local_3974 [3];
  undefined1 local_3968 [8];
  undefined8 local_3960;
  undefined8 uStack_3958;
  undefined4 local_3950;
  undefined4 auStack_20e8 [260];
  undefined8 local_1cd8;
  undefined1 local_1cc8 [28];
  uint local_1cac;
  undefined1 local_1ca8 [7296];
  ulonglong local_28;
  undefined8 local_20;
  
  local_20 = 0x18001fb95;
  local_28 = __security_cookie ^ (ulonglong)auStackY_39b8;
  uVar4 = 0x1c98;
  uVar5 = 0;
  local_3978[0] = 0;
  local_3978[1] = 0;
  memset(local_1cc8,0,0x1c98);
  uVar3 = 0x1c98;
  memset(local_3968,0,0x1c98);
  ICEndpoint::GetNegotiatedMessageVersion(*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)local_3978);
  if (local_3978[0] < 7) {
    if (local_3978[0] != 6) {
      uVar1 = VmlIsDebugTraceEnabled(0x4105);
      if ((int)CONCAT71(extraout_var,uVar1) != 0) {
        VmlDebugTrace(0x4105,
                      L"[ICVssParent::SendRqstQueryGuestClusterInformation] ICVssOperationQueryGuestClusterInformation is not supported by a guest with message version < 6.0\n\n"
                      ,uVar3,in_R9);
      }
      return -0x7ff8ffce;
    }
    uVar4 = 0x1c90;
  }
  local_1cac = *(uint *)(param_1 + 0x14);
  local_1cc8[0] = 8;
  local_3974[0] = uVar4;
  if (local_1cac != 0) {
    memcpy(local_1ca8,param_1 + 0x20,(ulonglong)local_1cac * 0x18);
  }
  lVar2 = ICEndpoint::MsgTransactRequest
                    (*(ICEndpoint **)(this + 0x18),5,local_1cc8,uVar4,local_3968,local_3974,1,60000)
  ;
  if (-1 < lVar2) {
    *(undefined4 *)(param_1 + 0x10) = local_3950;
    *(undefined8 *)param_1 = local_3960;
    *(undefined8 *)(param_1 + 8) = uStack_3958;
    uVar3 = 0xffffffffffffffff;
    if (6 < local_3978[0]) {
      uVar3 = local_1cd8;
    }
    *(undefined8 *)(param_1 + 0x18) = uVar3;
    if (*(int *)(param_1 + 0x14) != 0) {
      do {
        *(undefined4 *)(param_1 + uVar5 * 4 + 0x1880) = auStack_20e8[uVar5];
        uVar4 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar4;
      } while (uVar4 < *(uint *)(param_1 + 0x14));
    }
    lVar2 = 0;
  }
  return lVar2;
}

