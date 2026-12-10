////////// DllGetClassObject @ 18000da90 (size=14) //////////

HRESULT __stdcall DllGetClassObject(IID *rclsid,IID *riid,LPVOID *ppv)

{
  long lVar1;
  
                    /* 0xda90  2  DllGetClassObject */
  lVar1 = Vml::VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_>::DllGetClassObject
                    ((VmComDllModule<VmDynMemModule,Vml::VmDllModule<VmDynMemModule>_> *)rclsid,
                     rclsid,riid,ppv);
  return lVar1;
}

