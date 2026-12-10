
/* void __cdecl ICMsgPack(void * __ptr64,unsigned int,struct _IC_VERSION,struct _IC_VERSION,unsigned
   short,void const * __ptr64,unsigned short,unsigned char,unsigned char,unsigned int) */

void __cdecl
ICMsgPack(undefined4 *param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined2 param_5,
         void *param_6,ushort param_7,undefined1 param_8)

{
  memset(param_1,0,(ulonglong)param_2);
  *(undefined2 *)(param_1 + 1) = param_5;
  *(undefined1 *)(param_1 + 4) = param_8;
  *param_1 = param_3;
  *(undefined4 *)((longlong)param_1 + 6) = param_4;
  *(ushort *)((longlong)param_1 + 10) = param_7;
  param_1[3] = 0;
  *(undefined1 *)((longlong)param_1 + 0x11) = 3;
  if ((param_7 != 0) && (param_6 != (void *)0x0)) {
    memcpy(param_1 + 5,param_6,(ulonglong)param_7);
  }
  return;
}

