////////// Initialize  scope: VndCompletionHandler @ 14002b0b4 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: long __cdecl VndCompletionHandler::Initialize(unsigned int,unsigned int,int) __ptr64 */

long __thiscall
VndCompletionHandler::Initialize(VndCompletionHandler *this,uint param_1,uint param_2,int param_3)

{
  VmSharableObject *this_00;
  VndCompletionThreadpool *this_01;
  VmSharableObject *this_02;
  int in_stack_ffffffffffffffc8;
  
  this_01 = operator_new(0xa8);
  memset(this_01,0,0xa8);
  this_02 = (VmSharableObject *)
            VndCompletionThreadpool::VndCompletionThreadpool
                      (this_01,this,param_1,param_3,in_stack_ffffffffffffffc8);
  if (this_02 != (VmSharableObject *)0x0) {
    Vml::VmSharableObject::IncrementUserCount(this_02);
  }
  VndCompletionThreadpool::Start((VndCompletionThreadpool *)this_02);
  this_00 = *(VmSharableObject **)(this + 8);
  *(VmSharableObject **)(this + 8) = this_02;
  if (this_00 != (VmSharableObject *)0x0) {
    Vml::VmSharableObject::DecrementUserCount(this_00);
  }
  return 0;
}

