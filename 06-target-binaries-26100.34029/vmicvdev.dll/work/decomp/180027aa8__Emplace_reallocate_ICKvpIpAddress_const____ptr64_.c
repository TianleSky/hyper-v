
/* private: struct ICKvpIpAddress * __ptr64 __cdecl std::vector<struct ICKvpIpAddress,class
   std::allocator<struct ICKvpIpAddress> >::_Emplace_reallocate<struct ICKvpIpAddress const &
   __ptr64>(struct ICKvpIpAddress * __ptr64 const,struct ICKvpIpAddress const & __ptr64) __ptr64 */

ICKvpIpAddress * __thiscall
std::vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_>::
_Emplace_reallocate<ICKvpIpAddress_const&___ptr64>
          (vector<ICKvpIpAddress,std::allocator<ICKvpIpAddress>_> *this,ICKvpIpAddress *param_1,
          ICKvpIpAddress *param_2)

{
  allocator<ICKvpIpAddress> *paVar1;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar2;
  code *pcVar3;
  longlong lVar4;
  allocator<ICKvpIpAddress> *paVar5;
  void *pvVar6;
  allocator<ICKvpIpAddress> *paVar7;
  ICKvpIpAddress *pIVar8;
  void *pvVar9;
  longlong lVar10;
  ICKvpIpAddress *pIVar11;
  ICKvpIpAddress *pIVar12;
  ICKvpIpAddress *pIVar13;
  allocator<ICKvpIpAddress> *paVar14;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *this_00;
  ICKvpIpAddress *pIVar15;
  
  lVar10 = ((longlong)param_1 - *(longlong *)this) / 6 +
           ((longlong)param_1 - *(longlong *)this >> 0x3f);
  lVar4 = (*(longlong *)(this + 8) - *(longlong *)this >> 6) * -0x5555555555555555;
  paVar14 = (allocator<ICKvpIpAddress> *)0x155555555555555;
  if (lVar4 == 0x155555555555555) {
                    /* WARNING: Subroutine does not return */
    vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>::_Xlength()
    ;
  }
  paVar1 = (allocator<ICKvpIpAddress> *)(lVar4 + 1);
  paVar7 = (allocator<ICKvpIpAddress> *)
           ((*(longlong *)(this + 0x10) - *(longlong *)this >> 6) * -0x5555555555555555);
  paVar5 = (allocator<ICKvpIpAddress> *)(0x155555555555555 - ((ulonglong)paVar7 >> 1));
  if (paVar7 < paVar5 || (longlong)paVar7 - (longlong)paVar5 == 0) {
    paVar5 = paVar1;
    if (paVar1 <= paVar7 + ((ulonglong)paVar7 >> 1)) {
      paVar5 = paVar7 + ((ulonglong)paVar7 >> 1);
    }
    if ((allocator<ICKvpIpAddress> *)0x155555555555555 < paVar5) {
LAB_180027cd3:
                    /* WARNING: Subroutine does not return */
      __scrt_throw_std_bad_array_new_length();
    }
    paVar5 = (allocator<ICKvpIpAddress> *)((longlong)paVar5 * 0xc0);
    if ((allocator<ICKvpIpAddress> *)0xfff < paVar5) {
      paVar7 = paVar5 + 0x27;
      if (paVar7 <= paVar5) goto LAB_180027cd3;
      goto LAB_180027b80;
    }
    if (paVar5 == (allocator<ICKvpIpAddress> *)0x0) {
      pIVar12 = (ICKvpIpAddress *)0x0;
    }
    else {
      paVar7 = paVar5;
      pIVar12 = operator_new((__uint64)paVar5);
    }
  }
  else {
    paVar5 = (allocator<ICKvpIpAddress> *)0xffffffffffffffc0;
    paVar7 = (allocator<ICKvpIpAddress> *)0xffffffffffffffe7;
LAB_180027b80:
    pvVar6 = operator_new((__uint64)paVar7);
    if (pvVar6 == (void *)0x0) goto LAB_180027cc6;
    pIVar12 = (ICKvpIpAddress *)((longlong)pvVar6 + 0x27U & 0xffffffffffffffe0);
    *(void **)(pIVar12 + -8) = pvVar6;
  }
  pIVar15 = pIVar12 + ((lVar10 >> 5) - (lVar10 >> 0x3f)) * 0xc0;
  _Default_allocator_traits<std::allocator<ICKvpIpAddress>_>::
  construct<ICKvpIpAddress,ICKvpIpAddress_const&___ptr64>(paVar7,pIVar15,param_2);
  pIVar11 = *(ICKvpIpAddress **)(this + 8);
  pIVar8 = *(ICKvpIpAddress **)this;
  pIVar13 = pIVar12;
  if (param_1 != pIVar11) {
    _Uninitialized_move<ICKvpIpAddress*___ptr64,std::allocator<ICKvpIpAddress>_>
              (*(ICKvpIpAddress **)this,param_1,pIVar12,paVar14);
    pIVar11 = *(ICKvpIpAddress **)(this + 8);
    pIVar8 = param_1;
    pIVar13 = pIVar15 + 0xc0;
  }
  _Uninitialized_move<ICKvpIpAddress*___ptr64,std::allocator<ICKvpIpAddress>_>
            (pIVar8,pIVar11,pIVar13,paVar14);
  this_00 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              **)this;
  if (this_00 !=
      (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
       *)0x0) {
    pbVar2 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
               **)(this + 8);
    for (; this_00 != pbVar2; this_00 = this_00 + 0xc0) {
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::
      ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                (this_00 + 0xa0);
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::
      ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                (this_00);
    }
    pvVar6 = *(void **)this;
    pvVar9 = pvVar6;
    if ((0xfff < (ulonglong)((*(longlong *)(this + 0x10) - (longlong)pvVar6 >> 6) << 6)) &&
       (pvVar9 = *(void **)((longlong)pvVar6 + -8),
       0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar9)))) {
LAB_180027cc6:
      _o__invalid_parameter_noinfo_noreturn();
      pcVar3 = (code *)swi(3);
      pIVar12 = (ICKvpIpAddress *)(*pcVar3)();
      return pIVar12;
    }
    operator_delete__(pvVar9);
  }
  *(ICKvpIpAddress **)this = pIVar12;
  *(ICKvpIpAddress **)(this + 8) = pIVar12 + (longlong)paVar1 * 0xc0;
  *(allocator<ICKvpIpAddress> **)(this + 0x10) = paVar5 + (longlong)pIVar12;
  return pIVar15;
}

