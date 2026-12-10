
////////// VhdmpHwStateChangeCallback @ 140034910 //////////

/* void __cdecl VhdmpHwStateChangeCallback(void * __ptr64,void * __ptr64,short,void *
   __ptr64,unsigned long) */

void __cdecl
VhdmpHwStateChangeCallback(void *param_1,void *param_2,short param_3,void *param_4,ulong param_5)

{
  ulonglong uVar1;
  longlong lVar2;
  char cVar3;
  undefined1 uVar4;
  long lVar5;
  _VHD_SURFACE *p_Var6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulong local_res10 [2];
  undefined8 local_38;
  
  local_38 = 0;
  local_res10[0] = 0;
  lVar5 = VhdmpiStorportStatusToNtStatus(param_5);
  if (4 < DAT_140088708) {
    cVar3 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar3 != '\0') {
      TraceEvents("VhdmpHwStateChangeCallback",0x129c,4,0x10,
                  "Received HwStateChangeCallback on surface %p");
    }
  }
  KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
  lVar2 = VhdmpAdapterExtension;
  *(uint *)((longlong)param_2 + 0x38) = *(uint *)((longlong)param_2 + 0x38) | 0x20;
  KeReleaseSpinLock(lVar2 + 0x30);
  if (lVar5 < 0) {
    if (3 < DAT_140088708) {
      cVar3 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar3 != '\0') {
        TraceEvents("VhdmpHwStateChangeCallback",0x12b1,3,0x10,
                    "Targeted scan on (%u,%u,%u) failed with 0x%x");
      }
    }
    VhdmpiCancelSurfaceDiskRequestAndRelease((longlong)param_2,lVar5);
  }
  else {
    VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)param_2,'\0');
  }
  uVar4 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
  uVar8 = 1;
  uVar9 = 0;
  uVar1 = VhdmpAdapterExtension + 0x20;
  for (uVar7 = *(ulonglong *)(VhdmpAdapterExtension + 0x28); uVar7 != uVar1;
      uVar7 = *(ulonglong *)(uVar7 + 8)) {
    if ((*(longlong *)(uVar7 + 0x10) != 0) && ((*(uint *)(uVar7 + 0x38) & 0x231) == 0x10)) {
      if (uVar9 == 0) {
        local_38 = CONCAT35(*(undefined3 *)(uVar7 + 0x20),8);
        p_Var6 = VhdmpiAddRundownRefSurfaceByAddress((longlong)&local_38);
        uVar9 = -(ulonglong)(p_Var6 != (_VHD_SURFACE *)0x0) & uVar7;
      }
      else {
        uVar8 = uVar8 | 2;
      }
    }
  }
  KeReleaseSpinLock(VhdmpAdapterExtension + 0x30,uVar4);
  if (uVar9 == 0) {
    if (4 < DAT_140088708) {
      cVar3 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar3 != '\0') {
        TraceEvents("VhdmpHwStateChangeCallback",0x1339,4,0x10,"No surfaces left to report.");
      }
    }
  }
  else {
    StorPortNotification
              (0x1005,VhdmpAdapterExtension,uVar8,uVar9 + 0x18,0,VhdmpHwStateChangeCallback,uVar9,
               local_res10);
    lVar5 = VhdmpiStorportStatusToNtStatus(local_res10[0]);
    if (lVar5 < 0) {
      VhdmpiReleaseRundownRefVirtualDiskSurface(uVar9,'\0');
    }
    else {
      if (uVar8 == 1) {
        uVar4 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
        VhdmpiMarkSurfaceAsReported((longlong)param_2);
        KeReleaseSpinLock(VhdmpAdapterExtension + 0x30,uVar4);
      }
      if (4 < DAT_140088708) {
        cVar3 = _tlgKeywordOn(0x140088708,0x10);
        if (cVar3 != '\0') {
          TraceEvents("VhdmpHwStateChangeCallback",0x1334,4,0x10,
                      "Targeted scan request sent for (%u,%u,%u)");
        }
      }
    }
  }
  return;
}


////////// VhdmpiIsoAsyncNotify @ 140049110 //////////

void VhdmpiIsoAsyncNotify(longlong param_1)

{
  undefined4 local_res8 [8];
  
  local_res8[0] = 0xc1000002;
  StorPortNotification
            (0x1007,VhdmpAdapterExtension,*(longlong *)(param_1 + 200) + 0x18,1,local_res8);
  return;
}


////////// VhdmpQuerySymbolicLink @ 1400b8050 //////////

undefined4
VhdmpQuerySymbolicLink
          (undefined8 param_1,uint param_2,uint *param_3,uint param_4,undefined8 *param_5,
          undefined4 *param_6)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  undefined4 uVar4;
  uint uVar5;
  ushort local_38 [8];
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  local_38[0] = 0;
  local_38[1] = 0;
  local_38[2] = 0;
  local_38[3] = 0;
  local_38[4] = 0;
  local_38[5] = 0;
  local_38[6] = 0;
  local_38[7] = 0;
  if (5 < DAT_140088708) {
    uVar5 = 0x10;
    cVar1 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpQuerySymbolicLink",0x6d8,uVar5 - 0xb,uVar5,
                  "VhdmpiQuerySymbolicLink: enter...");
    }
  }
  if (*param_3 < 3) {
    uVar4 = 3;
    if ((param_3[1] - 1 < 4) || ((param_3[1] == 0 && (param_3[6] != 0)))) {
      if (param_3[6] == 0) {
        local_38[0] = 0;
        local_38[1] = 0;
        local_38[2] = 0;
        local_38[3] = 0;
        local_38[4] = 0;
        local_38[5] = 0;
        local_38[6] = 0;
        local_38[7] = 0;
      }
      else {
        uVar3 = VhdmpiValidateFileName
                          ((longlong)param_3,0x20,param_2,param_3[7],param_3[6],local_38);
        if ((char)uVar3 == '\0') goto LAB_1400b8116;
      }
      if (param_6 != (undefined4 *)0x0) {
        iVar2 = VhdmpiGetDriveType((int *)(param_3 + 1),local_38);
        if (iVar2 == 0) {
          uVar4 = 0xc00000bb;
          goto LAB_1400b811b;
        }
        if (iVar2 == 1) {
          uVar4 = 2;
        }
        else if (iVar2 != 2) {
          if (iVar2 == 3) {
            uVar4 = 1;
          }
          else if (iVar2 == 4) {
            uVar4 = 4;
          }
          else {
            uVar4 = 0;
          }
        }
        *param_6 = 0x30;
        uStack_24 = 0xec984aec;
        uStack_20 = 0x47e9a0f9;
        uStack_1c = 0x41711f90;
        uStack_18 = 0x5b34665a;
        local_28 = uVar4;
        if (param_4 < 0x30) {
          uVar4 = 0xc0000023;
          goto LAB_1400b811b;
        }
        if (param_5 != (undefined8 *)0x0) {
          *(undefined4 *)((longlong)param_5 + 0x14) = 0x1c;
          *param_5 = CONCAT44(0xec984aec,uVar4);
          param_5[1] = 0x41711f9047e9a0f9;
          *(undefined4 *)(param_5 + 2) = 0x5b34665a;
          *(undefined4 *)(param_5 + 3) = 0x14;
          *(undefined8 *)((longlong)param_5 + 0x1c) = 0x5c002e005c005c;
          *(undefined8 *)((longlong)param_5 + 0x24) = 0x4d004400480056;
          *(undefined4 *)((longlong)param_5 + 0x2c) = 0x50;
          return 0;
        }
      }
    }
  }
LAB_1400b8116:
  uVar4 = 0xc000000d;
LAB_1400b811b:
  if (2 < DAT_140088708) {
    uVar5 = 0x80000;
    cVar1 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpQuerySymbolicLink",0x737,2,uVar5,"Return with status 0x%08X: ErrorId = %d");
    }
  }
  return uVar4;
}


////////// VhdmpiInitializeThreadPool @ 1400ee208 //////////

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int VhdmpiInitializeThreadPool(void)

{
  int iVar1;
  
  DAT_14008b028 = FsRtlQueryMaximumVirtualDiskNestingLevel();
  if (DAT_14008b028 == 0) {
    DAT_14008b028 = 1;
  }
  VhdmpThreadPool = (longlong *)ExAllocatePool2(0x40,(ulonglong)(DAT_14008b028 + 1) << 3,0x67444856)
  ;
  if (VhdmpThreadPool == (longlong *)0x0) {
    iVar1 = -0x3fffff66;
  }
  else {
    _VhdmpThreadPoolLock = 0;
    _DAT_14008b018 = 0xffffffffffffffff;
    iVar1 = VhdmpiInitializeNestingLevel(0,4);
    if (-1 < iVar1) {
      if (VhdmpLockBackingFileThread == 0) {
        VhdmpLockBackingFileThread = *(longlong *)(*VhdmpThreadPool + 0x118);
      }
      return 0;
    }
  }
  VhdmpiShutdownThreadPool();
  return iVar1;
}


////////// VhdmpiInitializeSrbExtensionWorkQueues @ 1400ee110 //////////

ulonglong VhdmpiInitializeSrbExtensionWorkQueues(void)

{
  int iVar1;
  uint uVar2;
  VHD_SRB_EXTENSION_WORK_QUEUE *pVVar3;
  ulonglong uVar4;
  uint uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  
  iVar1 = FsRtlQueryMaximumVirtualDiskNestingLevel();
  VhdmpSrbExtensionWorkQueues =
       (VHD_SRB_EXTENSION_WORK_QUEUE **)
       ExAllocatePool2(0x40,(ulonglong)(iVar1 + 1U) << 3,0x79444856);
  uVar4 = 0;
  if (VhdmpSrbExtensionWorkQueues == (VHD_SRB_EXTENSION_WORK_QUEUE **)0x0) {
LAB_1400ee1d8:
    uVar4 = 0xc000009a;
    VhdmpiCleanupSrbExtensionWorkQueues();
  }
  else {
    uVar2 = KeQueryMaximumProcessorCountEx(0xffff);
    uVar6 = uVar4;
    while (uVar5 = (uint)uVar6, uVar5 < iVar1 + 1U) {
      pVVar3 = (VHD_SRB_EXTENSION_WORK_QUEUE *)
               ExAllocatePool2(0x48,(ulonglong)uVar2 << 6,0x79444856);
      VhdmpSrbExtensionWorkQueues[uVar6] = pVVar3;
      if (pVVar3 == (VHD_SRB_EXTENSION_WORK_QUEUE *)0x0) goto LAB_1400ee1d8;
      uVar7 = uVar4;
      uVar8 = (ulonglong)uVar2;
      if (uVar2 != 0) {
        do {
          VhdmpiInitializeSrbExtensionWorkQueue
                    ((undefined8 *)(VhdmpSrbExtensionWorkQueues[uVar6] + uVar7));
          uVar8 = uVar8 - 1;
          uVar7 = uVar7 + 0x40;
        } while (uVar8 != 0);
      }
      uVar6 = (ulonglong)(uVar5 + 1);
    }
  }
  return uVar4;
}


////////// VhdmpiInitializePrefetchEngine @ 1400ee078 //////////

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* long __cdecl VhdmpiInitializePrefetchEngine(void) */

long __cdecl VhdmpiInitializePrefetchEngine(void)

{
  int iVar1;
  
  _VhdmpPrefetchEngine = ExAllocatePool2(0x40,0x20000,0x46444856);
  if ((_VhdmpPrefetchEngine == 0) ||
     (DAT_14008f430 = IoAllocateMdl(_VhdmpPrefetchEngine,0x20000,0,0,0), DAT_14008f430 == 0)) {
    iVar1 = -0x3fffff66;
  }
  else {
    MmBuildMdlForNonPagedPool();
    iVar1 = VhdmpiInitializeNestingLevel(0,1);
    if (-1 < iVar1) {
      return iVar1;
    }
  }
  VhdmpiTeardownPrefetchEngine();
  return iVar1;
}


////////// VhdmpiDecoupleVirtualDiskSurface @ 140034f34 //////////

/* void __cdecl VhdmpiDecoupleVirtualDiskSurface(struct _VHD_SURFACE * __ptr64) */

void __cdecl VhdmpiDecoupleVirtualDiskSurface(_VHD_SURFACE *param_1)

{
  _VHD_VIRTUAL_DISK *p_Var1;
  _VHD_SURFACE *p_Var2;
  longlong lVar3;
  _VHD_VIRTUAL_DISK *p_Var4;
  code *pcVar5;
  char cVar6;
  undefined1 uVar7;
  int iVar8;
  _VHD_BACKING_STORE_HEADER *p_Var9;
  longlong lVar10;
  undefined8 uVar11;
  undefined1 *puVar12;
  _VHD_SURFACE *p_Var13;
  uint uVar14;
  undefined8 *puVar15;
  _GUID *p_Var16;
  undefined1 auStackY_48 [8];
  undefined1 auStackY_40 [24];
  
  puVar12 = auStackY_48;
  p_Var4 = *(_VHD_VIRTUAL_DISK **)(param_1 + 0x10);
  if ((5 < DAT_140088708) && (cVar6 = _tlgKeywordOn(0x140088708,0x10), cVar6 != '\0')) {
    TraceEvents("VhdmpiDecoupleVirtualDiskSurface",0x4a0,5,0x10,
                "VhdmpiDecoupleVirtualDiskSurface: enter... VirtualDisk: 0x%p");
  }
  p_Var1 = p_Var4 + 0x70;
  VhdmpiAcquirePassiveLock((longlong)p_Var1);
  p_Var16 = (_GUID *)0x0;
  iVar8 = KeWaitForSingleObject(param_1 + 0x80,0,0);
  if (iVar8 != 0) {
    VhdmpiReleasePassiveLock((longlong)p_Var1);
    p_Var16 = (_GUID *)0x0;
    KeWaitForSingleObject(param_1 + 0x80,0,0);
    VhdmpiAcquirePassiveLock((longlong)p_Var1);
  }
  p_Var9 = (_VHD_BACKING_STORE_HEADER *)param_1;
  VhdmpiUnregisterDiskWithDependencyDriver((longlong)p_Var4,(longlong)param_1);
  VhdmpiUnregisterForBootSurface(param_1);
  p_Var2 = param_1 + 0x38;
  uVar14 = *(uint *)p_Var2;
  puVar15 = (undefined8 *)(ulonglong)uVar14;
  if ((uVar14 >> 0xc & 1) == 0) {
    for (p_Var1 = *(_VHD_VIRTUAL_DISK **)(p_Var4 + 0xa0); p_Var1 != p_Var4 + 0xa0;
        p_Var1 = *(_VHD_VIRTUAL_DISK **)p_Var1) {
      if (*(_VHD_SURFACE **)(p_Var1 + 0x10) == param_1) {
        VhdmpiDisableCachedRundowns((longlong)(p_Var1 + -0x40));
        ExWaitForRundownProtectionRelease(p_Var1 + 0xd0);
        VhdmpiEnableCachedRundowns((longlong)(p_Var1 + -0x40));
        p_Var9 = *(_VHD_BACKING_STORE_HEADER **)(p_Var4 + 0x90);
        uVar14 = *(uint *)p_Var2 >> 8 & 1;
        puVar15 = (undefined8 *)(ulonglong)uVar14;
        VhdmpiReleaseSurfaceBackingStoreChainAccess
                  ((VHD_SECURITY_CONTEXT *)(p_Var1 + -0x30),p_Var9,uVar14);
      }
    }
  }
  else {
    p_Var9 = *(_VHD_BACKING_STORE_HEADER **)(p_Var4 + 0x90);
    uVar14 = uVar14 >> 8 & 1;
    puVar15 = (undefined8 *)(ulonglong)uVar14;
    VhdmpiReleaseSurfaceBackingStoreChainAccess
              ((VHD_SECURITY_CONTEXT *)(param_1 + 0x5b8),p_Var9,uVar14);
  }
  p_Var13 = param_1 + 0x38;
  VhdmpiReleaseParentBackingStoreChain((undefined8 *)p_Var4,p_Var9,(ulonglong)puVar15,p_Var16);
  if ((*(uint *)p_Var2 & 0x400) != 0) {
    VhdmpiNonPnpUnsurface(param_1);
  }
  VhdmpiAcquirePassiveLock((longlong)(p_Var4 + 0xb8));
  *(undefined8 *)(*(longlong *)(param_1 + 0x10) + 200) = 0;
  uVar7 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
  lVar3 = VhdmpAdapterExtension;
  lVar10 = CONCAT71((int7)((ulonglong)p_Var9 >> 8),uVar7);
  *(undefined8 *)(param_1 + 0x10) = 0;
  KeReleaseSpinLock(lVar3 + 0x30,lVar10);
  if ((*(uint *)p_Var13 & 0x1000) == 0) {
    for (p_Var1 = *(_VHD_VIRTUAL_DISK **)(p_Var4 + 0xa0); p_Var1 != p_Var4 + 0xa0;
        p_Var1 = *(_VHD_VIRTUAL_DISK **)p_Var1) {
      if (*(_VHD_SURFACE **)(p_Var1 + 0x10) == param_1) {
        *(undefined8 *)(p_Var1 + 0x10) = 0;
        *(undefined8 *)(p_Var1 + 0xe0) = 0;
        *(longlong *)(param_1 + 0x30) = *(longlong *)(param_1 + 0x30) + -1;
      }
    }
  }
  else {
    SeReleaseSubjectContext(param_1 + 0x5b8);
    *(uint *)p_Var13 = *(uint *)p_Var13 & 0xffffefff;
  }
  VhdmpiReleasePassiveLock((longlong)(p_Var4 + 0xb8));
  VhdmpiReleasePassiveLock((longlong)(p_Var4 + 0x70));
  uVar7 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
  LOCK();
  p_Var2 = param_1 + 0x48;
  lVar3 = *(longlong *)p_Var2;
  *(longlong *)p_Var2 = *(longlong *)p_Var2 + 1;
  UNLOCK();
  if (lVar3 + 1 < 2) {
    pcVar5 = (code *)swi(0x29);
    (*pcVar5)(0xe);
    puVar12 = auStackY_40;
  }
  if ((*(uint *)(param_1 + 0x38) & 1) == 0) {
    *(undefined8 *)(puVar12 + -8) = 0x1400351c2;
    VhdmpiTryRemoveSurfaceFromSurfaceList((longlong *)param_1);
  }
  else {
    puVar15 = (undefined8 *)0x0;
    *(undefined8 *)(puVar12 + -8) = 0x1400351d9;
    lVar10 = VhdmpAdapterExtension;
    StorPortNotification(7,VhdmpAdapterExtension);
  }
  uVar11 = CONCAT71((int7)((ulonglong)lVar10 >> 8),uVar7);
  *(undefined8 *)(puVar12 + -8) = 0x1400351f3;
  KeReleaseSpinLock(VhdmpAdapterExtension + 0x30);
  *(undefined8 *)(puVar12 + -8) = 0x140035200;
  VhdmpiReleaseVirtualDisk(p_Var4,uVar11,puVar15,p_Var16);
  *(undefined8 *)(puVar12 + -8) = 0x140035210;
  KeSetEvent(param_1 + 0x68,0,0);
  *(undefined8 *)(puVar12 + -8) = 0x14003521d;
  VhdmpiReleaseSurface((longlong)param_1);
  if (5 < DAT_140088708) {
    *(undefined8 *)(puVar12 + -8) = 0x140035237;
    cVar6 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar6 != '\0') {
      *(char **)(puVar12 + 0x20) = "VhdmpiDecoupleVirtualDiskSurface: leaving...";
      *(undefined8 *)(puVar12 + -8) = 0x140035262;
      TraceEvents("VhdmpiDecoupleVirtualDiskSurface",0x576,5,0x10,*(char **)(puVar12 + 0x20));
    }
  }
  return;
}


////////// VhdmpiReportLoopbackSurfaceAndQueueIrp @ 1400353b4 //////////

/* void __cdecl VhdmpiReportLoopbackSurfaceAndQueueIrp(struct _VHD_VIRTUAL_DISK * __ptr64,struct
   _VHD_SURFACE * __ptr64,struct _IRP * __ptr64) */

void __cdecl
VhdmpiReportLoopbackSurfaceAndQueueIrp
          (_VHD_VIRTUAL_DISK *param_1,_VHD_SURFACE *param_2,_IRP *param_3)

{
  longlong lVar1;
  char cVar2;
  undefined1 uVar3;
  long lVar4;
  uint uVar5;
  ulong local_res8 [2];
  
  local_res8[0] = 0;
  if (5 < DAT_140088708) {
    cVar2 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar2 != '\0') {
      TraceEvents("VhdmpiReportLoopbackSurfaceAndQueueIrp",0xd6d,5,0x10,
                  "VhdmpiSurfaceVirtualDisk: queueing irp 0x%p for surface %p");
    }
  }
  if (DAT_14008f340 != 0) {
    *(uint *)(param_2 + 0x1e0) = DAT_14008f340;
    if (DAT_14008f344 == 0) {
      *(uint *)(param_2 + 0x1e4) = DAT_14008f340;
      uVar5 = DAT_14008f340;
    }
    else {
      uVar5 = DAT_14008f344;
      if (DAT_14008f340 < DAT_14008f344) {
        uVar5 = DAT_14008f340;
      }
      *(uint *)(param_2 + 0x1e4) = uVar5;
    }
    VhdmpiAddRundownRefSurfaceByVirtualDisk((longlong)param_1);
    KeSetTimer(param_2 + 0x160,(ulonglong)uVar5 * -10000000,param_2 + 0x1a0);
  }
  VhdmpiEnqueueControlDeviceIoctl((longlong)param_3);
  lVar1 = VhdmpAdapterExtension;
  *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + 1;
  uVar3 = KeAcquireSpinLockRaiseToDpc(lVar1 + 0x30);
  lVar1 = VhdmpAdapterExtension;
  *(uint *)(param_2 + 0x38) = *(uint *)(param_2 + 0x38) | 0x10;
  KeReleaseSpinLock(lVar1 + 0x30,uVar3);
  if (4 < DAT_140088708) {
    cVar2 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar2 != '\0') {
      TraceEvents("VhdmpiReportLoopbackSurfaceAndQueueIrp",0xdae,4,0x10,
                  "Surface %p ready for enumeration.");
    }
  }
  VhdmpiAddRundownRefSurfaceByVirtualDisk((longlong)param_1);
  StorPortNotification
            (0x1005,VhdmpAdapterExtension,1,param_2 + 0x18,0,VhdmpHwStateChangeCallback,param_2,
             local_res8);
  lVar4 = VhdmpiStorportStatusToNtStatus(local_res8[0]);
  if (lVar4 < 0) {
    VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)param_2,'\0');
  }
  else {
    uVar3 = KeAcquireSpinLockRaiseToDpc(VhdmpAdapterExtension + 0x30);
    VhdmpiMarkSurfaceAsReported((longlong)param_2);
    KeReleaseSpinLock(VhdmpAdapterExtension + 0x30,uVar3);
    if (4 < DAT_140088708) {
      cVar2 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar2 != '\0') {
        TraceEvents("VhdmpiReportLoopbackSurfaceAndQueueIrp",0xddd,4,0x10,
                    "Targeted scan request sent for (%u,%u,%u) for surface %p");
      }
    }
  }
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


////////// VhdmpiUnitPnp @ 1400b44ec //////////

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* long __cdecl VhdmpiUnitPnp(struct _DEVICE_OBJECT * __ptr64,struct _IRP * __ptr64) */

long __cdecl VhdmpiUnitPnp(_DEVICE_OBJECT *param_1,_IRP *param_2)

{
  longlong lVar1;
  code *pcVar2;
  bool bVar3;
  ulonglong uVar4;
  char cVar5;
  long lVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  _VHD_SURFACE *p_Var10;
  _VHD_LUN_EXTENSION *p_Var11;
  _VHD_SURFACE *p_Var12;
  undefined8 uVar13;
  long lVar14;
  longlong lVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  undefined8 in_R8;
  undefined7 uVar18;
  undefined1 auStackY_1f8 [8];
  undefined1 auStackY_1f0 [24];
  char local_1b8 [4];
  long local_1b4;
  void *local_1b0;
  undefined4 local_1a8;
  undefined8 local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined1 *puStack_188;
  longlong local_180;
  longlong local_178;
  _IRP *local_170;
  undefined8 local_168;
  void *pvStack_160;
  undefined8 *local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined1 local_138 [12];
  ushort local_12c;
  undefined1 local_128 [240];
  ulonglong local_38;
  
  puVar16 = auStackY_1f8;
  local_38 = __security_cookie ^ (ulonglong)auStackY_1f8;
  local_178 = *(longlong *)(param_2 + 0xb8);
  local_1a0 = 0;
  lVar15 = 0;
  local_198 = 0;
  local_1a8 = 0;
  local_1b0 = (void *)0x0;
  bVar3 = true;
  local_1b8[0] = '\0';
  local_190 = 0;
  puStack_188 = (undefined1 *)0x0;
  local_180 = 0;
  local_168 = 0;
  pvStack_160 = (void *)0x0;
  local_158 = (undefined8 *)0x0;
  uStack_150 = 0;
  local_148 = 0;
  uStack_140 = 0;
  local_170 = param_2;
  p_Var10 = VhdmpiAddRundownRefSurfaceByPdo(param_1,'\0');
  if (p_Var10 != (_VHD_SURFACE *)0x0) {
    lVar15 = *(longlong *)(p_Var10 + 0x10);
    local_180 = lVar15;
  }
  cVar5 = *(char *)(local_178 + 1);
  if (cVar5 == '\0') {
    if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,0x10), cVar5 != '\0')) {
      in_R8 = 4;
      TraceEvents("VhdmpiUnitPnp",0x610,4,0x10,"VhdmpPnp: START... DO: %p");
    }
    if (p_Var10 != (_VHD_SURFACE *)0x0) {
      if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,0x10), cVar5 != '\0')) {
        in_R8 = 4;
        TraceEvents("VhdmpiUnitPnp",0x61a,4,0x10,"VhdmpPnp: START... Surface: %p");
      }
      local_1b4 = 0;
      lVar6 = VhdmpiRegisterDiskWithDependencyDriver
                        ((longlong)p_Var10,param_1,(char)in_R8,&local_1b4);
      lVar14 = local_1b4;
      if (lVar6 < 0) {
        if ((2 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,0x10), cVar5 != '\0')) {
          TraceEvents("VhdmpiUnitPnp",0x634,2,0x10,
                      "VhdmpPnp: START: failed to register w/ depends driver. (0x%x)");
        }
      }
      else {
        if (local_1b4 < 0) {
          if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,0x10), cVar5 != '\0')) {
            in_R8 = 4;
            TraceEvents("VhdmpiUnitPnp",0x645,4,0x10,
                        "VhdmpPnp: unsurface the disk %p as the backing store is no longer accessible."
                       );
          }
          LOCK();
          p_Var12 = p_Var10 + 0x48;
          lVar15 = *(longlong *)p_Var12;
          *(longlong *)p_Var12 = *(longlong *)p_Var12 + 1;
          UNLOCK();
          puVar16 = auStackY_1f8;
          if (lVar15 + 1 < 2) {
            pcVar2 = (code *)swi(0x29);
            (*pcVar2)(0xe);
            puVar16 = auStackY_1f0;
          }
          uVar13 = 0;
          *(undefined8 *)(puVar16 + -8) = 0x1400b49bc;
          VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)p_Var10,'\0');
          *(undefined8 *)(puVar16 + -8) = 0x1400b49c7;
          VhdmpiHaltSurfaceOrWait(p_Var10,CONCAT71((int7)((ulonglong)uVar13 >> 8),1),in_R8);
          *(undefined8 *)(puVar16 + -8) = 0x1400b49cf;
          VhdmpiReleaseSurface((longlong)p_Var10);
          goto LAB_1400b4c41;
        }
        iVar7 = IoOpenDeviceRegistryKey(param_1,1,0x20019,&local_1b0);
        if (iVar7 < 0) {
          local_1b0 = (void *)0x0;
        }
        if (local_1b0 != (void *)0x0) {
          local_1b4 = 0;
          iVar9 = ZwEnumerateKey(local_1b0,0,0,local_138);
          iVar7 = local_1b4;
          while (-1 < iVar9) {
            uVar4 = (ulonglong)local_190 >> 0x20;
            local_190._4_4_ = (undefined4)uVar4;
            local_190._0_4_ = CONCAT22(local_12c,local_12c);
            if (local_12c < 0xf0) {
              memmove(local_138,local_128,(ulonglong)local_12c);
              puStack_188 = local_138;
              iVar9 = RtlCompareUnicodeString(&local_190,&DAT_140063850,1);
              if (iVar9 == 0) {
                VhdmpiCleanupPartMgrKey(local_1b0,(_UNICODE_STRING *)&local_190);
              }
              else {
                pvStack_160 = local_1b0;
                local_158 = &local_190;
                local_168 = CONCAT44(local_168._4_4_,0x30);
                uStack_150 = CONCAT44(uStack_150._4_4_,0x240);
                local_148 = 0;
                uStack_140 = 0;
                iVar9 = ZwOpenKey(&local_198,0x10000,&local_168);
                if (-1 < iVar9) {
                  iVar9 = ZwDeleteKey(local_198);
                  ZwClose(local_198);
                  if (-1 < iVar9) goto LAB_1400b4b73;
                }
                if ((2 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,0x10), cVar5 != '\0'))
                {
                  TraceEvents("VhdmpiUnitPnp",0x69f,2,0x10,
                              "VhdmpPnp: START: failed to delete the %S registry key. (Status 0x%x.)"
                             );
                }
              }
              iVar7 = iVar7 + 1;
            }
LAB_1400b4b73:
            iVar9 = ZwEnumerateKey(local_1b0,iVar7,0,local_138);
            param_2 = local_170;
          }
          ZwClose(local_1b0);
        }
        if ((4 < DAT_140088708) && (cVar5 = _tlgKeywordOn(0x140088708,0x10), cVar5 != '\0')) {
          TraceEvents("VhdmpiUnitPnp",0x6b1,4,0x10,
                      "VhdmpPnp: Status of clearing registry keys is 0x%x.");
        }
        lVar6 = (*DAT_14008e318)(param_1);
        bVar3 = false;
        if (-1 < lVar6) {
          IoInvalidateDeviceRelations(param_1);
        }
      }
      goto LAB_1400b4c32;
    }
    lVar14 = -0x3ffffff2;
  }
  else {
    if (cVar5 == '\x02') {
      VhdmpiSendSyncDeviceIoControlToDevice(0x2d190c,param_1,'\0',0,0,local_1b8,1);
      p_Var12 = VhdmpiAddRefSurfaceByPdo(param_1);
      if (p_Var12 != (_VHD_SURFACE *)0x0) {
        cVar5 = KeCancelTimer(p_Var12 + 0x160);
        if (cVar5 != '\0') {
          VhdmpiCancelSurfaceDiskRequestAndRelease((longlong)p_Var12,-0x3ffffee0);
        }
        if (local_1b8[0] != '\0') {
          VhdmpiAcquirePassiveLock((longlong)(p_Var12 + 0x130));
          VhdmpiHwDeleteLun(p_Var12);
          VhdmpiReleasePassiveLock((longlong)(p_Var12 + 0x130));
        }
        VhdmpiReleaseSurface((longlong)p_Var12);
      }
      goto LAB_1400b4818;
    }
    if (cVar5 == '\a') {
      if (*(int *)(local_178 + 8) != 2) goto LAB_1400b4818;
      lVar6 = VhdmpiQueryPowerRelations(param_1,param_2);
LAB_1400b4827:
      bVar3 = false;
    }
    else {
      if (cVar5 == '\t') {
        if (p_Var10 != (_VHD_SURFACE *)0x0) {
          uVar8 = *(uint *)(*(longlong *)(local_178 + 8) + 4) & 0xffffffef;
          if (*(char *)(lVar15 + 0x50) == '\0') {
            uVar8 = uVar8 | 0x208;
          }
          *(uint *)(*(longlong *)(local_178 + 8) + 4) = uVar8;
        }
        goto LAB_1400b4818;
      }
      if (cVar5 == '\x11') {
        puVar16 = auStackY_1f8;
        if (p_Var10 != (_VHD_SURFACE *)0x0) {
          LOCK();
          p_Var12 = p_Var10 + 0x48;
          lVar1 = *(longlong *)p_Var12;
          *(longlong *)p_Var12 = *(longlong *)p_Var12 + 1;
          UNLOCK();
          puVar16 = auStackY_1f8;
          if (lVar1 + 1 < 2) {
            pcVar2 = (code *)swi(0x29);
            (*pcVar2)(0xe);
            puVar16 = auStackY_1f0;
          }
          uVar13 = 0;
          *(undefined8 *)(puVar16 + -8) = 0x1400b46e9;
          VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)p_Var10,'\0');
          if (4 < DAT_140088708) {
            uVar13 = 0;
            *(undefined8 *)(puVar16 + -8) = 0x1400b4701;
            cVar5 = _tlgKeywordOn(0x140088708,0x10);
            if (cVar5 != '\0') {
              *(longlong *)(puVar16 + 0x28) = lVar15;
              uVar13 = 0x74a;
              *(char **)(puVar16 + 0x20) =
                   "VhdmpPnp: unsurface the disk %p as the user is requesting that the disk be un-enumerated."
              ;
              in_R8 = 4;
              *(undefined8 *)(puVar16 + -8) = 0x1400b4730;
              TraceEvents("VhdmpiUnitPnp",0x74a,4,0x10,*(char **)(puVar16 + 0x20));
            }
          }
          *(undefined8 *)(puVar16 + -8) = 0x1400b473b;
          VhdmpiHaltSurfaceOrWait(p_Var10,CONCAT71((int7)((ulonglong)uVar13 >> 8),1),in_R8);
          *(undefined8 *)(puVar16 + -8) = 0x1400b4743;
          VhdmpiReleaseSurface((longlong)p_Var10);
        }
        lVar14 = 0;
        goto LAB_1400b4c41;
      }
      if (cVar5 == '\x13') {
        if (*(int *)(local_178 + 8) == 0) {
          uVar18 = (undefined7)((ulonglong)in_R8 >> 8);
          iVar7 = VhdmpiSendSyncDeviceIoControlToDevice(0x41018,param_1,'\x01',0,0,&local_1a0,8);
          if (-1 < iVar7) {
            p_Var11 = (_VHD_LUN_EXTENSION *)
                      StorPortGetLogicalUnit
                                (VhdmpAdapterExtension,local_1a0 >> 0x28 & 0xff,
                                 CONCAT71(uVar18,local_1a0._6_1_),local_1a0 >> 0x38);
            if ((p_Var11 != (_VHD_LUN_EXTENSION *)0x0) && (*p_Var11 == (_VHD_LUN_EXTENSION)0x0)) {
              *p_Var11 = (_VHD_LUN_EXTENSION)0x1;
              *(_DEVICE_OBJECT **)(p_Var11 + 0x10) = param_1;
              p_Var12 = VhdmpiAddRundownRefSurfaceByAddress((longlong)&local_1a0);
              if (p_Var12 != (_VHD_SURFACE *)0x0) {
                if ((*(uint *)(p_Var12 + 0x38) & 0x200) == 0) {
                  VhdmpiHwCreateLun(param_1,p_Var11,p_Var12);
                }
                VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)p_Var12,'\0');
              }
            }
          }
        }
LAB_1400b4818:
        lVar6 = (*DAT_14008e318)(param_1);
        goto LAB_1400b4827;
      }
      if (cVar5 == '\x14') {
        *(ulonglong *)(param_2 + 0x38) = *(ulonglong *)(param_2 + 0x38) | 0x20;
        goto LAB_1400b4818;
      }
      if (cVar5 != '\x16') goto LAB_1400b4818;
      lVar6 = VhdmpiNotifyDeviceUsage(p_Var10,param_2);
      if (-1 < lVar6) {
        lVar6 = (*DAT_14008e318)(param_1);
        goto LAB_1400b4827;
      }
    }
    if (p_Var10 != (_VHD_SURFACE *)0x0) {
LAB_1400b4c32:
      VhdmpiReleaseRundownRefVirtualDiskSurface((longlong)p_Var10,'\0');
    }
    puVar16 = auStackY_1f8;
    puVar17 = auStackY_1f8;
    lVar14 = lVar6;
    if (!bVar3) goto LAB_1400b4cad;
  }
LAB_1400b4c41:
  if (4 < DAT_140088708) {
    *(undefined8 *)(puVar16 + -8) = 0x1400b4c59;
    cVar5 = _tlgKeywordOn(0x140088708,0x10);
    if (cVar5 != '\0') {
      *(long *)(puVar16 + 0x30) = lVar14;
      *(uint *)(puVar16 + 0x28) = (uint)*(byte *)(local_178 + 1);
      *(char **)(puVar16 + 0x20) = "VhdmpPnp: failed MinorFunction 0x%x (Status 0x%x)";
      *(undefined8 *)(puVar16 + -8) = 0x1400b4c93;
      TraceEvents("VhdmpiUnitPnp",0x786,4,0x10,*(char **)(puVar16 + 0x20));
    }
  }
  *(undefined8 *)(param_2 + 0x38) = 0;
  *(long *)(param_2 + 0x30) = lVar14;
  *(undefined8 *)(puVar16 + -8) = 0x1400b4ca8;
  IofCompleteRequest(param_2,0);
  puVar17 = puVar16;
LAB_1400b4cad:
  *(undefined8 *)(puVar17 + -8) = 0x1400b4cbe;
  return lVar14;
}


!! NOT FOUND: VhdmpiFreeAdapterResources

////////// VhdmpInitializeTracing @ 1400c7310 //////////

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* void __cdecl VhdmpInitializeTracing(void * __ptr64,void * __ptr64) */

void __cdecl VhdmpInitializeTracing(void *param_1,void *param_2)

{
  char cVar1;
  
  _DAT_14008d888 = 1;
  _WPP_MAIN_CB = 0;
  DAT_14008d868 = &WPP_ThisDir_CTLGUID_VhdmpTraceGuid;
  DAT_14008d870 = 0;
  _DAT_14008d880 = 0;
  _DAT_14008d8a0 = 0;
  _DAT_14008d8a8 = 0;
  WppLoadTracingSupport();
  _DAT_14008d880 = 0;
  WppInitKm(param_1,param_2);
  VhdmpiInitializeIoPerf();
  if (4 < DAT_140088708) {
    cVar1 = _tlgKeywordOn(0x140088708,1);
    if (cVar1 != '\0') {
      TraceEvents("VhdmpInitializeTracing",0x8aa,4,1,"VHD HBA Driver");
    }
  }
  TraceLoggingRegisterEx_EtwRegister_EtwSetInformation(0x1400886d0,0,0);
  TlgRegisterAggregateProviderEx();
  return;
}


////////// VhdmpCleanupTracing @ 1400c7270 //////////

/* void __cdecl VhdmpCleanupTracing(void * __ptr64) */

void __cdecl VhdmpCleanupTracing(void *param_1)

{
  uint uVar1;
  char cVar2;
  undefined8 uVar3;
  undefined8 in_RDX;
  uint uVar4;
  _GUID *in_R8;
  
  if (4 < DAT_140088708) {
    in_RDX = 1;
    cVar2 = _tlgKeywordOn(0x140088708,1);
    if (cVar2 != '\0') {
      uVar1 = (uint)in_RDX;
      uVar4 = uVar1 + 3;
      in_R8 = (_GUID *)(ulonglong)uVar4;
      in_RDX = 0x8d4;
      TraceEvents("VhdmpCleanupTracing",0x8d4,uVar4,uVar1,
                  "VhdmpCleanupTracing: cleanup up tracing...");
    }
  }
  WppCleanupKm(param_1);
  uVar3 = DAT_1400886f0;
  DAT_1400886f0 = 0;
  DAT_1400886d0 = 0;
  EtwUnregister();
  TlgUnregisterAggregateProvider(uVar3,in_RDX,in_R8);
  return;
}


////////// VhdmpiNonPnpCreateDevice @ 1400ce5a4 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int VhdmpiNonPnpCreateDevice(longlong param_1,uint *param_2)

{
  longlong lVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
  *puVar5;
  uint uVar6;
  ulonglong uVar7;
  uint uVar8;
  longlong lVar9;
  undefined1 auStackY_218 [32];
  longlong local_1c8 [2];
  undefined8 local_1b8;
  undefined1 *puStack_1b0;
  undefined8 local_1a8;
  undefined1 *puStack_1a0;
  undefined8 local_198;
  undefined1 *puStack_190;
  undefined8 local_188;
  longlong lStack_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 local_168;
  longlong lStack_160;
  unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
  local_158 [32];
  undefined1 local_138 [128];
  undefined1 local_b8 [128];
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStackY_218;
  uVar7 = (ulonglong)(*(int *)(*(longlong *)(param_1 + 0x10) + 0x48) - 1);
  if (((*(ulonglong *)(param_2 + 0x12) & uVar7) != 0) ||
     ((*(ulonglong *)(param_2 + 0x14) & uVar7) != 0)) {
    if (DAT_140088708 < 3) {
      return -0x3ffffff3;
    }
    uVar8 = 0x80000;
    cVar2 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar2 == '\0') {
      return -0x3ffffff3;
    }
    TraceEvents("VhdmpiNonPnpCreateDevice",0xef,2,uVar8,
                "Return with status 0x%08X: offset %llu, length %llu, sector %d");
    return -0x3ffffff3;
  }
  puStack_1b0 = local_138;
  local_1a8 = 0x720000;
  local_1b8 = 0x720000;
  puStack_1a0 = puStack_1b0;
  iVar3 = VhdmpiNonPnpBuildPath
                    ((_UNICODE_STRING *)&local_1b8,L"Device",
                     (uint *)(*(longlong *)(param_1 + 0x10) + 0x970));
  if (iVar3 < 0) {
    if (DAT_140088708 < 3) {
      return iVar3;
    }
    uVar8 = 0x80000;
    cVar2 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar2 == '\0') {
      return iVar3;
    }
    uVar6 = 0xf5;
    pcVar4 = 
    "Return with status 0x%08X [VhdmpiNonPnpBuildPath(&DevicePath, L\"Device\", Surface->VirtualDisk->InstanceID)]"
    ;
LAB_1400ce673:
    TraceEvents("VhdmpiNonPnpCreateDevice",(ulonglong)uVar6,2,uVar8,pcVar4);
    return iVar3;
  }
  puStack_190 = local_b8;
  local_198 = 0x7a0000;
  local_178 = 0x7a0000;
  puStack_170 = puStack_190;
  iVar3 = VhdmpiNonPnpBuildPath
                    ((_UNICODE_STRING *)&local_178,L"DosDevices",
                     (uint *)(*(longlong *)(param_1 + 0x10) + 0x970));
  if (iVar3 < 0) {
    if (DAT_140088708 < 3) {
      return iVar3;
    }
    uVar8 = 0x80000;
    cVar2 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar2 == '\0') {
      return iVar3;
    }
    uVar6 = 0xf9;
    pcVar4 = 
    "Return with status 0x%08X [VhdmpiNonPnpBuildPath(&SymbolicLink, L\"DosDevices\", Surface->VirtualDisk->InstanceID)]"
    ;
    goto LAB_1400ce673;
  }
  lStack_180 = param_1 + 0xa8;
  local_188 = 0x6c0000;
  local_168 = 0x6c0000;
  lStack_160 = lStack_180;
  iVar3 = VhdmpiNonPnpBuildPath
                    ((_UNICODE_STRING *)&local_168,L"??",
                     (uint *)(*(longlong *)(param_1 + 0x10) + 0x970));
  if (iVar3 < 0) {
    if (DAT_140088708 < 3) {
      return iVar3;
    }
    uVar8 = 0x80000;
    cVar2 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar2 == '\0') {
      return iVar3;
    }
    uVar6 = 0xfc;
    pcVar4 = 
    "Return with status 0x%08X [VhdmpiNonPnpBuildPath(&DiskPhysicalPath, L\"??\", Surface->VirtualDisk->InstanceID)]"
    ;
    goto LAB_1400ce673;
  }
  local_1c8[0] = 0;
  wil::
  out_param<wistd::unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>_>
            (local_158);
  iVar3 = IoCreateDevice(VhdmpDriverObject,0x40,&local_1b8);
  wil::details::
  out_param_t<wistd::unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>_>
  ::
  ~out_param_t<wistd::unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>_>
            ((out_param_t<wistd::unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>_>
              *)local_158);
  lVar1 = local_1c8[0];
  if (iVar3 < 0) {
    if (DAT_140088708 < 3) goto LAB_1400cea91;
    uVar8 = 0x80000;
    cVar2 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar2 == '\0') goto LAB_1400cea91;
    uVar6 = 0x10e;
    pcVar4 = 
    "Return with status 0x%08X [IoCreateDevice( VhdmpDriverObject, sizeof(VHD_NONPNP_DEVICE) - sizeof(DEVICE_OBJECT), &DevicePath, 0x00000007, 0x00020000 | Characteristics, 0, wil::out_param(DeviceObject))]"
    ;
  }
  else {
    *(undefined8 *)(local_1c8[0] + 0x150) = 0x6e646876706e706f;
    *(undefined8 *)(local_1c8[0] + 0x158) = 0;
    *(undefined8 *)(local_1c8[0] + 0x160) = 0;
    *(undefined8 *)(local_1c8[0] + 0x168) = 0;
    *(undefined8 *)(local_1c8[0] + 0x170) = 0;
    *(undefined8 *)(local_1c8[0] + 0x178) = 0;
    *(uint *)(local_1c8[0] + 0x30) = *(uint *)(local_1c8[0] + 0x30) | 0x10;
    *(undefined1 *)(local_1c8[0] + 0x180) = 0;
    lVar9 = *(longlong *)(param_1 + 0x1e8);
    if ((lVar9 == 0) || (iVar3 = ObSetSecurityObjectByPointer(local_1c8[0]), -1 < iVar3)) {
      cVar2 = (char)lVar9;
      iVar3 = IoCreateSymbolicLink(&local_178);
      if (iVar3 < 0) {
        if (DAT_140088708 < 3) goto LAB_1400cea91;
        uVar8 = 0x80000;
        cVar2 = _tlgKeywordOn(0x140088708,0x80000);
        if (cVar2 == '\0') goto LAB_1400cea91;
        uVar6 = 0x11e;
        pcVar4 = "Return with status 0x%08X [IoCreateSymbolicLink(&SymbolicLink, &DevicePath)]";
      }
      else {
        *(longlong *)(lVar1 + 0x160) = param_1;
        *(undefined8 *)(lVar1 + 0x168) = *(undefined8 *)(param_1 + 0x10);
        *(undefined8 *)(lVar1 + 0x170) = *(undefined8 *)(param_2 + 0x12);
        *(ulonglong *)(lVar1 + 0x178) = *(ulonglong *)(param_2 + 0x14);
        VhdmpiAcquirePassiveLock(param_1 + 0x118);
        *(undefined8 *)(param_1 + 0x98) = local_168;
        *(longlong *)(param_1 + 0xa0) = lStack_160;
        VhdmpiReleasePassiveLock(param_1 + 0x118);
        *(undefined4 *)(param_1 + 0x5c) = 1;
        puVar5 = (unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
                  *)wistd::
                    unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
                    ::
                    unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
                              ((unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
                                *)&local_1a8,
                               (unique_ptr<struct__DEVICE_OBJECT,struct_wil::function_deleter<void_(__cdecl*)(struct__DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
                                *)local_1c8);
        VhdmpiNonPnpSetSurfaceDevice(param_1,puVar5);
        *(uint *)(lVar1 + 0x30) = *(uint *)(lVar1 + 0x30) & 0xffffff7f;
        iVar3 = VhdmpiNonPnpRegisterWithDepends(lVar1,puVar5,cVar2);
        if (iVar3 < 0) {
          if (DAT_140088708 < 3) goto LAB_1400cea91;
          uVar8 = 0x80000;
          cVar2 = _tlgKeywordOn(0x140088708,0x80000);
          if (cVar2 == '\0') goto LAB_1400cea91;
          uVar6 = 0x138;
          pcVar4 = "Return with status 0x%08X [VhdmpiNonPnpRegisterWithDepends(Device)]";
        }
        else {
          if ((*param_2 & 0x200) == 0) {
LAB_1400cea9f:
            wistd::
            unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
            ::reset((unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
                     *)local_1c8,(_DEVICE_OBJECT *)0x0);
            return 0;
          }
          iVar3 = VhdmpiNonPnpNotifyMountManager((ushort *)&local_1b8,0x6d402c);
          if (iVar3 < 0) {
            if (DAT_140088708 < 3) goto LAB_1400cea91;
            uVar8 = 0x80000;
            cVar2 = _tlgKeywordOn(0x140088708,0x80000);
            if (cVar2 == '\0') goto LAB_1400cea91;
            uVar6 = 0x13c;
            pcVar4 = 
            "Return with status 0x%08X [VhdmpiNonPnpNotifyMountManager(&DevicePath, ( ((0x0000006D) << 16) | ((( 0x0001 )) << 14) | ((11) << 2) | (0) ))]"
            ;
          }
          else {
            *(undefined1 *)(lVar1 + 0x180) = 1;
            iVar3 = VhdmpiNonPnpNotifyMountManager((ushort *)&local_1b8,0x6dc04c);
            if (-1 < iVar3) goto LAB_1400cea9f;
            if (DAT_140088708 < 3) goto LAB_1400cea91;
            uVar8 = 0x80000;
            cVar2 = _tlgKeywordOn(0x140088708,0x80000);
            if (cVar2 == '\0') goto LAB_1400cea91;
            uVar6 = 0x142;
            pcVar4 = 
            "Return with status 0x%08X [VhdmpiNonPnpNotifyMountManager(&DevicePath, ( ((0x0000006D) << 16) | ((( 0x0001 ) | ( 0x0002 )) << 14) | ((19) << 2) | (0) ))]"
            ;
          }
        }
      }
    }
    else {
      if (DAT_140088708 < 3) goto LAB_1400cea91;
      uVar8 = 0x80000;
      cVar2 = _tlgKeywordOn(0x140088708,0x80000);
      if (cVar2 == '\0') goto LAB_1400cea91;
      uVar6 = 0x11b;
      pcVar4 = 
      "Return with status 0x%08X [ObSetSecurityObjectByPointer( &Device->DeviceObject, (0x00000004L) | (0x00000010L), Surface->AclBuffer)]"
      ;
    }
  }
  TraceEvents("VhdmpiNonPnpCreateDevice",(ulonglong)uVar6,2,uVar8,pcVar4);
LAB_1400cea91:
  wistd::
  unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
  ::reset((unique_ptr<_DEVICE_OBJECT,wil::function_deleter<void_(__cdecl*)(_DEVICE_OBJECT*___ptr64),&void___cdecl_IoDeleteDevice(struct__DEVICE_OBJECT*___ptr64)>_>
           *)local_1c8,(_DEVICE_OBJECT *)0x0);
  return iVar3;
}


!! NOT FOUND: VhdmpiCreateNonPnpDevice

!! NOT FOUND: VhdmpQueryDeviceInformation

////////// VhdmpiSurfaceVirtualDisk @ 1400b8b8c //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VhdmpiSurfaceVirtualDisk(_VHD_HANDLE_CONTEXT *param_1,_IRP *param_2)

{
  longlong lVar1;
  _STORAGE_SURFACE_VIRTUAL_DISK_LEV1_REQUEST *p_Var2;
  longlong *plVar3;
  _VHD_BACKING_STORE_HEADER *p_Var4;
  wchar_t *pwVar5;
  code *pcVar6;
  bool bVar7;
  char cVar8;
  uchar uVar9;
  long lVar10;
  uint uVar11;
  char *pcVar12;
  undefined8 uVar13;
  char *pcVar14;
  VHD_SECURITY_CONTEXT *pVVar15;
  _VHD_SURFACE *p_Var16;
  __uint64 _Var17;
  undefined1 *puVar18;
  longlong lVar19;
  _VHD_VIRTUAL_DISK *p_Var20;
  VHD_SURFACE_PARAMETERS *pVVar21;
  VHD_SURFACE_PARAMETERS *pVVar22;
  ulonglong uVar23;
  undefined4 *puVar24;
  uint uVar25;
  _VHD_HANDLE_CONTEXT *p_Var26;
  undefined8 uStackY_110;
  undefined1 auStackY_108 [32];
  uchar local_c7 [7];
  _VHD_SURFACE *local_c0;
  _VHD_HANDLE_CONTEXT *local_b8;
  uint local_a8;
  uint local_a4;
  _STORAGE_SURFACE_VIRTUAL_DISK_LEV1_REQUEST *local_a0;
  undefined4 local_98;
  uint local_94;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  ulonglong local_48;
  
  puVar18 = auStackY_108;
  local_48 = __security_cookie ^ (ulonglong)auStackY_108;
  pVVar22 = (VHD_SURFACE_PARAMETERS *)0x0;
  local_c0 = (_VHD_SURFACE *)0x0;
  local_c7[0] = '\0';
  uVar13 = 0;
  bVar7 = false;
  p_Var20 = (_VHD_VIRTUAL_DISK *)0x0;
  local_b8 = param_1;
  memset(&local_a8,0,0x58);
  if ((5 < DAT_140088708) && (cVar8 = _tlgKeywordOn(0x140088708,0x10), cVar8 != '\0')) {
    uVar13 = 0;
    TraceEvents("VhdmpiSurfaceVirtualDisk",0x7a5,5,0x10,
                "VhdmpiSurfaceVirtualDisk: enter... Irp: 0x%p, HandleContext: 0x%p");
  }
  lVar1 = *(longlong *)(param_2 + 0xb8);
  p_Var2 = *(_STORAGE_SURFACE_VIRTUAL_DISK_LEV1_REQUEST **)(param_2 + 0x18);
  pVVar21 = (VHD_SURFACE_PARAMETERS *)CONCAT71((int7)((ulonglong)uVar13 >> 8),param_2[0x40]);
  pcVar14 = (char *)(ulonglong)*(uint *)(lVar1 + 0x10);
  uVar9 = VhdmpiIsValidSurfaceRequest(*(uint *)(lVar1 + 0x10),p_Var2,(char)param_2[0x40]);
  uVar23 = 2;
  if (uVar9 == '\0') {
    if (2 < DAT_140088708) {
      pcVar14 = (char *)&DAT_140088708;
      cVar8 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar8 != '\0') {
        pVVar21 = (VHD_SURFACE_PARAMETERS *)(uVar23 & 0xffffffff);
        pcVar14 = "VhdmpiSurfaceVirtualDisk";
        TraceEvents("VhdmpiSurfaceVirtualDisk",0x7b5,(int)uVar23,0x10,
                    "VhdmpiSurfaceVirtualDisk: invalid surface request");
      }
    }
    lVar10 = -0x3ffffff3;
    puVar18 = auStackY_108;
    p_Var26 = local_b8;
    bVar7 = false;
    goto LAB_1400b92ea;
  }
  lVar19 = 0;
  if (0x57 < *(uint *)(lVar1 + 0x10)) {
    lVar19 = *(longlong *)(param_2 + 0x18);
  }
  puVar24 = (undefined4 *)0x0;
  if (0x2f < *(uint *)(lVar1 + 8)) {
    puVar24 = *(undefined4 **)(param_2 + 0x18);
  }
  local_a8 = *(uint *)(p_Var2 + 4);
  p_Var20 = *(_VHD_VIRTUAL_DISK **)(local_b8 + 0x38);
  cVar8 = (char)local_a8;
  pcVar14 = (char *)local_b8;
  if (p_Var20[0x56] == (_VHD_VIRTUAL_DISK)0x0) {
LAB_1400b8d63:
    if ((*(uint *)(local_b8 + 4) & 1) == 0) {
      if ((*(uint *)(local_b8 + 4) & 0x10) == 0) {
LAB_1400b8ddc:
        uVar23 = 2;
        if (*(uint *)(p_Var2 + 0xc) != 0) {
          local_a0 = p_Var2 + *(uint *)(p_Var2 + 0xc);
          local_98 = *(undefined4 *)(p_Var2 + 0x10);
        }
        if (((byte)p_Var2[0x14] & 8) != 0) {
          local_90 = *(undefined8 *)(p_Var2 + 0x18);
          uStack_88 = *(undefined8 *)(p_Var2 + 0x20);
        }
        if (((byte)p_Var2[0x14] & 2) != 0) {
          if ((lVar19 == 0) || (puVar24 == (undefined4 *)0x0)) {
            if (2 < DAT_140088708) {
              pcVar14 = (char *)&DAT_140088708;
              cVar8 = _tlgKeywordOn(0x140088708,4);
              if (cVar8 != '\0') {
                pVVar21 = (VHD_SURFACE_PARAMETERS *)(uVar23 & 0xffffffff);
                pcVar14 = "VhdmpiSurfaceVirtualDisk";
                TraceEvents("VhdmpiSurfaceVirtualDisk",0x808,(int)uVar23,4,
                            "VhdmpiRegisterIoCallbacks: input or output buffer is too small");
              }
            }
            lVar10 = -0x3fffffdd;
            goto LAB_1400b8d29;
          }
          local_68 = *(undefined8 *)(lVar19 + 0x38);
          local_78 = *(undefined8 *)(lVar19 + 0x40);
          local_70 = *(undefined8 *)(lVar19 + 0x48);
          local_80 = *(undefined8 *)(lVar19 + 0x50);
        }
        local_a4 = (uint)*(ushort *)(p_Var2 + 0x14);
        local_94 = (uint)*(ushort *)(p_Var2 + 0x16);
        if (cVar8 < '\0') {
          local_60 = *(undefined8 *)(p_Var2 + 0x28);
          local_58 = *(undefined8 *)(p_Var2 + 0x30);
        }
        pcVar14 = (char *)(p_Var20 + 0x70);
        pVVar15 = (VHD_SECURITY_CONTEXT *)pcVar14;
        VhdmpiAcquirePassiveLock((longlong)pcVar14);
        uVar25 = local_a8 & 1;
        pVVar22 = (VHD_SURFACE_PARAMETERS *)(ulonglong)uVar25;
        if ((Microsoft_Windows_VHDMPEnableBits & 1) != 0) {
          McTemplateK0zp_EtwWriteTransfer
                    (pVVar15,&VhdSurfaceBegin,pVVar21,
                     *(wchar_t **)(*(longlong *)(p_Var20 + 0x90) + 0x78));
        }
        p_Var26 = local_b8;
        pVVar21 = pVVar22;
        uVar23 = VhdmpiAcquireSurfaceBackingStoreChainAccess
                           ((VHD_SECURITY_CONTEXT *)(local_b8 + 0x10),
                            *(_VHD_BACKING_STORE_HEADER **)(p_Var20 + 0x90),uVar25);
        lVar10 = (long)uVar23;
        if (lVar10 < 0) {
          VhdmpiReleasePassiveLock((longlong)pcVar14);
        }
        else {
          local_c7[0] = '\x01';
          puVar18 = auStackY_108;
          while (p_Var16 = *(_VHD_SURFACE **)(p_Var20 + 200), p_Var16 != (_VHD_SURFACE *)0x0) {
            local_c0 = p_Var16;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8f23;
            KeResetEvent(p_Var16 + 0x80);
            p_Var16 = local_c0;
            pVVar21 = (VHD_SURFACE_PARAMETERS *)&local_a8;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8f38;
            uVar9 = VhdmpiIsSurfaceShareable(p_Var26,p_Var16,pVVar21);
            if (uVar9 == '\0') {
              lVar10 = -0x3fffffbd;
              LOCK();
              p_Var16 = p_Var16 + 0x48;
              lVar1 = *(longlong *)p_Var16;
              *(longlong *)p_Var16 = *(longlong *)p_Var16 + 1;
              UNLOCK();
              if (lVar1 + 1 < 2) {
                pcVar6 = (code *)swi(0x29);
                (*pcVar6)(0xe);
                puVar18 = puVar18 + 8;
              }
              bVar7 = true;
              *(undefined8 *)(puVar18 + -8) = 0x1400b9095;
              VhdmpiReleasePassiveLock((longlong)(p_Var20 + 0x70));
              pVVar21 = (VHD_SURFACE_PARAMETERS *)0x0;
              pcVar14 = (char *)(local_c0 + 0x80);
              *(undefined8 *)(puVar18 + -8) = 0x1400b90a9;
              KeSetEvent(pcVar14,0);
              goto LAB_1400b92ea;
            }
            if ((*(longlong *)(p_Var16 + 0x30) != 0) && (p_Var16[0x41] == (_VHD_SURFACE)0x0)) {
              *(undefined8 *)(puVar18 + -8) = 0x1400b902e;
              VhdmpiAcquirePassiveLock((longlong)(p_Var20 + 0xb8));
              *(longlong *)(local_c0 + 0x30) = *(longlong *)(local_c0 + 0x30) + 1;
              *(_VHD_SURFACE **)(p_Var26 + 0x50) = local_c0;
              *(undefined8 *)(puVar18 + -8) = 0x1400b9046;
              VhdmpiReleasePassiveLock((longlong)(p_Var20 + 0xb8));
              *(undefined8 *)(p_Var26 + 0x120) = local_68;
              *(undefined8 *)(puVar18 + -8) = 0x1400b905f;
              ExReInitializeRundownProtection(p_Var26 + 0x110);
              break;
            }
            LOCK();
            p_Var16 = p_Var16 + 0x48;
            lVar1 = *(longlong *)p_Var16;
            *(longlong *)p_Var16 = *(longlong *)p_Var16 + 1;
            UNLOCK();
            if (lVar1 + 1 < 2) {
              pcVar6 = (code *)swi(0x29);
              (*pcVar6)(0xe);
              puVar18 = puVar18 + 8;
            }
            *(undefined8 *)(puVar18 + -8) = 0x1400b8f72;
            VhdmpiReleasePassiveLock((longlong)pcVar14);
            pVVar21 = (VHD_SURFACE_PARAMETERS *)0x0;
            p_Var16 = local_c0 + 0x80;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8f86;
            KeSetEvent(p_Var16);
            p_Var16 = local_c0;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8f96;
            VhdmpiHaltSurfaceOrWait(p_Var16,0,pVVar21);
            p_Var16 = local_c0;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8f9f;
            VhdmpiReleaseSurface((longlong)p_Var16);
            local_c0 = (_VHD_SURFACE *)0x0;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8fab;
            VhdmpiAcquirePassiveLock((longlong)pcVar14);
          }
          if (local_c0 == (_VHD_SURFACE *)0x0) {
            *(_VHD_SURFACE ***)(puVar18 + 0x20) = &local_c0;
            pVVar21 = (VHD_SURFACE_PARAMETERS *)&local_a8;
            *(undefined8 *)(puVar18 + -8) = 0x1400b8fe6;
            lVar10 = VhdmpiCreateSurface(p_Var26,p_Var20,pVVar21,local_c7,
                                         *(_VHD_SURFACE ***)(puVar18 + 0x20));
            if (lVar10 < 0) {
              *(undefined8 *)(puVar18 + -8) = 0x1400b8ff9;
              VhdmpiReleasePassiveLock((longlong)(p_Var20 + 0x70));
              pcVar14 = (char *)0x0;
              if (local_c0 != (_VHD_SURFACE *)0x0) {
                pcVar14 = (char *)(local_c0 + 0x80);
                pVVar21 = (VHD_SURFACE_PARAMETERS *)0x0;
                *(undefined8 *)(puVar18 + -8) = 0x1400b9012;
                KeSetEvent(pcVar14,0);
              }
              bVar7 = false;
              goto LAB_1400b92ea;
            }
          }
          LOCK();
          p_Var16 = local_c0 + 0x48;
          lVar1 = *(longlong *)p_Var16;
          *(longlong *)p_Var16 = *(longlong *)p_Var16 + 1;
          UNLOCK();
          if (lVar1 + 1 < 2) {
            pcVar6 = (code *)swi(0x29);
            (*pcVar6)(0xe);
            puVar18 = puVar18 + 8;
          }
          uVar25 = local_a8;
          p_Var16 = local_c0;
          bVar7 = true;
          if ((*(uint *)(local_c0 + 0x38) & 0x2000) != 0) {
            *(undefined8 *)(puVar18 + -8) = 0x1400b90ef;
            lVar10 = VhdmpiRegisterForBootSurface(p_Var16,uVar25);
            if (lVar10 < 0) {
              if (2 < DAT_140088708) {
                uVar25 = 0x10;
                *(undefined8 *)(puVar18 + -8) = 0x1400b910f;
                cVar8 = _tlgKeywordOn(0x140088708,0x10);
                if (cVar8 != '\0') {
                  *(long *)(puVar18 + 0x28) = lVar10;
                  *(char **)(puVar18 + 0x20) =
                       "VhdmpiSurfaceVirtualDisk: failure to register for auto-attach: 0x%08x";
                  *(undefined8 *)(puVar18 + -8) = 0x1400b913d;
                  TraceEvents("VhdmpiSurfaceVirtualDisk",0x88d,uVar25 - 0xe,uVar25,
                              *(char **)(puVar18 + 0x20));
                }
              }
              *(undefined8 *)(puVar18 + -8) = 0x1400b9146;
              VhdmpiReleasePassiveLock((longlong)(p_Var20 + 0x70));
              pVVar21 = (VHD_SURFACE_PARAMETERS *)0x0;
              p_Var16 = local_c0 + 0x80;
              uVar13 = 0;
              *(undefined8 *)(puVar18 + -8) = 0x1400b915a;
              KeSetEvent(p_Var16,0);
              pcVar14 = (char *)local_c0;
              *(undefined8 *)(puVar18 + -8) = 0x1400b916a;
              VhdmpiHaltSurfaceOrWait
                        ((_VHD_SURFACE *)pcVar14,CONCAT71((int7)((ulonglong)uVar13 >> 8),1),pVVar21)
              ;
              goto LAB_1400b92ea;
            }
          }
          *(undefined8 *)(puVar18 + -8) = 0x1400b9178;
          VhdmpiReleasePassiveLock((longlong)(p_Var20 + 0x70));
          if ((local_a4 & 2) != 0) {
            *(_VHD_HANDLE_CONTEXT **)(puVar24 + 2) = p_Var26;
            *(code **)(puVar24 + 4) = VhdmpParserStartIo;
            *(undefined8 *)(puVar18 + -8) = 0x1400b91a0;
            uVar11 = VhdmpiSrbExtensionSize((longlong)p_Var20);
            uVar25 = local_94;
            puVar24[1] = uVar11;
            *(code **)(puVar24 + 6) = VhdmpSaveData;
            *(code **)(puVar24 + 8) = VhdmpRestoreData;
            *puVar24 = 0x38;
            puVar24[10] = 0;
            plVar3 = *(longlong **)(p_Var20 + 0x90);
            pcVar6 = *(code **)(*plVar3 + 0x238);
            if (pcVar6 != (code *)0x0) {
              *(undefined8 *)(puVar18 + -8) = 0x1400b91e8;
              cVar8 = (*pcVar6)(plVar3,uVar25);
              if (cVar8 != '\0') {
                puVar24[10] = puVar24[10] | 1;
              }
            }
            *(undefined8 *)(param_2 + 0x38) = 0x30;
            if ((local_a4 & 0x200) != 0) {
              *(undefined8 *)(puVar18 + -8) = 0x1400b9206;
              uVar13 = PsGetCurrentProcess();
              *(undefined8 *)(p_Var26 + 0x60) = uVar13;
              *(undefined8 *)(puVar18 + -8) = 0x1400b921e;
              ObfReferenceObjectWithTag(uVar13,0x75444856);
            }
          }
          p_Var16 = local_c0;
          if ((p_Var20[0x51] != (_VHD_VIRTUAL_DISK)0x0) && (p_Var20[0x52] == (_VHD_VIRTUAL_DISK)0x0)
             ) {
            *(undefined8 *)(puVar18 + -8) = 0x1400b9238;
            VhdmpiInitializePrefetchState(p_Var16);
          }
          p_Var16 = local_c0;
          uVar25 = *(uint *)(local_c0 + 0x38);
          if ((uVar25 & 0x200) == 0) {
            if ((uVar25 >> 10 & 1) == 0) {
              *(undefined8 *)(puVar18 + -8) = 0x1400b92c4;
              VhdmpiReportLoopbackSurfaceAndQueueIrp(p_Var20,p_Var16,param_2);
              lVar10 = 0x103;
            }
            else {
              pVVar21 = (VHD_SURFACE_PARAMETERS *)&local_a8;
              *(undefined8 *)(puVar18 + -8) = 0x1400b9281;
              lVar10 = VhdmpiNonPnpSurface(p_Var16,p_Var20,pVVar21);
              if ((-1 < lVar10) && ((Microsoft_Windows_VHDMPEnableBits & 1) != 0)) {
                lVar1 = *(longlong *)(p_Var20 + 0x90);
                *(_VHD_VIRTUAL_DISK **)(puVar18 + 0x20) = p_Var20 + 0x970;
                pwVar5 = *(wchar_t **)(lVar1 + 0x78);
                *(undefined8 *)(puVar18 + -8) = 0x1400b92b3;
                McTemplateK0zj_EtwWriteTransfer
                          (p_Var16,&VhdSurfaceNonPnp,pVVar21,pwVar5,*(undefined8 *)(puVar18 + 0x20))
                ;
              }
            }
          }
          else {
            lVar10 = 0;
            if ((Microsoft_Windows_VHDMPEnableBits & 1) != 0) {
              lVar1 = *(longlong *)(p_Var20 + 0x90);
              *(undefined4 *)(puVar18 + 0x20) = 0;
              pwVar5 = *(wchar_t **)(lVar1 + 0x78);
              *(undefined8 *)(puVar18 + -8) = 0x1400b9267;
              McTemplateK0zqp_EtwWriteTransfer((ulonglong)uVar25,&VhdSurfaceHidden,pVVar21,pwVar5);
            }
          }
          pVVar21 = (VHD_SURFACE_PARAMETERS *)0x0;
          pcVar14 = (char *)(local_c0 + 0x80);
          local_c7[0] = '\0';
          *(undefined8 *)(puVar18 + -8) = 0x1400b92e1;
          KeSetEvent(pcVar14,0);
        }
        goto LAB_1400b92ea;
      }
      lVar10 = -0x3fffffde;
    }
    else {
      uVar9 = VhdmpiVerifySurfaceAccess(local_b8,p_Var2);
      if (uVar9 != '\0') goto LAB_1400b8ddc;
      if (2 < DAT_140088708) {
        pcVar14 = (char *)&DAT_140088708;
        cVar8 = _tlgKeywordOn(0x140088708,0x10);
        if (cVar8 != '\0') {
          pcVar14 = "VhdmpiSurfaceVirtualDisk";
          pVVar21 = (VHD_SURFACE_PARAMETERS *)0x2;
          TraceEvents("VhdmpiSurfaceVirtualDisk",0x7ed,2,0x10,
                      "VhdmpiSurfaceVirtualDisk: caller has insufficient access to surface the VHD")
          ;
        }
      }
      lVar10 = -0x3fffffde;
    }
  }
  else {
    if ((local_a8 & 4) == 0) {
      if (p_Var20[0x57] != (_VHD_VIRTUAL_DISK)0x0) goto LAB_1400b8d63;
      if (2 < DAT_140088708) {
        pcVar14 = (char *)&DAT_140088708;
        cVar8 = _tlgKeywordOn(0x140088708,0x10);
        if (cVar8 != '\0') {
          _Var17 = 0x7da;
          pcVar12 = "VhdmpiSurfaceVirtualDisk: custom diff-chain not yet built";
          goto LAB_1400b8d06;
        }
      }
    }
    else if (2 < DAT_140088708) {
      pcVar14 = (char *)&DAT_140088708;
      cVar8 = _tlgKeywordOn(0x140088708,0x10);
      if (cVar8 != '\0') {
        _Var17 = 1999;
        pcVar12 = "VhdmpiSurfaceVirtualDisk: custom diff-chain is not allowed to attach permanently"
        ;
LAB_1400b8d06:
        pVVar21 = (VHD_SURFACE_PARAMETERS *)(uVar23 & 0xffffffff);
        pcVar14 = "VhdmpiSurfaceVirtualDisk";
        TraceEvents("VhdmpiSurfaceVirtualDisk",_Var17,(int)uVar23,0x10,pcVar12);
      }
    }
    lVar10 = -0x3ffffff3;
  }
LAB_1400b8d29:
  bVar7 = false;
  puVar18 = auStackY_108;
  p_Var26 = local_b8;
LAB_1400b92ea:
  if (local_c7[0] != '\0') {
    p_Var4 = *(_VHD_BACKING_STORE_HEADER **)(p_Var20 + 0x90);
    pcVar14 = (char *)(p_Var26 + 0x10);
    *(undefined8 *)(puVar18 + -8) = 0x1400b9306;
    VhdmpiReleaseSurfaceBackingStoreChainAccess
              ((VHD_SECURITY_CONTEXT *)pcVar14,p_Var4,(uint)pVVar22);
    pVVar21 = pVVar22;
  }
  if (((lVar10 < 0) && (p_Var20 != (_VHD_VIRTUAL_DISK *)0x0)) &&
     ((Microsoft_Windows_VHDMPEnableBits & 2) != 0)) {
    lVar1 = *(longlong *)(p_Var20 + 0x90);
    *(long *)(puVar18 + 0x20) = lVar10;
    pwVar5 = *(wchar_t **)(lVar1 + 0x78);
    *(undefined8 *)(puVar18 + -8) = 0x1400b932f;
    McTemplateK0zqp_EtwWriteTransfer(pcVar14,&VhdSurfaceError,pVVar21,pwVar5);
  }
  p_Var16 = local_c0;
  if (bVar7) {
    *(undefined8 *)(puVar18 + -8) = 0x1400b933d;
    VhdmpiReleaseSurface((longlong)p_Var16);
  }
  if ((lVar10 < 0) && (2 < DAT_140088708)) {
    uVar25 = 0x80000;
    *(undefined8 *)(puVar18 + -8) = 0x1400b935f;
    cVar8 = _tlgKeywordOn(0x140088708,0x80000);
    if (cVar8 != '\0') {
      *(long *)(puVar18 + 0x28) = lVar10;
      *(char **)(puVar18 + 0x20) = "Return with status 0x%08X";
      *(undefined8 *)(puVar18 + -8) = 0x1400b938a;
      TraceEvents("VhdmpiSurfaceVirtualDisk",0x8f7,2,uVar25,*(char **)(puVar18 + 0x20));
    }
  }
  *(undefined8 *)(puVar18 + -8) = 0x1400b9398;
  return lVar10;
}

