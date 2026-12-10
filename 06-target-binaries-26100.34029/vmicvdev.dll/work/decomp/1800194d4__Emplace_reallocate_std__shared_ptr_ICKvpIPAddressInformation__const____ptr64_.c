
/* private: class std::shared_ptr<class ICKvpIPAddressInformation> * __ptr64 __cdecl
   std::vector<class std::shared_ptr<class ICKvpIPAddressInformation>,class std::allocator<class
   std::shared_ptr<class ICKvpIPAddressInformation> > >::_Emplace_reallocate<class
   std::shared_ptr<class ICKvpIPAddressInformation> const & __ptr64>(class std::shared_ptr<class
   ICKvpIPAddressInformation> * __ptr64 const,class std::shared_ptr<class ICKvpIPAddressInformation>
   const & __ptr64) __ptr64 */

shared_ptr<ICKvpIPAddressInformation> * __thiscall
std::
vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
::_Emplace_reallocate<std::shared_ptr<ICKvpIPAddressInformation>_const&___ptr64>
          (vector<std::shared_ptr<ICKvpIPAddressInformation>,std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
           *this,shared_ptr<class_ICKvpIPAddressInformation> *param_1,
          shared_ptr<class_ICKvpIPAddressInformation> *param_2)

{
  ulonglong uVar1;
  int *piVar2;
  shared_ptr<ICKvpIPAddressInformation> *psVar3;
  allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *paVar4;
  code *pcVar5;
  longlong lVar6;
  void *pvVar7;
  shared_ptr<ICKvpIPAddressInformation> *psVar8;
  ulonglong uVar9;
  shared_ptr<ICKvpIPAddressInformation> *psVar10;
  shared_ptr<ICKvpIPAddressInformation> *psVar11;
  void *pvVar12;
  shared_ptr<ICKvpIPAddressInformation> *psVar13;
  shared_ptr<ICKvpIPAddressInformation> *psVar14;
  longlong lVar15;
  allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *paVar16;
  ulonglong uVar17;
  shared_ptr<class_ICKvpIPAddressInformation> *psVar18;
  
  lVar15 = (longlong)param_1 - *(longlong *)this >> 4;
  lVar6 = *(longlong *)(this + 8) - *(longlong *)this >> 4;
  if (lVar6 == 0xfffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>::_Xlength()
    ;
  }
  uVar1 = lVar6 + 1;
  uVar9 = *(longlong *)(this + 0x10) - *(longlong *)this >> 4;
  if (0xfffffffffffffff - (uVar9 >> 1) < uVar9) {
LAB_18001976d:
                    /* WARNING: Subroutine does not return */
    __scrt_throw_std_bad_array_new_length();
  }
  uVar9 = (uVar9 >> 1) + uVar9;
  uVar17 = uVar1;
  if (uVar1 <= uVar9) {
    uVar17 = uVar9;
  }
  if (0xfffffffffffffff < uVar17) goto LAB_18001976d;
  uVar17 = uVar17 * 0x10;
  if (uVar17 < 0x1000) {
    psVar13 = (shared_ptr<ICKvpIPAddressInformation> *)0x0;
    if (uVar17 != 0) {
      psVar13 = operator_new(uVar17);
    }
  }
  else {
    if (uVar17 + 0x27 <= uVar17) goto LAB_18001976d;
    pvVar7 = operator_new(uVar17 + 0x27);
    if (pvVar7 == (void *)0x0) goto LAB_180019760;
    psVar13 = (shared_ptr<ICKvpIPAddressInformation> *)
              ((longlong)pvVar7 + 0x27U & 0xffffffffffffffe0);
    *(void **)(psVar13 + -8) = pvVar7;
  }
  psVar3 = psVar13 + lVar15 * 0x10;
  *(undefined8 *)psVar3 = 0;
  *(undefined8 *)(psVar3 + 8) = 0;
  if (*(longlong *)(param_2 + 8) != 0) {
    LOCK();
    piVar2 = (int *)(*(longlong *)(param_2 + 8) + 8);
    *piVar2 = *piVar2 + 1;
    UNLOCK();
  }
  *(undefined8 *)psVar3 = *(undefined8 *)param_2;
  *(undefined8 *)(psVar3 + 8) = *(undefined8 *)(param_2 + 8);
  paVar16 = *(allocator<std::shared_ptr<ICKvpIPAddressInformation>_> **)(this + 8);
  paVar4 = *(allocator<std::shared_ptr<ICKvpIPAddressInformation>_> **)this;
  if (param_1 == (shared_ptr<class_ICKvpIPAddressInformation> *)paVar16) {
    psVar10 = psVar13;
    if (paVar4 != paVar16) {
      lVar6 = (longlong)paVar4 - (longlong)psVar13;
      do {
        *(undefined8 *)psVar10 = 0;
        *(undefined8 *)(psVar10 + 8) = 0;
        *(undefined8 *)psVar10 = *(undefined8 *)(psVar10 + lVar6);
        *(undefined8 *)(psVar10 + 8) = *(undefined8 *)(psVar10 + lVar6 + 8);
        *(undefined8 *)(psVar10 + lVar6) = 0;
        *(undefined8 *)(psVar10 + lVar6 + 8) = 0;
        psVar10 = psVar10 + 0x10;
      } while ((allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *)(psVar10 + lVar6) !=
               paVar16);
    }
  }
  else {
    psVar11 = psVar13;
    if (paVar4 != (allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *)param_1) {
      lVar6 = (longlong)paVar4 - (longlong)psVar13;
      do {
        *(undefined8 *)psVar11 = 0;
        *(undefined8 *)(psVar11 + 8) = 0;
        *(undefined8 *)psVar11 = *(undefined8 *)(psVar11 + lVar6);
        *(undefined8 *)(psVar11 + 8) = *(undefined8 *)(psVar11 + lVar6 + 8);
        *(undefined8 *)(psVar11 + lVar6) = 0;
        *(undefined8 *)(psVar11 + lVar6 + 8) = 0;
        psVar11 = psVar11 + 0x10;
      } while (psVar11 + lVar6 != (shared_ptr<ICKvpIPAddressInformation> *)param_1);
    }
    _Destroy_range<std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
              (psVar11,(shared_ptr<class_ICKvpIPAddressInformation> *)psVar11,paVar16);
    psVar11 = *(shared_ptr<ICKvpIPAddressInformation> **)(this + 8);
    psVar10 = psVar3 + 0x10;
    if (param_1 != (shared_ptr<class_ICKvpIPAddressInformation> *)psVar11) {
      psVar18 = param_1 + (lVar15 * -0x10 - (longlong)psVar13);
      psVar14 = psVar3 + 0x10;
      do {
        *(undefined8 *)psVar14 = 0;
        *(undefined8 *)(psVar14 + 8) = 0;
        *(undefined8 *)psVar14 = *(undefined8 *)(psVar14 + (longlong)(psVar18 + -0x10));
        *(undefined8 *)(psVar14 + 8) = *(undefined8 *)(psVar14 + (longlong)(psVar18 + -8));
        *(undefined8 *)(psVar14 + (longlong)(psVar18 + -0x10)) = 0;
        *(undefined8 *)(psVar14 + (longlong)(psVar18 + -8)) = 0;
        psVar8 = psVar14 + (longlong)psVar18;
        psVar10 = psVar14 + 0x10;
        psVar14 = psVar14 + 0x10;
      } while (psVar8 != psVar11);
    }
  }
  _Destroy_range<std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
            (psVar10,(shared_ptr<class_ICKvpIPAddressInformation> *)psVar10,paVar16);
  if (*(longlong *)this != 0) {
    _Destroy_range<std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
              (*(shared_ptr<ICKvpIPAddressInformation> **)this,
               *(shared_ptr<class_ICKvpIPAddressInformation> **)(this + 8),paVar16);
    pvVar7 = *(void **)this;
    pvVar12 = pvVar7;
    if ((0xfff < (*(longlong *)(this + 0x10) - (longlong)pvVar7 & 0xfffffffffffffff0U)) &&
       (pvVar12 = *(void **)((longlong)pvVar7 + -8),
       0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar12)))) {
LAB_180019760:
      _o__invalid_parameter_noinfo_noreturn();
      pcVar5 = (code *)swi(3);
      psVar13 = (shared_ptr<ICKvpIPAddressInformation> *)(*pcVar5)();
      return psVar13;
    }
    operator_delete__(pvVar12);
  }
  *(shared_ptr<ICKvpIPAddressInformation> **)this = psVar13;
  *(shared_ptr<ICKvpIPAddressInformation> **)(this + 8) = psVar13 + uVar1 * 0x10;
  *(shared_ptr<ICKvpIPAddressInformation> **)(this + 0x10) = psVar13 + uVar17;
  return psVar3;
}

