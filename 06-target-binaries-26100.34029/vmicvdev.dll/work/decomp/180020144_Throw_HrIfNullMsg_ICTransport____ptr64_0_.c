
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* class ICTransport * __ptr64 __cdecl wil::details::in1diag3::Throw_HrIfNullMsg<class ICTransport *
   __ptr64,0>(void * __ptr64,unsigned int,char const * __ptr64,long,class ICTransport * __ptr64,char
   const * __ptr64,...) */

ICTransport * __cdecl
wil::details::in1diag3::Throw_HrIfNullMsg<ICTransport*___ptr64,0>
          (void *param_1,uint param_2,char *param_3,long param_4,ICTransport *param_5,char *param_6,
          ...)

{
  code *pcVar1;
  ICTransport *pIVar2;
  void *unaff_retaddr;
  
  if (param_5 != (ICTransport *)0x0) {
    return param_5;
  }
  _Throw_HrMsg(param_1,param_2,param_3,unaff_retaddr,param_4,param_6,&stack0x00000038);
  pcVar1 = (code *)swi(3);
  pIVar2 = (ICTransport *)(*pcVar1)();
  return pIVar2;
}

