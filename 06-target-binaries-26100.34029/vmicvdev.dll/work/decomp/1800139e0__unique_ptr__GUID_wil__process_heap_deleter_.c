
/* public: __cdecl wistd::unique_ptr<struct _GUID,struct
   wil::process_heap_deleter>::~unique_ptr<struct _GUID,struct wil::process_heap_deleter>(void)
   __ptr64 */

void __thiscall
wistd::unique_ptr<_GUID,wil::process_heap_deleter>::~unique_ptr<_GUID,wil::process_heap_deleter>
          (unique_ptr<_GUID,wil::process_heap_deleter> *this)

{
  LPVOID lpMem;
  HANDLE hHeap;
  
  lpMem = *(LPVOID *)this;
  *(undefined8 *)this = 0;
  if (lpMem != (LPVOID)0x0) {
    hHeap = GetProcessHeap();
    HeapFree(hHeap,0,lpMem);
  }
  return;
}

