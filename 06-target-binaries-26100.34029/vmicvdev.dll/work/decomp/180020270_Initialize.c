
/* public: virtual bool __cdecl IC::Initialize(void) __ptr64 */

bool __thiscall IC::Initialize(IC *this)

{
  bool bVar1;
  ICEndpoint *pIVar2;
  ICTransportVMBus *pIVar3;
  void *unaff_retaddr;
  
  wil::details::in1diag3::Throw_HrIfMsg
            (unaff_retaddr,0xa5,"onecore\\vm\\ic\\framework\\ic.cpp",-0x7fff0001,(bool)this[0x20],
             "IC alrady initialized");
  wil::details::in1diag3::Throw_HrIfNullMsg<ICTransport*___ptr64,0>
            (unaff_retaddr,0xa8,"onecore\\vm\\ic\\framework\\ic.cpp",-0x7fff0001,
             *(ICTransport **)(this + 0x10),"No transport set");
  pIVar2 = operator_new(0x110);
  memset(pIVar2,0,0x110);
  pIVar2 = (ICEndpoint *)ICEndpoint::ICEndpoint(pIVar2,*(ICTransport **)(this + 0x10));
  *(ICEndpoint **)(this + 0x18) = pIVar2;
  bVar1 = ICEndpoint::Initialize(pIVar2,*(ushort *)(this + 0x30),*(_IC_VERSION **)(this + 0x38));
  wil::details::in1diag3::Throw_GetLastErrorIfFalseMsg
            (unaff_retaddr,0xaf,"onecore\\vm\\ic\\framework\\ic.cpp",bVar1,
             "Endpoint initialization failed");
  pIVar3 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
  *(ICTransportVMBus **)(this + 0x28) = pIVar3;
  wil::details::in1diag3::Log_IfNullAllocMsg<ICTransportVMBus*___ptr64,0>
            (unaff_retaddr,0xb6,"onecore\\vm\\ic\\framework\\ic.cpp",pIVar3,
             "Failed to create pause/resume event");
  this[0x20] = (IC)0x1;
  return true;
}

