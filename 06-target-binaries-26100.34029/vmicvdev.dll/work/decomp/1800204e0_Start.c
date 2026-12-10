
/* public: virtual bool __cdecl IC::Start(void) __ptr64 */

bool __thiscall IC::Start(IC *this)

{
  undefined8 *puVar1;
  
  if ((*(longlong *)(this + 0x10) != 0) &&
     (puVar1 = *(undefined8 **)(*(longlong *)(this + 0x10) + 0x20), puVar1 != (undefined8 *)0x0)) {
    ResetEvent((HANDLE)puVar1[1]);
    SetEvent((HANDLE)*puVar1);
  }
  return true;
}

