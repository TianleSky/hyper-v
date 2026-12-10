
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* class ICTransport * __ptr64 __cdecl ICFeatureTransportGen(enum IC_FEATURE_IDX,enum
   IC_TRANSPORT_ROLE,void * __ptr64,enum IC_TRANSPORT_PROTO,struct IVmbusServices * __ptr64) */

ICTransport * __cdecl
ICFeatureTransportGen
          (IC_FEATURE_IDX param_1,IC_TRANSPORT_ROLE param_2,void *param_3,IC_TRANSPORT_PROTO param_4
          ,IVmbusServices *param_5)

{
  char cVar1;
  ICTransportVMBus *pIVar2;
  uint uVar3;
  char *pcVar4;
  void *unaff_retaddr;
  
  if (((param_1 == 0xffffffff) || (8 < param_1)) ||
     ((_GUID *)(&DAT_180048ee0 + (longlong)(int)param_1 * 0x10) == (_GUID *)0x0)) {
    pcVar4 = "GUID lookup failed for TypeGuid";
    uVar3 = 0x85;
  }
  else {
    if ((_GUID *)(&DAT_180048e50 + (longlong)(int)param_1 * 0x10) != (_GUID *)0x0) {
      pIVar2 = ICTransportVMBusGen((_GUID *)(&DAT_180048ee0 + (longlong)(int)param_1 * 0x10),
                                   (_GUID *)(&DAT_180048e50 + (longlong)(int)param_1 * 0x10),
                                   (IC_TRANSPORT_ROLE)param_3,param_3,param_5);
      if (pIVar2 != (ICTransportVMBus *)0x0) {
        cVar1 = (**(code **)(*(longlong *)pIVar2 + 0x10))(pIVar2);
        if (cVar1 != '\0') {
          return (ICTransport *)pIVar2;
        }
        wil::details::in1diag3::Log_GetLastErrorMsg
                  (unaff_retaddr,0xb2,"onecore\\vm\\ic\\framework\\icfeaturetransport.cpp",
                   "Failed to initialize transport");
        (*(code *)**(undefined8 **)pIVar2)(pIVar2,1);
        return (ICTransport *)0x0;
      }
      goto LAB_18001fff7;
    }
    pcVar4 = "GUID lookup failed for InstanceGuid";
    uVar3 = 0x8c;
  }
  wil::details::in1diag3::Log_GetLastErrorMsg
            (unaff_retaddr,uVar3,"onecore\\vm\\ic\\framework\\icfeaturetransport.cpp",pcVar4);
LAB_18001fff7:
  wil::details::in1diag3::Log_IfNullAllocMsg<ICTransportVMBus*___ptr64,0>
            (unaff_retaddr,0xac,"onecore\\vm\\ic\\framework\\icfeaturetransport.cpp",
             (ICTransportVMBus *)0x0,"Failed to allocate transport");
  return (ICTransport *)0x0;
}

