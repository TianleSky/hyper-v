
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual bool __cdecl ICTransportVMBusServer::Open(unsigned int) __ptr64 */

bool __thiscall ICTransportVMBusServer::Open(ICTransportVMBusServer *this,uint param_1)

{
  ICTransportVMBusServer *pIVar1;
  char cVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  DWORD DVar6;
  void *unaff_retaddr;
  undefined1 auStack_68 [32];
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStack_68;
  uStack_40 = 0;
  local_38 = 0;
  uStack_30 = 0;
  local_28 = 0;
  bVar4 = false;
  local_48 = (void *)0x0;
  if ((((byte)this[0x38] & 1) == 0) &&
     (cVar2 = (**(code **)(*(longlong *)this + 0x10))(), cVar2 == '\0')) {
    wil::details::in1diag3::Log_GetLastErrorMsg
              (unaff_retaddr,0x86,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
               "Initialization failed");
    ICAsyncCtrl::~ICAsyncCtrl((ICAsyncCtrl *)&local_48);
    return false;
  }
  this[0x38] = (ICTransportVMBusServer)((byte)this[0x38] & 0xfb);
  this[0x38] = (ICTransportVMBusServer)((byte)this[0x38] | 2);
  bVar3 = ICAsyncCtrl::Initialize((ICAsyncCtrl *)&local_48);
  if (!bVar3) {
    wil::details::in1diag3::Log_GetLastErrorMsg
              (unaff_retaddr,0x91,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
               "Failed to initialize async control");
    goto LAB_180026a4d;
  }
  if ((*(longlong *)(this + 0x18) + 1U & 0xfffffffffffffffe) == 0) {
    cVar2 = (**(code **)(*(longlong *)this + 0x38))(this);
    bVar4 = false;
    if (cVar2 == '\0') goto LAB_180026a4d;
  }
  bVar3 = ICTransport::IoStart((ICTransport *)this,0);
  bVar4 = false;
  if (bVar3) {
    iVar5 = VmbusPipeServerConnectPipe(*(undefined8 *)(this + 0x18),&uStack_40);
    if ((iVar5 == 0) && (DVar6 = GetLastError(), DVar6 != 0x217)) {
      DVar6 = GetLastError();
      if (DVar6 == 0x3e5) {
        bVar4 = ICEventMonitor::WaitForEvent
                          (*(ICEventMonitor **)(this + 0x20),local_48,true,param_1);
        if (bVar4) goto LAB_180026a01;
      }
      else {
        bVar4 = false;
        wil::details::in1diag3::Log_GetLastErrorMsg
                  (unaff_retaddr,0xc1,"onecore\\vm\\ic\\vdev\\common\\ictransportvmbusserver.cpp",
                   "Failed in attempt to connect pipe");
      }
      ICTransport::CancelIoSynchronous((ICTransport *)this,(ICAsyncCtrl *)&local_48);
    }
    else {
      bVar4 = true;
    }
LAB_180026a01:
    LOCK();
    pIVar1 = this + 0x28;
    iVar5 = *(int *)pIVar1;
    *(int *)pIVar1 = *(int *)pIVar1 + -1;
    UNLOCK();
    if (iVar5 == -0x7fffffff) {
      SetEvent(*(HANDLE *)(this + 0x30));
    }
  }
  if (local_48 != (HANDLE)0x0) {
    CloseHandle(local_48);
    local_48 = (void *)0x0;
  }
  if (bVar4 != false) {
    this[0x38] = (ICTransportVMBusServer)((byte)this[0x38] & 0xfd | 4);
  }
LAB_180026a4d:
  ICAsyncCtrl::~ICAsyncCtrl((ICAsyncCtrl *)&local_48);
  return bVar4;
}

