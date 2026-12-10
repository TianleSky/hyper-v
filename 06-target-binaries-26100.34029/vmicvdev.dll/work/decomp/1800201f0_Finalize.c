
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual void __cdecl IC::Finalize(void) __ptr64 */

void __thiscall IC::Finalize(IC *this)

{
  ICEndpoint *this_00;
  undefined8 *puVar1;
  
  this_00 = *(ICEndpoint **)(this + 0x18);
  if (this_00 != (ICEndpoint *)0x0) {
    ICEndpoint::~ICEndpoint(this_00);
    operator_delete__(this_00);
    *(undefined8 *)(this + 0x18) = 0;
  }
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
    *(undefined8 *)(this + 0x10) = 0;
  }
  if (*(HANDLE *)(this + 0x28) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(this + 0x28));
    *(undefined8 *)(this + 0x28) = 0;
  }
  this[0x20] = (IC)0x0;
  return;
}

