////////// SetupForEmulation  full-scope: EmulatorVp @ 14000d304 //////////

/* private: int __cdecl EmulatorVp::SetupForEmulation(void) __ptr64 */

int __thiscall EmulatorVp::SetupForEmulation(EmulatorVp *this)

{
  ulonglong uVar1;
  bool bVar2;
  EmulatorVp EVar3;
  EmulatorVp EVar4;
  
  uVar1 = *(ulonglong *)(this + 0x1a0);
  EVar4 = (EmulatorVp)((byte)this[0x15e] >> 5 & 3);
  this[0x218] = EVar4;
  if ((((uVar1 & 0x40000) == 0) || ((*(uint *)(this + 0x20) & 0x40000) == 0)) ||
     (EVar4 != (EmulatorVp)0x3)) {
    this[0x21d] = (EmulatorVp)((*(ulonglong *)(this + 0x20) & 0x20000) != 0);
    if (((*(ulonglong *)(this + 0x20) & 0x20000) == 0) && ((uVar1 & 1) != 0)) {
      EVar3 = (EmulatorVp)0x0;
    }
    else {
      EVar3 = (EmulatorVp)0x1;
    }
    this[0x21c] = EVar3;
    this[0x21a] = (EmulatorVp)0x0;
    this[0x228] = (EmulatorVp)((uint)(byte)EVar4 <= (*(uint *)(this + 0x20) >> 0xc & 3));
    bVar2 = false;
    this[0x219] = (EmulatorVp)((*(uint *)(this + 0x1e0) >> 10 & 1) != 0);
    if (((*(uint *)(this + 0x1e0) >> 10 & 1) != 0) && ((*(ushort *)(this + 0x14e) & 0x2000) != 0)) {
      bVar2 = true;
      this[0x21a] = (EmulatorVp)0x1;
      *(undefined4 *)(this + 0x22c) = 0x30000;
      if ((*(uint *)(this + 0x1c0) >> 0xc & 1) != 0) {
        this[0x21b] = (EmulatorVp)0x1;
      }
    }
    if (((uVar1 >> 0x1f & 1) == 0 || (*(ulonglong *)(this + 0x1c0) & 0x200000) == 0) ||
       (EVar4 == (EmulatorVp)0x3)) {
      EVar4 = (EmulatorVp)0x0;
    }
    else {
      EVar4 = (EmulatorVp)0x1;
    }
    this[0x21e] = EVar4;
    if ((bVar2) || ((*(ushort *)(this + 0x14e) & 0x2000) == 0)) {
      this[0x212] = (EmulatorVp)0x1;
      if (!bVar2) {
        *(uint *)(this + 0x22c) = -(uint)((*(ushort *)(this + 0x14e) & 0x4000) != 0) & 0x30000;
      }
      return 1;
    }
  }
  return 0;
}

