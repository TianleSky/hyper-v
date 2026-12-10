
/* public: void __cdecl ICKvpExchangeParent::SendStagedGuestIpInformation(void) __ptr64 */

void __thiscall ICKvpExchangeParent::SendStagedGuestIpInformation(ICKvpExchangeParent *this)

{
  shared_ptr<ICKvpIPAddressInformation> *psVar1;
  bool bVar2;
  uchar uVar3;
  long lVar4;
  undefined7 extraout_var;
  ulonglong uVar5;
  shared_ptr<class_ICKvpIPAddressInformation> *psVar6;
  undefined8 in_R9;
  
  bVar2 = false;
  uVar5 = 0;
  while( true ) {
    psVar6 = *(shared_ptr<class_ICKvpIPAddressInformation> **)(this + 0xa8);
    psVar1 = *(shared_ptr<ICKvpIPAddressInformation> **)(this + 0xa0);
    if ((ulonglong)((longlong)psVar6 - (longlong)psVar1 >> 4) <= uVar5) break;
    lVar4 = SetGuestIpAddressInformationInternal
                      (this,*(ICKvpIPAddressInformation **)(psVar1 + uVar5 * 0x10));
    if (lVar4 < 0) {
      uVar3 = VmlIsDebugTraceEnabled(0x4102);
      if ((int)CONCAT71(extraout_var,uVar3) != 0) {
        VmlDebugTrace(0x4102,
                      L"[ICKvpExchangeParent::SendStagedGuestIpInformation] Failed to set IP address information\n"
                      ,psVar6,in_R9);
      }
      bVar2 = true;
    }
    uVar5 = (ulonglong)((int)uVar5 + 1);
  }
  if (!bVar2) {
    if (psVar1 != (shared_ptr<ICKvpIPAddressInformation> *)psVar6) {
      std::_Destroy_range<std::allocator<std::shared_ptr<ICKvpIPAddressInformation>_>_>
                (psVar1,psVar6,(allocator<std::shared_ptr<ICKvpIPAddressInformation>_> *)psVar6);
      *(undefined8 *)(this + 0xa8) = *(undefined8 *)(this + 0xa0);
    }
    ClearGuestIpInformation(this);
  }
  return;
}

