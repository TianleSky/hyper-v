
/* public: __cdecl wil::details_abi::ThreadLocalStorage<class
   wil::details::ThreadFailureCallbackHolder * __ptr64>::~ThreadLocalStorage<class
   wil::details::ThreadFailureCallbackHolder * __ptr64>(void) __ptr64 */

void __thiscall
wil::details_abi::ThreadLocalStorage<wil::details::ThreadFailureCallbackHolder*___ptr64>::
~ThreadLocalStorage<wil::details::ThreadFailureCallbackHolder*___ptr64>
          (ThreadLocalStorage<wil::details::ThreadFailureCallbackHolder*___ptr64> *this)

{
  ThreadLocalStorage<wil::details::ThreadFailureCallbackHolder*___ptr64> *pTVar1;
  LPVOID pvVar2;
  HANDLE hHeap;
  LPVOID lpMem;
  
  pTVar1 = this + 0x50;
  for (; this != pTVar1; this = this + 8) {
    lpMem = *(LPVOID *)this;
    while (lpMem != (LPVOID)0x0) {
      pvVar2 = *(LPVOID *)((longlong)lpMem + 8);
      hHeap = GetProcessHeap();
      HeapFree(hHeap,0,lpMem);
      lpMem = pvVar2;
    }
    *(undefined8 *)this = 0;
  }
  return;
}

