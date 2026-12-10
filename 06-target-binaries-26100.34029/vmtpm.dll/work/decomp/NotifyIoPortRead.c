// ===== NotifyIoPortRead @ 180013a60 (NotifyIoPortRead) =====

/* public: virtual long __cdecl VTpmDevice::NotifyIoPortRead(unsigned short,unsigned short,unsigned
   int * __ptr64) __ptr64 */

long __thiscall
VTpmDevice::NotifyIoPortRead(VTpmDevice *this,ushort param_1,ushort param_2,uint *param_3)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int iVar1;
  uchar uVar2;
  uint uVar3;
  undefined7 extraout_var;
  undefined6 in_register_00000082;
  undefined8 uVar4;
  uint *puVar5;
  
  uVar4 = CONCAT62(in_register_00000082,param_2);
  lpCriticalSection = (LPCRITICAL_SECTION)(this + -0x70);
  puVar5 = param_3;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  *param_3 = 0xffffffff;
  if (*(int *)(this + 0x18) == 0) {
    if ((param_2 == 4) && (param_1 == 0x1044)) {
      iVar1 = *(int *)(this + 0x90);
      if (iVar1 == 2) {
        uVar3 = *(uint *)(this + 0x7c);
      }
      else if (iVar1 == 3) {
        uVar3 = *(uint *)(this + 0x94);
      }
      else if (iVar1 == 5) {
        uVar3 = *(uint *)(this + 0xa0);
      }
      else if (iVar1 == 6) {
        uVar3 = *(uint *)(this + 0xa4);
      }
      else if (iVar1 == 7) {
        uVar3 = *(uint *)(this + 0x9c);
      }
      else if (iVar1 == 8) {
        uVar3 = ProcessPPIOperations(this + -0x110,*(uint *)(this + 0x98));
      }
      else {
        uVar3 = 0;
        if (iVar1 == 0x40) {
          uVar3 = (uint)(0x1ff < *(uint *)(this + 0x178));
        }
      }
      *param_3 = uVar3;
    }
    else {
      uVar2 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var,uVar2) != 0) {
        VmlDebugTrace(0x4163,L"VTpmDevice::NotifyIoPortRead failed.",uVar4,puVar5);
      }
      *(undefined4 *)(this + 0x18) = 1;
    }
  }
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

