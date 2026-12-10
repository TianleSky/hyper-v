
////////// entry @ 1400ee010 //////////

void entry(_DRIVER_OBJECT *param_1,_UNICODE_STRING *param_2)

{
  __security_init_cookie();
  DriverEntry(param_1,param_2);
  return;
}


////////// DriverEntry @ 1400ee440 //////////

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong DriverEntry(_DRIVER_OBJECT *param_1,_UNICODE_STRING *param_2)

{
  _DRIVER_OBJECT *p_Var1;
  char cVar2;
  uint uVar3;
  undefined **ppuVar4;
  _ACL *p_Var5;
  undefined8 *puVar6;
  ulonglong uVar7;
  _UNICODE_STRING *p_Var8;
  _DRIVER_OBJECT *p_Var9;
  _VHD_GLOBAL_POLICY *p_Var10;
  longlong lVar11;
  ulonglong uVar12;
  undefined8 in_stack_fffffffffffffef8;
  undefined4 local_e8;
  undefined4 local_e4;
  code *local_e0;
  code *local_d8;
  undefined8 local_d0;
  code *local_c8;
  code *local_c0;
  undefined4 local_a8;
  undefined4 local_a4;
  uint local_a0;
  undefined4 local_9c;
  undefined4 local_90;
  undefined1 local_8c;
  code *local_70;
  code *local_60;
  code *local_48;
  code *local_40;
  undefined4 local_30;
  
  uVar3 = (uint)((ulonglong)in_stack_fffffffffffffef8 >> 0x20);
  memset(&local_e8,0,0xd0);
  VhdmpDriverObject = param_1;
  McGenEventRegister_EtwRegister();
  wil_InitializeFeatureStaging();
  p_Var10 = (_VHD_GLOBAL_POLICY *)0x0;
  uVar3 = ExInitializeLookasideListEx
                    (&VhdmpTraceBuffers,0,0,0x200,(ulonglong)uVar3 << 0x20,0x200,0x74444856,0);
  uVar12 = (ulonglong)uVar3;
  if (-1 < (int)uVar3) {
    VhdmpTraceBuffersInitialized = '\x01';
    p_Var8 = param_2;
    uVar3 = VhdmpiInitializeGlobalPolicyData(param_2,p_Var10);
    uVar12 = (ulonglong)uVar3;
    if (-1 < (int)uVar3) {
      ppuVar4 = &Parsers;
      lVar11 = 3;
      do {
        uVar3 = *(uint *)(*ppuVar4 + 0x24);
        if (uVar3 < VhdmpiMaximumTransferLength) {
          VhdmpiMaximumTransferLength = uVar3;
        }
        uVar3 = *(uint *)(*ppuVar4 + 0x30);
        if (VhdmpiMaximumSrbContextSize < uVar3) {
          VhdmpiMaximumSrbContextSize = uVar3;
        }
        ppuVar4 = ppuVar4 + 1;
        lVar11 = lVar11 + -1;
      } while (lVar11 != 0);
      p_Var5 = VhdmpiCreateNonGenericSecurityDescriptorFromSddlString
                         ((ulonglong)p_Var8,0,&VhdmpiVhdSecurityDescriptor);
      uVar12 = (ulonglong)p_Var5 & 0xffffffff;
      if (-1 < (int)p_Var5) {
        p_Var5 = VhdmpiCreateNonGenericSecurityDescriptorFromSddlString
                           ((ulonglong)p_Var8,lVar11,&VhdmpiIsoSecurityDescriptor);
        uVar12 = (ulonglong)p_Var5 & 0xffffffff;
        if (-1 < (int)p_Var5) {
          VhdmpiInitializeVhdScsiParser();
          VhdmpiInitializeIsoScsiParser();
          _VhdmpBackingStoreHashTableLock = 0;
          _DAT_14008b280 = 0xffffffffffffffff;
          puVar6 = &VhdmpBackingStoreHashTable;
          lVar11 = 0x100;
          do {
            puVar6[1] = puVar6;
            *puVar6 = puVar6;
            puVar6 = puVar6 + 2;
            lVar11 = lVar11 + -1;
          } while (lVar11 != 0);
          KeInitializeSpinLock(&VhdmpSurfaceTableLock);
          uVar7 = VhdmpiInitializeGlobalData();
          uVar12 = uVar7 & 0xffffffff;
          if (-1 < (int)uVar7) {
            memset(&ZeroToken,0,0x200);
            _ZeroToken = 0x100ffff;
            _DAT_14008e046 = 0xf801;
            _VhdmpiEmptyISOBackingStore = &IsoParser;
            _DAT_14008d900 = 0x800;
            _DAT_14008d904 = 0x800;
            _DAT_14008dff0 = &DAT_14008dfe8;
            _DAT_14008dfe8 = &DAT_14008dfe8;
            DAT_14008b290 = &VhdSetList;
            VhdSetList = &VhdSetList;
            DAT_14008d8f8 = 1;
            _DAT_14008dd20 = 0;
            _DAT_14008dd28 = 0xffffffffffffffff;
            _DAT_14008db40 = 0;
            _DAT_14008db48 = 0xffffffffffffffff;
            _DAT_14008dcf0 = 0;
            _DAT_14008dcf8 = 0xffffffffffffffff;
            _DAT_14008db50 = 1;
            _DAT_14008db60 = 1;
            _DAT_14008b298 = 0;
            _DAT_14008b2a0 = 0xffffffffffffffff;
            uVar3 = VhdmpiInitializeThreadPool();
            uVar12 = (ulonglong)uVar3;
            if (-1 < (int)uVar3) {
              uVar7 = VhdmpiInitializeSrbExtensionWorkQueues();
              uVar12 = uVar7 & 0xffffffff;
              if (-1 < (int)uVar7) {
                uVar3 = VhdmpiInitializePrefetchEngine();
                uVar12 = (ulonglong)uVar3;
                if (-1 < (int)uVar3) {
                  local_e8 = 0xd0;
                  local_e0 = VhdmpInitialize;
                  local_d0 = 0;
                  local_d8 = VhdmpStartIo;
                  local_c8 = VhdmpFindAdapter;
                  local_c0 = VhdmpResetBus;
                  local_60 = VhdmpFreeAdapterResources;
                  local_48 = VhdmpInitializeTracing;
                  local_40 = VhdmpCleanupTracing;
                  local_70 = VhdmpAdapterControl;
                  local_30 = 5;
                  local_a8 = 0x70;
                  local_a0 = VhdmpiSrbExtensionSize(0);
                  local_a4 = 0x18;
                  local_9c = 0;
                  local_90 = 0x1010002;
                  local_8c = 1;
                  local_e4 = 0;
                  uVar3 = StorPortInitialize(param_1,param_2,&local_e8,0);
                  uVar12 = (ulonglong)uVar3;
                  if ((4 < DAT_140088708) && (cVar2 = _tlgKeywordOn(0x140088708,1), cVar2 != '\0'))
                  {
                    TraceEvents("DriverEntry",0x2de,4,1,
                                "VhdmpDriverEntry: StorPortInitialize returned 0x%08x");
                  }
                  if (-1 < (int)uVar3) {
                    lVar11 = 0x1c;
                    p_Var9 = param_1 + 0x70;
                    do {
                      *(undefined8 *)(p_Var9 + (0x14008e1d0 - (longlong)param_1)) =
                           *(undefined8 *)p_Var9;
                      *(code **)p_Var9 = VhdmpFirstLevelIrpHandler;
                      p_Var1 = VhdmpDriverObject;
                      p_Var9 = p_Var9 + 8;
                      lVar11 = lVar11 + -1;
                    } while (lVar11 != 0);
                    StorportDriverUnload = *(_func_void__DRIVER_OBJECT_ptr **)(param_1 + 0x68);
                    *(code **)(param_1 + 0x68) = VhdmpiDriverUnload;
                    ObfReferenceObject(p_Var1);
                    return uVar12;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  VhdmpiDriverUnload(param_1);
  return uVar12;
}

