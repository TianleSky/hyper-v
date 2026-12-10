// ===== NotifyMmioWrite @ 180013db0 (NotifyMmioWrite) =====

/* public: virtual long __cdecl VTpmDevice::NotifyMmioWrite(unsigned __int64,unsigned
   __int64,unsigned __int64,unsigned char const * __ptr64 const) __ptr64 */

long __thiscall
VTpmDevice::NotifyMmioWrite
          (VTpmDevice *this,__uint64 param_1,__uint64 param_2,__uint64 param_3,uchar *param_4)

{
  LPCRITICAL_SECTION lpCriticalSection;
  uchar uVar1;
  undefined7 extraout_var;
  ushort uVar2;
  uint uVar3;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + -0x78);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  if (*(int *)(this + 0x5c) == 0) {
    if (param_3 == 1) {
      uVar3 = (uint)*param_4;
    }
    else if (param_3 == 2) {
      uVar3 = (uint)*(ushort *)param_4;
    }
    else {
      if (param_3 != 4) goto LAB_180013f19;
      uVar3 = *(uint *)param_4;
    }
    if ((param_2 & 3) == 0) {
      if (*(int *)(this + 0x28) != 0) {
        if (param_2 < 0x40) {
          if (param_2 == 8) {
            *(uint *)(this + 0x14) = ~(uVar3 >> 1) & 1;
          }
          goto LAB_180013f19;
        }
        param_2 = param_2 - 0x40;
      }
      if ((param_2 < 0x30) && (param_2 + param_3 < 0x31)) {
        if (param_2 == 8) {
          CancelTpmCommand(this + -0x118,uVar3);
        }
        else if ((param_2 == 0xc) && (uVar3 != 0)) {
          if (uVar3 != 1) {
            if (g_BreakOnChildAssert == 0) {
              uVar2 = 0x4000;
            }
            else {
              uVar2 = 0;
            }
            uVar1 = VmlIsDebugTraceEnabled(uVar2);
            if ((int)CONCAT71(extraout_var,uVar1) != 0) {
              VmlDebugTrace(~-(ushort)(g_BreakOnChildAssert != 0) & 0x4000,
                            L"%hs(%u) : assertion failed : %hs\n",
                            "onecore\\vm\\dv\\tpm\\vdev\\dll\\vtpmdevice.cpp",0x6e0);
            }
          }
          if (*(int *)(this + 100) == 0) {
            *(undefined4 *)(this + 100) = 1;
            ResetEvent(*(HANDLE *)(this + 0x148));
            SetEvent(*(HANDLE *)(this + 0x138));
          }
        }
      }
    }
  }
LAB_180013f19:
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

