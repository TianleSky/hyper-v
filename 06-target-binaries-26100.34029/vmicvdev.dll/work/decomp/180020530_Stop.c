
/* public: virtual bool __cdecl IC::Stop(void) __ptr64 */

bool __thiscall IC::Stop(IC *this)

{
  longlong lVar1;
  
  if ((*(longlong *)(this + 0x10) != 0) &&
     (lVar1 = *(longlong *)(*(longlong *)(this + 0x10) + 0x20), lVar1 != 0)) {
    SetEvent(*(HANDLE *)(lVar1 + 8));
  }
  if (*(ICEndpoint **)(this + 0x18) != (ICEndpoint *)0x0) {
    ICEndpoint::Disconnect(*(ICEndpoint **)(this + 0x18),false);
  }
  return true;
}

