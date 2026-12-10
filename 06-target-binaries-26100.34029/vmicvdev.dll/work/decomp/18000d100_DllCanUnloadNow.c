
HRESULT __stdcall DllCanUnloadNow(void)

{
  HRESULT HVar1;
  
                    /* 0xd100  1  DllCanUnloadNow */
  HVar1 = 0;
  if ((DAT_18003f3b0 != 0) || (Vml::VmSharableObject::gm_AllocatedObjectCount != 0)) {
    HVar1 = 1;
  }
  return HVar1;
}

