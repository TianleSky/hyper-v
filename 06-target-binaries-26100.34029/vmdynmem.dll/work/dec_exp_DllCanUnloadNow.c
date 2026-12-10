////////// DllCanUnloadNow @ 18000da60 (size=28) //////////

HRESULT __stdcall DllCanUnloadNow(void)

{
  HRESULT HVar1;
  
                    /* 0xda60  1  DllCanUnloadNow */
  HVar1 = 0;
  if ((DAT_18004e328 != 0) || (Vml::VmSharableObject::gm_AllocatedObjectCount != 0)) {
    HVar1 = 1;
  }
  return HVar1;
}

