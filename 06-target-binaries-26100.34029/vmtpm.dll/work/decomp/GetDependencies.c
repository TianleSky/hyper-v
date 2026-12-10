// ===== GetDependencies @ 18000f880 (GetDependencies) =====

/* public: virtual long __cdecl ServiceDependencies<struct ISecurityManager,struct
   IVmAmd64EmulationServices,struct IVmGuestMemoryAccess>::Mixin<class
   VirtualDeviceBaseLegacy>::GetDependencies(struct IVirtualDeviceRepository * __ptr64,unsigned int
   * __ptr64,struct _GUID * __ptr64 * __ptr64,unsigned int * __ptr64) __ptr64 */

long __thiscall
ServiceDependencies<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>::
Mixin<VirtualDeviceBaseLegacy>::GetDependencies
          (Mixin<VirtualDeviceBaseLegacy> *this,IVirtualDeviceRepository *param_1,uint *param_2,
          _GUID **param_3,uint *param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  _GUID *p_Var3;
  _GUID *p_Var4;
  ulonglong uVar5;
  ulonglong uVar6;
  long lVar7;
  uint uVar9;
  array<_GUID,3> *paVar10;
  array<bool,3> *paVar11;
  void *unaff_retaddr;
  ulonglong uVar8;
  
  uVar8 = 0;
  lVar7 = 0;
  *param_3 = (_GUID *)0x0;
  *param_2 = 0;
  *param_4 = 0;
  p_Var3 = CoTaskMemAlloc(0x30);
  if (p_Var3 == (_GUID *)0x0) {
    lVar7 = -0x7ff8fff2;
    wil::details::in1diag3::Return_Hr
              (unaff_retaddr,0x6a,"onecore\\vm\\dv\\inc\\VirtualDeviceServices.h",-0x7ff8fff2);
  }
  else {
    for (p_Var4 = p_Var3; p_Var4 != p_Var3 + 3; p_Var4 = p_Var4 + 1) {
      p_Var4->Data1 = 0;
      p_Var4->Data2 = 0;
      p_Var4->Data3 = 0;
      p_Var4->Data4[0] = '\0';
      p_Var4->Data4[1] = '\0';
      p_Var4->Data4[2] = '\0';
      p_Var4->Data4[3] = '\0';
      p_Var4->Data4[4] = '\0';
      p_Var4->Data4[5] = '\0';
      p_Var4->Data4[6] = '\0';
      p_Var4->Data4[7] = '\0';
    }
    paVar11 = &Details::ServiceList<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>
               ::Optional;
    paVar10 = &Details::ServiceList<ISecurityManager,IVmAmd64EmulationServices,IVmGuestMemoryAccess>
               ::IID;
    uVar5 = uVar8;
    do {
      uVar1 = *(undefined8 *)paVar10;
      uVar2 = *(undefined8 *)(paVar10 + 8);
      if (*paVar11 == (array<bool,3>)0x0) {
        uVar6 = (ulonglong)((int)uVar5 + 1);
      }
      else {
        uVar6 = uVar5;
        uVar5 = (ulonglong)(((int)uVar5 - (int)uVar8) + 2);
      }
      uVar9 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar9;
      paVar11 = paVar11 + 1;
      paVar10 = paVar10 + 0x10;
      p_Var4 = p_Var3 + uVar5;
      p_Var4->Data1 = (int)uVar1;
      p_Var4->Data2 = (short)((ulonglong)uVar1 >> 0x20);
      p_Var4->Data3 = (short)((ulonglong)uVar1 >> 0x30);
      *(undefined8 *)p_Var4->Data4 = uVar2;
      uVar5 = uVar6;
    } while (uVar9 < 3);
    *param_2 = 3;
    *param_3 = p_Var3;
    *param_4 = (uint)uVar6;
  }
  return lVar7;
}

