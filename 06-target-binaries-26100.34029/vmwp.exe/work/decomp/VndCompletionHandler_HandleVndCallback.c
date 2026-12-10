////////// HandleVndCallback  full-scope: VndCompletionHandler @ 14002c9b0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: int __cdecl VndCompletionHandler::HandleVndCallback(void * __ptr64,struct _VID_MSG_DATA
   * __ptr64,struct _VID_MSG_RETURN_DATA * __ptr64,void * __ptr64) __ptr64 */

int __thiscall
VndCompletionHandler::HandleVndCallback
          (VndCompletionHandler *this,void *param_1,_VID_MSG_DATA *param_2,
          _VID_MSG_RETURN_DATA *param_3,void *param_4)

{
  _VID_MSG_DATA _Var1;
  longlong *plVar2;
  VmSharableObject *this_00;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  bool bVar8;
  void *unaff_retaddr;
  undefined1 auStack_e8 [32];
  undefined8 local_c8;
  void *local_c0;
  _VID_MSG_DATA *local_b8;
  uint local_a8;
  VndCompletionHandler *local_a0;
  _VID_MSG_DATA *local_98;
  longlong **local_90;
  undefined1 local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 local_58;
  _VID_MSG_RETURN_DATA *local_50;
  longlong *local_48;
  ulonglong local_40;
  
  local_40 = __security_cookie ^ (ulonglong)auStack_e8;
  iVar6 = 0;
  iVar7 = 0;
  bVar8 = (*(uint *)param_2 & 0x1000000) != 0;
  local_a0 = this;
  local_98 = param_2;
  local_50 = param_3;
  if (bVar8) {
    (**(code **)(**(longlong **)(*(longlong *)this + 0x20) + 0x70))
              (*(longlong **)(*(longlong *)this + 0x20),*(undefined4 *)(param_2 + 0x10));
  }
  local_a8 = (uint)bVar8;
  iVar5 = *(int *)param_2;
  if (iVar5 < 0x1000005) {
    if (iVar5 == 0x1000004) goto LAB_14002ceb6;
    if (iVar5 == 8) {
      (**(code **)(**(longlong **)(*(longlong *)this + 0x20) + 0x20))
                (*(longlong **)(*(longlong *)this + 0x20),param_2,local_50);
    }
    else if (iVar5 == 10) {
      plVar2 = *(longlong **)(*(longlong *)this + 0x18);
      bVar8 = Vml::VmSharableObject::TryAddUser
                        ((VmSharableObject *)
                         ((longlong)*(int *)(plVar2[1] + 4) + 8 + (longlong)plVar2),(ulong *)0x0);
      if (bVar8) {
        local_80 = 0x30000000d;
        uStack_78 = 0;
        local_70 = 0;
        uStack_68 = 0;
        local_60 = 0;
        local_58 = 0;
        local_48 = plVar2;
        (**(code **)(*plVar2 + 0x10))(plVar2,&local_80);
        std::
        vector<Schema::Responses::Attribution::AttributionRecord,std::allocator<Schema::Responses::Attribution::AttributionRecord>_>
        ::_Tidy((vector<Schema::Responses::Attribution::AttributionRecord,std::allocator<Schema::Responses::Attribution::AttributionRecord>_>
                 *)&local_70);
        Vml::VmSharableObject::DecrementUserCount
                  ((VmSharableObject *)((longlong)*(int *)(plVar2[1] + 4) + 8 + (longlong)plVar2));
      }
    }
    else {
      if (iVar5 != 0xb) {
        if (iVar5 == 0xd) {
          (**(code **)(**(longlong **)(*(longlong *)this + 0x30) + 0x150))
                    (*(longlong **)(*(longlong *)this + 0x30),*(undefined4 *)(param_2 + 0x20));
          iVar7 = iVar6;
          goto LAB_14002cecd;
        }
        goto LAB_14002cc99;
      }
      local_48 = *(longlong **)(*(longlong *)this + 0x10);
      if ((local_48 != (longlong *)0x0) &&
         (bVar8 = Vml::VmSharableObject::TryAddWeakUser
                            ((VmSharableObject *)
                             ((longlong)local_48 + (longlong)*(int *)(local_48[1] + 4) + 8),
                             (ulong *)0x0), !bVar8)) {
                    /* WARNING: Subroutine does not return */
        wil::details::in1diag3::_FailFast_Unexpected
                  (unaff_retaddr,0x39d,"onecore\\vm\\common\\vml\\VmSharableObject.h");
      }
      bVar8 = Vml::VmSharableObject::TryAddUser
                        ((VmSharableObject *)
                         ((longlong)(local_48 + 1) + (longlong)*(int *)(local_48[1] + 4)),
                         (ulong *)(longlong)*(int *)(local_48[1] + 4));
      if (bVar8) {
        local_90 = &local_48;
        local_88 = 1;
        local_b8 = param_2 + 0x38;
        local_c0 = *(void **)(param_2 + 0x30);
        local_c8 = *(undefined8 *)(param_2 + 0x28);
        cVar3 = (**(code **)(*local_48 + 0x78))
                          (local_48,*(undefined4 *)(param_2 + 0x20),
                           param_2[0x24] != (_VID_MSG_DATA)0x0,param_2[0x25] != (_VID_MSG_DATA)0x0);
        if (cVar3 == '\0') {
          *(undefined4 *)local_50 = 0xc0000001;
          *(undefined4 *)(local_50 + 8) = 0;
        }
        else {
          *(undefined4 *)local_50 = 0;
          uVar4 = (**(code **)(*local_48 + 0x80))();
          *(undefined4 *)(local_50 + 8) = uVar4;
        }
        Vml::VmSharableObject::DecrementUserCount
                  ((VmSharableObject *)
                   ((longlong)local_48 + (longlong)*(int *)(local_48[1] + 4) + 8));
      }
      if (local_48 != (longlong *)0x0) {
        Vml::VmSharableObject::DecrementWeakUserCount
                  ((VmSharableObject *)
                   ((longlong)local_48 + (longlong)*(int *)(local_48[1] + 4) + 8));
      }
    }
  }
  else {
    if (iVar5 != 0x1000005) {
      if (iVar5 == 0x1000006) {
        _Var1 = param_2[0x22];
        iVar7 = *(int *)(param_2 + 0x24);
        local_48 = *(longlong **)(*(longlong *)this + 0x10);
        if ((local_48 != (longlong *)0x0) &&
           (bVar8 = Vml::VmSharableObject::TryAddWeakUser
                              ((VmSharableObject *)
                               ((longlong)local_48 + (longlong)*(int *)(local_48[1] + 4) + 8),
                               (ulong *)0x0), !bVar8)) {
                    /* WARNING: Subroutine does not return */
          wil::details::in1diag3::_FailFast_Unexpected
                    (unaff_retaddr,0x39d,"onecore\\vm\\common\\vml\\VmSharableObject.h");
        }
        bVar8 = Vml::VmSharableObject::TryAddUser
                          ((VmSharableObject *)
                           ((longlong)(local_48 + 1) + (longlong)*(int *)(local_48[1] + 4)),
                           (ulong *)(longlong)*(int *)(local_48[1] + 4));
        if (bVar8) {
          local_90 = &local_48;
          local_88 = 1;
          if ((_Var1 != (_VID_MSG_DATA)0x0) && (iVar7 - 0x210U < 6)) {
            (**(code **)(**(longlong **)(*(longlong *)this + 0x10) + 0x88))
                      (*(longlong **)(*(longlong *)this + 0x10),*(undefined4 *)(param_2 + 0x10),
                       iVar7,param_2 + 0x30);
          }
          Vml::VmSharableObject::DecrementUserCount
                    ((VmSharableObject *)
                     ((longlong)local_48 + (longlong)*(int *)(local_48[1] + 4) + 8));
        }
        iVar7 = 1;
        if (local_48 != (longlong *)0x0) {
          Vml::VmSharableObject::DecrementWeakUserCount
                    ((VmSharableObject *)
                     ((longlong)local_48 + (longlong)*(int *)(local_48[1] + 4) + 8));
        }
        goto LAB_14002cecd;
      }
      if (iVar5 != 0x1000010) {
LAB_14002cc99:
        this_00 = *(VmSharableObject **)(param_2 + 8);
        *(undefined8 *)(param_2 + 8) = *(undefined8 *)(this_00 + 0x78);
        if (iVar5 < 0x1000003) {
          if (((iVar5 != 0x1000002) && (iVar5 != 1)) && ((iVar5 != 7 && (iVar5 != 9)))) {
            bVar8 = iVar5 == 0xc;
LAB_14002ccdc:
            if (!bVar8) {
              wil::details::in1diag3::Log_Hr
                        (unaff_retaddr,0x247,
                         "onecore\\vm\\worker\\vidpartition\\vndcompletionhandler.cpp",-0x7fff0001);
              iVar5 = VmlIsDebugTraceEnabled(0);
              iVar7 = iVar6;
              if (iVar5 != 0) {
                VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_1402741d8);
              }
              goto LAB_14002cecd;
            }
          }
        }
        else if (((iVar5 != 0x1000003) && (iVar5 != 0x100000e)) && (iVar5 != 0x100000f)) {
          bVar8 = iVar5 == 0x1000011;
          goto LAB_14002ccdc;
        }
        if ((iVar5 - 7U & 0xfffffffd) == 0) {
          *(undefined4 *)local_50 = 0;
          local_c0 = param_4;
          local_c8 = CONCAT44(local_c8._4_4_,0xffffffff);
          iVar6 = VidHandleMessageAndGetNextMessage(param_1,2,&local_50);
          if (iVar6 == 0) {
            wil::details::in1diag3::Log_Hr
                      (unaff_retaddr,0x280,
                       "onecore\\vm\\worker\\vidpartition\\vndcompletionhandler.cpp",-0x7fff0001);
            iVar6 = VmlIsDebugTraceEnabled(0);
            if (iVar6 != 0) {
              VmlDebugTraceEx(0,&PTR_u_Unexpected_erro_1402741f0);
            }
          }
          Vml::VmSharableObject::DecrementUserCount(this_00);
          goto LAB_14002cecd;
        }
        (**(code **)**(undefined8 **)(this_00 + 0x80))
                  (*(undefined8 **)(this_00 + 0x80),param_2,local_50);
        goto LAB_14002cec8;
      }
    }
LAB_14002ceb6:
    VndIce::HandleExecutionRequest((VndIce *)(*(longlong *)this + 0x70),param_2,local_50);
  }
LAB_14002cec8:
  iVar7 = 1;
LAB_14002cecd:
  if (local_a8 != 0) {
    (**(code **)(**(longlong **)(*(longlong *)this + 0x20) + 0x78))
              (*(longlong **)(*(longlong *)this + 0x20),*(undefined4 *)(param_2 + 0x10));
  }
  return iVar7;
}

