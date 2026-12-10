// ===== ProcessPPIOperations @ 180011de4 (ProcessPPIOperations) =====

/* private: unsigned int __cdecl VTpmDevice::ProcessPPIOperations(unsigned int) __ptr64 */

uint __thiscall VTpmDevice::ProcessPPIOperations(VTpmDevice *this,uint param_1)

{
  int iVar1;
  
  iVar1 = IsSupportedPPIOperation(this,param_1);
  if (*(int *)(this + 0x1a0) == 8) {
    if (iVar1 != 0) {
      return 4;
    }
  }
  else if (*(int *)(this + 0x1a0) == 7) {
    if (iVar1 == 0) {
      *(undefined4 *)(this + 0x1ac) = 1;
    }
    else {
      *(undefined4 *)(this + 0x1ac) = 0;
      *(uint *)(this + 0x1a4) = param_1;
    }
  }
  return 0;
}

