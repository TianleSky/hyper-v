
/* public: void __cdecl ICTransport::Cancel(void) __ptr64 */

void __thiscall ICTransport::Cancel(ICTransport *this)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  if (*(longlong *)(this + 0x18) != 0) {
    ResetEvent(*(HANDLE *)(this + 0x30));
    uVar2 = *(uint *)(this + 0x28);
    do {
      LOCK();
      uVar1 = *(uint *)(this + 0x28);
      bVar3 = uVar2 == uVar1;
      if (bVar3) {
        *(uint *)(this + 0x28) = uVar2 | 0x80000000;
        uVar1 = uVar2;
      }
      uVar2 = uVar1;
      UNLOCK();
    } while (!bVar3);
    CancelIoEx(*(HANDLE *)(this + 0x18),(LPOVERLAPPED)0x0);
    if ((uVar2 & 0x7fffffff) != 0) {
      WaitForSingleObject(*(HANDLE *)(this + 0x30),0xffffffff);
    }
    LOCK();
    *(uint *)(this + 0x28) = *(uint *)(this + 0x28) & 0x7fffffff;
    UNLOCK();
  }
  return;
}

