////////// FindMmioHandler  full-scope: VidNotificationDispatcher @ 14020e158 //////////

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: struct VND_HANDLER_CONTEXT * __ptr64 __cdecl
   VidNotificationDispatcher::FindMmioHandler(unsigned __int64) __ptr64 */

VND_HANDLER_CONTEXT * __thiscall
VidNotificationDispatcher::FindMmioHandler(VidNotificationDispatcher *this,__uint64 param_1)

{
  VidNotificationDispatcher *pVVar1;
  longlong *plVar2;
  VmSharableObject *this_00;
  int iVar3;
  longlong lVar4;
  void *unaff_retaddr;
  undefined1 auStack_78 [32];
  VidNotificationDispatcher *local_58;
  undefined1 local_50 [8];
  __uint64 local_48 [3];
  longlong *local_30;
  ulonglong local_28;
  
  local_28 = __security_cookie ^ (ulonglong)auStack_78;
  pVVar1 = this + 0x1790;
  iVar3 = RrwLockAcquireShared(pVVar1,0xffffffff);
  if (iVar3 == 0) {
                    /* WARNING: Subroutine does not return */
    wil::details::in1diag3::Throw_Win32
              (unaff_retaddr,0x249,"onecore\\vm\\common\\vml\\VmReaderWriterLock.h",0x102);
  }
  local_58 = pVVar1;
  lVar4 = std::
          _Tree<std::_Tmap_traits<unsigned___int64,HyperVStorageObject*___ptr64,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,HyperVStorageObject*___ptr64>_>,0>_>
          ::_Find_lower_bound<unsigned___int64>
                    ((_Tree<std::_Tmap_traits<unsigned___int64,HyperVStorageObject*___ptr64,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,HyperVStorageObject*___ptr64>_>,0>_>
                      *)(this + 0x50),local_48);
  local_30 = *(longlong **)(lVar4 + 0x10);
  plVar2 = *(longlong **)(this + 0x50);
  if (local_30 != (longlong *)*plVar2) {
    std::
    _Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<PageRange_const_,MemoryNotification>_>_>_>
    ::operator--((_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<PageRange_const_,MemoryNotification>_>_>_>
                  *)&local_30,(int)local_50);
  }
  while( true ) {
    if ((local_30 == plVar2) || (param_1 < (ulonglong)local_30[4])) {
      RrwLockRelease(pVVar1);
      return (VND_HANDLER_CONTEXT *)0x0;
    }
    this_00 = (VmSharableObject *)local_30[5];
    if ((param_1 <= (*(ulonglong *)(this_00 + 0xb0) - 1) + *(longlong *)(this_00 + 0xb8)) &&
       (*(ulonglong *)(this_00 + 0xb0) <= param_1)) break;
    std::
    _Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,HyperVStoragePerformanceData>_>_>,std::_Iterator_base0>
    ::operator++((_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<std::basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>_const_,HyperVStoragePerformanceData>_>_>,std::_Iterator_base0>
                  *)&local_30);
  }
  Vml::VmSharableObject::IncrementUserCount(this_00);
  RrwLockRelease(pVVar1);
  return (VND_HANDLER_CONTEXT *)this_00;
}

