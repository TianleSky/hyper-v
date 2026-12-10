
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl wil::details::in1diag3::Log_IfNullAllocMsg<class std::unique_ptr<unsigned char
   [0],struct std::default_delete<unsigned char [0]> >,0>(void * __ptr64,unsigned int,char const *
   __ptr64,class std::unique_ptr<unsigned char [0],struct std::default_delete<unsigned char [0]> >
   const & __ptr64,char const * __ptr64,...) */

void __cdecl
wil::details::in1diag3::
Log_IfNullAllocMsg<std::unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_>,0>
          (void *param_1,uint param_2,char *param_3,
          unique_ptr<unsigned_char_[0],std::default_delete<unsigned_char_[0]>_> *param_4,
          char *param_5,...)

{
  char *unaff_retaddr;
  char *in_stack_ffffffffffffffb8;
  
  if (*(longlong *)param_4 == 0) {
    ReportFailure_HrMsg<2>
              (param_1,param_2,param_3,unaff_retaddr,in_stack_ffffffffffffffb8,unaff_retaddr,
               -0x7ff8fff2,param_5,&stack0x00000030);
  }
  return;
}

