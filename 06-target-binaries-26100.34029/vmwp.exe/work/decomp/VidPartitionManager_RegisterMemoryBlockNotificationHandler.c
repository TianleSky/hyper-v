////////// RegisterMemoryBlockNotificationHandler  full-scope: VidPartitionManager @ 140048b30 //////////

/* public: virtual long __cdecl VidPartitionManager::RegisterMemoryBlockNotificationHandler(void *
   __ptr64,int,void * __ptr64,struct IVndCallback & __ptr64,void * __ptr64 & __ptr64) __ptr64 */

long __thiscall
VidPartitionManager::RegisterMemoryBlockNotificationHandler
          (VidPartitionManager *this,void *param_1,int param_2,void *param_3,IVndCallback *param_4,
          void **param_5)

{
  long lVar1;
  
  lVar1 = VidNotificationDispatcher::RegisterMemoryBlockNotificationHandler
                    (*(VidNotificationDispatcher **)(this + 0x40),param_1,param_2,param_3,param_4,
                     param_5);
  return lVar1;
}

