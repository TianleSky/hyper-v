
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: virtual bool __cdecl ICKvpExchangeParent::Initialize(void) __ptr64 */

bool __thiscall ICKvpExchangeParent::Initialize(ICKvpExchangeParent *this)

{
  uchar uVar1;
  bool bVar2;
  undefined7 extraout_var;
  ICTransport *pIVar3;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  IC_TRANSPORT_ROLE in_EDX;
  ICKvpExchangeParent *in_R8;
  IC_TRANSPORT_PROTO in_R9D;
  undefined4 in_register_0000008c;
  
  uVar1 = VmlIsDebugTraceEnabled(0xc102);
  if ((int)CONCAT71(extraout_var,uVar1) != 0) {
    in_EDX = 0x80030d80;
    VmlDebugTrace(0xc102,L"[ICKvpExchangeParent::Initialize] Enter\n",in_R8,
                  CONCAT44(in_register_0000008c,in_R9D));
  }
  if (*(longlong *)(this + 0x10) == 0) {
    in_R8 = this + 0x40;
    pIVar3 = ICFeatureTransportGen
                       (*(IC_FEATURE_IDX *)(this + 8),in_EDX,in_R8,in_R9D,
                        *(IVmbusServices **)(this + 0x60));
    *(ICTransport **)(this + 0x10) = pIVar3;
    if (pIVar3 == (ICTransport *)0x0) {
      uVar1 = VmlIsDebugTraceEnabled(0x4102);
      if ((int)CONCAT71(extraout_var_00,uVar1) != 0) {
        VmlDebugTrace(0x4102,L"[ICKvpExchangeParent::Initialize] Transport creation failed\n",in_R8,
                      CONCAT44(in_register_0000008c,in_R9D));
      }
    }
  }
  bVar2 = IC::Initialize((IC *)this);
  if (!bVar2) {
    uVar1 = VmlIsDebugTraceEnabled(0x4102);
    if ((int)CONCAT71(extraout_var_01,uVar1) != 0) {
      VmlDebugTrace(0x4102,L"[ICKvpExchangeParent::Initialize] Failed to initialize parent\n",in_R8,
                    CONCAT44(in_register_0000008c,in_R9D));
    }
    (**(code **)(*(longlong *)this + 8))(this);
  }
  return bVar2;
}

