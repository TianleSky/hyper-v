// ===== NotifyIoPortWrite @ 180013ba0 (NotifyIoPortWrite) =====

/* public: virtual long __cdecl VTpmDevice::NotifyIoPortWrite(unsigned short,unsigned short,unsigned
   int) __ptr64 */

long __thiscall
VTpmDevice::NotifyIoPortWrite(VTpmDevice *this,ushort param_1,ushort param_2,uint param_3)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int iVar1;
  uchar uVar2;
  undefined7 extraout_var;
  undefined6 in_register_00000082;
  undefined8 uVar3;
  uint uVar4;
  undefined4 in_register_0000008c;
  
  uVar3 = CONCAT62(in_register_00000082,param_2);
  lpCriticalSection = (LPCRITICAL_SECTION)(this + -0x70);
  uVar4 = param_3;
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  if (*(int *)(this + 0x18) == 0) {
    if ((param_2 == 4) && ((param_1 + 0xefc0 & 0xfffb) == 0)) {
      if (param_1 == 0x1040) {
        *(uint *)(this + 0x90) = param_3;
      }
      else {
        iVar1 = *(int *)(this + 0x90);
        if (iVar1 == 1) {
          MapSharedMemory(this + -0x110,(ulonglong)param_3);
        }
        else if (iVar1 == 7) {
          ProcessPPIOperations(this + -0x110,param_3);
        }
        else if (iVar1 == 8) {
          *(uint *)(this + 0x98) = param_3;
        }
        else if (iVar1 == 0x20) {
          *(uint *)(this + 0xa8) = param_3;
        }
        else if (iVar1 == 0x41) {
          *(uint *)(this + 0xac) = param_3;
        }
      }
    }
    else {
      uVar2 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var,uVar2) != 0) {
        VmlDebugTrace(0x4163,L"VTpmDevice::NotifyIoPortWrite failed.",uVar3,
                      CONCAT44(in_register_0000008c,uVar4));
      }
      *(undefined4 *)(this + 0x18) = 1;
    }
  }
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

