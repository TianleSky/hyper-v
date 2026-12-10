
/* public: void __cdecl ICMsgTransactionTbl::Complete(unsigned char,unsigned int,class
   gsl::span<unsigned char const ,-1>) __ptr64 */

void __thiscall
ICMsgTransactionTbl::Complete
          (ICMsgTransactionTbl *this,byte param_1,undefined4 param_2,uint *param_4)

{
  undefined8 *puVar1;
  longlong lVar2;
  undefined8 *puVar3;
  uint uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(this + 8));
  puVar1 = *(undefined8 **)(this + 0x30);
  uVar4 = 0;
  puVar3 = (undefined8 *)puVar1[1];
  puVar6 = puVar1;
  while (puVar5 = puVar3, *(char *)((longlong)puVar5 + 0x19) == '\0') {
    if (*(byte *)(puVar5 + 4) < param_1) {
      puVar3 = (undefined8 *)puVar5[2];
    }
    else {
      puVar3 = (undefined8 *)*puVar5;
      puVar6 = puVar5;
    }
  }
  if ((((*(char *)((longlong)puVar6 + 0x19) == '\0') && (*(byte *)(puVar6 + 4) <= param_1)) &&
      (puVar6 != puVar1)) && (lVar2 = puVar6[5], lVar2 != 0)) {
    *(undefined4 *)(lVar2 + 0x14) = param_2;
    if (((*(longlong *)(lVar2 + 8) != 0) && (*(uint *)(lVar2 + 0x10) != 0)) &&
       (*(void **)(param_4 + 2) != (void *)0x0)) {
      if (*(longlong *)param_4 == -1) {
                    /* WARNING: Subroutine does not return */
        gsl::details::terminate();
      }
      uVar4 = 0;
      if (*param_4 != 0) {
        if (*(uint *)(lVar2 + 0x10) < *param_4) {
          *(undefined4 *)(lVar2 + 0x14) = 0x8007006f;
        }
        else {
          memcpy(*(void **)(lVar2 + 8),*(void **)(param_4 + 2),(ulonglong)*param_4);
          uVar4 = *param_4;
        }
      }
    }
    *(uint *)(lVar2 + 0x10) = uVar4;
    SetEvent(*(HANDLE *)(lVar2 + 0x18));
  }
                    /* WARNING: Could not recover jumptable at 0x0001800229bf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)(this + 8));
  return;
}

