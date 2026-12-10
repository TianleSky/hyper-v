
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* class ICTransportVMBus * __ptr64 __cdecl ICTransportVMBusGen(struct _GUID const & __ptr64,struct
   _GUID const & __ptr64,enum IC_TRANSPORT_ROLE,struct _GUID const * __ptr64,struct IVmbusServices *
   __ptr64) */

ICTransportVMBus * __cdecl
ICTransportVMBusGen(_GUID *param_1,_GUID *param_2,IC_TRANSPORT_ROLE param_3,_GUID *param_4,
                   IVmbusServices *param_5)

{
  undefined8 uVar1;
  ICTransportVMBus *pIVar2;
  ulong uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  pIVar2 = operator_new(0xa8);
  memset(pIVar2 + 0x28,0,0x80);
  *(undefined ***)pIVar2 = ICTransport::vftable;
  *(undefined8 *)(pIVar2 + 8) = 0;
  *(undefined8 *)(pIVar2 + 0x10) = 0;
  *(undefined8 *)(pIVar2 + 0x18) = 0;
  *(undefined8 *)(pIVar2 + 0x20) = 0;
  *(undefined4 *)(pIVar2 + 0x28) = 0;
  *(undefined8 *)(pIVar2 + 0x30) = 0;
  pIVar2[0x38] = (ICTransportVMBus)0x0;
  *(undefined ***)pIVar2 = ICTransportVMBus::vftable;
  uVar1 = *(undefined8 *)param_1->Data4;
  *(undefined8 *)(pIVar2 + 0x68) = *(undefined8 *)param_1;
  *(undefined8 *)(pIVar2 + 0x70) = uVar1;
  uVar4 = *(undefined4 *)&param_2->Data2;
  uVar5 = *(undefined4 *)param_2->Data4;
  uVar6 = *(undefined4 *)(param_2->Data4 + 4);
  *(ulong *)(pIVar2 + 0x78) = param_2->Data1;
  *(undefined4 *)(pIVar2 + 0x7c) = uVar4;
  *(undefined4 *)(pIVar2 + 0x80) = uVar5;
  *(undefined4 *)(pIVar2 + 0x84) = uVar6;
  *(undefined ***)pIVar2 = ICTransportVMBusServer::vftable;
  *(undefined8 *)(pIVar2 + 0xa0) = 0;
  pIVar2[0x98] = (ICTransportVMBus)(param_4 == (_GUID *)0x0);
  if (param_4 == (_GUID *)0x0) {
    uVar3 = 0;
    uVar4 = 0;
    uVar5 = 0;
    uVar6 = 0;
  }
  else {
    uVar3 = param_4->Data1;
    uVar4._0_2_ = param_4->Data2;
    uVar4._2_2_ = param_4->Data3;
    uVar5 = *(undefined4 *)param_4->Data4;
    uVar6 = *(undefined4 *)(param_4->Data4 + 4);
  }
  *(ulong *)(pIVar2 + 0x88) = uVar3;
  *(undefined4 *)(pIVar2 + 0x8c) = uVar4;
  *(undefined4 *)(pIVar2 + 0x90) = uVar5;
  *(undefined4 *)(pIVar2 + 0x94) = uVar6;
  *(IVmbusServices **)(pIVar2 + 0xa0) = param_5;
  (**(code **)(*(longlong *)param_5 + 8))();
  return pIVar2;
}

