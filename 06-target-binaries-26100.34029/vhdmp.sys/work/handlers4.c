
////////// VhdmpiAllocateSurface @ 1400b6424 //////////

/* long __cdecl VhdmpiAllocateSurface(struct _VHD_SURFACE * __ptr64 * __ptr64) */

long __cdecl VhdmpiAllocateSurface(_VHD_SURFACE **param_1)

{
  _VHD_SURFACE *p_Var1;
  char cVar2;
  long lVar3;
  _VHD_SURFACE *p_Var4;
  
  p_Var4 = (_VHD_SURFACE *)ExAllocatePool2(0x40,0x640,0x75444856);
  if (p_Var4 == (_VHD_SURFACE *)0x0) {
    if (2 < DAT_140088708) {
      cVar2 = _tlgKeywordOn(0x140088708,0x40);
      if (cVar2 != '\0') {
        TraceEvents("VhdmpiAllocateSurface",0x9f9,2,0x40,
                    "VhdmpiSurfaceVirtualDisk: failed to alloc surface structure");
      }
    }
    lVar3 = -0x3fffff66;
  }
  else {
    ExInitializeRundownProtection(p_Var4 + 0x50);
    KeInitializeEvent(p_Var4 + 0x148,0,0);
    KeInitializeTimer(p_Var4 + 0x160);
    KeInitializeDpc(p_Var4 + 0x1a0,VhdmpiCompletionTimerExpired,p_Var4);
    KeInitializeEvent(p_Var4 + 0x68,0,0);
    KeInitializeEvent(p_Var4 + 0x80,0,0);
    VhdmpiInitializePassiveLock((undefined8 *)(p_Var4 + 0x118));
    VhdmpiInitializePassiveLock((undefined8 *)(p_Var4 + 0x130));
    p_Var1 = p_Var4 + 0x610;
    ExInitializeRundownProtection(p_Var1);
    ExWaitForRundownProtectionRelease(p_Var1);
    ExRundownCompleted(p_Var1);
    VhdmpiInitializePassiveLock((undefined8 *)(p_Var4 + 0x600));
    *(undefined8 *)(p_Var4 + 0x248) = 0;
    *(undefined4 *)(p_Var4 + 0x268) = 1;
    *(code **)(p_Var4 + 600) = VhdmpiSrbExtensionWorkerRoutine;
    *(_VHD_SURFACE **)(p_Var4 + 0x260) = p_Var4 + 0x248;
    DvInitializeWorkQueue((undefined8 *)(p_Var4 + 0x240));
    lVar3 = 0;
    *(undefined4 *)(p_Var4 + 0x1f8) = 0x103;
    *(undefined4 *)(p_Var4 + 500) = 3;
    *param_1 = p_Var4;
  }
  return lVar3;
}


////////// VhdmpiInitializeScsiStateForSurface @ 1400b7520 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* long __cdecl VhdmpiInitializeScsiStateForSurface(struct _VHD_SURFACE * __ptr64,struct
   _VHD_VIRTUAL_DISK * __ptr64) */

long __cdecl VhdmpiInitializeScsiStateForSurface(_VHD_SURFACE *param_1,_VHD_VIRTUAL_DISK *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined **ppuVar3;
  ulonglong uVar4;
  undefined1 uVar5;
  char cVar6;
  uint uVar7;
  int iVar8;
  undefined8 uVar9;
  _FILE_OBJECT *p_Var10;
  undefined1 auStackY_108 [32];
  _FILE_OBJECT *local_c8;
  __uint64 local_c0;
  _VHD_VIRTUAL_DISK *local_b8;
  undefined4 local_b0;
  undefined4 uStack_ac;
  undefined4 local_a8;
  ulonglong local_a0;
  undefined8 uStack_98;
  longlong local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined4 local_50;
  ulonglong local_48;
  
  local_48 = __security_cookie ^ (ulonglong)auStackY_108;
  local_c0 = 0;
  local_70 = 0;
  p_Var10 = (_FILE_OBJECT *)0x0;
  local_b0 = 0;
  uStack_ac = 0;
  local_a8 = 0;
  local_58 = 0;
  local_50 = 0;
  local_b8 = param_2 + 0x80;
  local_c8 = (_FILE_OBJECT *)0x0;
  local_a0 = 0;
  uStack_98 = 0;
  local_90 = 0;
  uStack_88 = 0;
  local_80 = 0;
  uStack_78 = 0;
  local_68 = 0;
  uStack_60 = 0;
  VhdmpiAcquirePassiveLockShared(local_b8);
  plVar1 = *(longlong **)(param_2 + 0x90);
  lVar2 = *plVar1;
  local_a0 = (**(code **)(lVar2 + 0xa0))(plVar1);
  uVar7 = (**(code **)(lVar2 + 0xe8))(plVar1);
  if (uVar7 == 0) {
    uVar7 = 0x200000;
  }
  ppuVar3 = (undefined **)*plVar1;
  if (ppuVar3 != &IsoParser) {
    uStack_98 = (ulonglong)uVar7 << 0x20;
  }
  else {
    uStack_98 = CONCAT44(uVar7,1);
  }
  local_90 = plVar1[8];
  uStack_88 = CONCAT71(uStack_88._1_7_,(char)((uint)*(undefined4 *)(param_1 + 0x38) >> 8)) &
              0xffffffffffffff01;
  if (*(code **)(lVar2 + 0x1d8) != (code *)0x0) {
    uVar5 = (**(code **)(lVar2 + 0x1d8))(9);
    uStack_88._0_2_ = CONCAT11(uVar5,(undefined1)uStack_88);
  }
  uStack_88 = CONCAT44(CONCAT31(uStack_88._5_3_,*(undefined1 *)((longlong)plVar1 + 0x70c)),
                       CONCAT13(DAT_14008f35c == '\0',
                                CONCAT12(DAT_14008f35d == '\0',(undefined2)uStack_88)));
  (**(code **)(lVar2 + 0xe0))(plVar1,&local_80);
  uVar7 = *(uint *)(param_1 + 0x38);
  local_70 = CONCAT44(local_70._4_4_,*(undefined4 *)(lVar2 + 0x24));
  uStack_88._0_7_ = CONCAT25(1,(uint5)uStack_88);
  if ((uVar7 >> 0x12 & 1) == 0) {
    iVar8 = 0;
    if ((uVar7 >> 8 & 1) == 0) {
      uVar9 = VhdmpiPinFile((undefined *)plVar1,'\x01',(void **)0x0,&local_c8);
      p_Var10 = local_c8;
      iVar8 = (int)uVar9;
      if (iVar8 < 0) goto LAB_1400b7713;
      uStack_ac = 0;
      local_a8 = 0;
      local_b0 = 4;
      iVar8 = VhdmpiSendSyncFSIoControlToFile
                        ((_VHD_FILE_WRAPPER *)0x0,0x90388,local_c8,&local_b0,0xc,&local_68,0x1c,
                         &local_c0);
      uVar4 = uStack_88;
      if (iVar8 < 0) {
        if (iVar8 == -0x3fffff66) goto LAB_1400b7713;
        if (4 < DAT_140088708) {
          uVar7 = 0x10;
          cVar6 = _tlgKeywordOn(0x140088708,0x10);
          if (cVar6 != '\0') {
            TraceEvents("VhdmpiInitializeScsiStateForSurface",0x13e5,uVar7 - 0xc,uVar7,
                        "FSCTL_VIRTUAL_STORAGE_QUERY_PROPERTY failed for virtual disk %p: 0x%08x");
          }
        }
        iVar8 = 0;
      }
      else {
        if (local_c0 < 0x1c) {
          iVar8 = -0x3fffff3d;
          goto LAB_1400b7713;
        }
        if (uStack_60._4_4_ == 2) {
          uStack_88._0_6_ = CONCAT15(1,(uint5)uStack_88);
        }
        else {
          uStack_88._0_6_ = (uint6)(uint5)uStack_88;
        }
        uStack_88._7_1_ = SUB81(uVar4,7);
        if (local_58._4_4_ == 2) {
          uStack_88._0_7_ = CONCAT16(1,(uint6)uStack_88);
        }
        else {
          uStack_88._0_7_ = (uint7)(uint6)uStack_88;
        }
        if (5 < DAT_140088708) {
          uVar7 = 0x10;
          cVar6 = _tlgKeywordOn(0x140088708,0x10);
          if (cVar6 != '\0') {
            TraceEvents("VhdmpiInitializeScsiStateForSurface",0x13dd,uVar7 - 0xb,uVar7,
                        "FSCTL_VIRTUAL_STORAGE_QUERY_PROPERTY succeeded for virtual disk %p: WriteCacheEnabled = %c, SupportsFUA = %c"
                       );
          }
        }
      }
    }
  }
  else {
    uStack_88 = CONCAT26(uStack_88._6_2_,CONCAT15(-((uVar7 & 0x80000) != 0),(uint5)uStack_88)) &
                0xffff01ffffffffff;
    iVar8 = 0;
    if ((uVar7 >> 0x14 & 1) != 0) {
      uStack_88._0_7_ = CONCAT16(1,(uint6)uStack_88);
      iVar8 = 0;
    }
  }
  if (*(code **)(*plVar1 + 0x230) != (code *)0x0) {
    cVar6 = (**(code **)(*plVar1 + 0x230))(plVar1,0);
    uVar5 = uStack_88._7_1_;
    if (cVar6 != '\0') {
      uVar5 = 1;
    }
    uStack_88 = CONCAT17(uVar5,(uint7)uStack_88);
  }
  VhdmpiInitializeScsiState((ulonglong *)(param_1 + 0x290),&local_a0);
  if (ppuVar3 == &IsoParser) {
    VhdmpiSetInitialScsiStateMediaState
              ((longlong)(param_1 + 0x290),plVar1 != (longlong *)&VhdmpiEmptyISOBackingStore);
  }
  KeInitializeTimer(param_1 + 0x530);
  KeInitializeDpc(param_1 + 0x570,VhdmpiScsiTimerDpc,param_1);
  param_1[0x5b0] = (_VHD_SURFACE)0x0;
LAB_1400b7713:
  if ((p_Var10 != (_FILE_OBJECT *)0x0) && (plVar1 != (longlong *)&VhdmpiEmptyISOBackingStore)) {
    VhdmpiFileWrapperUnpinFile((_VHD_FILE_WRAPPER *)(plVar1 + 9),1);
  }
  VhdmpiReleasePassiveLockShared(local_b8);
  return iVar8;
}


////////// AeAllocateTimer @ 140056b0c //////////

undefined8 * AeAllocateTimer(undefined8 param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)ExAllocatePool2(0x40,0x90,0x69744541);
  if (puVar1 != (undefined8 *)0x0) {
    KeInitializeTimer(puVar1 + 2);
    KeInitializeDpc(puVar1 + 10,VhdmpiAeTimerDpcRoutine,puVar1);
    puVar1[1] = 0;
    *puVar1 = param_1;
  }
  return puVar1;
}


////////// EnableFlushTimer @ 140060390 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void EnableFlushTimer(longlong param_1,ulonglong param_2)

{
  undefined1 auStack_48 [32];
  undefined8 local_28;
  undefined8 local_20;
  ulonglong local_18;
  
  if (param_1 != 0) {
    local_18 = __security_cookie ^ (ulonglong)auStack_48;
    local_28 = 0;
    local_20 = 0xffffffffffffffff;
    ExSetTimer(param_1,(param_2 & 0xffffffff) * -10000,0,&local_28);
  }
  return;
}


////////// VhdmpiCTLogInitTracking @ 140023b60 //////////

void VhdmpiCTLogInitTracking(longlong param_1)

{
  KeInitializeSpinLock(param_1 + 0x748);
  *(undefined8 *)(param_1 + 0x750) = 0;
  *(undefined8 *)(param_1 + 0x758) = 0xffffffffffffffff;
  *(undefined8 *)(param_1 + 0x740) = 2;
  *(undefined8 *)(param_1 + 0x760) = 0;
  *(undefined8 *)(param_1 + 0x768) = 0xffffffffffffffff;
  *(code **)(param_1 + 0x668) = VhdmpiCTLogChangeStateToError;
  *(undefined4 *)(param_1 + 0x670) = 0;
  *(undefined4 *)(param_1 + 0x660) = 1;
  *(code **)(param_1 + 0x650) = VhdmpiMultiTriggerThreadPoolWorkerRoutine;
  *(undefined8 **)(param_1 + 0x658) = (undefined8 *)(param_1 + 0x640);
  *(undefined8 *)(param_1 + 0x640) = 0;
  *(code **)(param_1 + 0x630) = VhdmpiCTLogSrbProcessingRoutine;
  *(undefined4 *)(param_1 + 0x638) = 0;
  *(undefined4 *)(param_1 + 0x628) = 1;
  *(code **)(param_1 + 0x618) = VhdmpiMultiTriggerThreadPoolWorkerRoutine;
  *(undefined8 **)(param_1 + 0x620) = (undefined8 *)(param_1 + 0x608);
  *(undefined8 *)(param_1 + 0x608) = 0;
  *(code **)(param_1 + 0x810) = VhdmpiCTFlushBuffersRoutine;
  *(undefined4 *)(param_1 + 0x818) = 0;
  *(undefined4 *)(param_1 + 0x808) = 1;
  *(code **)(param_1 + 0x7f8) = VhdmpiMultiTriggerThreadPoolWorkerRoutine;
  *(undefined8 **)(param_1 + 0x800) = (undefined8 *)(param_1 + 0x7e8);
  *(undefined8 *)(param_1 + 0x7e8) = 0;
  *(undefined1 *)(param_1 + 0x820) = 0;
  *(undefined4 *)(param_1 + 0x844) = 0;
  *(undefined8 *)(param_1 + 0x848) = 0;
  *(undefined2 *)(param_1 + 0x850) = 0;
  *(undefined4 *)(param_1 + 0x854) = 1;
  *(undefined8 *)(param_1 + 0x858) = 0;
  *(undefined8 *)(param_1 + 0x868) = 0xffffffffffffffff;
  *(undefined4 *)(param_1 + 0x860) = 0;
  *(undefined8 *)(param_1 + 0x870) = 0;
  *(undefined8 *)(param_1 + 0x878) = 0;
  *(undefined8 *)(param_1 + 0x880) = 0;
  *(undefined8 *)(param_1 + 0x888) = 0;
  *(undefined8 *)(param_1 + 0x890) = 0xffffffffffffffff;
  *(undefined1 *)(param_1 + 0x958) = 0;
  *(undefined4 *)(param_1 + 0x95c) = 0;
  *(undefined4 *)(param_1 + 0x960) = 0;
  *(undefined4 *)(param_1 + 0x964) = 0;
  *(undefined4 *)(param_1 + 0x968) = 0;
  *(undefined4 *)(param_1 + 0x96c) = 0;
  KeInitializeTimerEx(param_1 + 0x898,0);
  KeInitializeDpc(param_1 + 0x8d8,VhdmpiCTServerTimeoutHandler,param_1);
  *(undefined4 *)(param_1 + 0x938) = 1;
  *(code **)(param_1 + 0x928) = VhdmpiCTServerTimeoutWorkerRoutine;
  *(undefined8 **)(param_1 + 0x930) = (undefined8 *)(param_1 + 0x918);
  *(undefined8 *)(param_1 + 0x918) = 0;
  KeInitializeEvent(param_1 + 0x940,0,1);
  return;
}


////////// VhdmpiAdapterPnp @ 1400b3ca0 //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* long __cdecl VhdmpiAdapterPnp(struct _DEVICE_OBJECT * __ptr64,struct _IRP * __ptr64) */

long __cdecl VhdmpiAdapterPnp(_DEVICE_OBJECT *param_1,_IRP *param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  
  bVar2 = false;
  cVar1 = *(char *)(*(longlong *)(param_2 + 0xb8) + 1);
  if (cVar1 == '\0') {
    bVar2 = true;
  }
  else if (cVar1 == '\x01') {
    if ((VhdmpAdapterExtension != (_VHD_ADAPTER_EXTENSION *)0x0) && (VhdmpControlExtension != 0)) {
      *(undefined1 *)(VhdmpControlExtension + 0xd8) = 1;
      LOCK();
      UNLOCK();
      if (0 < *(longlong *)(VhdmpControlExtension + 0xd0)) {
        *(undefined4 *)(param_2 + 0x30) = 0x80000011;
        IofCompleteRequest(param_2,0);
        return -0x7fffffef;
      }
    }
  }
  else if (((cVar1 == '\x03') && (VhdmpAdapterExtension != (_VHD_ADAPTER_EXTENSION *)0x0)) &&
          (VhdmpControlExtension != 0)) {
    *(undefined1 *)(VhdmpControlExtension + 0xd8) = 0;
  }
  iVar3 = (*DAT_14008e318)();
  if (((iVar3 < 0) && (bVar2)) && (VhdmpAdapterExtension != (_VHD_ADAPTER_EXTENSION *)0x0)) {
    VhdmpiUnregisterWithRootEnumerator(VhdmpAdapterExtension);
  }
  return iVar3;
}


////////// VhdmpiExecuteScsiRequestWorkItem @ 1400b34a0 //////////

void VhdmpiExecuteScsiRequestWorkItem(longlong param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  
  puVar4 = *(undefined8 **)(param_1 + 0x28);
  *(undefined8 *)(param_1 + 0x28) = 0;
  while (puVar4 != (undefined8 *)0x0) {
    plVar1 = puVar4 + -0x13;
    puVar2 = (undefined8 *)*puVar4;
    puVar4[-0x12] = *(undefined8 *)(param_1 + -0x908);
    uVar3 = VhdmpiExecuteScsiRequest(plVar1);
    puVar4 = puVar2;
    if ((byte)uVar3 != 0) {
      VhdmpiCompleteScsiRequest(plVar1,(byte)uVar3);
      VhdmpiCompleteRequestToInitiator((longlong)plVar1);
    }
  }
  return;
}

