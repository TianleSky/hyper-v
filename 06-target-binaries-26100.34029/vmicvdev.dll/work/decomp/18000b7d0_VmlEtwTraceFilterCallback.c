
/* void __cdecl VmlEtwTraceFilterCallback(struct _GUID const * __ptr64,unsigned long,unsigned
   char,unsigned __int64,unsigned __int64,struct _EVENT_FILTER_DESCRIPTOR * __ptr64,void * __ptr64)
    */

void __cdecl
VmlEtwTraceFilterCallback
          (_GUID *param_1,ulong param_2,uchar param_3,__uint64 param_4,__uint64 param_5,
          _EVENT_FILTER_DESCRIPTOR *param_6,void *param_7)

{
  ushort uVar1;
  ULONG UVar2;
  int *piVar3;
  uint uVar4;
  ulonglong *puVar5;
  
  uVar4 = 0;
  if (((param_6 != (_EVENT_FILTER_DESCRIPTOR *)0x0) &&
      (piVar3 = (int *)param_6->Ptr, piVar3 != (int *)0x0)) && (param_6->Size == 0x108)) {
    UVar2 = param_6->Type;
    puVar5 = (ulonglong *)(piVar3 + 2);
    uVar1 = *(ushort *)(piVar3 + 1);
    if ((puVar5 != (ulonglong *)0x0) && (*piVar3 != 0)) {
      do {
        if (UVar2 == 1) {
          LOCK();
          (&g_TraceEnabled)[uVar4] = (__int64 *)*puVar5;
          UNLOCK();
        }
        else if (UVar2 == 2) {
          LOCK();
          (&g_TraceEnabled)[uVar4] = (__int64 *)((ulonglong)(&g_TraceEnabled)[uVar4] | *puVar5);
          UNLOCK();
        }
        else if (UVar2 == 3) {
          LOCK();
          (&g_TraceEnabled)[uVar4] = (__int64 *)((ulonglong)(&g_TraceEnabled)[uVar4] & ~*puVar5);
          UNLOCK();
        }
        uVar4 = uVar4 + 1;
        puVar5 = puVar5 + 1;
      } while (uVar4 < 0x20);
      g_TraceLevel = uVar1;
      return;
    }
  }
  VmlDebugSetDefaultTraceFilter();
  return;
}

