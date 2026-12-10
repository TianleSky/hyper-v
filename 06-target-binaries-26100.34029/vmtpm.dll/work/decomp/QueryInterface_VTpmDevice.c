// ===== QueryInterface_VTpmDevice @ 180011e40 (QueryInterface) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl VTpmDevice::QueryInterface(struct _GUID const & __ptr64,void *
   __ptr64 * __ptr64) __ptr64 */

long __thiscall VTpmDevice::QueryInterface(VTpmDevice *this,_GUID *param_1,void **param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  undefined8 *puVar6;
  long lVar7;
  VTpmDevice *pVVar8;
  
  puVar6 = *(undefined8 **)(this + -8);
  pVVar8 = this + -0x18;
  if (puVar6 != (undefined8 *)0x0) {
    lVar7 = (**(code **)*puVar6)(puVar6);
    return lVar7;
  }
  if (param_2 != (void **)0x0) {
    lVar1._0_4_ = param_1->Data1;
    lVar1._4_2_ = param_1->Data2;
    lVar1._6_2_ = param_1->Data3;
    if ((lVar1 != 0) || (*(longlong *)param_1->Data4 != 0x46000000000000c0)) {
      lVar2._0_4_ = param_1->Data1;
      lVar2._4_2_ = param_1->Data2;
      lVar2._6_2_ = param_1->Data3;
      if ((lVar2 != 0x4d878a8a0693ed7d) || (*(longlong *)param_1->Data4 != 0x9c3dc6b8031168a4)) {
        lVar3._0_4_ = param_1->Data1;
        lVar3._4_2_ = param_1->Data2;
        lVar3._6_2_ = param_1->Data3;
        if ((lVar3 == 0x4cb7b62052604d3a) && (*(longlong *)param_1->Data4 == 0x9a8f4e6509932ab)) {
          this = this + 0xf8;
        }
        else {
          lVar4._0_4_ = param_1->Data1;
          lVar4._4_2_ = param_1->Data2;
          lVar4._6_2_ = param_1->Data3;
          if ((lVar4 == 0x4220a132dcf3c21f) && (*(longlong *)param_1->Data4 == 0xac001cb3e4815a2)) {
            this = this + 0x100;
          }
          else {
            lVar5._0_4_ = param_1->Data1;
            lVar5._4_2_ = param_1->Data2;
            lVar5._6_2_ = param_1->Data3;
            if ((lVar5 != 0x46231d59e072acfd) || (*(longlong *)param_1->Data4 != 0x158894ebd653e984)
               ) {
              *param_2 = (void *)0x0;
              return -0x7fffbffe;
            }
            this = this + 0x108;
          }
        }
      }
      pVVar8 = (VTpmDevice *)(-(ulonglong)(pVVar8 != (VTpmDevice *)0x0) & (ulonglong)this);
    }
    *param_2 = pVVar8;
    if (pVVar8 == (VTpmDevice *)0x0) {
      return -0x7fffbffe;
    }
    (**(code **)(*(longlong *)pVVar8 + 8))();
    return 0;
  }
  return -0x7fffbffd;
}

