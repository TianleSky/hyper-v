
/* protected: bool __cdecl ICTransport::IoStart(unsigned long) __ptr64 */

bool __thiscall ICTransport::IoStart(ICTransport *this,ulong param_1)

{
  int iVar1;
  bool bVar2;
  DWORD DVar3;
  int iVar4;
  
  if ((((byte)this[0x38] & 6) == 0) || (((byte)this[0x38] & 8) != 0)) {
    DVar3 = 0x45d;
  }
  else {
    if (((param_1 & 1) == 0) ||
       (bVar2 = ICEventMonitor::WaitUntilRunnable(*(ICEventMonitor **)(this + 0x20),0), bVar2)) {
      bVar2 = ICEventMonitor::WaitUntilRunnable(*(ICEventMonitor **)(this + 0x20),0xffffffff);
      if (bVar2) {
        while (iVar1 = *(int *)(this + 0x28), -1 < iVar1) {
          LOCK();
          iVar4 = *(int *)(this + 0x28);
          if (iVar1 == iVar4) {
            *(int *)(this + 0x28) = iVar1 + 1;
            iVar4 = iVar1;
          }
          UNLOCK();
          if (iVar1 == iVar4) {
            return true;
          }
        }
        DVar3 = 0x3e3;
        goto LAB_180022f2b;
      }
    }
    else {
      DVar3 = GetLastError();
      if (DVar3 == 0x102) {
        return false;
      }
    }
    DVar3 = 0x50b;
  }
LAB_180022f2b:
  SetLastError(DVar3);
  return false;
}

