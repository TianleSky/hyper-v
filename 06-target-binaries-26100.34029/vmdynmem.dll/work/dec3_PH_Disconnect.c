////////// Disconnect @ 18002b744 (size=105) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: void __cdecl DynMemProtocolHandler::Disconnect(void) __ptr64 */

void __thiscall DynMemProtocolHandler::Disconnect(DynMemProtocolHandler *this)

{
  int iVar1;
  undefined4 uVar2;
  
  OnMessageSent(this,0);
  iVar1 = *(int *)(this + 0x24);
  if (iVar1 == 0xb) {
    uVar2 = 1;
  }
  else if ((iVar1 == 0xc) || (iVar1 == 0xd)) {
    uVar2 = 2;
  }
  else {
    if (iVar1 != 0xe) goto LAB_18002b791;
    uVar2 = 3;
  }
  (**(code **)(**(longlong **)this + 8))(*(longlong **)this,uVar2,0x4ca);
LAB_18002b791:
  *(undefined8 *)(this + 0x24) = 2;
  *(undefined8 *)(this + 0x38) = 0xffffffffffffffff;
  *(undefined4 *)(this + 0x40) = 0;
  *(undefined8 *)(this + 0x30) = 0;
  return;
}

