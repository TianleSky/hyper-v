
/* public: bool __cdecl ICKvpExchangeParent::StageValueAdd(enum _IC_KVP_EXCHANGE_POOL,unsigned short
   const * __ptr64,void const * __ptr64,enum ICKvpExchangePairTableFlags,unsigned int) __ptr64 */

bool __thiscall
ICKvpExchangeParent::StageValueAdd
          (ICKvpExchangeParent *this,_IC_KVP_EXCHANGE_POOL param_1,ushort *param_2,void *param_3,
          ICKvpExchangePairTableFlags param_4,uint param_5)

{
  bool bVar1;
  longlong lVar2;
  
  if (param_1 == 0) {
    lVar2 = 0x80;
  }
  else {
    if (param_1 != 3) {
      return false;
    }
    lVar2 = 0x90;
  }
  bVar1 = ICKvpExchangePairTable::SetEntry
                    ((ICKvpExchangePairTable *)(this + lVar2),param_2,param_3,param_4,param_5);
  return bVar1;
}

