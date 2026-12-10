// ===== SetVirtualMachineId @ 180012b74 (SetVirtualMachineId) =====

/* public: void __cdecl _VML_ETW_TRACE::SetVirtualMachineId(struct _GUID const & __ptr64) __ptr64 */

void __thiscall _VML_ETW_TRACE::SetVirtualMachineId(_VML_ETW_TRACE *this,_GUID *param_1)

{
  _VML_ETW_TRACE *p_Var1;
  
  p_Var1 = g_VmlEtwTrace;
  Vml::VmGuid::ToStringInternal(param_1,(ushort *)(g_VmlEtwTrace + 0xea));
  *(undefined2 *)(p_Var1 + 0x132) = 0;
  return;
}

