
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_fffff80000394840(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  void *pvVar2;
  longlong lVar3;
  undefined8 uVar4;
  undefined8 in_R10;
  undefined8 in_R11;
  undefined4 uStack_14;
  
  pvVar2 = ExceptionList;
  uVar4 = param_4;
  do {
    *(byte *)(DAT_ff00000448 + 0x35) = *(byte *)(DAT_ff00000448 + 0x35) & 0xfd;
    uVar1 = *(undefined8 *)(param_1 + 0x118);
    clgi();
    vmload(uVar1);
    vmrun(uVar1);
    vmsave(uVar1);
    lVar3 = *(longlong *)((longlong)pvVar2 + 0x2e940);
    *(undefined8 *)(lVar3 + 0x48) = param_2;
    *(undefined8 *)(lVar3 + 0x50) = param_3;
    *(undefined8 *)(lVar3 + 0x58) = param_4;
    *(undefined8 *)(lVar3 + 0x60) = uVar4;
    *(undefined8 *)(lVar3 + 0x68) = in_R10;
    *(undefined8 *)(lVar3 + 0x70) = in_R11;
    TaskRegister(0x30);
    uStack_14 = (undefined4)((ulonglong)pvVar2 >> 0x20);
    wrmsr(0xc0000101,pvVar2);
    lVar3 = *(longlong *)(param_1 + 0x110);
    *(undefined1 *)(lVar3 + 0x5c) = 0;
    stgi();
    if (*(longlong *)(lVar3 + 0x70) != 0x60) {
      lVar3 = FUN_fffff80000336050(0xc0000101,uStack_14);
      if (lVar3 != 0x79) {
        return;
      }
    }
    param_2 = *(undefined8 *)(_DAT_ff0002e940 + 0x48);
    param_3 = *(undefined8 *)(_DAT_ff0002e940 + 0x50);
    param_4 = *(undefined8 *)(_DAT_ff0002e940 + 0x58);
    uVar4 = *(undefined8 *)(_DAT_ff0002e940 + 0x60);
    in_R10 = *(undefined8 *)(_DAT_ff0002e940 + 0x68);
    in_R11 = *(undefined8 *)(_DAT_ff0002e940 + 0x70);
  } while( true );
}

