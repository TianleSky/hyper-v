
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */

void wil_StagingConfig_LogStagedFeatureUsage(uint param_1,uint param_2,undefined1 param_3)

{
  FARPROC pFVar1;
  
  pFVar1 = g_wil_details_pfnLogStagedFeatureUsage;
  if (g_wil_details_pfnLogStagedFeatureUsage == (FARPROC)0x0) {
    if ((`__int64_(__cdecl*__cdecl_wil_details_GetKernelBaseProcAddress(char_const*___ptr64))(void)'
         ::__l2::wil_details_kernelbaseModuleHandle != (HINSTANCE__ *)0x0) ||
       (`__int64_(__cdecl*__cdecl_wil_details_GetKernelBaseProcAddress(char_const*___ptr64))(void)'
        ::__l2::wil_details_kernelbaseModuleHandle = GetModuleHandleW(L"kernelbase.dll"),
       `__int64_(__cdecl*__cdecl_wil_details_GetKernelBaseProcAddress(char_const*___ptr64))(void)'::
       __l2::wil_details_kernelbaseModuleHandle != (HMODULE)0x0)) {
      pFVar1 = GetProcAddress(`__int64_(__cdecl*__cdecl_wil_details_GetKernelBaseProcAddress(char_const*___ptr64))(void)'
                              ::__l2::wil_details_kernelbaseModuleHandle,"LogStagedFeatureUsage");
    }
    g_wil_details_pfnLogStagedFeatureUsage = pFVar1;
    if (pFVar1 == (FARPROC)0x0) {
      return;
    }
  }
  (*g_wil_details_pfnLogStagedFeatureUsage)((ulonglong)param_1,(ulonglong)param_2,param_3);
  return;
}

