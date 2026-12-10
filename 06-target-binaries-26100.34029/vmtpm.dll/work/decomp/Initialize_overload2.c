// ===== Initialize_overload2 @ 180010160 (Initialize) =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x00018001038e) */
/* WARNING: Removing unreachable block (ram,0x000180010223) */
/* public: virtual long __cdecl VTpmDevice::Initialize(struct IVirtualDeviceRepository *
   __ptr64,unsigned __int64,struct IUnknown * __ptr64) __ptr64 */

long __thiscall
VTpmDevice::Initialize
          (VTpmDevice *this,IVirtualDeviceRepository *param_1,__uint64 param_2,IUnknown *param_3)

{
  VTpmDevice *pVVar1;
  longlong *plVar2;
  uchar uVar3;
  long lVar4;
  uint uVar5;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined7 extraout_var_03;
  HANDLE pvVar6;
  undefined7 extraout_var_04;
  VTpmDevice *pVVar7;
  __uint64 _Var8;
  undefined8 uVar9;
  IUnknown *pIVar10;
  void *unaff_retaddr;
  undefined1 auStack_88 [48];
  uint local_58 [2];
  ulonglong local_50;
  
  local_50 = __security_cookie ^ (ulonglong)auStack_88;
  _Var8 = param_2;
  pIVar10 = param_3;
  uVar3 = VmlIsDebugTraceEnabled(0xc163);
  if ((int)CONCAT71(extraout_var,uVar3) != 0) {
    VmlDebugTrace(0xc163,L"VTpmDevice::Initialize",_Var8,pIVar10);
  }
  pVVar7 = this;
  lVar4 = ServiceDependencies<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>::
          Mixin<VirtualDeviceBaseLegacy>::Initialize
                    ((Mixin<VirtualDeviceBaseLegacy> *)this,param_1,param_2,param_3);
  if (lVar4 < 0) {
    wil::details::in1diag3::Return_Hr
              (unaff_retaddr,0xbf,"onecore\\vm\\dv\\tpm\\vdev\\dll\\vtpmdevice.cpp",lVar4);
    return lVar4;
  }
  if (g_VmlEtwTrace != (_VML_ETW_TRACE *)0x0) {
    _VML_ETW_TRACE::SetVirtualMachineId((_VML_ETW_TRACE *)pVVar7,(_GUID *)(this + 0x48));
  }
  uVar5 = (**(code **)(*(longlong *)param_1 + 0x88))(param_1,0,0);
  if (-1 < (int)uVar5) {
    pVVar7 = this + 0x270;
    uVar9 = 0x200;
    param_3 = (IUnknown *)pVVar7;
    uVar5 = (**(code **)(*(longlong *)param_1 + 0x38))(param_1,0x100);
    if ((int)uVar5 < 0) {
      uVar3 = VmlIsDebugTraceEnabled(0x4163);
      if ((int)CONCAT71(extraout_var_01,uVar3) != 0) {
        VmlDebugTrace(0x4163,L"VTpmDevice configure repository vDev version check failed.",uVar9,
                      param_3);
      }
      if (param_1 != (IVirtualDeviceRepository *)0x0) {
        (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
      }
    }
    else {
      uVar5 = (**(code **)(*(longlong *)param_1 + 0x20))(param_1,this + 0x274);
      if ((int)uVar5 < 0) {
        if (param_1 != (IVirtualDeviceRepository *)0x0) {
          (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
        }
      }
      else {
        if (param_1 != (IVirtualDeviceRepository *)0x0) {
          (**(code **)(*(longlong *)param_1 + 0x90))(param_1);
        }
        pVVar1 = this + 0x268;
        uVar5 = (**(code **)(*(longlong *)param_1 + 0x138))(param_1,pVVar1);
        if (-1 < (int)uVar5) {
          local_58[0] = 0;
          plVar2 = *(longlong **)pVVar1;
          uVar5 = (**(code **)(*plVar2 + 0x88))(plVar2,1);
          if (-1 < (int)uVar5) {
            param_3 = (IUnknown *)local_58;
            uVar9 = 0x200;
            uVar5 = (**(code **)(**(longlong **)pVVar1 + 0x38))(*(longlong **)pVVar1,0x100);
            if (uVar5 == 0x80070002) {
              uVar5 = (**(code **)(**(longlong **)pVVar1 + 0x28))
                                (*(longlong **)pVVar1,*(int *)pVVar7);
              if (-1 < (int)uVar5) {
                uVar5 = (**(code **)(**(longlong **)pVVar1 + 0x98))();
              }
              local_58[0] = *(uint *)pVVar7;
            }
            if ((int)uVar5 < 0) {
              uVar3 = VmlIsDebugTraceEnabled(0x4163);
              if ((int)CONCAT71(extraout_var_02,uVar3) != 0) {
                VmlDebugTrace(0x4163,L"VTpmDevice runtime repository vDev version check failed.",
                              uVar9,param_3);
              }
              if (plVar2 != (longlong *)0x0) {
                (**(code **)(*plVar2 + 0x90))(plVar2);
              }
            }
            else if (local_58[0] == *(uint *)pVVar7) {
              if (plVar2 != (longlong *)0x0) {
                (**(code **)(*plVar2 + 0x90))(plVar2);
              }
              param_3 = (IUnknown *)0x2;
              uVar5 = BCryptGenRandom((BCRYPT_ALG_HANDLE)0x0,(PUCHAR)(this + 0x1a8),8,2);
              if ((int)uVar5 < 0) {
                uVar5 = uVar5 | 0x10000000;
              }
              else {
                param_3 = (IUnknown *)0x0;
                pvVar6 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,1,(LPCWSTR)0x0);
                *(HANDLE *)(this + 0x248) = pvVar6;
                if (pvVar6 != (HANDLE)0x0) {
                  param_3 = (IUnknown *)0x0;
                  pvVar6 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
                  *(HANDLE *)(this + 0x238) = pvVar6;
                  if (pvVar6 != (HANDLE)0x0) {
                    param_3 = (IUnknown *)0x0;
                    pvVar6 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
                    *(HANDLE *)(this + 0x240) = pvVar6;
                    if (pvVar6 != (HANDLE)0x0) {
                      uVar5 = ConnectTrustlet(this + -0x18);
                      if (-1 < (int)uVar5) {
                        g_fpW8TpmSubmit = TpmApiPlatformW8TbsSubmit;
                        g_fpGetRandom = TpmApiPlatformGetRandom;
                        g_fpHash = TpmApiPlatformHash;
                        g_fpAesCfbEncrypt = TpmApiPlatformAesCfbEncrypt;
                        g_fpAesCfbDecrypt = TpmApiPlatformAesCfbDecrypt;
                        DAT_180035ac0 = TpmApiAllocImpl;
                        DAT_180035ab8 = TpmApiFreeImpl;
                        DAT_180035ac8 = TpmApiCallvTpm;
                        DAT_180035ad0 = 2;
                        return 0;
                      }
                      uVar3 = VmlIsDebugTraceEnabled(0x4163);
                      if ((int)CONCAT71(extraout_var_04,uVar3) != 0) {
                        VmlDebugTrace(0x4163,L"ConnectTrustlet failed (0x%x).",(ulonglong)uVar5,
                                      param_3);
                      }
                      goto LAB_180010236;
                    }
                  }
                }
                uVar5 = GetLastError();
                if (0 < (int)uVar5) {
                  uVar5 = uVar5 & 0xffff | 0x80070000;
                }
              }
              if (-1 < (int)uVar5) {
                return uVar5;
              }
            }
            else {
              uVar5 = 0x8000ffff;
              uVar3 = VmlIsDebugTraceEnabled(0x4163);
              if ((int)CONCAT71(extraout_var_03,uVar3) != 0) {
                param_3 = (IUnknown *)(ulonglong)local_58[0];
                VmlDebugTrace(0x4163,L"VTpmDevice vDev version check (%d) (%d).",
                              (ulonglong)*(uint *)(this + 0x270),param_3);
              }
              if (plVar2 != (longlong *)0x0) {
                (**(code **)(*plVar2 + 0x90))(plVar2);
              }
            }
          }
        }
      }
    }
  }
LAB_180010236:
  uVar3 = VmlIsDebugTraceEnabled(0x4163);
  if ((int)CONCAT71(extraout_var_00,uVar3) != 0) {
    VmlDebugTrace(0x4163,L"VTpmDevice::Initialize failed (0x%x).",(ulonglong)uVar5,param_3);
  }
  if ((int)uVar5 < 0) {
    Teardown(this);
  }
  return uVar5;
}

