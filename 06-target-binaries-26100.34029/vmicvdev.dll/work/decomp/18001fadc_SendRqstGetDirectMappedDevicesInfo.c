
/* public: long __cdecl ICVssParent::SendRqstGetDirectMappedDevicesInfo(unsigned int & __ptr64)
   __ptr64 */

long __thiscall ICVssParent::SendRqstGetDirectMappedDevicesInfo(ICVssParent *this,uint *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  uint local_res8 [2];
  
  puVar1 = *(undefined8 **)(this + 0x70);
  local_res8[0] = 0x20;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1 = *(undefined8 **)(this + 0x78);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  **(undefined1 **)(this + 0x70) = 3;
  *(uint *)(*(longlong *)(this + 0x70) + 8) = *param_1;
  lVar2 = ICEndpoint::MsgTransactRequest
                    (*(ICEndpoint **)(this + 0x18),5,*(void **)(this + 0x70),0x20,
                     *(void **)(this + 0x78),local_res8,1,60000);
  if (-1 < lVar2) {
    lVar2 = 0;
    *param_1 = *(uint *)(*(longlong *)(this + 0x78) + 8);
  }
  return lVar2;
}

