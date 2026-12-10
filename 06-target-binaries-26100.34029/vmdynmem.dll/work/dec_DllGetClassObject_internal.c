////////// DllGetClassObject @ 180006e14 (size=254) //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl Vml::VmComDllModule<class VmDynMemModule,class Vml::VmDllModule<class
   VmDynMemModule> >::DllGetClassObject(struct _GUID const & __ptr64,struct _GUID const &
   __ptr64,void * __ptr64 * __ptr64) __ptr64 */

long __thiscall
Vml::VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_>::DllGetClassObject
          (VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_> *this,_GUID *param_1,
          _GUID *param_2,void **param_3)

{
  longlong *plVar1;
  longlong lVar2;
  int iVar3;
  long lVar4;
  undefined **ppuVar5;
  void *unaff_retaddr;
  undefined1 auStack_38 [32];
  longlong *local_18;
  ulonglong local_10;
  
  local_10 = __security_cookie ^ (ulonglong)auStack_38;
  if (param_3 == (void **)0x0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0x167c,"onecore\\vm\\common\\vml\\VmCom.h",-0x7fffbffd);
  }
  *param_3 = (void *)0x0;
  local_18 = (longlong *)0x0;
  ppuVar5 = &g_ObjectMap;
  do {
    plVar1 = (longlong *)*ppuVar5;
    if (plVar1 == (longlong *)0x0) {
LAB_180006e86:
      plVar1 = local_18;
      if (local_18 == (longlong *)0x0) {
        lVar4 = -0x7ffbfeef;
      }
      else {
        iVar3 = (**(code **)*local_18)(local_18,param_2,param_3);
        if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
          wil::details::in1diag3::_Throw_Hr
                    (unaff_retaddr,0x168f,"onecore\\vm\\common\\vml\\VmCom.h",iVar3);
        }
        (**(code **)(*plVar1 + 0x10))(plVar1);
        lVar4 = 0;
      }
      return lVar4;
    }
    lVar2._0_4_ = param_1->Data1;
    lVar2._4_2_ = param_1->Data2;
    lVar2._6_2_ = param_1->Data3;
    if ((lVar2 == *plVar1) && (*(longlong *)param_1->Data4 == plVar1[1])) {
      local_18 = (longlong *)(*(code *)ppuVar5[2])();
      goto LAB_180006e86;
    }
    ppuVar5 = ppuVar5 + 6;
  } while( true );
}

