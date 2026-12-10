
HRESULT __stdcall DllGetClassObject(IID *rclsid,IID *riid,LPVOID *ppv)

{
  long lVar1;
  
                    /* 0xd130  2  DllGetClassObject */
  lVar1 = Vml::VmComDllModule<ICVdevDeviceModule,Vml::VmDllModule<ICVdevDeviceModule>_>::
          DllGetClassObject((VmComDllModule<ICVdevDeviceModule,Vml::VmDllModule<ICVdevDeviceModule>_>
                             *)rclsid,rclsid,riid,ppv);
  return lVar1;
}

