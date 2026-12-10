
/* public: long __cdecl ICVssParent::SendRqstCheckHotBackupSupport(enum VM_HOT_BACKUP_STATUS &
   __ptr64) __ptr64 */

long __thiscall
ICVssParent::SendRqstCheckHotBackupSupport(ICVssParent *this,VM_HOT_BACKUP_STATUS *param_1)

{
  undefined8 *puVar1;
  uchar uVar2;
  long lVar3;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined8 in_R8;
  undefined8 in_R9;
  undefined8 uVar4;
  void *unaff_retaddr;
  uint local_res8 [2];
  
  local_res8[0] = 0;
  ICEndpoint::GetNegotiatedMessageVersion(*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)local_res8);
  if ((ushort)local_res8[0] < 5) {
    uVar2 = VmlIsDebugTraceEnabled(0xc105);
    if ((int)CONCAT71(extraout_var,uVar2) != 0) {
      VmlDebugTrace(0xc105,
                    L"[ICVssParent::SendRqstCheckHotBackupSupport] Talking to a guest with message version < 5.0\n\n"
                    ,in_R8,in_R9);
    }
    lVar3 = -0x7ff8ffce;
  }
  else {
    puVar1 = *(undefined8 **)(this + 0x70);
    uVar4 = 0x20;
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
    **(undefined1 **)(this + 0x70) = 2;
    lVar3 = ICEndpoint::MsgTransactRequest
                      (*(ICEndpoint **)(this + 0x18),5,*(void **)(this + 0x70),0x20,
                       *(void **)(this + 0x78),local_res8,1,60000);
    if (-1 < lVar3) {
      if (*(VM_HOT_BACKUP_STATUS *)(*(longlong *)(this + 0x78) + 8) < 7) {
        *param_1 = *(VM_HOT_BACKUP_STATUS *)(*(longlong *)(this + 0x78) + 8);
        lVar3 = 0;
      }
      else {
        uVar2 = VmlIsDebugTraceEnabled(0x4105);
        if ((int)CONCAT71(extraout_var_00,uVar2) != 0) {
          VmlDebugTrace(0x4105,
                        L"[ICVssParent::SendRqstCheckHotBackupSupport] Client returns illegal value %d for CheckHotBackup\n\n"
                        ,(ulonglong)*(uint *)(*(longlong *)(this + 0x78) + 8),uVar4);
        }
        wil::details::in1diag3::Return_Hr
                  (unaff_retaddr,0x11e,"onecore\\vm\\ic\\features\\vss\\vdev\\icvssparent.cpp",
                   -0x7fffbffb);
        lVar3 = -0x7fffbffb;
      }
    }
  }
  return lVar3;
}

