
/* public: bool __cdecl ICEndpoint::GetNegotiatedMessageVersion(struct _IC_VERSION & __ptr64)
   __ptr64 */

bool __thiscall ICEndpoint::GetNegotiatedMessageVersion(ICEndpoint *this,_IC_VERSION *param_1)

{
  EnterCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
  *(undefined4 *)param_1 = *(undefined4 *)(this + 0x10c);
  LeaveCriticalSection((LPCRITICAL_SECTION)(this + 0xa8));
  return true;
}

