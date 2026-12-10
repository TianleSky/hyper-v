////////// ObjectToJson @ 18001b740 (size=555) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* bool __cdecl Marshal::Details::ObjectToJson(class Marshal::JsonWriter & __ptr64,void const *
   __ptr64,class Marshal::MarshalContext const & __ptr64,class Marshal::Details::ArrayView<struct
   Marshal::FieldData>,class Marshal::Details::ArrayView<struct Marshal::Details::BaseTypeData const
   * __ptr64>,class Marshal::Details::ArrayView<struct Marshal::Details::JsonTypeData const *
   __ptr64>) */

bool __cdecl
Marshal::Details::ObjectToJson
          (JsonWriter *param_1,longlong param_2,undefined8 param_3,undefined8 *param_4,
          longlong *param_5,longlong *param_6)

{
  JsonWriter JVar1;
  uint uVar2;
  ulonglong uVar3;
  longlong *plVar4;
  longlong lVar5;
  ulonglong uVar6;
  char cVar7;
  undefined8 *puVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined8 uVar11;
  longlong lVar12;
  undefined4 local_78;
  undefined4 uStack_74;
  uint uStack_70;
  undefined1 uStack_6c;
  undefined2 uStack_6b;
  undefined1 uStack_69;
  longlong *local_68;
  undefined8 local_60;
  undefined8 local_58;
  longlong lStack_50;
  
  puVar8 = *(undefined8 **)param_1;
  lVar12 = 0;
  uVar3 = puVar8[2];
  local_68 = param_6;
  local_60 = param_3;
  if (uVar3 < (ulonglong)puVar8[3]) {
    puVar8[2] = uVar3 + 1;
    if (7 < (ulonglong)puVar8[3]) {
      puVar8 = (undefined8 *)*puVar8;
    }
    *(undefined4 *)((longlong)puVar8 + uVar3 * 2) = 0x7b;
  }
  else {
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    _Reallocate_grow_by<<lambda_3fdb14453883e86a37ebade6a7a0ebb0>,unsigned_short>();
  }
  plVar4 = (longlong *)param_4[1];
  plVar10 = (longlong *)*param_4;
  param_1[8] = (JsonWriter)0x1;
  lVar9 = lVar12;
  for (; plVar10 != plVar4; plVar10 = plVar10 + 4) {
    uVar2 = *(uint *)(plVar10 + 1);
    if (((*(byte *)((longlong)plVar10 + 0xc) & 1) == 0) ||
       (cVar7 = (*(code *)**(undefined8 **)(lVar12 + *param_5))
                          ((ulonglong)uVar2 + param_2,plVar10[2],param_5,0x2c), cVar7 == '\0')) {
      puVar8 = *(undefined8 **)param_1;
      JVar1 = param_1[8];
      uStack_70 = uStack_70 & 0xff;
      uStack_6c = 0;
      uStack_6b = 0;
      uVar3 = puVar8[2];
      uStack_69 = 0;
      if (JVar1 == (JsonWriter)0x0) {
        if (uVar3 < (ulonglong)puVar8[3]) {
          puVar8[2] = uVar3 + 1;
          if (7 < (ulonglong)puVar8[3]) {
            puVar8 = (undefined8 *)*puVar8;
          }
          *(undefined4 *)((longlong)puVar8 + uVar3 * 2) = 0x2c;
        }
        else {
          std::
          basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
          ::_Reallocate_grow_by<<lambda_3fdb14453883e86a37ebade6a7a0ebb0>,unsigned_short>();
        }
      }
      param_1[8] = (JsonWriter)0x0;
      lStack_50 = -1;
      lVar5 = *plVar10;
      do {
        lStack_50 = lStack_50 + 1;
      } while (*(short *)(lVar5 + lStack_50 * 2) != 0);
      local_58._0_4_ = (undefined4)lVar5;
      local_58._4_4_ = (undefined4)((ulonglong)lVar5 >> 0x20);
      local_78 = (undefined4)local_58;
      uStack_74 = local_58._4_4_;
      uStack_70 = (uint)lStack_50;
      uStack_6c = (undefined1)((ulonglong)lStack_50 >> 0x20);
      uStack_6b = (undefined2)((ulonglong)lStack_50 >> 0x28);
      uStack_69 = (undefined1)((ulonglong)lStack_50 >> 0x38);
      local_58 = lVar5;
      JsonWriter::WriteValue(param_1,&local_78);
      puVar8 = *(undefined8 **)param_1;
      uVar6 = puVar8[2];
      if (uVar6 < (ulonglong)puVar8[3]) {
        puVar8[2] = uVar6 + 1;
        if (7 < (ulonglong)puVar8[3]) {
          puVar8 = (undefined8 *)*puVar8;
        }
        *(undefined4 *)((longlong)puVar8 + uVar6 * 2) = 0x3a;
      }
      else {
        std::
        basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
        ::_Reallocate_grow_by<<lambda_3fdb14453883e86a37ebade6a7a0ebb0>,unsigned_short>();
      }
      uVar11 = local_60;
      cVar7 = (*(code *)**(undefined8 **)(lVar12 + *local_68))(param_1,(ulonglong)uVar2 + param_2);
      if (((*(byte *)((longlong)plVar10 + 0xc) & 1) == 0) || (cVar7 != '\0')) {
        lVar9 = lVar9 + 1;
      }
      else {
        std::
        basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
        ::resize(*(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                   **)param_1,uVar3,(ushort)uVar11);
        param_1[8] = JVar1;
      }
    }
    lVar12 = lVar12 + 8;
  }
  puVar8 = *(undefined8 **)param_1;
  uVar3 = puVar8[2];
  if (uVar3 < (ulonglong)puVar8[3]) {
    puVar8[2] = uVar3 + 1;
    if (7 < (ulonglong)puVar8[3]) {
      puVar8 = (undefined8 *)*puVar8;
    }
    *(undefined4 *)((longlong)puVar8 + uVar3 * 2) = 0x7d;
  }
  else {
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    _Reallocate_grow_by<<lambda_3fdb14453883e86a37ebade6a7a0ebb0>,unsigned_short>();
  }
  param_1[8] = (JsonWriter)0x0;
  return lVar9 != 0;
}

