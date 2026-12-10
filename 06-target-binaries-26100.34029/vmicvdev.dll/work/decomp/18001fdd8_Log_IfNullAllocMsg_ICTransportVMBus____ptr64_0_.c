
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* class ICTransportVMBus * __ptr64 __cdecl wil::details::in1diag3::Log_IfNullAllocMsg<class
   ICTransportVMBus * __ptr64,0>(void * __ptr64,unsigned int,char const * __ptr64,class
   ICTransportVMBus * __ptr64,char const * __ptr64,...) */

ICTransportVMBus * __cdecl
wil::details::in1diag3::Log_IfNullAllocMsg<ICTransportVMBus*___ptr64,0>
          (void *param_1,uint param_2,char *param_3,ICTransportVMBus *param_4,char *param_5,...)

{
  char *unaff_retaddr;
  char *in_stack_ffffffffffffffb8;
  
  if (param_4 == (ICTransportVMBus *)0x0) {
    ReportFailure_HrMsg<2>
              (param_1,param_2,param_3,unaff_retaddr,in_stack_ffffffffffffffb8,unaff_retaddr,
               -0x7ff8fff2,param_5,&stack0x00000030);
  }
  return param_4;
}

