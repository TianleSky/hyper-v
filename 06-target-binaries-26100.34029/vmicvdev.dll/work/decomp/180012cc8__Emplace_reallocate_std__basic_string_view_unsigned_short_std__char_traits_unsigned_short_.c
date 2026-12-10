
/* private: struct std::pair<class std::basic_string<unsigned short,struct std::char_traits<unsigned
   short>,class std::allocator<unsigned short> >,enum Marshal::UnmarshalError> * __ptr64 __cdecl
   std::vector<struct std::pair<class std::basic_string<unsigned short,struct
   std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError>,class std::allocator<struct std::pair<class std::basic_string<unsigned
   short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,enum
   Marshal::UnmarshalError> > >::_Emplace_reallocate<class std::basic_string_view<unsigned
   short,struct std::char_traits<unsigned short> > & __ptr64,enum Marshal::UnmarshalError &
   __ptr64>(struct std::pair<class std::basic_string<unsigned short,struct std::char_traits<unsigned
   short>,class std::allocator<unsigned short> >,enum Marshal::UnmarshalError> * __ptr64 const,class
   std::basic_string_view<unsigned short,struct std::char_traits<unsigned short> > & __ptr64,enum
   Marshal::UnmarshalError & __ptr64) __ptr64 */

pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>
* __thiscall
std::
vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
::
_Emplace_reallocate<std::basic_string_view<unsigned_short,std::char_traits<unsigned_short>_>&___ptr64,Marshal::UnmarshalError&___ptr64>
          (vector<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>_>_>
           *this,pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
                 *param_1,
          basic_string_view<unsigned_short,std::char_traits<unsigned_short>_> *param_2,
          UnmarshalError *param_3)

{
  ulonglong uVar1;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *this_00;
  undefined8 *puVar2;
  code *pcVar3;
  undefined8 uVar4;
  longlong lVar5;
  ulonglong uVar6;
  void *pvVar7;
  pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
  *ppVar8;
  pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
  *ppVar9;
  pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>
  *ppVar10;
  ulonglong uVar11;
  longlong lVar12;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar13;
  void *pvVar14;
  undefined8 *puVar15;
  void *pvVar16;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar17;
  
  lVar12 = ((longlong)param_1 - *(longlong *)this) / 0x28;
  lVar5 = (*(longlong *)(this + 8) - *(longlong *)this >> 3) * -0x3333333333333333;
  if (lVar5 == 0x666666666666666) {
                    /* WARNING: Subroutine does not return */
    vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>::_Xlength()
    ;
  }
  uVar1 = lVar5 + 1;
  uVar11 = (*(longlong *)(this + 0x10) - *(longlong *)this >> 3) * -0x3333333333333333;
  uVar6 = 0x666666666666666 - (uVar11 >> 1);
  if (uVar6 <= uVar11 && uVar11 - uVar6 != 0) {
LAB_18001300f:
                    /* WARNING: Subroutine does not return */
    __scrt_throw_std_bad_array_new_length();
  }
  uVar11 = (uVar11 >> 1) + uVar11;
  uVar6 = uVar1;
  if (uVar1 <= uVar11) {
    uVar6 = uVar11;
  }
  if (0x666666666666666 < uVar6) goto LAB_18001300f;
  uVar6 = uVar6 * 0x28;
  if (uVar6 < 0x1000) {
    pvVar16 = (void *)0x0;
    if (uVar6 != 0) {
      pvVar16 = operator_new(uVar6);
    }
  }
  else {
    if (uVar6 + 0x27 <= uVar6) goto LAB_18001300f;
    pvVar7 = operator_new(uVar6 + 0x27);
    if (pvVar7 == (void *)0x0) goto LAB_180013002;
    pvVar16 = (void *)((longlong)pvVar7 + 0x27U & 0xffffffffffffffe0);
    *(void **)((longlong)pvVar16 + -8) = pvVar7;
  }
  this_00 = (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
             *)(lVar12 * 0x28 + (longlong)pvVar16);
  *(undefined8 *)this_00 = 0;
  *(undefined8 *)(this_00 + 8) = 0;
  *(undefined8 *)(this_00 + 0x10) = 0;
  *(undefined8 *)(this_00 + 0x18) = 0;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
  _Construct<1,unsigned_short_const*___ptr64>
            (this_00,*(ushort **)param_2,*(__uint64 *)(param_2 + 8));
  *(UnmarshalError *)(this_00 + 0x20) = *param_3;
  ppVar9 = *(pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
             **)(this + 8);
  ppVar8 = *(pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
             **)this;
  if (param_1 == ppVar9) {
    if (ppVar8 != ppVar9) {
      lVar12 = (longlong)ppVar8 - (longlong)pvVar16;
      puVar15 = (undefined8 *)((longlong)pvVar16 + 0x18);
      do {
        puVar15[-3] = 0;
        puVar15[-2] = 0;
        puVar15[-1] = 0;
        *puVar15 = 0;
        puVar2 = (undefined8 *)(lVar12 + -0x18 + (longlong)puVar15);
        uVar4 = puVar2[1];
        puVar15[-3] = *puVar2;
        puVar15[-2] = uVar4;
        puVar2 = (undefined8 *)(lVar12 + -8 + (longlong)puVar15);
        uVar4 = puVar2[1];
        puVar15[-1] = *puVar2;
        *puVar15 = uVar4;
        *(undefined8 *)(lVar12 + -8 + (longlong)puVar15) = 0;
        *(undefined8 *)((longlong)puVar15 + lVar12) = 7;
        *(undefined2 *)(lVar12 + -0x18 + (longlong)puVar15) = 0;
        *(undefined4 *)(puVar15 + 1) = *(undefined4 *)(lVar12 + 8 + (longlong)puVar15);
        ppVar8 = (pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
                  *)((longlong)puVar15 + lVar12 + 0x10);
        puVar15 = puVar15 + 5;
      } while (ppVar8 != ppVar9);
    }
  }
  else {
    if (ppVar8 != param_1) {
      lVar5 = (longlong)ppVar8 - (longlong)pvVar16;
      puVar15 = (undefined8 *)((longlong)pvVar16 + 0x18);
      do {
        puVar15[-3] = 0;
        puVar15[-2] = 0;
        puVar15[-1] = 0;
        *puVar15 = 0;
        puVar2 = (undefined8 *)(lVar5 + -0x18 + (longlong)puVar15);
        uVar4 = puVar2[1];
        puVar15[-3] = *puVar2;
        puVar15[-2] = uVar4;
        puVar2 = (undefined8 *)(lVar5 + -8 + (longlong)puVar15);
        uVar4 = puVar2[1];
        puVar15[-1] = *puVar2;
        *puVar15 = uVar4;
        *(undefined8 *)(lVar5 + -8 + (longlong)puVar15) = 0;
        *(undefined8 *)((longlong)puVar15 + lVar5) = 7;
        *(undefined2 *)(lVar5 + -0x18 + (longlong)puVar15) = 0;
        *(undefined4 *)(puVar15 + 1) = *(undefined4 *)(lVar5 + 8 + (longlong)puVar15);
        ppVar9 = (pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
                  *)((longlong)puVar15 + lVar5 + 0x10);
        puVar15 = puVar15 + 5;
      } while (ppVar9 != param_1);
    }
    pbVar17 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                **)(this + 8);
    if (param_1 !=
        (pair<class_std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,enum_Marshal::UnmarshalError>
         *)pbVar17) {
      pbVar13 = this_00 + 0x40;
      lVar12 = lVar12 * -0x28 - (longlong)pvVar16;
      do {
        *(undefined8 *)(pbVar13 + -0x18) = 0;
        *(undefined8 *)(pbVar13 + -0x10) = 0;
        *(undefined8 *)(pbVar13 + -8) = 0;
        *(undefined8 *)pbVar13 = 0;
        uVar4 = *(undefined8 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x40) + 8);
        *(undefined8 *)(pbVar13 + -0x18) =
             *(undefined8 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x40));
        *(undefined8 *)(pbVar13 + -0x10) = uVar4;
        uVar4 = *(undefined8 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x30) + 8);
        *(undefined8 *)(pbVar13 + -8) =
             *(undefined8 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x30));
        *(undefined8 *)pbVar13 = uVar4;
        *(undefined8 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x30)) = 0;
        *(undefined8 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x28)) = 7;
        *(undefined2 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x40)) = 0;
        *(undefined4 *)(pbVar13 + 8) =
             *(undefined4 *)(pbVar13 + (longlong)(param_1 + lVar12 + -0x20));
        pbVar13 = pbVar13 + 0x28;
      } while (pbVar13 + (longlong)(param_1 + lVar12 + -0x40) != pbVar17);
    }
  }
  pbVar17 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              **)this;
  if (pbVar17 !=
      (basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
       *)0x0) {
    pbVar13 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                **)(this + 8);
    for (; pbVar17 != pbVar13; pbVar17 = pbVar17 + 0x28) {
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::
      ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                (pbVar17);
    }
    pvVar7 = *(void **)this;
    pvVar14 = pvVar7;
    if ((0xfff < (ulonglong)((*(longlong *)(this + 0x10) - (longlong)pvVar7 >> 3) << 3)) &&
       (pvVar14 = *(void **)((longlong)pvVar7 + -8),
       0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar14)))) {
LAB_180013002:
      _o__invalid_parameter_noinfo_noreturn();
      pcVar3 = (code *)swi(3);
      ppVar10 = (pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>
                 *)(*pcVar3)();
      return ppVar10;
    }
    operator_delete__(pvVar14);
  }
  *(void **)this = pvVar16;
  *(void **)(this + 8) = (void *)((longlong)pvVar16 + uVar1 * 0x28);
  *(void **)(this + 0x10) = (void *)(uVar6 + (longlong)pvVar16);
  return (pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,Marshal::UnmarshalError>
          *)this_00;
}

