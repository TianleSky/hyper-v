// ===== RpcPersistVTpmDataCallback @ 1800137f0 (RpcPersistVTpmDataCallback) =====

long RpcPersistVTpmDataCallback(ulong param_1,uchar *param_2)

{
  long lVar1;
  
  if (param_1 == 0) {
    return -0x7ff8ffa9;
  }
  lVar1 = VTpmDevice::PersistState(g_VTpmDevice,param_2,param_1);
  return lVar1;
}

