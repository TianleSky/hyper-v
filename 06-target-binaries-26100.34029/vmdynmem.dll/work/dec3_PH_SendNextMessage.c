////////// SendNextMessage @ 18002df44 (size=69) //////////

/* public: long __cdecl DynMemProtocolHandler::SendNextMessage(void) __ptr64 */

long __thiscall DynMemProtocolHandler::SendNextMessage(DynMemProtocolHandler *this)

{
  long lVar1;
  int iVar2;
  
  iVar2 = *(int *)(this + 0x24);
  if (iVar2 == 3) {
    iVar2 = 1;
  }
  else {
    if ((iVar2 != 4) && (iVar2 != 5)) {
      if (iVar2 == 7) {
        iVar2 = 1;
      }
      else {
        if (iVar2 != 8) {
          if (iVar2 != 0xc) {
            return 0;
          }
          lVar1 = SendUnballoonRanges(this);
          return lVar1;
        }
        iVar2 = 0;
      }
      lVar1 = SendCapabilitiesResponse(this,iVar2);
      return lVar1;
    }
    iVar2 = 0;
  }
  lVar1 = SendVersionResponse(this,iVar2);
  return lVar1;
}

