////////// NotifyCallback  full-scope: VmbComExceptionHandlerAdapter @ 14022b8c0 //////////

/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: static void __cdecl VmbComExceptionHandlerAdapter::NotifyCallback(void * __ptr64,struct
   _VID_MSG_DATA_EXCEPTION * __ptr64,unsigned int,int * __ptr64) */

void __cdecl
VmbComExceptionHandlerAdapter::NotifyCallback
          (void *param_1,_VID_MSG_DATA_EXCEPTION *param_2,uint param_3,int *param_4)

{
  (**(code **)(**(longlong **)((longlong)param_1 + 0x38) + 0x20))();
  return;
}

