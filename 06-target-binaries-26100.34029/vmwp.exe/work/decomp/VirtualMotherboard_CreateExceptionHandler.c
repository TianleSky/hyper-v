////////// CreateExceptionHandler  scope: VirtualMotherboard @ 1402169dc //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VirtualMotherboard::CreateExceptionHandler(unsigned char,unsigned int,void *
   __ptr64,void (__cdecl*)(void * __ptr64,struct _VID_MSG_DATA_EXCEPTION * __ptr64,unsigned int,int
   * __ptr64),void (__cdecl*)(void * __ptr64),void * __ptr64 & __ptr64) __ptr64 */

long __thiscall
VirtualMotherboard::CreateExceptionHandler
          (VirtualMotherboard *this,uchar param_1,uint param_2,void *param_3,
          _func_void_void_ptr__VID_MSG_DATA_EXCEPTION_ptr_uint_int_ptr *param_4,
          _func_void_void_ptr *param_5,void **param_6)

{
  int iVar1;
  undefined8 *puVar2;
  void *unaff_retaddr;
  undefined1 auStack_88 [32];
  undefined8 local_68;
  undefined8 *local_60;
  undefined8 *local_48;
  undefined4 local_40;
  int local_3c;
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_88;
  local_3c = 0;
  local_40 = 0;
  (**(code **)(**(longlong **)(this + 0xf8) + 0x50))
            (*(longlong **)(this + 0xf8),&local_3c,&local_40);
  if (local_3c != 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xc62,"onecore\\vm\\worker\\vmb\\virtualmotherboard.cpp",-0x7ff8fffb);
  }
  *param_6 = (void *)0xffffffffffffffff;
  puVar2 = operator_new(0x38,&std::nothrow);
  local_48 = puVar2;
  if (puVar2 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar2 + 1) = 0;
    *puVar2 = _EXCEPTION_CALLBACK_INFO::vftable;
    *(undefined4 *)(puVar2 + 1) = 6;
    puVar2[3] = 0;
    if (puVar2 != (undefined8 *)0x0) {
      puVar2[2] = param_3;
      puVar2[5] = 0;
      puVar2[6] = VmbComExceptionHandlerAdapter::NotifyCallback;
      puVar2[3] = VmbComVndHandlerAdapter<IVndMmioHandler,VmbComMmioHandlerAdapter>::
                  UnregisterCompletionCallback;
      Vml::VmSharableObject::IncrementUserCount((VmSharableObject *)(*(longlong *)(this + 200) + 8))
      ;
      local_68 = *(undefined8 *)(this + 200);
      local_60 = puVar2 + 4;
      iVar1 = (**(code **)(**(longlong **)(this + 0xe0) + 0x30))
                        (*(longlong **)(this + 0xe0),param_1,param_2,puVar2);
      if (-1 < iVar1) {
        *param_6 = puVar2;
        return 0;
      }
      Vml::VmSharableObject::DecrementUserCount((VmSharableObject *)(*(longlong *)(this + 200) + 8))
      ;
      (**(code **)*puVar2)(puVar2,1);
                    /* WARNING: Subroutine does not return */
      wil::details::in1diag3::_Throw_Hr
                (unaff_retaddr,0xca7,"onecore\\vm\\worker\\vmb\\virtualmotherboard.cpp",iVar1);
    }
  }
                    /* WARNING: Subroutine does not return */
  wil::details::in1diag3::_Throw_Hr
            (unaff_retaddr,0xc7a,"onecore\\vm\\worker\\vmb\\virtualmotherboard.cpp",-0x7ff8fff2);
}

