////////// InitiateDump  full-scope: GuestCrashDumpWriter @ 1400b46b8 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl GuestCrashDumpWriter::InitiateDump(unsigned int) __ptr64 */

long __thiscall GuestCrashDumpWriter::InitiateDump(GuestCrashDumpWriter *this,uint param_1)

{
  uint uVar1;
  ushort *puVar2;
  ushort *puVar3;
  LPCWSTR lpFileName;
  uint uVar4;
  undefined8 *puVar5;
  uint *puVar6;
  _GUID *in_R8;
  ushort *in_R9;
  uint uVar7;
  undefined1 auStackY_98 [32];
  ulong uVar8;
  undefined8 in_stack_ffffffffffffff88;
  ulong uVar9;
  undefined8 in_stack_ffffffffffffff90;
  _SECURITY_ATTRIBUTES *in_stack_ffffffffffffff98;
  void *in_stack_ffffffffffffffa0;
  ushort *local_58 [2];
  GuestCrashDumpWriter *local_48;
  uint local_40 [2];
  undefined8 local_38;
  _EVENT_DESCRIPTOR local_30;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStackY_98;
  puVar2 = (ushort *)0x0;
  local_58[0] = (ushort *)0x0;
  local_30.Id = 0x48ac;
  local_30.Version = '\0';
  local_30.Channel = '\x10';
  local_30.Level = '\x01';
  local_30.Opcode = '\0';
  local_30.Task = 0;
  local_30.Keyword = 0x8000000000000000;
  local_40[0] = 0;
  uVar1 = 0;
  local_48 = this;
  uVar4 = param_1;
  if ((*(int *)(this + 0x28) == 0) || (*(int *)(this + 0x30) == 0)) {
    local_40[0] = 1;
    puVar2 = (ushort *)0x0;
  }
  else {
    uVar1 = (**(code **)(**(longlong **)(this + 0x40) + 0x28))();
    uVar9 = (ulong)in_stack_ffffffffffffff90;
    uVar8 = (ulong)in_stack_ffffffffffffff88;
    puVar3 = puVar2;
    if (uVar1 != 0) {
      do {
        uVar7 = (uint)puVar3;
        in_R8 = (_GUID *)(ulonglong)(uVar7 != param_1);
        uVar4 = uVar7;
        (**(code **)(**(longlong **)(this + 0x40) + 0x40))();
        uVar9 = (ulong)in_stack_ffffffffffffff90;
        uVar8 = (ulong)in_stack_ffffffffffffff88;
        puVar3 = (ushort *)(ulonglong)(uVar7 + 1);
      } while (uVar7 + 1 < uVar1);
    }
    if (*(int *)(this + 0x30) == 0) {
      uVar1 = 1;
    }
    else if (*(int *)(this + 0x30) == 1) {
      puVar2 = operator_new(0xa0);
      in_R8 = (_GUID *)0x80;
      memset(puVar2 + 8,0,0x80);
      *(undefined ***)puVar2 = TriageDump64::vftable;
      puVar2[4] = 0;
      puVar2[5] = 0;
      puVar2[6] = 0;
      puVar2[7] = 0;
      puVar2[8] = 0;
      puVar2[9] = 0;
      puVar2[10] = 0;
      puVar2[0xb] = 0;
      puVar2[0xc] = 0;
      puVar2[0xd] = 0;
      puVar2[0xe] = 0;
      puVar2[0xf] = 0;
      puVar2[0x10] = 0;
      puVar2[0x11] = 0;
      puVar2[0x12] = 0;
      puVar2[0x13] = 0;
      puVar2[0x14] = 0;
      puVar2[0x15] = 0;
      puVar2[0x16] = 0;
      puVar2[0x17] = 0;
      puVar2[0x18] = 0;
      puVar2[0x19] = 0;
      puVar2[0x1a] = 0;
      puVar2[0x1b] = 0;
      puVar2[0x1c] = 0;
      puVar2[0x1d] = 0;
      puVar2[0x1e] = 0;
      puVar2[0x1f] = 0;
      puVar2[0x20] = 0;
      puVar2[0x21] = 0;
      puVar2[0x22] = 0;
      puVar2[0x23] = 0;
      puVar2[0x24] = 0;
      puVar2[0x25] = 0;
      puVar2[0x26] = 0;
      puVar2[0x27] = 0;
      puVar2[0x28] = 0;
      puVar2[0x29] = 0;
      puVar2[0x2a] = 0;
      puVar2[0x2b] = 0;
      puVar2[0x2c] = 0;
      puVar2[0x2d] = 0;
      puVar2[0x2e] = 0;
      puVar2[0x2f] = 0;
      puVar2[0x30] = 0;
      puVar2[0x31] = 0;
      puVar2[0x32] = 0;
      puVar2[0x33] = 0;
      puVar2[0x34] = 0;
      puVar2[0x35] = 0;
      puVar2[0x36] = 0;
      puVar2[0x37] = 0;
      puVar2[0x38] = 0;
      puVar2[0x39] = 0;
      puVar2[0x3a] = 0;
      puVar2[0x3b] = 0;
      puVar2[0x3c] = 0;
      puVar2[0x3d] = 0;
      puVar2[0x40] = 0;
      puVar2[0x41] = 0;
      puVar2[0x42] = 0;
      puVar2[0x43] = 0;
      puVar2[0x44] = 0;
      puVar2[0x45] = 0;
      puVar2[0x48] = 0;
      puVar2[0x49] = 0;
      puVar2[0x4a] = 0;
      puVar2[0x4b] = 0;
      puVar2[0x4c] = 0;
      puVar2[0x4d] = 0;
      puVar2[0x4e] = 0;
      puVar2[0x4f] = 0;
      *(uint *)(this + 0x48) = param_1;
      local_40[0] = 2;
      uVar4 = (int)this + 0x38;
      local_58[0] = puVar2;
      uVar1 = (**(code **)(*(longlong *)puVar2 + 8))(puVar2);
      if (-1 < (int)uVar1) {
        local_40[0] = 3;
        local_38 = 0;
        puVar3 = std::_String_val<std::_Simple_types<unsigned_short>_>::_Myptr
                           ((_String_val<std::_Simple_types<unsigned_short>_> *)(this + 8));
        in_R9 = (ushort *)(ulonglong)*(uint *)(this + 0x2c);
        Vml::VmFile::VmFile((VmFile *)&local_38,puVar3,(ulong)in_R8,*(uint *)(this + 0x2c),uVar8,
                            uVar9,in_stack_ffffffffffffff98,in_stack_ffffffffffffffa0);
        local_40[0] = 4;
        puVar5 = &local_38;
        uVar1 = (**(code **)(*(longlong *)puVar2 + 0x10))(puVar2);
        Vml::VmFile::Reset((VmFile *)&local_38,puVar5);
        if ((int)uVar1 < 0) {
          local_40[0] = uVar1;
          lpFileName = (LPCWSTR)std::_String_val<std::_Simple_types<unsigned_short>_>::_Myptr
                                          ((_String_val<std::_Simple_types<unsigned_short>_> *)
                                           (this + 8));
          DeleteFileW(lpFileName);
          Vml::VmFile::Reset((VmFile *)&local_38,puVar5);
          uVar4 = (uint)puVar5;
        }
        else {
          puVar6 = local_40;
          (**(code **)(*(longlong *)puVar2 + 0x18))(puVar2);
          local_30.Id = 0x48aa;
          local_30.Version = '\0';
          local_30.Channel = '\x10';
          local_30.Level = '\x01';
          local_30.Opcode = '\0';
          local_30.Task = 0;
          local_30.Keyword = 0x8000000000000000;
          Vml::VmFile::Reset((VmFile *)&local_38,puVar6);
          uVar1 = 0;
          uVar4 = (uint)puVar6;
        }
      }
    }
    else {
      uVar1 = 0x80070057;
    }
  }
  local_48 = (GuestCrashDumpWriter *)(**(code **)(*(longlong *)(*(longlong *)this + 0x10) + 8))();
  local_58[0] = (ushort *)(*(code *)**(undefined8 **)(*(longlong *)this + 0x10))();
  VmEventWriteAndReport<unsigned_short_const*___ptr64,unsigned_short_const*___ptr64,unsigned_int&___ptr64>
            (&local_30,uVar4,in_R8,in_R9,local_58,(ushort **)&local_48,local_40);
  if (puVar2 != (ushort *)0x0) {
    (*(code *)**(undefined8 **)puVar2)(puVar2,1);
  }
  return uVar1;
}

