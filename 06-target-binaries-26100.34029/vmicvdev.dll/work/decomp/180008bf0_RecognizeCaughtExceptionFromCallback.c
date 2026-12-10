
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* long __cdecl wil::details::RecognizeCaughtExceptionFromCallback(unsigned short * __ptr64,unsigned
   __int64) */

long __cdecl wil::details::RecognizeCaughtExceptionFromCallback(ushort *param_1,__uint64 param_2)

{
  long lVar1;
  
  lVar1 = (*g_pfnResultFromCaughtException)();
  if ((lVar1 < 0) && (param_1 == (ushort *)0x0)) {
    return lVar1;
  }
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}

