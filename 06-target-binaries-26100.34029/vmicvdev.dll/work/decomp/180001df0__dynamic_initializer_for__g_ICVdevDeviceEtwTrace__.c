
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _dynamic_initializer_for__g_ICVdevDeviceEtwTrace__(void)

{
  longlong lVar1;
  ulonglong uVar2;
  longlong lVar3;
  longlong lVar4;
  ushort uVar5;
  
  lVar3 = 0;
  _g_ICVdevDeviceEtwTrace = 0x4c5638732b74a015;
  uRam0000000180040cf8 = 0x87278bc580ea2899;
  lVar4 = 0x20;
  do {
    uVar5 = 0;
    do {
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      lVar1 = lVar3 + uVar2 * 4;
      *(undefined **)(&DAT_180040e40 + lVar1 * 8) = &MSVML_HEARTBEAT_INFO;
      *(undefined **)(&DAT_180040e38 + lVar1 * 8) = &MSVML_HEARTBEAT_WARNING;
      *(undefined **)(&DAT_180040e30 + lVar1 * 8) = &MSVML_HEARTBEAT_ERROR;
      *(undefined **)(&DAT_180040e28 + lVar1 * 8) = &MSVML_HEARTBEAT_CRITICAL;
    } while (uVar5 < 0x20);
    lVar3 = lVar3 + 0x80;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  _DAT_180048e40 = 0;
  _DAT_180048e38 = 0;
  _DAT_180048e30 = 0;
  _DAT_180048e28 = 0;
  atexit(_dynamic_atexit_destructor_for__g_ICVdevDeviceEtwTrace__);
  return;
}

