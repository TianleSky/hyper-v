
/* public: long __cdecl ICVssParent::SendRqstThawApplications(void) __ptr64 */

long __thiscall ICVssParent::SendRqstThawApplications(ICVssParent *this)

{
  undefined8 *puVar1;
  uchar uVar2;
  long lVar3;
  long lVar4;
  undefined7 extraout_var;
  undefined8 in_R8;
  undefined8 in_R9;
  uint local_res8 [2];
  
  local_res8[0] = 0;
  ICEndpoint::GetNegotiatedMessageVersion(*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)local_res8);
  if ((ushort)local_res8[0] < 5) {
    uVar2 = VmlIsDebugTraceEnabled(0x4105);
    if ((int)CONCAT71(extraout_var,uVar2) != 0) {
      VmlDebugTrace(0x4105,
                    L"[ICVssParent::SendRqstThawApplications] ICVssOperationThawApplications is not supported by a guest with message version < 5.0\n\n"
                    ,in_R8,in_R9);
    }
    lVar4 = -0x7ff8ffce;
  }
  else {
    puVar1 = *(undefined8 **)(this + 0x70);
    local_res8[0] = 0x20;
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1 = *(undefined8 **)(this + 0x78);
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    **(undefined1 **)(this + 0x70) = 6;
    lVar3 = ICEndpoint::MsgTransactRequest
                      (*(ICEndpoint **)(this + 0x18),5,*(void **)(this + 0x70),0x20,
                       *(void **)(this + 0x78),local_res8,1,60000);
    lVar4 = 0;
    if (lVar3 < 0) {
      lVar4 = lVar3;
    }
  }
  return lVar4;
}

