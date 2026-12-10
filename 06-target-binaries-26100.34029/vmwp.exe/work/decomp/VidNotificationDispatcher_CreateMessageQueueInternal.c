////////// CreateMessageQueueInternal  full-scope: VidNotificationDispatcher @ 14020dd60 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* private: long __cdecl VidNotificationDispatcher::CreateMessageQueueInternal(unsigned int) __ptr64
    */

long __thiscall
VidNotificationDispatcher::CreateMessageQueueInternal(VidNotificationDispatcher *this,uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  DWORD DVar5;
  uint uVar6;
  VmSharableObject *this_00;
  undefined8 *puVar7;
  undefined4 *puVar8;
  uint uVar9;
  int in_R9D;
  bool bVar10;
  
  iVar4 = VidSetupMessageQueue(*(undefined8 *)(this + 0x28),2);
  if (iVar4 != 0) {
    this_00 = operator_new(0x58,&std::nothrow);
    if (this_00 == (VmSharableObject *)0x0) {
      DVar5 = 0x8007000e;
    }
    else {
      uVar9 = 0x58;
      memset(this_00,0,0x58);
      Vml::VmSharableObject::VmSharableObject(this_00);
      *(undefined ***)this_00 = VND_QUEUE_INFO::vftable;
      Vml::VmSharableObject::IncrementUserCount(this_00);
      puVar7 = operator_new(0x20,&std::nothrow);
      if (puVar7 == (undefined8 *)0x0) {
        puVar7 = (undefined8 *)0x0;
      }
      else {
        puVar8 = (undefined4 *)
                 (**(code **)(*(longlong *)(*(longlong *)(this + 0x10) + 0x10) + 0x10))();
        *puVar7 = this;
        puVar7[1] = 0;
        uVar1 = puVar8[1];
        uVar2 = puVar8[2];
        uVar3 = puVar8[3];
        *(undefined4 *)(puVar7 + 2) = *puVar8;
        *(undefined4 *)((longlong)puVar7 + 0x14) = uVar1;
        *(undefined4 *)(puVar7 + 3) = uVar2;
        *(undefined4 *)((longlong)puVar7 + 0x1c) = uVar3;
      }
      *(undefined8 **)(this_00 + 0x50) = puVar7;
      if (puVar7 == (undefined8 *)0x0) {
        DVar5 = 0x8007000e;
      }
      else {
        uVar6 = (**(code **)(**(longlong **)(this + 0x20) + 0x28))();
        DVar5 = VndCompletionHandler::Initialize
                          (*(VndCompletionHandler **)(this_00 + 0x50),uVar6,uVar9,in_R9D);
        if (-1 < (int)DVar5) {
          *(VmSharableObject **)(this + 0x60) = this_00;
          return 0;
        }
      }
      Vml::VmSharableObject::DecrementUserCount(this_00);
    }
    goto LAB_14020de9c;
  }
  DVar5 = GetLastError();
  if ((DVar5 & 0x1fff0000) == 0) {
    bVar10 = (int)DVar5 < 0;
    if (0 < (int)DVar5) {
      DVar5 = DVar5 & 0xffff | 0x80070000;
LAB_14020ddbf:
      bVar10 = (int)DVar5 < 0;
    }
  }
  else {
    bVar10 = (int)DVar5 < 0;
    if (0 < (int)DVar5) {
      DVar5 = DVar5 & 0xfffffff | 0x80000000;
      goto LAB_14020ddbf;
    }
  }
  if (!bVar10) {
    return DVar5;
  }
LAB_14020de9c:
  *(undefined8 *)(this + 0x60) = 0;
  return DVar5;
}

