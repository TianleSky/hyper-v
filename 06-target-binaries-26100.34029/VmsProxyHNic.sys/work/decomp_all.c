/***********************************************
 * 140001020  VmsNicPxyAdapterShutdownEx  (146 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyAdapterShutdownEx(longlong param_1,undefined4 param_2,undefined8 param_3)

{
  bool bVar1;
  longlong lVar2;
  
  *(undefined1 *)(param_1 + 0x92) = 0;
  lVar2 = param_1;
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_Lq(lVar2,4,param_3,0x57);
    }
    (*DAT_1400081a0)(*(undefined8 *)(param_1 + 0x40),param_2);
    VmsNicPxyMiniportDeref(param_1);
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Lq(lVar2,2,param_3,0x58);
  }
  return;
}



/***********************************************
 * 1400010bc  VmsNicPxyAllocateMiniport  (546 bytes)
 ***********************************************/

longlong *
VmsNicPxyAllocateMiniport(longlong param_1,char param_2,ushort *param_3,undefined4 *param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  longlong *plVar5;
  void *_Dst;
  undefined8 uVar6;
  undefined8 *puVar7;
  undefined1 *puVar8;
  undefined8 uVar9;
  undefined2 uVar10;
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [40];
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  puVar8 = auStack_58;
  local_28 = 0;
  uStack_20 = 0;
  uVar6 = 0x40;
  local_18 = 0;
  uVar9 = 0x6e536d56;
  plVar5 = (longlong *)ExAllocatePool2(0x40,0xd8);
  if (plVar5 == (longlong *)0x0) {
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) {
      return (longlong *)0x0;
    }
    WPP_RECORDER_SF_(uVar6,2,uVar9,0x34);
    return (longlong *)0x0;
  }
  if (param_2 == '\0') {
    if ((*(longlong *)(param_3 + 4) == 0) || (0x7fff < *param_3)) {
      if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
        uVar10 = 0x35;
LAB_14000128f:
        WPP_RECORDER_SF_(uVar6,2,uVar9,uVar10);
      }
    }
    else {
      uVar6 = 0x40;
      uVar9 = 0x6e536d56;
      _Dst = (void *)ExAllocatePool2(0x40,*param_3);
      plVar5[4] = (longlong)_Dst;
      if (_Dst != (void *)0x0) {
        memmove(_Dst,*(void **)(param_3 + 4),(ulonglong)*param_3);
        *(ushort *)(plVar5 + 3) = *param_3;
        *(ushort *)((longlong)plVar5 + 0x1a) = *param_3;
        goto LAB_1400011bf;
      }
      if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
        uVar10 = 0x36;
        goto LAB_14000128f;
      }
    }
    if (plVar5[4] != 0) {
      ExFreePoolWithTag(plVar5[4],0);
    }
    ExFreePoolWithTag(plVar5,0);
    plVar5 = (longlong *)0x0;
  }
  else {
    uVar2 = param_4[1];
    uVar3 = param_4[2];
    uVar4 = param_4[3];
    *(undefined4 *)(plVar5 + 5) = *param_4;
    *(undefined4 *)((longlong)plVar5 + 0x2c) = uVar2;
    *(undefined4 *)(plVar5 + 6) = uVar3;
    *(undefined4 *)((longlong)plVar5 + 0x34) = uVar4;
LAB_1400011bf:
    *(undefined4 *)((longlong)plVar5 + 0x9c) = 0;
    *(char *)(plVar5 + 2) = param_2;
    *(undefined2 *)((longlong)plVar5 + 0x91) = 1;
    plVar5[8] = param_1;
    KeInitializeSpinLock(plVar5 + 0x14);
    KeInitializeEvent(plVar5 + 0x15,0,0);
    KeInitializeEvent(plVar5 + 0x18,0,0);
    KeAcquireInStackQueuedSpinLock(&DAT_140008200,&local_28);
    puVar7 = &DAT_1400081f0;
    if ((longlong **)DAT_1400081f0[1] != &DAT_1400081f0) {
      puVar7 = (undefined8 *)0x3;
      pcVar1 = (code *)swi(0x29);
      DAT_1400081f0 = (longlong *)(*pcVar1)();
      puVar8 = auStack_50;
    }
    plVar5[1] = (longlong)puVar7;
    *plVar5 = (longlong)DAT_1400081f0;
    DAT_1400081f0[1] = (longlong)plVar5;
    *(undefined8 *)(puVar8 + -8) = 0x14000126b;
    DAT_1400081f0 = plVar5;
    KeReleaseInStackQueuedSpinLock(puVar8 + 0x30);
    LOCK();
    DAT_140008208 = DAT_140008208 + 1;
    UNLOCK();
  }
  return plVar5;
}



/***********************************************
 * 1400012f0  VmsNicPxyCancelDirectOidRequest  (133 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyCancelDirectOidRequest(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  longlong lVar2;
  
  lVar2 = param_1;
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_q(lVar2,4,param_3,0x4c);
    }
    (*DAT_1400081b8)(*(undefined8 *)(param_1 + 0x40),param_2);
    VmsNicPxyMiniportDeref(param_1);
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(lVar2,2,param_3,0x4d);
  }
  return;
}



/***********************************************
 * 140001380  VmsNicPxyCancelOidRequest  (133 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyCancelOidRequest(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  longlong lVar2;
  
  lVar2 = param_1;
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_q(lVar2,4,param_3,0x48);
    }
    (*DAT_1400081a8)(*(undefined8 *)(param_1 + 0x40),param_2);
    VmsNicPxyMiniportDeref(param_1);
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(lVar2,2,param_3,0x49);
  }
  return;
}



/***********************************************
 * 140001410  VmsNicPxyCancelSendNetBufferLists  (39 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyCancelSendNetBufferLists(longlong param_1)

{
  if ((DAT_140008180 != (code *)0x0) && (*(char *)(param_1 + 0x92) != '\0')) {
    (*DAT_140008180)(*(undefined8 *)(param_1 + 0x40));
  }
  return;
}



/***********************************************
 * 140001440  VmsNicPxyClose  (79 bytes)
 ***********************************************/

undefined8 VmsNicPxyClose(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x1b);
  }
  LOCK();
  DAT_140008120 = DAT_140008120 + -1;
  UNLOCK();
  *(undefined4 *)(param_2 + 0x30) = 0;
  *(undefined8 *)(param_2 + 0x38) = 0;
  IofCompleteRequest(param_2,0);
  return 0;
}



/***********************************************
 * 1400014a0  VmsNicPxyCloseNDKAdapterHandler  (140 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyCloseNDKAdapterHandler(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  longlong lVar2;
  
  lVar2 = param_1;
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_q(lVar2,4,param_3,0x5c);
    }
    (*DAT_1400081d8)(*(undefined8 *)(param_1 + 0x40),param_2);
    LOCK();
    *(int *)(param_1 + 0x98) = *(int *)(param_1 + 0x98) + -1;
    UNLOCK();
    VmsNicPxyMiniportDeref(param_1);
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(lVar2,2,param_3,0x5d);
  }
  return;
}



/***********************************************
 * 140001540  VmsNicPxyConfigRestore  (89 bytes)
 ***********************************************/

undefined8 VmsNicPxyConfigRestore(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,100);
  }
  puVar1 = VmsNicPxyFindMiniportByHandle(param_1);
  if (puVar1 != (undefined8 *)0x0) {
    uVar2 = puVar1[0x11];
    puVar1[0x11] = 0;
  }
  return uVar2;
}



/***********************************************
 * 1400015a0  VmsNicPxyConfigSave  (282 bytes)
 ***********************************************/

undefined8 VmsNicPxyConfigSave(longlong param_1,void *param_2,ulonglong param_3)

{
  undefined8 *puVar1;
  void *_Dst;
  undefined8 uVar2;
  ulonglong _Size;
  
  _Size = param_3 & 0xffffffff;
  uVar2 = 0;
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_qd(param_1,4,param_3,0x60);
  }
  puVar1 = VmsNicPxyFindMiniportByHandle(param_1);
  if ((puVar1 == (undefined8 *)0x0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  if (puVar1[0x11] != 0) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_(param_1,4,param_3,0x62);
    }
    ExFreePoolWithTag(puVar1[0x11],0);
    puVar1[0x11] = 0;
  }
  _Dst = (void *)ExAllocatePool2(0x40,_Size,0x6e536d56);
  puVar1[0x11] = _Dst;
  if (_Dst == (void *)0x0) {
    uVar2 = 0xc000009a;
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_D();
    }
  }
  else {
    memmove(_Dst,param_2,_Size);
  }
  return uVar2;
}



/***********************************************
 * 1400016d0  VmsNicPxyCreate  (79 bytes)
 ***********************************************/

undefined8 VmsNicPxyCreate(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x1a);
  }
  LOCK();
  DAT_140008120 = DAT_140008120 + 1;
  UNLOCK();
  *(undefined4 *)(param_2 + 0x30) = 0;
  *(undefined8 *)(param_2 + 0x38) = 0;
  IofCompleteRequest(param_2,0);
  return 0;
}



/***********************************************
 * 140001730  VmsNicPxyDeviceControl  (178 bytes)
 ***********************************************/

int VmsNicPxyDeviceControl(undefined4 *param_1,longlong param_2,undefined8 param_3)

{
  int iVar1;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x2c);
  }
  if ((*(char *)(param_2 + 0x40) == '\0') &&
     (*(int *)(*(longlong *)(param_2 + 0xb8) + 0x18) == 0x220047)) {
    iVar1 = VmsNicPxySwitchRegister(param_1,param_2,param_3);
  }
  else {
    iVar1 = -0x3ffffff0;
  }
  *(int *)(param_2 + 0x30) = iVar1;
  IofCompleteRequest(param_2,0);
  if ((iVar1 < 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_qqd();
  }
  return iVar1;
}



/***********************************************
 * 1400017f0  VmsNicPxyDevicePnPEvent  (147 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyDevicePnPEvent(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  longlong lVar2;
  
  lVar2 = param_1;
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_Lq(lVar2,4,param_3,0x4e);
    }
    (*DAT_140008198)(*(undefined8 *)(param_1 + 0x40),param_2);
    VmsNicPxyMiniportDeref(param_1);
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Lq(lVar2,2,param_3,0x4f);
  }
  return;
}



/***********************************************
 * 140001890  VmsNicPxyDirectOidRequest  (162 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyDirectOidRequest(longlong param_1,undefined8 param_2)

{
  bool bVar1;
  int iVar2;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_DLq();
  }
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    iVar2 = (*DAT_1400081b0)(*(undefined8 *)(param_1 + 0x40),param_2);
    VmsNicPxyMiniportDeref(param_1);
    if (iVar2 == 0) {
      return 0;
    }
  }
  else {
    iVar2 = -0x3ffeffef;
  }
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Dd();
  }
  return iVar2;
}



/***********************************************
 * 140001940  VmsNicPxyDriverUnload  (64 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyDriverUnload(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x59);
  }
  if (DAT_140008150 != (code *)0x0) {
    (*DAT_140008150)(param_1);
  }
  return;
}



/***********************************************
 * 140001988  VmsNicPxyFindMiniportByHandle  (120 bytes)
 ***********************************************/

undefined8 * VmsNicPxyFindMiniportByHandle(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  local_28 = 0;
  uStack_20 = 0;
  local_18 = 0;
  KeAcquireInStackQueuedSpinLock(&DAT_140008200,&local_28);
  for (puVar1 = DAT_1400081f0;
      (puVar2 = (undefined8 *)0x0, (undefined8 **)puVar1 != &DAT_1400081f0 &&
      (puVar2 = puVar1, puVar1[7] != param_1)); puVar1 = (undefined8 *)*puVar1) {
  }
  KeReleaseInStackQueuedSpinLock(&local_28);
  return puVar2;
}



/***********************************************
 * 140001a10  VmsNicPxyHaltEx  (154 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyHaltEx(longlong *param_1,undefined4 param_2,undefined8 param_3)

{
  bool bVar1;
  longlong *plVar2;
  
  *(undefined1 *)((longlong)param_1 + 0x92) = 0;
  plVar2 = param_1;
  bVar1 = VmsNicPxyMiniportRef((longlong)param_1);
  if (bVar1) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_Lq(plVar2,4,param_3,0x55);
    }
    (*DAT_140008148)(param_1[8],param_2);
    VmsNicPxyMiniportDeref((longlong)param_1);
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Lq(plVar2,2,param_3,0x56);
  }
  VmsNicPxyRemoveMiniport(param_1);
  return;
}



/***********************************************
 * 140001ac0  VmsNicPxyIMInitDevInstance  (515 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyIMInitDevInstance(longlong param_1,ushort *param_2,longlong param_3)

{
  ushort uVar1;
  int iVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined2 uVar6;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  
  if ((param_1 != DAT_1400081e0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  local_48 = 0;
  uStack_40 = 0;
  local_38 = 0;
  KeAcquireInStackQueuedSpinLock(&DAT_140008200);
  puVar5 = (undefined8 *)0x0;
  if ((undefined8 **)DAT_1400081f0 != &DAT_1400081f0) {
    uVar1 = *param_2;
    puVar4 = DAT_1400081f0;
    do {
      if ((*(ushort *)(puVar4 + 3) == uVar1) &&
         (iVar2 = memcmp((void *)puVar4[4],*(void **)(param_2 + 4),(ulonglong)uVar1),
         puVar5 = puVar4, iVar2 == 0)) break;
      puVar4 = (undefined8 *)*puVar4;
      puVar5 = (undefined8 *)0x0;
    } while ((undefined8 **)puVar4 != &DAT_1400081f0);
  }
  KeReleaseInStackQueuedSpinLock(&local_48);
  if (puVar5 == (undefined8 *)0x0) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_Zq();
    }
    plVar3 = VmsNicPxyAllocateMiniport(param_3,'\0',param_2,(undefined4 *)0x0);
    if (plVar3 == (longlong *)0x0) {
      iVar2 = -0x3fffff66;
      goto LAB_140001c76;
    }
    iVar2 = NdisIMInitializeDeviceInstanceEx(param_1,param_2);
    if (iVar2 == 0) {
      return 0;
    }
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) {
      return iVar2;
    }
    uVar6 = 0x3c;
  }
  else {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_Zq();
    }
    param_1 = puVar5[7];
    plVar3 = puVar5 + 9;
    *(undefined1 *)(puVar5 + 0x12) = 1;
    puVar5[8] = param_3;
    puVar5[0xb] = param_3;
    iVar2 = (*DAT_140008140)(param_1,0);
    if (iVar2 == 0) {
      *(undefined1 *)((longlong)puVar5 + 0x92) = 1;
      VmsNicPxyMiniportRefOpen((longlong)puVar5);
      return 0;
    }
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) {
      return iVar2;
    }
    uVar6 = 0x3e;
  }
  WPP_RECORDER_SF_qd(param_1,2,plVar3,uVar6);
LAB_140001c76:
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Zqd();
  }
  return iVar2;
}



/***********************************************
 * 140001cd0  VmsNicPxyIndicateStatus  (253 bytes)
 ***********************************************/

void VmsNicPxyIndicateStatus(longlong param_1,longlong param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  uint uVar2;
  undefined2 uVar4;
  ulonglong uVar3;
  
  puVar1 = VmsNicPxyFindMiniportByHandle(param_1);
  if ((puVar1 == (undefined8 *)0x0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  if (*(int *)(param_2 + 0x14) == 0x40010017) {
    uVar3 = *(ulonglong *)(param_2 + 0x30);
    *(undefined4 *)((longlong)puVar1 + 0x94) = *(undefined4 *)(uVar3 + 4);
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) goto LAB_140001da6;
    uVar4 = 0x51;
  }
  else {
    uVar2 = *(int *)(param_2 + 0x14) + 0xbffeffe8;
    uVar3 = (ulonglong)uVar2;
    if (uVar2 == 0) {
      if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) goto LAB_140001da6;
      uVar4 = 0x52;
    }
    else {
      if (uVar2 != 0x10048) {
        if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
          WPP_RECORDER_SF_dq();
        }
        goto LAB_140001da6;
      }
      if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) goto LAB_140001da6;
      uVar4 = 0x53;
    }
  }
  WPP_RECORDER_SF_Lq(uVar3,4,param_3,uVar4);
LAB_140001da6:
  NdisMIndicateStatusEx(param_1,param_2);
  return;
}



/***********************************************
 * 140001de0  VmsNicPxyInitializeEx  (215 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyInitializeEx(undefined8 param_1,undefined8 param_2,undefined8 *param_3)

{
  longlong lVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  int iVar6;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_qq();
  }
  lVar1 = param_3[2];
  *(undefined8 *)(lVar1 + 0x38) = param_1;
  param_3[2] = *(longlong *)(lVar1 + 0x40);
  uVar5 = param_3[1];
  *(undefined8 *)(lVar1 + 0x48) = *param_3;
  *(undefined8 *)(lVar1 + 0x50) = uVar5;
  uVar5 = param_3[3];
  *(undefined8 *)(lVar1 + 0x58) = param_3[2];
  *(undefined8 *)(lVar1 + 0x60) = uVar5;
  uVar2 = *(undefined4 *)((longlong)param_3 + 0x24);
  uVar3 = *(undefined4 *)(param_3 + 5);
  uVar4 = *(undefined4 *)((longlong)param_3 + 0x2c);
  *(undefined4 *)(lVar1 + 0x68) = *(undefined4 *)(param_3 + 4);
  *(undefined4 *)(lVar1 + 0x6c) = uVar2;
  *(undefined4 *)(lVar1 + 0x70) = uVar3;
  *(undefined4 *)(lVar1 + 0x74) = uVar4;
  uVar2 = *(undefined4 *)((longlong)param_3 + 0x34);
  uVar3 = *(undefined4 *)(param_3 + 7);
  uVar4 = *(undefined4 *)((longlong)param_3 + 0x3c);
  *(undefined4 *)(lVar1 + 0x78) = *(undefined4 *)(param_3 + 6);
  *(undefined4 *)(lVar1 + 0x7c) = uVar2;
  *(undefined4 *)(lVar1 + 0x80) = uVar3;
  *(undefined4 *)(lVar1 + 0x84) = uVar4;
  iVar6 = (*DAT_140008140)(param_1,param_2);
  if ((iVar6 != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_qd(param_1,2,param_3,0x2f);
  }
  *(undefined1 *)(lVar1 + 0x92) = 1;
  VmsNicPxyMiniportRefOpen(lVar1);
  return iVar6;
}



/***********************************************
 * 140001ec0  VmsNicPxyIsMiniportReloaded  (104 bytes)
 ***********************************************/

undefined8 VmsNicPxyIsMiniportReloaded(longlong param_1,undefined1 *param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  undefined1 uVar2;
  undefined7 uVar3;
  undefined8 uVar4;
  
  uVar2 = (undefined1)param_1;
  uVar3 = (undefined7)((ulonglong)param_1 >> 8);
  puVar1 = VmsNicPxyFindMiniportByHandle(param_1);
  uVar4 = 0;
  if (puVar1 == (undefined8 *)0x0) {
    uVar4 = 0xc0010006;
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_qd(CONCAT71(uVar3,uVar2),2,param_3,0x71);
    }
  }
  else {
    *param_2 = *(undefined1 *)(puVar1 + 0x12);
  }
  return uVar4;
}



/***********************************************
 * 140001f30  VmsNicPxyLWMInitialize  (435 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyLWMInitialize(longlong param_1,longlong param_2,longlong *param_3,longlong *param_4)

{
  int iVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  
  iVar1 = 0;
  if ((param_1 != DAT_1400081e8) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  local_28 = 0;
  local_38 = 0;
  uStack_30 = 0;
  KeAcquireInStackQueuedSpinLock(&DAT_140008200,&local_38);
  for (plVar3 = DAT_1400081f0;
      (plVar2 = (longlong *)0x0, (longlong **)plVar3 != &DAT_1400081f0 &&
      ((plVar3[5] != *param_3 || (plVar2 = plVar3, plVar3[6] != param_3[1]))));
      plVar3 = (longlong *)*plVar3) {
  }
  KeReleaseInStackQueuedSpinLock(&local_38);
  if (plVar2 == (longlong *)0x0) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF__guid_q();
    }
    plVar2 = VmsNicPxyAllocateMiniport(param_2,'\x01',(ushort *)0x0,(undefined4 *)param_3);
    if (plVar2 == (longlong *)0x0) {
      iVar1 = -0x3fffff66;
    }
    else {
      iVar1 = (*VmsNdisLWMInitializeNetworkInterface)(param_1,plVar2,param_3,plVar2 + 7);
      if (iVar1 == 0) goto LAB_1400020bb;
      if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
        WPP_RECORDER_SF__guid_d();
      }
      VmsNicPxyRemoveMiniport(plVar2);
    }
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF__guid_qd();
    }
  }
  else {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF__guid_q();
    }
    *(undefined1 *)(plVar2 + 0x12) = 1;
    plVar2[8] = param_2;
LAB_1400020bb:
    *param_4 = plVar2[7];
  }
  return iVar1;
}



/***********************************************
 * 1400020f0  VmsNicPxyLWMStart  (201 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyLWMStart(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  undefined8 *puVar2;
  
  iVar1 = 0;
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,0x6c);
  }
  puVar2 = VmsNicPxyFindMiniportByHandle(param_1);
  if ((puVar2 == (undefined8 *)0x0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  *(undefined1 *)((longlong)puVar2 + 0x92) = 1;
  VmsNicPxyMiniportRefOpen((longlong)puVar2);
  if (*(char *)(puVar2 + 0x12) != '\x01') {
    iVar1 = (*VmsNdisLWMStartNetworkInterface)();
    if ((iVar1 != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_qd(param_1,2,param_3,0x6e);
    }
  }
  return iVar1;
}



/***********************************************
 * 1400021c0  VmsNicPxyLWMUninitialize  (158 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyLWMUninitialize(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  longlong *plVar1;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,0x6f);
  }
  plVar1 = VmsNicPxyFindMiniportByHandle(param_1);
  if ((plVar1 == (longlong *)0x0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  (*VmsNdisLWMUninitializeNetworkInterface)(param_1);
  (*DAT_140008148)(plVar1[8],1);
  VmsNicPxyRemoveMiniport(plVar1);
  return;
}



/***********************************************
 * 140002268  VmsNicPxyMiniportDeref  (152 bytes)
 ***********************************************/

void VmsNicPxyMiniportDeref(longlong param_1)

{
  int *piVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  local_18 = 0;
  local_28 = 0;
  uStack_20 = 0;
  KeAcquireInStackQueuedSpinLock(param_1 + 0xa0,&local_28);
  piVar1 = (int *)(param_1 + 0x9c);
  *piVar1 = *piVar1 + -1;
  if ((*piVar1 < 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  if (*(int *)(param_1 + 0x9c) == 0) {
    KeSetEvent(param_1 + 0xc0,0,0);
  }
  KeReleaseInStackQueuedSpinLock(&local_28);
  return;
}



/***********************************************
 * 140002308  VmsNicPxyMiniportRef  (191 bytes)
 ***********************************************/

bool VmsNicPxyMiniportRef(longlong param_1)

{
  char cVar1;
  int iVar2;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  local_28 = 0;
  uStack_20 = 0;
  local_18 = 0;
  cVar1 = KeGetCurrentIrql();
  if (cVar1 == '\0') {
    KeWaitForSingleObject(param_1 + 0xa8,0,0,0,0);
  }
  KeAcquireInStackQueuedSpinLock(param_1 + 0xa0,&local_28);
  iVar2 = KeReadStateEvent(param_1 + 0xa8);
  if (iVar2 != 0) {
    *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0x9c) + 1;
    KeClearEvent(param_1 + 0xc0);
  }
  KeReleaseInStackQueuedSpinLock(&local_28);
  return iVar2 != 0;
}



/***********************************************
 * 1400023d0  VmsNicPxyMiniportRefOpen  (167 bytes)
 ***********************************************/

void VmsNicPxyMiniportRefOpen(longlong param_1)

{
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  local_18 = 0;
  local_28 = 0;
  uStack_20 = 0;
  KeAcquireInStackQueuedSpinLock(param_1 + 0xa0,&local_28);
  if ((*(int *)(param_1 + 0x9c) != 0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  KeSetEvent(param_1 + 0xa8,0,0);
  KeSetEvent(param_1 + 0xc0,0,0);
  KeReleaseInStackQueuedSpinLock(&local_28);
  return;
}



/***********************************************
 * 140002480  VmsNicPxyMiniportUnload  (250 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyMiniportUnload(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,0x65);
  }
  puVar1 = VmsNicPxyFindMiniportByHandle(param_1);
  if ((puVar1 == (undefined8 *)0x0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  *(undefined1 *)((longlong)puVar1 + 0x92) = 0;
  local_18 = 0;
  local_28 = 0;
  uStack_20 = 0;
  KeAcquireInStackQueuedSpinLock(puVar1 + 0x14,&local_28);
  KeClearEvent(puVar1 + 0x15);
  KeReleaseInStackQueuedSpinLock(&local_28);
  KeWaitForSingleObject(puVar1 + 0x18,0,0,0,0);
  (*DAT_140008148)(puVar1[8],1);
  puVar1[8] = 0;
  puVar1[0xb] = 0;
  return;
}



/***********************************************
 * 140002590  VmsNicPxyNetPnPEvent  (137 bytes)
 ***********************************************/

int VmsNicPxyNetPnPEvent(undefined8 param_1)

{
  int iVar1;
  
  iVar1 = NdisMNetPnPEvent();
  if (iVar1 == 0) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_Lq(param_1,4,&WPP_RECORDER_INITIALIZED,0x5f);
    }
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Lqd();
  }
  return iVar1;
}



/***********************************************
 * 140002620  VmsNicPxyOidRequest  (181 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyOidRequest(longlong param_1,longlong param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_2 + 4);
  bVar2 = VmsNicPxyMiniportRef(param_1);
  if (bVar2) {
    iVar3 = (*DAT_140008168)(*(undefined8 *)(param_1 + 0x40),param_2);
    VmsNicPxyMiniportDeref(param_1);
  }
  else {
    iVar3 = -0x3ffeffef;
  }
  if ((iVar1 != 2) && (iVar3 != -0x3fffff45)) {
    if (iVar3 == 0) {
      if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
        WPP_RECORDER_SF_DL();
      }
    }
    else if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_DLd();
    }
  }
  return iVar3;
}



/***********************************************
 * 1400026e0  VmsNicPxyOpenNDKAdapterHandler  (175 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyOpenNDKAdapterHandler(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  int iVar2;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,0x5a);
  }
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    iVar2 = (*DAT_1400081d0)(*(undefined8 *)(param_1 + 0x40),param_2,param_3);
    if (iVar2 == 0) {
      LOCK();
      *(int *)(param_1 + 0x98) = *(int *)(param_1 + 0x98) + 1;
      UNLOCK();
    }
    VmsNicPxyMiniportDeref(param_1);
    if (iVar2 == 0) {
      return 0;
    }
  }
  else {
    iVar2 = -0x3ffeffef;
  }
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_D();
  }
  return iVar2;
}



/***********************************************
 * 1400027a0  VmsNicPxyPause  (208 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyPause(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  int iVar2;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_Lq(param_1,4,param_3,0x40);
  }
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((*(char *)(param_1 + 0x91) != '\0') &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    iVar2 = (*DAT_140008158)(*(undefined8 *)(param_1 + 0x40),param_2);
    if (iVar2 == 0) {
      *(undefined1 *)(param_1 + 0x91) = 1;
    }
    VmsNicPxyMiniportDeref(param_1);
    if (iVar2 == 0) {
      return 0;
    }
  }
  else {
    iVar2 = -0x3ffeffef;
  }
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_D();
  }
  return iVar2;
}



/***********************************************
 * 140002878  VmsNicPxyRemoveMiniport  (324 bytes)
 ***********************************************/

void VmsNicPxyRemoveMiniport(longlong *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  int iVar3;
  code *pcVar4;
  int iVar5;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  local_28 = 0;
  uStack_20 = 0;
  local_18 = 0;
  KeAcquireInStackQueuedSpinLock(&DAT_140008200,&local_28);
  lVar1 = *param_1;
  if ((*(longlong **)(lVar1 + 8) == param_1) &&
     (plVar2 = (longlong *)param_1[1], (longlong *)*plVar2 == param_1)) {
    *plVar2 = lVar1;
    *(longlong **)(lVar1 + 8) = plVar2;
    KeReleaseInStackQueuedSpinLock(&local_28);
    LOCK();
    iVar5 = DAT_140008208 + -1;
    UNLOCK();
    iVar3 = DAT_140008208 + -1;
    DAT_140008208 = iVar5;
    if ((iVar3 < 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if ((*(int *)((longlong)param_1 + 0x9c) != 0) &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if (((int)param_1[0x13] != 0) &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if (param_1[4] != 0) {
      ExFreePoolWithTag(param_1[4],0);
    }
    if (param_1[0x11] != 0) {
      ExFreePoolWithTag(param_1[0x11],0);
    }
    ExFreePoolWithTag(param_1,0);
    return;
  }
  pcVar4 = (code *)swi(0x29);
  (*pcVar4)(3);
  pcVar4 = (code *)swi(3);
  (*pcVar4)();
  return;
}



/***********************************************
 * 1400029d0  VmsNicPxyRestart  (200 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int VmsNicPxyRestart(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  int iVar2;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,0x43);
  }
  bVar1 = VmsNicPxyMiniportRef(param_1);
  if (bVar1) {
    if ((*(char *)(param_1 + 0x91) != '\x01') &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    iVar2 = (*DAT_140008160)(*(undefined8 *)(param_1 + 0x40),param_2);
    if (iVar2 == 0) {
      *(undefined1 *)(param_1 + 0x91) = 0;
    }
    VmsNicPxyMiniportDeref(param_1);
    if (iVar2 == 0) {
      return 0;
    }
  }
  else {
    iVar2 = -0x3ffeffef;
  }
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_D();
  }
  return iVar2;
}



/***********************************************
 * 140002aa0  VmsNicPxyReturnNetBufferLists  (39 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyReturnNetBufferLists(longlong param_1)

{
  if ((DAT_140008178 != (code *)0x0) && (*(char *)(param_1 + 0x92) != '\0')) {
    (*DAT_140008178)(*(undefined8 *)(param_1 + 0x40));
  }
  return;
}



/***********************************************
 * 140002ad0  VmsNicPxySendNetBufferLists  (39 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxySendNetBufferLists(longlong param_1)

{
  if ((DAT_140008170 != (code *)0x0) && (*(char *)(param_1 + 0x92) != '\0')) {
    (*DAT_140008170)(*(undefined8 *)(param_1 + 0x40));
  }
  return;
}



/***********************************************
 * 140002b00  VmsNicPxySetMiniportAttributes  (255 bytes)
 ***********************************************/

int VmsNicPxySetMiniportAttributes(longlong param_1,char *param_2,undefined8 param_3)

{
  char cVar1;
  int iVar2;
  undefined8 *puVar3;
  
  cVar1 = *param_2;
  iVar2 = 0;
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_L(param_1,4,param_3,0x30);
  }
  puVar3 = VmsNicPxyFindMiniportByHandle(param_1);
  if ((puVar3 == (undefined8 *)0x0) &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  if (cVar1 == -0x62) {
    if ((puVar3[8] != *(longlong *)(param_2 + 8)) &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    *(undefined8 **)(param_2 + 8) = puVar3;
  }
  if (*(char *)(puVar3 + 0x12) == '\0') {
    iVar2 = NdisMSetMiniportAttributes(param_1,param_2);
    if ((iVar2 != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_qd(param_1,2,param_3,0x33);
    }
  }
  return iVar2;
}



/***********************************************
 * 140002c10  VmsNicPxySetOptionalHandlers  (229 bytes)
 ***********************************************/

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 VmsNicPxySetOptionalHandlers(undefined8 param_1,char *param_2,undefined8 param_3)

{
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_qL();
  }
  if (*param_2 == -0x4e) {
    if ((*(short *)(param_2 + 2) == 0x18) && (param_2[1] == '\x01')) {
      _DAT_1400081c8 = *(undefined8 *)param_2;
      DAT_1400081d0 = *(undefined8 *)(param_2 + 8);
      DAT_1400081d8 = *(undefined8 *)(param_2 + 0x10);
      return 0;
    }
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) {
      return 0xc000000d;
    }
    WPP_RECORDER_SF_Hc();
  }
  else {
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) {
      return 0xc000000d;
    }
    WPP_RECORDER_SF_L(param_1,2,param_3,0x13);
  }
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_qLd();
  }
  return 0xc000000d;
}



/***********************************************
 * 140002d00  VmsNicPxySetOptionsHandler  (147 bytes)
 ***********************************************/

int VmsNicPxySetOptionsHandler(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  undefined4 local_28;
  undefined4 local_24;
  code *local_20;
  code *local_18;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_q(param_1,4,param_3,0x10);
  }
  local_24 = 0;
  local_20 = VmsNicPxyOpenNDKAdapterHandler;
  local_28 = 0x1801b2;
  local_18 = VmsNicPxyCloseNDKAdapterHandler;
  iVar1 = NdisSetOptionalHandlers(param_1,&local_28);
  if ((iVar1 != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_D();
  }
  return iVar1;
}



/***********************************************
 * 140002d9c  VmsNicPxySwitchRegister  (739 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int VmsNicPxySwitchRegister(undefined4 *param_1,longlong param_2,undefined8 param_3)

{
  longlong lVar1;
  uint *puVar2;
  int iVar3;
  code *pcVar4;
  code *pcVar5;
  undefined2 uVar6;
  code *pcVar7;
  bool bVar8;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x1e);
  }
  lVar1 = *(longlong *)(param_2 + 0xb8);
  pcVar5 = (code *)0xa8;
  if ((*(uint *)(lVar1 + 0x10) < 0xa8) || (*(uint *)(lVar1 + 8) < 0x90)) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_D();
    }
    iVar3 = -0x3ffffff3;
    goto LAB_140003048;
  }
  if (DAT_140008124 != '\0') {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      WPP_RECORDER_SF_(param_1,2,0xa8,0x21);
    }
    iVar3 = -0x3fffffc8;
    goto LAB_140003048;
  }
  puVar2 = *(uint **)(lVar1 + 0x20);
  if ((puVar2[1] == 0) || (*puVar2 < 0xa8)) {
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      uVar6 = 0x22;
LAB_14000303c:
      WPP_RECORDER_SF_(param_1,2,pcVar5,uVar6);
    }
  }
  else {
    bVar8 = g_IsLWMSupported == '\0';
    param_1 = *(undefined4 **)(param_2 + 0x70);
    *(code **)(param_1 + 0x22) = VmsNicPxySwitchUnregister;
    *(code **)(param_1 + 0x20) = VmsNicPxyMiniportUnload;
    *(code **)(param_1 + 10) = VmsNicPxySetMiniportAttributes;
    *(code **)(param_1 + 0xc) = VmsNicPxyIndicateStatus;
    *(code **)(param_1 + 0x12) = VmsNicPxyNetPnPEvent;
    *(code **)(param_1 + 0xe) = VmsNicPxyIMInitDevInstance;
    *(code **)(param_1 + 0x10) = VmsNicPxySetOptionalHandlers;
    *(code **)(param_1 + 0x1c) = VmsNicPxyConfigSave;
    *(code **)(param_1 + 0x1e) = VmsNicPxyConfigRestore;
    *param_1 = 0x90;
    param_1[1] = 1;
    param_1[2] = 0xa8;
    param_1[3] = 1;
    if (bVar8) {
      pcVar4 = (code *)0x0;
      pcVar5 = (code *)0x0;
      pcVar7 = (code *)0x0;
    }
    else {
      pcVar4 = VmsNicPxyLWMUninitialize;
      pcVar5 = VmsNicPxyLWMStart;
      pcVar7 = VmsNicPxyLWMInitialize;
    }
    *(code **)(param_1 + 0x14) = pcVar7;
    *(code **)(param_1 + 0x16) = pcVar5;
    *(code **)(param_1 + 0x18) = pcVar4;
    *(code **)(param_1 + 0x1a) = VmsNicPxyIsMiniportReloaded;
    *(undefined8 *)(param_1 + 4) = DAT_1400081e0;
    *(undefined8 *)(param_1 + 6) = DAT_1400081e8;
    if (0 < DAT_140008108) {
      *(undefined1 *)(param_1 + 8) = 1;
    }
    if ((2 < *(byte *)((longlong)puVar2 + 9)) && (0x9f < *(ushort *)((longlong)puVar2 + 10))) {
      _DAT_140008128 = *(undefined8 *)(puVar2 + 2);
      uRam0000000140008130 = *(undefined8 *)(puVar2 + 4);
      DAT_140008138 = *(code **)(puVar2 + 6);
      DAT_140008140 = *(undefined8 *)(puVar2 + 8);
      DAT_140008148 = *(undefined8 *)(puVar2 + 10);
      DAT_140008150 = *(undefined8 *)(puVar2 + 0xc);
      DAT_140008158 = *(undefined8 *)(puVar2 + 0xe);
      DAT_140008160 = *(undefined8 *)(puVar2 + 0x10);
      DAT_140008168 = *(undefined8 *)(puVar2 + 0x12);
      DAT_140008170 = *(undefined8 *)(puVar2 + 0x14);
      DAT_140008178 = *(undefined8 *)(puVar2 + 0x16);
      DAT_140008180 = *(undefined8 *)(puVar2 + 0x18);
      _DAT_140008188 = *(undefined8 *)(puVar2 + 0x1a);
      uRam0000000140008190 = *(undefined8 *)(puVar2 + 0x1c);
      DAT_140008198 = *(undefined8 *)(puVar2 + 0x1e);
      DAT_1400081a0 = *(undefined8 *)(puVar2 + 0x20);
      DAT_1400081a8._0_4_ = puVar2[0x22];
      DAT_1400081a8._4_4_ = puVar2[0x23];
      DAT_1400081b0._0_4_ = puVar2[0x24];
      DAT_1400081b0._4_4_ = puVar2[0x25];
      DAT_1400081b8._0_4_ = puVar2[0x26];
      DAT_1400081b8._4_4_ = puVar2[0x27];
      uRam00000001400081c0 = puVar2[0x28];
      uRam00000001400081c4 = puVar2[0x29];
      iVar3 = (*DAT_140008138)(DAT_1400081e0,0);
      if (iVar3 == 0) {
        *(undefined8 *)(param_2 + 0x38) = 0x90;
        LOCK();
        DAT_140008108 = DAT_140008108 + 1;
        UNLOCK();
        DAT_140008124 = 1;
        return 0;
      }
      if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
        WPP_RECORDER_SF_D();
      }
      if (-1 < iVar3) {
        return iVar3;
      }
      goto LAB_140003048;
    }
    if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
      uVar6 = 0x23;
      goto LAB_14000303c;
    }
  }
  iVar3 = -0x3fffffa8;
LAB_140003048:
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_qqd();
  }
  return iVar3;
}



/***********************************************
 * 140003090  VmsNicPxySwitchUnregister  (396 bytes)
 ***********************************************/

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void VmsNicPxySwitchUnregister(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x2b);
  }
  DAT_140008124 = 0;
  local_18 = 0;
  local_28 = 0;
  uStack_20 = 0;
  KeAcquireInStackQueuedSpinLock(&DAT_140008200);
  for (puVar1 = DAT_1400081f0; (undefined8 **)puVar1 != &DAT_1400081f0;
      puVar1 = (undefined8 *)*puVar1) {
    if ((*(char *)((longlong)puVar1 + 0x91) == '\0') &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if ((*(char *)((longlong)puVar1 + 0x92) != '\0') &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if ((*(int *)((longlong)puVar1 + 0x9c) != 0) &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if ((*(int *)(puVar1 + 0x13) != 0) &&
       ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
    if ((puVar1[8] != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
      WPP_RECORDER_SF_s();
    }
  }
  KeReleaseInStackQueuedSpinLock(&local_28);
  memset(&DAT_140008128,0,0xa0);
  _DAT_1400081c8 = 0;
  DAT_1400081d0 = 0;
  DAT_1400081d8 = 0;
  return;
}



/***********************************************
 * 140003230  VmsNicPxyUnload  (289 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void VmsNicPxyUnload(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(param_1,4,param_3,0x16);
  }
  if ((DAT_140008120 != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED))
  {
    WPP_RECORDER_SF_s();
  }
  if ((DAT_140008208 != 0) && ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED))
  {
    WPP_RECORDER_SF_s();
  }
  if ((DAT_140008124 != '\0') &&
     ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED)) {
    WPP_RECORDER_SF_s();
  }
  if (DAT_140008118 != 0) {
    NdisDeregisterDeviceEx();
    DAT_140008118 = 0;
  }
  if (DAT_1400081e0 != 0) {
    NdisMDeregisterMiniportDriver();
    DAT_1400081e0 = 0;
  }
  if ((g_IsLWMSupported != '\0') && (DAT_1400081e8 != 0)) {
    (*VmsNdisLWMDeregisterMiniportDriver)();
    DAT_1400081e8 = 0;
  }
  WppCleanupKm(param_1);
  return;
}



/***********************************************
 * 140004a20  WppClassicProviderCallback  (84 bytes)
 ***********************************************/

void WppClassicProviderCallback
               (undefined8 param_1,byte param_2,undefined8 *param_3,longlong param_4)

{
  undefined8 uVar1;
  
  if (param_2 < 2) {
    if (param_2 == 0) {
      *(undefined1 *)(param_4 + 0x29) = 0;
      *(undefined4 *)(param_4 + 0x2c) = 0;
      *(undefined8 *)(param_4 + 0x18) = 0;
    }
    else {
      *(undefined4 *)(param_4 + 0x2c) = *(undefined4 *)((longlong)param_3 + 4);
      *(undefined1 *)(param_4 + 0x29) = *(undefined1 *)((longlong)param_3 + 2);
      uVar1 = *param_3;
      *(undefined8 *)(param_4 + 0x18) = uVar1;
      imp_WppRecorderReplay
                (WPP_GLOBAL_Control,uVar1,*(undefined4 *)((longlong)param_3 + 4),
                 *(undefined1 *)((longlong)param_3 + 2));
    }
  }
  return;
}



/***********************************************
 * 14000b008  WppCleanupKm  (169 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void WppCleanupKm(undefined8 param_1)

{
  undefined *puVar1;
  
  if ((undefined **)WPP_GLOBAL_Control != &WPP_GLOBAL_Control) {
    puVar1 = WPP_GLOBAL_Control;
    if (WPPTraceSuite == 4) {
      for (; puVar1 != (undefined *)0x0; puVar1 = *(undefined **)(puVar1 + 0x10)) {
        if (*(longlong *)(puVar1 + 0x38) != 0) {
          (*pfnEtwUnregister)();
          *(undefined8 *)(puVar1 + 0x38) = 0;
        }
      }
    }
    else if (WPPTraceSuite == 2) {
      IoWMIRegistrationControl(WPP_GLOBAL_Control,0x80000002);
    }
    WppAutoLogStop(WPP_GLOBAL_Control,param_1);
    WPP_GLOBAL_Control = (undefined *)&WPP_GLOBAL_Control;
    WPP_RECORDER_INITIALIZED = (undefined *)&WPP_RECORDER_INITIALIZED;
  }
  return;
}



/***********************************************
 * 14000b0b8  WppInitKm  (211 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void WppInitKm(undefined8 param_1,undefined8 param_2)

{
  code *pcVar1;
  undefined *puVar2;
  
  if (WPP_GLOBAL_Control != &WPP_MAIN_CB) {
    WPP_GLOBAL_Control = &WPP_MAIN_CB;
    if (WPPTraceSuite == 4) {
      puVar2 = &WPP_MAIN_CB;
      do {
        pcVar1 = pfnEtwRegisterClassicProvider;
        *(undefined8 *)(puVar2 + 0x38) = 0;
        (*pcVar1)(*(undefined8 *)(puVar2 + 8),0,WppClassicProviderCallback,puVar2,puVar2 + 0x38);
        puVar2 = *(undefined **)(puVar2 + 0x10);
      } while (puVar2 != (undefined *)0x0);
    }
    else if (WPPTraceSuite == 2) {
      _WPP_MAIN_CB = WppTraceCallback;
      IoWMIRegistrationControl(&WPP_MAIN_CB,0x80010001);
    }
    WppAutoLogStart(WPP_GLOBAL_Control,param_1,param_2);
    WPP_RECORDER_INITIALIZED = &WPP_MAIN_CB;
  }
  return;
}



/***********************************************
 * 14000b194  WppLoadTracingSupport  (316 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void WppLoadTracingSupport(void)

{
  uint local_res8 [8];
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_res8[0] = 0;
  local_18 = 0;
  uStack_10 = 0;
  RtlInitUnicodeString(&local_18,L"PsGetVersion");
  pfnWppGetVersion = (code *)MmGetSystemRoutineAddress(&local_18);
  RtlInitUnicodeString(&local_18,L"WmiTraceMessage");
  pfnWppTraceMessage = MmGetSystemRoutineAddress(&local_18);
  RtlInitUnicodeString(&local_18,L"WmiQueryTraceInformation");
  pfnWppQueryTraceInformation = MmGetSystemRoutineAddress(&local_18);
  WPPTraceSuite = 2;
  if (pfnWppGetVersion != (code *)0x0) {
    (*pfnWppGetVersion)(local_res8,0,0,0);
  }
  if (5 < local_res8[0]) {
    RtlInitUnicodeString(&local_18,L"EtwRegisterClassicProvider");
    pfnEtwRegisterClassicProvider = MmGetSystemRoutineAddress(&local_18);
    if (pfnEtwRegisterClassicProvider != 0) {
      RtlInitUnicodeString(&local_18,L"EtwUnregister");
      pfnEtwUnregister = MmGetSystemRoutineAddress(&local_18);
      WPPTraceSuite = 4;
    }
  }
  return;
}



/***********************************************
 * 14000b2e0  WppTraceCallback  (641 bytes)
 ***********************************************/

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

undefined4
WppTraceCallback(byte param_1,undefined8 param_2,uint param_3,uint *param_4,longlong param_5,
                uint *param_6)

{
  uint *puVar1;
  undefined8 uVar2;
  ushort *puVar3;
  undefined8 uVar4;
  int iVar5;
  undefined4 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  uint *puVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  undefined4 local_res8 [2];
  undefined1 uStack_36;
  undefined4 uStack_34;
  
  puVar1 = param_6;
  uVar10 = 0;
  *param_6 = 0;
  if (param_1 < 6) {
    if ((param_1 == 5) ||
       ((((param_1 != 0 && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 == 4))))
       )) {
      local_res8[0] = 0;
      param_6._0_4_ = 0;
      if (param_5 != 0) {
        if (param_3 < 0x30) {
          return 0xc000000d;
        }
        do {
          puVar1 = *(uint **)(param_5 + 8);
          if (((*puVar1 == param_4[6]) && (puVar1[1] == param_4[7])) &&
             ((puVar1[2] == param_4[8] && (puVar1[3] == param_4[9])))) break;
          param_5 = *(longlong *)(param_5 + 0x10);
        } while (param_5 != 0);
        if (param_5 != 0) {
          if (param_1 == 5) {
            *(undefined4 *)(param_5 + 0x2c) = 0;
            *(undefined8 *)(param_5 + 0x18) = 0;
            *(undefined1 *)(param_5 + 0x29) = 0;
            return 0;
          }
          bVar13 = WPPTraceSuite != 2;
          uVar2 = *(undefined8 *)(param_4 + 2);
          *(undefined8 *)(param_5 + 0x18) = uVar2;
          if (bVar13) {
            uStack_34 = (undefined4)((ulonglong)uVar2 >> 0x20);
            *(undefined4 *)(param_5 + 0x2c) = uStack_34;
            uStack_36 = (undefined1)((ulonglong)uVar2 >> 0x10);
            *(undefined1 *)(param_5 + 0x29) = uStack_36;
            return 0;
          }
          iVar5 = (*pfnWppQueryTraceInformation)(3,local_res8,4,&param_6,param_4);
          if (iVar5 == 0) {
            *(undefined1 *)(param_5 + 0x29) = (undefined1)local_res8[0];
          }
          uVar6 = (*pfnWppQueryTraceInformation)(2,param_5 + 0x2c,4,&param_6,param_4);
          return uVar6;
        }
      }
      return 0xc0000295;
    }
  }
  else {
    if (param_1 == 6) {
      return 0;
    }
    if (param_1 == 7) {
      return 0;
    }
    if (param_1 == 8) {
      puVar3 = *(ushort **)(param_5 + 0x20);
      lVar7 = param_5;
      do {
        lVar7 = *(longlong *)(lVar7 + 0x10);
        uVar10 = uVar10 + 1;
      } while (lVar7 != 0);
      if (0x3f < uVar10) {
        return 0xc000000d;
      }
      uVar11 = uVar10 * 0x20 + 0x18;
      if (puVar3 == (ushort *)0x0) {
        uVar12 = uVar11;
        uVar11 = 0;
      }
      else {
        uVar12 = *puVar3 + 2 + uVar11;
      }
      if (param_3 < uVar12) {
        if (3 < param_3) {
          *param_4 = uVar12;
          *param_6 = 4;
          return 0xc0000023;
        }
        return 0xc0000023;
      }
      memset(param_4,0,(ulonglong)param_3);
      *param_4 = uVar12;
      param_4[2] = uVar11;
      param_4[4] = uVar10;
      if (puVar3 != (ushort *)0x0) {
        *(ushort *)((ulonglong)uVar11 + (longlong)param_4) = *puVar3;
        memmove((ushort *)((ulonglong)uVar11 + (longlong)param_4) + 1,*(void **)(puVar3 + 4),
                (ulonglong)*puVar3);
      }
      if (uVar10 != 0) {
        uVar8 = (ulonglong)uVar10;
        puVar9 = param_4 + 10;
        do {
          uVar2 = **(undefined8 **)(param_5 + 8);
          uVar4 = (*(undefined8 **)(param_5 + 8))[1];
          *puVar9 = 0x81000;
          *(undefined8 *)(puVar9 + -4) = uVar2;
          *(undefined8 *)(puVar9 + -2) = uVar4;
          *(undefined1 *)(param_5 + 0x29) = 0;
          *(undefined4 *)(param_5 + 0x2c) = 0;
          param_5 = *(longlong *)(param_5 + 0x10);
          uVar8 = uVar8 - 1;
          puVar9 = puVar9 + 8;
        } while (uVar8 != 0);
      }
      *puVar1 = uVar12;
      return 0;
    }
  }
  return 0xc0000010;
}



/***********************************************
 * 14000c010  entry  (43 bytes)
 ***********************************************/

void entry(longlong param_1,undefined8 *param_2)

{
  __security_init_cookie();
  DriverEntry(param_1,param_2);
  return;
}



/***********************************************
 * 14000c078  DriverEntry  (1782 bytes)
 ***********************************************/

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int DriverEntry(longlong param_1,undefined8 *param_2)

{
  char cVar1;
  int iVar2;
  ulonglong *puVar3;
  ulonglong *puVar4;
  undefined *puVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined1 auStack_348 [32];
  undefined8 *local_328;
  longlong local_320;
  undefined8 *local_318;
  int local_310;
  undefined8 local_308;
  undefined8 uStack_300;
  undefined8 local_2f8;
  undefined8 *puStack_2f0;
  undefined8 *local_2e8;
  code **ppcStack_2e0;
  undefined8 local_2d8;
  undefined *puStack_2d0;
  undefined8 local_2c8;
  undefined8 local_2c0;
  undefined8 uStack_2b8;
  undefined8 local_2b0;
  undefined8 uStack_2a8;
  undefined8 local_2a0;
  undefined8 uStack_298;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_278;
  undefined4 uStack_274;
  undefined4 uStack_270;
  undefined4 uStack_26c;
  code *local_268;
  code *local_260;
  code *local_258;
  code *local_250;
  code *local_248;
  code *local_240;
  code *local_238;
  code *local_230;
  code *local_228;
  code *local_220;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  code *local_1f8;
  code *local_1f0;
  code *local_1e8;
  code *local_1e0;
  code *local_1d8;
  code *local_1d0;
  code *local_1c8;
  code *local_1c0;
  code *local_1b8;
  code *local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  code *local_198;
  code *local_190;
  code *local_188;
  code *local_180;
  code *local_178;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  ulonglong local_138 [4];
  code *local_118 [2];
  code *local_108;
  code *local_a8;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_348;
  local_138[2] = 0;
  local_168 = 0;
  uStack_160 = 0;
  local_158 = 0;
  uStack_150 = 0;
  local_148 = 0;
  uStack_140 = 0;
  local_138[0] = 0;
  local_138[1] = 0;
  local_2b0 = 0;
  uStack_2a8 = 0;
  local_2a0 = 0;
  uStack_298 = 0;
  memset(local_118,0,0xe0);
  local_1fc = 0;
  local_1a8 = 0;
  uStack_1a0 = 0;
  local_170 = 0;
  local_2c0 = 0;
  uStack_2b8 = 0;
  memset(&local_288,0,0x78);
  _DAT_140008268 = 1;
  _WPP_MAIN_CB = 0;
  DAT_140008250 = 0;
  local_2c8 = 0;
  DAT_140008248 = &WPP_ThisDir_CTLGUID_VmsNicProxy;
  local_2f8 = 0;
  puStack_2f0 = (undefined8 *)0x0;
  _DAT_140008260 = 0;
  local_2e8 = (undefined8 *)0x0;
  ppcStack_2e0 = (code **)0x0;
  _DAT_140008280 = 0;
  local_2d8 = 0;
  puStack_2d0 = (undefined *)0x0;
  _DAT_140008288 = 0;
  local_308 = 0;
  uStack_300 = 0;
  WppLoadTracingSupport();
  _DAT_140008260 = 0;
  WppInitKm(param_1,param_2);
  local_158 = 0x38;
  local_138[0] = local_138[0] & 0xffffffffffffff00;
  uStack_140 = CONCAT44(0x10,(undefined4)uStack_140);
  local_148 = 0;
  uStack_140 = uStack_140 & 0xffffffffffffff00;
  puVar4 = local_138;
  lVar6 = 0x10;
  do {
    if ((lVar6 == -0x7fffffee) ||
       (cVar1 = *(char *)((longlong)puVar4 + ((longlong)"Global" - (longlong)local_138)),
       cVar1 == '\0')) break;
    *(char *)puVar4 = cVar1;
    puVar4 = (ulonglong *)((longlong)puVar4 + 1);
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  puVar7 = &VmsNicPrxyIfrLog;
  puVar3 = (ulonglong *)((longlong)puVar4 + -1);
  if (lVar6 != 0) {
    puVar3 = puVar4;
  }
  *(char *)puVar3 = '\0';
  local_138[2] = 0x200000002;
  uStack_150 = 0x333300010000;
  iVar2 = imp_WppRecorderLogCreate(WPP_GLOBAL_Control,&local_158);
  puVar5 = WPP_GLOBAL_Control;
  if (iVar2 == 0) {
    uStack_160 = 0x200000002;
    local_168 = CONCAT35(local_168._5_3_,0x10);
    imp_WppRecorderConfigure(WPP_GLOBAL_Control,&local_168);
  }
  else {
    cVar1 = imp_WppRecorderIsDefaultLogAvailable();
    if (cVar1 != '\0') {
      puVar5 = WPP_GLOBAL_Control;
      VmsNicPrxyIfrLog = imp_WppRecorderLogGetDefault();
    }
  }
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    WPP_RECORDER_SF_(puVar5,4,puVar7,10);
  }
  RtlInitUnicodeString(&local_308,L"NdisLWMRegisterMiniportDriver");
  VmsNdisLWMRegisterMiniportDriver = (code *)NdisGetRoutineAddress(&local_308);
  RtlInitUnicodeString(&local_308,L"NdisLWMDeregisterMiniportDriver");
  VmsNdisLWMDeregisterMiniportDriver = NdisGetRoutineAddress(&local_308);
  RtlInitUnicodeString(&local_308,L"NdisLWMInitializeNetworkInterface");
  VmsNdisLWMInitializeNetworkInterface = NdisGetRoutineAddress(&local_308);
  RtlInitUnicodeString(&local_308,L"NdisLWMStartNetworkInterface");
  VmsNdisLWMStartNetworkInterface = NdisGetRoutineAddress(&local_308);
  RtlInitUnicodeString(&local_308,L"NdisLWMUninitializeNetworkInterface");
  VmsNdisLWMUninitializeNetworkInterface = NdisGetRoutineAddress(&local_308);
  if ((((VmsNdisLWMRegisterMiniportDriver == (code *)0x0) ||
       (VmsNdisLWMDeregisterMiniportDriver == 0)) || (VmsNdisLWMInitializeNetworkInterface == 0)) ||
     ((VmsNdisLWMStartNetworkInterface == 0 ||
      (g_IsLWMSupported = '\x01', VmsNdisLWMUninitializeNetworkInterface == 0)))) {
    g_IsLWMSupported = '\0';
  }
  local_208 = 0xa0038a;
  local_1f0 = VmsNicPxyInitializeEx;
  local_204 = 0x1015306;
  local_1e8 = VmsNicPxyHaltEx;
  puVar8 = (undefined8 *)0x0;
  local_1d8 = VmsNicPxyPause;
  local_1e0 = VmsNicPxyDriverUnload;
  local_200 = 1;
  local_1d0 = VmsNicPxyRestart;
  local_1c8 = VmsNicPxyOidRequest;
  local_188 = VmsNicPxyCancelOidRequest;
  local_180 = VmsNicPxyDirectOidRequest;
  local_178 = VmsNicPxyCancelDirectOidRequest;
  local_1c0 = VmsNicPxySendNetBufferLists;
  local_1b8 = VmsNicPxyReturnNetBufferLists;
  local_1b0 = VmsNicPxyCancelSendNetBufferLists;
  local_198 = VmsNicPxyDevicePnPEvent;
  local_190 = VmsNicPxyAdapterShutdownEx;
  local_1f8 = VmsNicPxySetOptionsHandler;
  local_328 = &DAT_1400081e0;
  puVar7 = param_2;
  iVar2 = NdisMRegisterMiniportDriver(param_1,param_2,0,&local_208);
  if (iVar2 == 0) {
    if (g_IsLWMSupported != '\0') {
      local_288 = 0x7801c7;
      local_284 = 0x1015106;
      RtlInitUnicodeString(&local_2c0,L"VMSNPXY");
      local_260 = VmsNicPxyPause;
      local_258 = VmsNicPxyRestart;
      puVar8 = &DAT_1400081e8;
      local_280 = 1;
      local_250 = VmsNicPxyOidRequest;
      puVar7 = (undefined8 *)&local_288;
      local_230 = VmsNicPxyCancelOidRequest;
      local_228 = VmsNicPxyDirectOidRequest;
      local_220 = VmsNicPxyCancelDirectOidRequest;
      local_248 = VmsNicPxySendNetBufferLists;
      local_240 = VmsNicPxyReturnNetBufferLists;
      local_238 = VmsNicPxyCancelSendNetBufferLists;
      local_268 = VmsNicPxySetOptionsHandler;
      local_278 = (undefined4)local_2c0;
      uStack_274 = local_2c0._4_4_;
      uStack_270 = (undefined4)uStack_2b8;
      uStack_26c = uStack_2b8._4_4_;
      iVar2 = (*VmsNdisLWMRegisterMiniportDriver)(0);
      if (iVar2 != 0) {
        if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) goto LAB_14000c6e7;
        goto LAB_14000c6c2;
      }
    }
    local_2f8 = 0x380185;
    local_2d8 = 0;
    local_2c8 = 0;
    RtlInitUnicodeString(&local_2b0,L"\\Device\\VmsNicProxy");
    RtlInitUnicodeString(&local_2a0,L"\\DosDevices\\VmsNicProxy");
    puStack_2f0 = &local_2b0;
    local_2e8 = &local_2a0;
    puVar8 = (undefined8 *)&DAT_140008110;
    local_118[0] = VmsNicPxyCreate;
    puVar7 = &local_2f8;
    local_108 = VmsNicPxyClose;
    local_a8 = VmsNicPxyDeviceControl;
    ppcStack_2e0 = local_118;
    puStack_2d0 = &VmsNicPxyDeviceSddlString;
    iVar2 = NdisRegisterDeviceEx(DAT_1400081e0,puVar7,&DAT_140008110,&DAT_140008118);
    if (iVar2 == 0) {
      puVar5 = &DAT_140008200;
      _DAT_1400081f8 = &DAT_1400081f0;
      DAT_1400081f0 = &DAT_1400081f0;
      _Driver = param_1;
      KeInitializeSpinLock();
      *(code **)(param_1 + 0x68) = VmsNicPxyUnload;
      if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) {
        return 0;
      }
      WPP_RECORDER_SF_(puVar5,2,puVar8,0xf);
      return 0;
    }
    if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) goto LAB_14000c6e7;
  }
  else if ((undefined **)WPP_RECORDER_INITIALIZED == &WPP_RECORDER_INITIALIZED) goto LAB_14000c6e7;
LAB_14000c6c2:
  local_320 = CONCAT44(local_320._4_4_,iVar2);
  WPP_RECORDER_SF_D();
  if ((undefined **)WPP_RECORDER_INITIALIZED != &WPP_RECORDER_INITIALIZED) {
    local_320 = param_1;
    local_318 = param_2;
    local_310 = iVar2;
    WPP_RECORDER_SF_qZd();
  }
LAB_14000c6e7:
  VmsNicPxyUnload(param_1,puVar7,puVar8);
  return iVar2;
}



