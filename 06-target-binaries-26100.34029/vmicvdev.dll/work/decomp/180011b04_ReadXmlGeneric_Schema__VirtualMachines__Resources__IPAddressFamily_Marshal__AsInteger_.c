
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* bool __cdecl Marshal::Details::ReadXmlGeneric<enum
   Schema::VirtualMachines::Resources::IPAddressFamily,struct Marshal::AsInteger>(struct
   Marshal::XmlReader & __ptr64,enum Schema::VirtualMachines::Resources::IPAddressFamily *
   __ptr64,class Marshal::UnmarshalContext const & __ptr64,struct
   std::integral_constant<bool,1>,struct Marshal::AsInteger) */

bool __cdecl
Marshal::Details::
ReadXmlGeneric<Schema::VirtualMachines::Resources::IPAddressFamily,Marshal::AsInteger>
          (undefined8 param_1,undefined1 *param_2,UnmarshalContext *param_3)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  undefined1 auStack_78 [32];
  undefined4 local_58 [2];
  UnmarshalContext *local_50;
  XmlReader local_48 [32];
  short *local_28;
  ulonglong local_20;
  
  local_20 = __security_cookie ^ (ulonglong)auStack_78;
  local_50 = param_3;
  puVar1 = (undefined8 *)GetXmlString(local_48);
  local_28 = (short *)0x0;
  if (7 < (ulonglong)puVar1[3]) {
    puVar1 = (undefined8 *)*puVar1;
  }
  uVar2 = _o_wcstoull(puVar1,&local_28,0);
  if (*local_28 == 0) {
    if (3 < uVar2) {
      UnmarshalContext::ReportError(param_3,8);
    }
    else {
      *param_2 = (char)uVar2;
    }
    std::
    basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
    ~basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
                *)local_48);
    return 3 >= uVar2;
  }
  local_58[0] = 2;
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_58,(ThrowInfo *)&_TI1_AW4UnmarshalError_Marshal__);
}

