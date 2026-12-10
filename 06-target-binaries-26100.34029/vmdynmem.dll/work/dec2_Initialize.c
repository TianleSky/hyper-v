////////// Initialize @ 180019a90 (size=1222) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual long __cdecl DynMemDevice::Initialize(struct IVirtualDeviceRepository *
   __ptr64,unsigned __int64,struct IUnknown * __ptr64) __ptr64 */

long __thiscall
DynMemDevice::Initialize
          (DynMemDevice *this,IVirtualDeviceRepository *param_1,__uint64 param_2,IUnknown *param_3)

{
  DynMemDevice *this_00;
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
  *pbVar4;
  undefined1 auVar5 [16];
  DWORD DVar6;
  ulonglong uVar7;
  void *pvVar8;
  PTP_TIMER p_Var9;
  _tlgWrapSz<char> *p_Var10;
  code *pcVar11;
  basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
  *pbVar12;
  _tlgWrapperByVal<4> *p_Var13;
  _tlgWrapperByRef<16> *p_Var14;
  _tlgWrapperByVal<4> *p_Var15;
  DWORD local_98;
  DWORD local_94;
  DynMemDevice *local_90;
  char *local_88;
  DynMemDevice *local_80;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
  local_78 [32];
  undefined8 local_58;
  undefined8 local_50;
  basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
  local_48;
  basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
  local_47;
  
  TraceLoggingRegister_EventRegister_EventSetInformation(&DAT_18004e168);
  DVar6 = ServiceDependencies<IVmbusServices,IVmBios,IVmMemoryTopology,IVmMemoryManagement,IVmVidMemoryManagement,IVmGuestMemoryAccess>
          ::
          Mixin<ConfigurationSchema<Config::Devices::DynamicMemory::DynamicMemoryDevice,256,512,256>::Mixin<VirtualDeviceBaseLegacy>_>
          ::Initialize((Mixin<ConfigurationSchema<Config::Devices::DynamicMemory::DynamicMemoryDevice,256,512,256>::Mixin<VirtualDeviceBaseLegacy>_>
                        *)this,param_1,param_2,param_3);
  if ((int)DVar6 < 0) {
    if (DAT_18004e168 < 3) goto LAB_180019f3a;
    pcVar11 = (code *)(this + 0x48);
    local_94 = 300;
    local_80 = (DynMemDevice *)0x18003e4c0;
    p_Var15 = (_tlgWrapperByVal<4> *)&local_98;
    p_Var14 = (_tlgWrapperByRef<16> *)&local_90;
    p_Var13 = (_tlgWrapperByVal<4> *)&local_94;
    p_Var10 = (_tlgWrapSz<char> *)&local_80;
    local_98 = DVar6;
    local_90 = (DynMemDevice *)pcVar11;
  }
  else {
    pcVar11 = *(code **)(this + 0x118);
    DVar6 = (**(code **)(*(longlong *)pcVar11 + 0x30))(pcVar11,this + 0x590);
    if ((int)DVar6 < 0) {
      if (DAT_18004e168 < 3) goto LAB_180019f3a;
      local_98 = 0x133;
      local_94 = DVar6;
    }
    else {
      pcVar11 = *(code **)(this + 0x120);
      DVar6 = (**(code **)(*(longlong *)pcVar11 + 0x70))(pcVar11,this + 0x5a0);
      if ((int)DVar6 < 0) {
        if (DAT_18004e168 < 3) goto LAB_180019f3a;
        local_98 = 0x13a;
        local_94 = DVar6;
      }
      else {
        pcVar11 = (code *)0x6db6db6db6db6db7;
        uVar7 = (*(longlong *)(this + 0xf8) - *(longlong *)(this + 0xf0) >> 3) * 0x6db6db6db6db6db7;
        if ((uVar7 < 0x81) && ((uVar7 == 0 || (*(longlong *)(this + 0x5a0) == 2)))) {
          plVar1 = *(longlong **)(this + 0x120);
          plVar2 = *(longlong **)(this + 0x130);
          if (plVar1 != (longlong *)0x0) {
            (**(code **)(*plVar1 + 8))(plVar1);
          }
          plVar3 = *(longlong **)(this + 0x720);
          *(longlong **)(this + 0x720) = plVar1;
          if (plVar3 != (longlong *)0x0) {
            (**(code **)(*plVar3 + 0x10))();
          }
          if (plVar2 != (longlong *)0x0) {
            (**(code **)(*plVar2 + 8))(plVar2);
          }
          plVar1 = *(longlong **)(this + 0x718);
          *(longlong **)(this + 0x718) = plVar2;
          if (plVar1 != (longlong *)0x0) {
            (**(code **)(*plVar1 + 0x10))();
          }
          pbVar4 = *(basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
                     **)(this + 0xf8);
          for (pbVar12 = *(basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
                           **)(this + 0xf0); pbVar12 != pbVar4; pbVar12 = pbVar12 + 0x38) {
            std::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ::
            basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                      (local_78,pbVar12);
            local_58 = *(undefined8 *)(pbVar12 + 0x20);
            pcVar11 = (code *)(this + 0x6b0);
            local_50 = *(undefined8 *)(pbVar12 + 0x28);
            local_48 = pbVar12[0x30];
            local_47 = pbVar12[0x31];
            DVar6 = SharedRegionManager::AddRegion((SharedRegionManager *)pcVar11,local_78);
            if ((int)DVar6 < 0) {
              if (DAT_18004e168 < 3) goto LAB_180019f3a;
              local_98 = 0x155;
              local_94 = DVar6;
              goto LAB_180019ef2;
            }
          }
          auVar5 = ZEXT816(0x10) * ZEXT116((byte)this[0x590]);
          pcVar11 = auVar5._0_8_;
          if (auVar5._8_8_ != 0) {
            pcVar11 = (code *)0xffffffffffffffff;
          }
          pvVar8 = operator_new__((__uint64)pcVar11,&std::nothrow);
          *(void **)(this + 0x268) = pvVar8;
          if (pvVar8 == (void *)0x0) {
            DVar6 = 0x8007000e;
            if (DAT_18004e168 < 3) goto LAB_180019f3a;
            local_94 = 0x8007000e;
            local_98 = 0x15f;
          }
          else {
            this_00 = this + -0x18;
            pcVar11 = (code *)this_00;
            DVar6 = CreateProtocolHandler(this_00);
            if ((int)DVar6 < 0) {
              if (DAT_18004e168 < 3) goto LAB_180019f3a;
              local_98 = 0x166;
              local_94 = DVar6;
            }
            else {
              pcVar11 = (code *)this_00;
              DVar6 = TimerSetup(this_00);
              if ((int)DVar6 < 0) {
                if (DAT_18004e168 < 3) goto LAB_180019f3a;
                local_98 = 0x16d;
                local_94 = DVar6;
              }
              else {
                param_2 = 0;
                pcVar11 = PipeConnectionTimerCallback;
                p_Var9 = CreateThreadpoolTimer
                                   (PipeConnectionTimerCallback,this_00,(PTP_CALLBACK_ENVIRON)0x0);
                *(PTP_TIMER *)(this + 0x748) = p_Var9;
                if (p_Var9 == (PTP_TIMER)0x0) {
                  DVar6 = GetLastError();
                  if (0 < (int)DVar6) {
                    DVar6 = DVar6 & 0xffff | 0x80070000;
                  }
                  if ((int)DVar6 < 0) {
                    if (DAT_18004e168 < 3) goto LAB_180019f3a;
                    local_98 = 0x174;
                    local_94 = DVar6;
                    goto LAB_180019ef2;
                  }
                }
                pcVar11 = *(code **)(this + 0x120);
                DVar6 = (**(code **)(*(longlong *)pcVar11 + 0x58))(pcVar11,this + 0x568);
                if (-1 < (int)DVar6) {
                  (**(code **)(**(longlong **)(this + 0x120) + 0x60))
                            (*(longlong **)(this + 0x120),
                             -(ulonglong)(this_00 != (DynMemDevice *)0x0) &
                             (ulonglong)(this + 0x140));
                  return 0;
                }
                if (DAT_18004e168 < 3) goto LAB_180019f3a;
                local_98 = 0x17f;
                local_94 = DVar6;
              }
            }
          }
        }
        else {
          DVar6 = 0x80070032;
          if (DAT_18004e168 < 3) goto LAB_180019f3a;
          local_94 = 0x80070032;
          local_98 = 0x143;
        }
      }
    }
LAB_180019ef2:
    local_80 = this + 0x48;
    local_90 = (DynMemDevice *)0x18003e4c0;
    p_Var15 = (_tlgWrapperByVal<4> *)&local_94;
    p_Var14 = (_tlgWrapperByRef<16> *)&local_80;
    p_Var13 = (_tlgWrapperByVal<4> *)&local_98;
    p_Var10 = (_tlgWrapSz<char> *)&local_90;
    DVar6 = local_94;
  }
  local_88 = "onecore\\vm\\dv\\dm\\vdev\\dll\\dynmemdevice.cpp";
  _tlgWriteTemplate<long___cdecl(_tlgProvider_t_const*___ptr64,void_const*___ptr64,_GUID_const*___ptr64,_GUID_const*___ptr64,unsigned_int,_EVENT_DATA_DESCRIPTOR*___ptr64),&long___cdecl__tlgWriteTransfer_EventWriteTransfer(struct__tlgProvider_t_const*___ptr64,void_const*___ptr64,struct__GUID_const*___ptr64,struct__GUID_const*___ptr64,unsigned_int,struct__EVENT_DATA_DESCRIPTOR*___ptr64),_GUID_const*___ptr64,_GUID_const*___ptr64>
  ::
  Write<_tlgWrapSz<char>,_tlgWrapSz<char>,_tlgWrapperByVal<4>,_tlgWrapperByRef<16>,_tlgWrapperByVal<4>_>
            ((_tlgProvider_t *)pcVar11,&DAT_180045967,(_GUID *)param_2,(_GUID *)param_3,p_Var10,
             (_tlgWrapSz<char> *)&local_88,p_Var13,p_Var14,p_Var15);
LAB_180019f3a:
  Teardown(this);
  return DVar6;
}

