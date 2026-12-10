
/* public: virtual bool __cdecl ICTransport::Write(void const * __ptr64,unsigned int,unsigned int &
   __ptr64,unsigned long,unsigned int) __ptr64 */

bool __thiscall
ICTransport::Write(ICTransport *this,void *param_1,uint param_2,uint *param_3,ulong param_4,
                  uint param_5)

{
  bool bVar1;
  
  bVar1 = PerformIoOperation(this,(void *)0x0,param_1,param_2,param_3,param_4,param_5);
  return bVar1;
}

