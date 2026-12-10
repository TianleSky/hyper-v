
/* public: long __cdecl ICVssParent::SendRqstBackupComplete(int) __ptr64 */

long __thiscall ICVssParent::SendRqstBackupComplete(ICVssParent *this,int param_1)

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
  if ((ushort)local_res8[0] < 4) {
    uVar2 = VmlIsDebugTraceEnabled(0xc105);
    if ((int)CONCAT71(extraout_var,uVar2) != 0) {
      VmlDebugTrace(0xc105,
                    L"[ICVssParent::SendRqstBackupComplete] Talking to a guest with message version < 4.0\n\n"
                    ,in_R8,in_R9);
    }
    lVar4 = 0;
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
    **(undefined1 **)(this + 0x70) = 4;
    *(int *)(*(longlong *)(this + 0x70) + 8) = param_1;
    lVar3 = ICEndpoint::MsgTransactRequest
                      (*(ICEndpoint **)(this + 0x18),5,*(void **)(this + 0x70),0x20,
                       *(void **)(this + 0x78),local_res8,1,0xffffffff);
    lVar4 = 0;
    if (lVar3 < 0) {
      lVar4 = lVar3;
    }
  }
  return lVar4;
}

