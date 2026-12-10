
void FUN_fffff80000394810(void)

{
  do {
    vmmcall();
    FUN_fffff800003934f0(0x8000);
    FUN_fffff8000025b2c0();
    FUN_fffff800003935e0();
  } while( true );
}

