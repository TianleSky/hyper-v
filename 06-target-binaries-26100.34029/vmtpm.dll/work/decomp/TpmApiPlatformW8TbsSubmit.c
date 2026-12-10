// ===== TpmApiPlatformW8TbsSubmit @ 18001c4a0 (TpmApiPlatformW8TbsSubmit) =====

/* unsigned int __cdecl TpmApiPlatformW8TbsSubmit(void * __ptr64,unsigned char * __ptr64
   const,unsigned int,unsigned char * __ptr64,unsigned int * __ptr64) */

uint __cdecl
TpmApiPlatformW8TbsSubmit(void *param_1,uchar *param_2,uint param_3,uchar *param_4,uint *param_5)

{
  uint uVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (param_1 != (void *)0x0) {
    uVar2 = *(undefined8 *)param_1;
  }
  uVar1 = TpmApiCallbackTpmCall(uVar2,param_3,param_2,param_5,param_4);
  return uVar1;
}

