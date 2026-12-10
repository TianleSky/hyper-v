// ===== NotifyMmioRead @ 180013cc0 (NotifyMmioRead) =====

/* public: virtual long __cdecl VTpmDevice::NotifyMmioRead(unsigned __int64,unsigned
   __int64,unsigned __int64,unsigned char * __ptr64 const) __ptr64 */

long __thiscall
VTpmDevice::NotifyMmioRead
          (VTpmDevice *this,__uint64 param_1,__uint64 param_2,__uint64 param_3,uchar *param_4)

{
  LPCRITICAL_SECTION lpCriticalSection;
  VTpmDevice *_Src;
  longlong local_38 [2];
  
  lpCriticalSection = (LPCRITICAL_SECTION)(this + -0x78);
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    EnterCriticalSection(lpCriticalSection);
  }
  memset(param_4,0,param_3);
  if (*(int *)(this + 0x28) == 0) {
LAB_180013d5d:
    if (0x2f < param_2) goto LAB_180013d87;
    if (0x30 < param_3 + param_2) {
      param_3 = 0x30 - param_2;
    }
    _Src = this + param_2 + 0x58;
  }
  else {
    if (0x3f < param_2) {
      param_2 = param_2 - 0x40;
      goto LAB_180013d5d;
    }
    if (8 < param_3) goto LAB_180013d87;
    if (param_2 == 0) {
      local_38[0] = (ulonglong)(-(uint)(*(int *)(this + 0x14) != 0) & 2) + 0x81;
    }
    else if (param_2 == 8) {
      local_38[0] = 0;
    }
    else if (param_2 == 0xc) {
      local_38[0] = 1;
    }
    else {
      if (param_2 != 0x30) goto LAB_180013d87;
      local_38[0] = 0x4011;
    }
    _Src = (VTpmDevice *)local_38;
  }
  memcpy(param_4,_Src,param_3);
LAB_180013d87:
  if (lpCriticalSection != (LPCRITICAL_SECTION)0x0) {
    LeaveCriticalSection(lpCriticalSection);
  }
  return 0;
}

