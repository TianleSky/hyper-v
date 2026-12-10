// ===== IsSupportedPPIOperation @ 18001114c (IsSupportedPPIOperation) =====

/* private: int __cdecl VTpmDevice::IsSupportedPPIOperation(unsigned int) __ptr64 */

int __thiscall VTpmDevice::IsSupportedPPIOperation(VTpmDevice *this,uint param_1)

{
  int iVar1;
  
  if (param_1 < 10) {
    if (param_1 == 9) {
      return 1;
    }
    if (param_1 == 0) {
      return 1;
    }
    if (param_1 == 1) {
      return 1;
    }
    if (param_1 == 2) {
      return 1;
    }
    if (param_1 == 3) {
      return 1;
    }
    if (param_1 == 4) {
      return 1;
    }
    if (param_1 == 5) {
      return 1;
    }
    iVar1 = param_1 - 6;
  }
  else {
    if (param_1 == 10) {
      return 1;
    }
    if (param_1 == 0xb) {
      return 1;
    }
    if (param_1 == 0xe) {
      return 1;
    }
    if (param_1 == 0xf) {
      return 1;
    }
    if (param_1 == 0x10) {
      return 1;
    }
    iVar1 = param_1 - 0x15;
  }
  if (((iVar1 != 0) && (iVar1 != 1)) && (iVar1 != 2)) {
    return 0;
  }
  return 1;
}

