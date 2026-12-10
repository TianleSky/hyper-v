////////// Initialize  full-scope: HDV::IPC::DeviceHostServices @ 140236b10 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: virtual void __cdecl HDV::IPC::DeviceHostServices::Initialize(struct IVmDeviceHost *
   __ptr64,void * __ptr64,void * __ptr64 * __ptr64) __ptr64 */

void __thiscall
HDV::IPC::DeviceHostServices::Initialize
          (DeviceHostServices *this,IVmDeviceHost *param_1,void *param_2,void **param_3)

{
  span<unsigned_char,_1> *this_00;
  LPCVOID lpBaseAddress;
  longlong *plVar1;
  code *pcVar2;
  BOOL BVar3;
  HANDLE pvVar4;
  undefined4 *puVar5;
  __uint64 _Var6;
  undefined8 *puVar7;
  CallImpl *pCVar8;
  longlong lVar9;
  HANDLE hSourceProcessHandle;
  VmSharableObject *this_01;
  CallControlBlock *pCVar10;
  uint dwMaximumSizeLow;
  CallControlBlock *pCVar11;
  void *unaff_retaddr;
  undefined1 auStackY_b8 [32];
  undefined8 local_78;
  undefined8 uStack_70;
  void **local_68;
  longlong local_60 [2];
  ulonglong local_50;
  
  local_50 = __security_cookie ^ (ulonglong)auStackY_b8;
  local_68 = param_3;
  if (param_2 == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xd6,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp",-0x7ff8ffa9);
  }
  if (*(longlong *)(this + 0x70) != 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::_Throw_Hr
              (unaff_retaddr,0xd7,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp",-0x7ff8ec61);
  }
  if ((int)(((ulonglong)*(uint *)(this + 0x10) << 7) >> 0x20) != 0) {
                    /* WARNING: Subroutine does not return */
    msl::utilities::SafeIntErrorPolicy_SafeIntException::SafeIntOnOverflow();
  }
  dwMaximumSizeLow = (int)((ulonglong)*(uint *)(this + 0x10) << 7) + 0x40;
  pvVar4 = CreateFileMappingW((HANDLE)0xffffffffffffffff,(LPSECURITY_ATTRIBUTES)0x0,4,0,
                              dwMaximumSizeLow,(LPCWSTR)0x0);
  wil::details::
  unique_storage<wil::details::handle_invalid_resource_policy<int_(__cdecl*)(void*___ptr64),&int___cdecl_CloseHandle(void*___ptr64)>_>
  ::reset((unique_storage<wil::details::handle_invalid_resource_policy<int_(__cdecl*)(void*___ptr64),&int___cdecl_CloseHandle(void*___ptr64)>_>
           *)(this + 0x18),pvVar4);
  if (0xfffffffffffffffd < (longlong)*(HANDLE *)(this + 0x18) - 1U) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::Throw_GetLastError
              (unaff_retaddr,0xe3,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp");
  }
  puVar5 = MapViewOfFile(*(HANDLE *)(this + 0x18),6,0,0,0);
  lpBaseAddress = *(LPCVOID *)(this + 0x28);
  if (lpBaseAddress != (LPCVOID)0x0) {
    wil::last_error_context::last_error_context((last_error_context *)local_60);
    UnmapViewOfFile(lpBaseAddress);
    wil::last_error_context::~last_error_context((last_error_context *)local_60);
  }
  *(undefined4 **)(this + 0x28) = puVar5;
  if (puVar5 == (undefined4 *)0x0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::Throw_GetLastError
              (unaff_retaddr,0xe6,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp");
  }
  gsl::details::extent_type<-1>::extent_type<_1>
            ((extent_type<_1> *)&local_78,(ulonglong)dwMaximumSizeLow);
  uStack_70 = puVar5;
  if ((local_78 != (CallImpl *)0xffffffffffffffff) &&
     ((puVar5 != (undefined4 *)0x0 || (local_78 == (CallImpl *)0x0)))) {
    this_00 = (span<unsigned_char,_1> *)(this + 0x30);
    *(CallImpl **)this_00 = local_78;
    *(undefined4 **)(this + 0x38) = puVar5;
    _Var6 = gsl::span<gsl::byte_const_,-1>::size_bytes((span<gsl::byte_const_,_1> *)&local_78);
    memset(puVar5,0,_Var6);
    local_78 = *(CallImpl **)this_00;
    puVar5 = *(undefined4 **)(this + 0x38);
    uStack_70 = puVar5;
    _Var6 = gsl::span<gsl::byte_const_,-1>::size_bytes((span<gsl::byte_const_,_1> *)&local_78);
    if (0xb < _Var6) {
      gsl::span<gsl::byte_const_,-1>::size_bytes((span<gsl::byte_const_,_1> *)&local_78);
      *puVar5 = 0x1000;
      puVar5[1] = *(undefined4 *)(this + 0x10);
      puVar5[2] = 0x40;
      puVar7 = (undefined8 *)gsl::span<unsigned_char,-1>::subspan(this_00,(__uint64)local_60,0x40);
      pCVar8 = (CallImpl *)*puVar7;
      lVar9 = puVar7[1];
      local_78 = pCVar8;
      uStack_70 = (undefined4 *)lVar9;
      _Var6 = gsl::span<gsl::byte_const_,-1>::size_bytes((span<gsl::byte_const_,_1> *)&local_78);
      if ((_Var6 & 0x7f) == 0) {
        local_78 = pCVar8;
        uStack_70 = (undefined4 *)lVar9;
        _Var6 = gsl::span<gsl::byte_const_,-1>::size_bytes((span<gsl::byte_const_,_1> *)&local_78);
        gsl::details::extent_type<-1>::extent_type<_1>((extent_type<_1> *)&local_78,_Var6 >> 7);
        uStack_70 = (undefined4 *)lVar9;
        if ((local_78 != (CallImpl *)0xffffffffffffffff) &&
           ((lVar9 != 0 || (local_78 == (CallImpl *)0x0)))) {
          uStack_70._0_4_ = (undefined4)lVar9;
          uStack_70._4_4_ = (undefined4)((ulonglong)lVar9 >> 0x20);
          *(undefined4 *)(this + 0x40) = (undefined4)local_78;
          *(undefined4 *)(this + 0x44) = local_78._4_4_;
          *(undefined4 *)(this + 0x48) = (undefined4)uStack_70;
          *(undefined4 *)(this + 0x4c) = uStack_70._4_4_;
          pCVar10 = *(CallControlBlock **)(this + 0x48);
          pCVar11 = pCVar10 + *(longlong *)(this + 0x40) * 0x80;
          for (; pCVar10 != pCVar11; pCVar10 = pCVar10 + 0x80) {
            local_60[0] = 0;
            pCVar8 = operator_new(0xa0);
            local_78 = pCVar8;
            memset(pCVar8,0,0xa0);
            lVar9 = Details::CallImpl::CallImpl(pCVar8,pCVar10,param_2);
            if (lVar9 == 0) {
              this_01 = (VmSharableObject *)0x0;
            }
            else {
              this_01 = (VmSharableObject *)
                        ((longlong)*(int *)(*(longlong *)(lVar9 + 8) + 4) + 8 + lVar9);
            }
            Vml::VmSharableObject::IncrementUserCount(this_01);
            local_60[0] = lVar9;
            if (*(com_ptr_t<class_HDV::IPC::Details::CallImpl,struct_wil::err_exception_policy> **)
                 (this + 0x60) ==
                *(com_ptr_t<class_HDV::IPC::Details::CallImpl,struct_wil::err_exception_policy> **)
                 (this + 0x68)) {
              std::
              vector<wil::com_ptr_t<HDV::IPC::Details::CallImpl,wil::err_exception_policy>,std::allocator<wil::com_ptr_t<HDV::IPC::Details::CallImpl,wil::err_exception_policy>_>_>
              ::
              _Emplace_reallocate<wil::com_ptr_t<HDV::IPC::Details::CallImpl,wil::err_exception_policy>_>
                        ((vector<wil::com_ptr_t<HDV::IPC::Details::CallImpl,wil::err_exception_policy>,std::allocator<wil::com_ptr_t<HDV::IPC::Details::CallImpl,wil::err_exception_policy>_>_>
                          *)(this + 0x58),
                         *(com_ptr_t<class_HDV::IPC::Details::CallImpl,struct_wil::err_exception_policy>
                           **)(this + 0x60),
                         (com_ptr_t<class_HDV::IPC::Details::CallImpl,struct_wil::err_exception_policy>
                          *)local_60);
            }
            else {
              std::
              vector<std::unique_ptr<HyperVStorageObjectTable,std::default_delete<HyperVStorageObjectTable>_>,std::allocator<std::unique_ptr<HyperVStorageObjectTable,std::default_delete<HyperVStorageObjectTable>_>_>_>
              ::
              _Emplace_back_with_unused_capacity<std::unique_ptr<HyperVStorageObjectTable,std::default_delete<HyperVStorageObjectTable>_>_>
                        ((vector<std::unique_ptr<HyperVStorageObjectTable,std::default_delete<HyperVStorageObjectTable>_>,std::allocator<std::unique_ptr<HyperVStorageObjectTable,std::default_delete<HyperVStorageObjectTable>_>_>_>
                          *)(this + 0x58),
                         (unique_ptr<class_HyperVStorageObjectTable,struct_std::default_delete<class_HyperVStorageObjectTable>_>
                          *)local_60);
            }
            wil::com_ptr_t<HDV::IPC::DeviceHostServices,wil::err_exception_policy>::
            ~com_ptr_t<HDV::IPC::DeviceHostServices,wil::err_exception_policy>
                      ((com_ptr_t<HDV::IPC::DeviceHostServices,wil::err_exception_policy> *)local_60
                      );
          }
          pvVar4 = *(HANDLE *)(this + 0x18);
          hSourceProcessHandle = GetCurrentProcess();
          BVar3 = DuplicateHandle(hSourceProcessHandle,pvVar4,param_2,local_68,6,0,0);
          if (BVar3 == 0) {
                    /* WARNING: Subroutine does not return */
            wil::details::in1diag3::Throw_GetLastError
                      (unaff_retaddr,0x102,"onecore\\vm\\dv\\host\\ipc\\devicehostservices.cpp");
          }
          plVar1 = *(longlong **)(this + 0x70);
          *(IVmDeviceHost **)(this + 0x70) = param_1;
          if (param_1 != (IVmDeviceHost *)0x0) {
            (**(code **)(*(longlong *)param_1 + 8))(param_1);
          }
          if (plVar1 != (longlong *)0x0) {
            (**(code **)(*plVar1 + 0x10))(plVar1);
          }
          return;
        }
      }
      _o_terminate();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
  }
  _o_terminate();
  pcVar2 = (code *)swi(3);
  (*pcVar2)();
  return;
}

