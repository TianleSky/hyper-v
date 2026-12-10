
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual __cdecl ICParent::~ICParent(void) __ptr64 */

void __thiscall ICParent::~ICParent(ICParent *this)

{
  if (*(longlong **)(this + 0x60) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(this + 0x60) + 0x10))();
  }
  *(undefined ***)this = IC::vftable;
  return;
}

