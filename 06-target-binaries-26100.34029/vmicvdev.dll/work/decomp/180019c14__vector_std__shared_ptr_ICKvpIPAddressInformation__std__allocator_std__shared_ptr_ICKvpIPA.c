
/* public: __cdecl std::vector<class std::shared_ptr<class ICKvpIPAddressInformation>,class
   std::allocator<class std::shared_ptr<class ICKvpIPAddressInformation> > >::~vector<class
   std::shared_ptr<class ICKvpIPAddressInformation>,class std::allocator<class std::shared_ptr<class
   ICKvpIPAddressInformation> > >(void) __ptr64 */

void __thiscall
std::
vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
::
~vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
          (vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
           *this)

{
  void *pvVar1;
  code *pcVar2;
  void *pvVar3;
  ulonglong uVar4;
  allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *in_R8;
  
  if (*(shared_ptr<ICKvpIPAddressInformation> **)this !=
      (shared_ptr<ICKvpIPAddressInformation> *)0x0) {
    _Destroy_range<std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
              (*(shared_ptr<ICKvpIPAddressInformation> **)this,
               *(shared_ptr<class_ICKvpIPAddressInformation> **)(this + 8),in_R8);
    pvVar1 = *(void **)this;
    uVar4 = *(longlong *)(this + 0x10) - (longlong)pvVar1 & 0xfffffffffffffff0;
    pvVar3 = pvVar1;
    if (0xfff < uVar4) {
      pvVar3 = *(void **)((longlong)pvVar1 + -8);
      if (0x1f < ((longlong)pvVar1 - (longlong)pvVar3) - 8U) {
        _o__invalid_parameter_noinfo_noreturn((longlong)pvVar1 - (longlong)pvVar3,uVar4 + 0x27);
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
    }
    operator_delete__(pvVar3);
    *(undefined8 *)this = 0;
    *(undefined8 *)(this + 8) = 0;
    *(undefined8 *)(this + 0x10) = 0;
  }
  return;
}

