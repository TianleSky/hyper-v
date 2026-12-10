
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl ICKvpExchangeVdevDevice::Initialize(struct IVirtualDeviceRepository
   * __ptr64,unsigned __int64,struct IUnknown * __ptr64) __ptr64 */

long __thiscall
ICKvpExchangeVdevDevice::Initialize
          (ICKvpExchangeVdevDevice *this,IVirtualDeviceRepository *param_1,__uint64 param_2,
          IUnknown *param_3)

{
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar1;
  code *pcVar2;
  longlong *plVar3;
  uchar uVar4;
  uint uVar5;
  int iVar6;
  long lVar7;
  undefined7 extraout_var;
  ICKvpExchangeParent *this_00;
  undefined8 uVar8;
  size_t sVar9;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar10;
  ushort *puVar11;
  ushort *puVar12;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *pbVar13;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  *this_01;
  longlong *plVar14;
  longlong *plVar15;
  ushort *puVar16;
  IVmManagementAccess *pIVar17;
  ushort *puVar18;
  ushort *puVar19;
  void *unaff_retaddr;
  _GUID local_38;
  
  uVar5 = ServiceDependencies<ISecurityManager,IVmbusServices,IVmManagementAccess,IVmMemoryManagement,IVmPartitionServices>
          ::
          Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
          ::Initialize((Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
                        *)this,param_1,param_2,param_3);
  if ((int)uVar5 < 0) {
    param_3 = (IUnknown *)(ulonglong)uVar5;
    wil::details::in1diag3::Return_Hr
              (unaff_retaddr,0x11a,"onecore\\vm\\ic\\vdev\\common\\ICVdevDevice.h",uVar5);
  }
  else {
    this[0x58] = this[0x98];
    *(undefined4 *)(this + 0x88) = *(undefined4 *)(this + 0x90);
    uVar5 = 0;
  }
  if ((int)uVar5 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x74,
               "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangevdevdevice.cpp",uVar5);
  }
  uVar4 = VmlIsDebugTraceEnabled(0xc102);
  if ((int)CONCAT71(extraout_var,uVar4) != 0) {
    VmlDebugTrace(0xc102,
                  L"[ICKvpExchangeVdevDevice::Initialize] VDEV Initialize (Plugin) - PartitionId:  0x%I64X\n"
                  ,param_2,param_3);
  }
  iVar6 = (**(code **)(*(longlong *)
                        (-(ulonglong)(*(ulonglong *)(this + 200) != 0) & *(ulonglong *)(this + 200))
                      + 0x60))();
  if (iVar6 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x7b,
               "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangevdevdevice.cpp",iVar6);
  }
  this_00 = operator_new(0xb8);
  memset(this_00,0,0xb8);
  local_38._0_8_ = *(undefined8 *)(this + 0x68);
  local_38.Data4 = *(uchar (*) [8])(this + 0x70);
  pIVar17 = (IVmManagementAccess *)
            (-(ulonglong)(*(ulonglong *)(this + 0xd8) != 0) & *(ulonglong *)(this + 0xd8));
  uVar8 = ICKvpExchangeParent::ICKvpExchangeParent
                    (this_00,(IVmPartitionServices *)
                             (-(ulonglong)(*(ulonglong *)(this + 0xe8) != 0) &
                             *(ulonglong *)(this + 0xe8)),pIVar17,&local_38);
  *(undefined8 *)(this + 0x20) = uVar8;
  lVar7 = ICVdevDeviceBase::InitializeParent
                    ((ICVdevDeviceBase *)this,
                     (IVmbusServices *)
                     (-(ulonglong)(*(ulonglong *)(this + 0xd0) != 0) & *(ulonglong *)(this + 0xd0)))
  ;
  if (lVar7 < 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x81,
               "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangevdevdevice.cpp",lVar7);
  }
  this_01 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              **)(this + 0xa0);
  pbVar1 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
             **)(this + 0xa8);
  while( true ) {
    if (this_01 == pbVar1) {
      StageKvpItems(this + -0x18);
      plVar14 = (longlong *)**(undefined8 **)(this + 0xb8);
      while (*(char *)((longlong)plVar14 + 0x19) == '\0') {
        puVar11 = (ushort *)(plVar14 + 5);
        puVar12 = (ushort *)(plVar14 + 0x16);
        if (7 < (ulonglong)plVar14[0x19]) {
          puVar12 = *(ushort **)puVar12;
        }
        puVar18 = (ushort *)(plVar14 + 0x12);
        if (7 < (ulonglong)plVar14[0x15]) {
          puVar18 = *(ushort **)puVar18;
        }
        puVar19 = (ushort *)(plVar14 + 0xe);
        if (7 < (ulonglong)plVar14[0x11]) {
          puVar19 = *(ushort **)puVar19;
        }
        puVar16 = (ushort *)(plVar14 + 10);
        if (7 < (ulonglong)plVar14[0xd]) {
          puVar16 = *(ushort **)puVar16;
        }
        pIVar17 = (IVmManagementAccess *)CONCAT71((int7)((ulonglong)pIVar17 >> 8),(uchar)plVar14[9])
        ;
        if (7 < (ulonglong)plVar14[8]) {
          puVar11 = *(ushort **)puVar11;
        }
        lVar7 = SetGuestIpAddressInformation
                          (this + 0xf0,puVar11,(uchar)plVar14[9],
                           (uint)*(byte *)((longlong)plVar14 + 0x49),puVar16,puVar19,puVar18,puVar12
                          );
        if (lVar7 < 0) {
          wil::details::in1diag3::_Log_Hr(unaff_retaddr,0x4ee,(char *)pIVar17,lVar7);
        }
        plVar3 = (longlong *)plVar14[2];
        if (*(char *)(plVar14[2] + 0x19) == '\0') {
          do {
            plVar14 = plVar3;
            plVar3 = (longlong *)*plVar14;
          } while (*(char *)(*plVar14 + 0x19) == '\0');
        }
        else {
          plVar3 = (longlong *)plVar14[1];
          plVar15 = plVar14;
          while ((plVar14 = plVar3, *(char *)((longlong)plVar14 + 0x19) == '\0' &&
                 (plVar15 == (longlong *)plVar14[2]))) {
            plVar15 = plVar14;
            plVar3 = (longlong *)plVar14[1];
          }
        }
      }
      return 0;
    }
    pbVar13 = this_01;
    if (7 < *(ulonglong *)(this_01 + 0x18)) {
      pbVar13 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                  **)this_01;
    }
    sVar9 = wcsnlen((wchar_t *)pbVar13,0x100);
    uVar5 = (int)sVar9 + 1;
    if ((0x100 < uVar5) || (uVar5 == 1)) break;
    pbVar13 = this_01 + 0x20;
    pbVar10 = pbVar13;
    if (7 < *(ulonglong *)(this_01 + 0x38)) {
      pbVar10 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                  **)pbVar13;
    }
    sVar9 = wcsnlen((wchar_t *)pbVar10,0x400);
    if (0x400 < (int)sVar9 + 1U) break;
    pbVar10 = std::
              map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
              ::operator[]((map<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>,std::less<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_>,std::allocator<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,std::basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>_>_>_>
                            *)(this + 0x100),
                           (basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
                            *)this_01);
    if (pbVar10 != pbVar13) {
      pIVar17 = *(IVmManagementAccess **)(this_01 + 0x30);
      if (7 < *(ulonglong *)(this_01 + 0x38)) {
        pbVar13 = *(basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                    **)pbVar13;
      }
      std::
      basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
      ::assign(pbVar10,(ushort *)pbVar13,(__uint64)pIVar17);
    }
    this_01 = this_01 + 0x40;
  }
  puVar11 = std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::c_str(this_01 + 0x20);
  puVar12 = std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::c_str(this_01);
  lVar7 = wil::verify_hresult<long>(-0x7ff8ffa9);
  wil::details::in1diag3::Throw_HrMsg
            (unaff_retaddr,0x8b,
             "onecore\\vm\\ic\\features\\kvpexchange\\vdev\\ickvpexchangevdevdevice.cpp",lVar7,
             "%ls:%ls",puVar12,puVar11);
  pcVar2 = (code *)swi(3);
  lVar7 = (*pcVar2)();
  return lVar7;
}

