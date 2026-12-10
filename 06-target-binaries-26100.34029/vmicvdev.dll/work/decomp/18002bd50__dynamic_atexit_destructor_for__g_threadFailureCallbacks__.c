
void wil::details::_dynamic_atexit_destructor_for__g_threadFailureCallbacks__(void)

{
  details_abi::ThreadLocalStorage<wil::details::ThreadFailureCallbackHolder*___ptr64>::
  ~ThreadLocalStorage<wil::details::ThreadFailureCallbackHolder*___ptr64>(&g_threadFailureCallbacks)
  ;
  return;
}

