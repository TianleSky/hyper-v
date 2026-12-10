// ===== VerifyVdevVersion @ 1800133c8 (VerifyVdevVersion) =====

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VirtualDeviceBaseLegacy::VerifyVdevVersion(struct IVirtualDeviceRepository *
   __ptr64,unsigned int,struct _EVENT_DESCRIPTOR const & __ptr64) __ptr64 */

long __thiscall
VirtualDeviceBaseLegacy::VerifyVdevVersion
          (VirtualDeviceBaseLegacy *this,IVirtualDeviceRepository *param_1,uint param_2,
          _EVENT_DESCRIPTOR *param_3)

{
  _VML_ETW_TRACE *p_Var1;
  int iVar2;
  _EVENT_DESCRIPTOR *RegHandle;
  uint uVar3;
  undefined4 in_register_00000084;
  _GUID *p_Var4;
  PEVENT_DATA_DESCRIPTOR UserData;
  undefined1 auStackY_a8 [32];
  ulong uVar5;
  undefined4 local_58 [2];
  uint local_50 [4];
  _EVENT_DATA_DESCRIPTOR local_40 [3];
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStackY_a8;
  local_58[0] = 0;
  iVar2 = (**(code **)(*(longlong *)param_1 + 0x38))
                    (param_1,param_2,CONCAT44(in_register_00000084,param_2),local_58);
  p_Var1 = g_VmlEtwTrace;
  if ((((iVar2 + 0x80000000U & 0x80000000) == 0) && (iVar2 != -0x7ff8fffe)) &&
     (uVar5 = (int)this + 0x48, g_VmlEtwTrace != (_VML_ETW_TRACE *)0x0)) {
    VmCreateDataDescriptors<unsigned_short_const*___ptr64,_GUID_const&___ptr64,unsigned_short_const*___ptr64,0,1,2>
              (local_40,local_50);
    RegHandle = *(_EVENT_DESCRIPTOR **)(p_Var1 + 0x10);
    UserData = local_40;
    p_Var4 = (_GUID *)0x3;
    uVar3 = 0x800210e8;
    EventWrite((REGHANDLE)RegHandle,(PCEVENT_DESCRIPTOR)&MSVM_VDEV_MAJOR_VERSION_MISMATCH,3,UserData
              );
    VmEventReportCommon(RegHandle,uVar3,p_Var4,(ushort *)UserData,uVar5,local_40,local_50);
  }
  return iVar2;
}

