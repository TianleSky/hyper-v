
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* void __cdecl std::_Destroy_range<class std::allocator<class std::shared_ptr<class
   ICKvpIPAddressInformation> > >(class std::shared_ptr<class ICKvpIPAddressInformation> *
   __ptr64,class std::shared_ptr<class ICKvpIPAddressInformation> * __ptr64 const,class
   std::allocator<class std::shared_ptr<class ICKvpIPAddressInformation> > & __ptr64) */

void __cdecl
std::_Destroy_range<std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
          (shared_ptr<ICKvpIPAddressInformation> *param_1,
          shared_ptr<class_ICKvpIPAddressInformation> *param_2,
          allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  for (; param_1 != (shared_ptr<ICKvpIPAddressInformation> *)param_2; param_1 = param_1 + 0x10) {
    plVar4 = *(longlong **)(param_1 + 8);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
  }
  return;
}

