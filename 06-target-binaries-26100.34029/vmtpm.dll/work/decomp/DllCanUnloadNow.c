// ===== DllCanUnloadNow @ 18000c520 (DllCanUnloadNow) =====

HRESULT __stdcall DllCanUnloadNow(void)

{
  HRESULT HVar1;
  
                    /* 0xc520  1  DllCanUnloadNow */
  HVar1 = 0;
  if ((DAT_18002c1c0 != 0) || (Vml::VmSharableObject::gm_AllocatedObjectCount != 0)) {
    HVar1 = 1;
  }
  return HVar1;
}

