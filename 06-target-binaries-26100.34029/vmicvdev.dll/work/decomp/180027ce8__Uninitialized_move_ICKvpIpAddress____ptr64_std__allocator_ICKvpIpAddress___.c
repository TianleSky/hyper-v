
/* struct ICKvpIpAddress * __ptr64 __cdecl std::_Uninitialized_move<struct ICKvpIpAddress *
   __ptr64,class std::allocator<struct ICKvpIpAddress> >(struct ICKvpIpAddress * __ptr64
   const,struct ICKvpIpAddress * __ptr64 const,struct ICKvpIpAddress * __ptr64,class
   std::allocator<struct ICKvpIpAddress> & __ptr64) */

ICKvpIpAddress * __cdecl
std::_Uninitialized_move<ICKvpIpAddress*___ptr64,std::allocator<ICKvpIpAddress>_>
          (ICKvpIpAddress *param_1,ICKvpIpAddress *param_2,ICKvpIpAddress *param_3,
          allocator<ICKvpIpAddress> *param_4)

{
  ICKvpIpAddress *pIVar1;
  undefined8 uVar2;
  ICKvpIpAddress *pIVar3;
  longlong lVar4;
  
  if (param_1 != param_2) {
    lVar4 = (longlong)param_3 - (longlong)param_1;
    pIVar3 = param_1 + 0xb8;
    do {
      *(undefined8 *)param_3 = 0;
      *(undefined8 *)(param_3 + 8) = 0;
      *(undefined8 *)(pIVar3 + lVar4 + -0xa8) = 0;
      *(undefined8 *)(pIVar3 + lVar4 + -0xa0) = 0;
      uVar2 = *(undefined8 *)(pIVar3 + -0xb0);
      *(undefined8 *)param_3 = *(undefined8 *)(pIVar3 + -0xb8);
      *(undefined8 *)(param_3 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0xa0);
      *(undefined8 *)(param_3 + 0x10) = *(undefined8 *)(pIVar3 + -0xa8);
      *(undefined8 *)(param_3 + 0x18) = uVar2;
      *(undefined8 *)(pIVar3 + -0xa8) = 0;
      param_3 = param_3 + 0xc0;
      *(undefined8 *)(pIVar3 + -0xa0) = 7;
      *(undefined2 *)(pIVar3 + -0xb8) = 0;
      uVar2 = *(undefined8 *)(pIVar3 + -0x90);
      *(undefined8 *)(pIVar3 + lVar4 + -0x98) = *(undefined8 *)(pIVar3 + -0x98);
      *(undefined8 *)(pIVar3 + lVar4 + -0x98 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x80);
      *(undefined8 *)(pIVar3 + lVar4 + -0x88) = *(undefined8 *)(pIVar3 + -0x88);
      *(undefined8 *)(pIVar3 + lVar4 + -0x88 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x70);
      *(undefined8 *)(pIVar3 + lVar4 + -0x78) = *(undefined8 *)(pIVar3 + -0x78);
      *(undefined8 *)(pIVar3 + lVar4 + -0x78 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x60);
      *(undefined8 *)(pIVar3 + lVar4 + -0x68) = *(undefined8 *)(pIVar3 + -0x68);
      *(undefined8 *)(pIVar3 + lVar4 + -0x68 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x50);
      *(undefined8 *)(pIVar3 + lVar4 + -0x58) = *(undefined8 *)(pIVar3 + -0x58);
      *(undefined8 *)(pIVar3 + lVar4 + -0x58 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x40);
      *(undefined8 *)(pIVar3 + lVar4 + -0x48) = *(undefined8 *)(pIVar3 + -0x48);
      *(undefined8 *)(pIVar3 + lVar4 + -0x48 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x30);
      *(undefined8 *)(pIVar3 + lVar4 + -0x38) = *(undefined8 *)(pIVar3 + -0x38);
      *(undefined8 *)(pIVar3 + lVar4 + -0x38 + 8) = uVar2;
      uVar2 = *(undefined8 *)(pIVar3 + -0x20);
      *(undefined8 *)(pIVar3 + lVar4 + -0x28) = *(undefined8 *)(pIVar3 + -0x28);
      *(undefined8 *)(pIVar3 + lVar4 + -0x28 + 8) = uVar2;
      *(undefined8 *)(pIVar3 + lVar4 + -0x18) = 0;
      *(undefined8 *)(pIVar3 + lVar4 + -0x18 + 8) = 0;
      *(undefined8 *)(pIVar3 + lVar4 + -8) = 0;
      *(undefined8 *)(pIVar3 + lVar4) = 0;
      uVar2 = *(undefined8 *)(pIVar3 + -0x10);
      *(undefined8 *)(pIVar3 + lVar4 + -0x18) = *(undefined8 *)(pIVar3 + -0x18);
      *(undefined8 *)(pIVar3 + lVar4 + -0x18 + 8) = uVar2;
      uVar2 = *(undefined8 *)pIVar3;
      *(undefined8 *)(pIVar3 + lVar4 + -8) = *(undefined8 *)(pIVar3 + -8);
      *(undefined8 *)(pIVar3 + lVar4 + -8 + 8) = uVar2;
      *(undefined8 *)(pIVar3 + -8) = 0;
      *(undefined8 *)pIVar3 = 7;
      *(undefined2 *)(pIVar3 + -0x18) = 0;
      pIVar1 = pIVar3 + 8;
      pIVar3 = pIVar3 + 0xc0;
    } while (pIVar1 != param_2);
  }
  return param_3;
}

