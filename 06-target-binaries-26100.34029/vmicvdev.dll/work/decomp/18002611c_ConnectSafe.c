
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Function: _guard_dispatch_icall$thunk$10345483385596137414 replaced with injection:
   guard_dispatch_icall */
/* public: bool __cdecl ICParent::ConnectSafe(unsigned int) __ptr64 */

bool __thiscall ICParent::ConnectSafe(ICParent *this,uint param_1)

{
  LPFILETIME lpSystemTimeAsFileTime;
  LPCRITICAL_SECTION lpCriticalSection;
  _FILETIME _Var1;
  longlong lVar2;
  undefined8 *puVar3;
  uchar uVar4;
  bool bVar5;
  bool bVar6;
  DWORD DVar7;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined7 extraout_var_01;
  undefined7 extraout_var_02;
  undefined4 uVar8;
  wchar_t *lpSystemTime;
  uint uVar9;
  ulonglong uVar10;
  wchar_t *pwVar11;
  ulonglong in_R9;
  bool *pbVar12;
  undefined1 auStack_2a8 [32];
  undefined8 local_288;
  undefined8 local_280;
  uint local_278;
  uint local_270;
  uint local_268;
  _FILETIME local_260;
  bool local_258;
  bool local_257 [3];
  uint local_254;
  uint local_250;
  _SYSTEMTIME local_248;
  ushort local_238;
  undefined1 local_236 [254];
  ushort local_138;
  undefined1 local_136 [254];
  ulonglong local_38;
  
  local_38 = __security_cookie ^ (ulonglong)auStack_2a8;
  local_258 = false;
  local_257[0] = false;
  local_138 = 0;
  memset(local_136,0,0xfe);
  uVar10 = 0xfe;
  local_238 = 0;
  lpSystemTime = (wchar_t *)0x0;
  memset(local_236,0,0xfe);
  uVar4 = VmlIsDebugTraceEnabled(0xc100);
  if ((int)CONCAT71(extraout_var,uVar4) != 0) {
    lpSystemTime = L"[ICParent::ConnectSafe] Connecting endpoint\n";
    VmlDebugTrace(0xc100,L"[ICParent::ConnectSafe] Connecting endpoint\n",uVar10,in_R9);
  }
  bVar5 = ICEndpoint::Connect(*(ICEndpoint **)(this + 0x18),(uint)lpSystemTime);
  if (bVar5) {
    lpSystemTimeAsFileTime = (LPFILETIME)(this + 0x50);
    GetSystemTimeAsFileTime(lpSystemTimeAsFileTime);
    local_248.wYear = 0;
    local_248.wMonth = 0;
    local_248.wDayOfWeek = 0;
    local_248.wDay = 0;
    local_248.wHour = 0;
    local_248.wMinute = 0;
    local_248.wSecond = 0;
    local_248.wMilliseconds = 0;
    if (lpSystemTimeAsFileTime != (LPFILETIME)0x0) {
      _Var1 = *lpSystemTimeAsFileTime;
      lpSystemTime = (wchar_t *)&local_248;
      FileTimeToSystemTime(lpSystemTimeAsFileTime,(LPSYSTEMTIME)lpSystemTime);
      uVar4 = VmlIsDebugTraceEnabled(0xc100);
      if ((int)CONCAT71(extraout_var_00,uVar4) != 0) {
        in_R9 = (ulonglong)local_248._0_8_ >> 0x10 & 0xffff;
        uVar10 = local_248._0_8_ & 0xffff;
        local_268 = (uint)local_248.wMilliseconds;
        local_270 = (uint)local_248.wSecond;
        local_278 = (uint)local_248.wMinute;
        lpSystemTime = L"[ICUtilTimeTrace] Time:  %04u/%02u/%02u %02u:%02u:%02u.%0u, 0x%016I64X\n";
        local_280 = CONCAT44(local_280._4_4_,(uint)local_248.wHour);
        local_288 = (ushort *)CONCAT44(local_288._4_4_,(uint)local_248.wDay);
        local_260 = _Var1;
        VmlDebugTrace(0xc100,
                      L"[ICUtilTimeTrace] Time:  %04u/%02u/%02u %02u:%02u:%02u.%0u, 0x%016I64X\n",
                      uVar10,in_R9);
      }
    }
    uVar4 = VmlIsDebugTraceEnabled(0xc100);
    if ((int)CONCAT71(extraout_var_01,uVar4) != 0) {
      lpSystemTime = L"[ICParent::ConnectSafe] Connected\n";
      VmlDebugTrace(0xc100,L"[ICParent::ConnectSafe] Connected\n",uVar10,in_R9);
    }
    do {
      pbVar12 = local_257;
      pwVar11 = (wchar_t *)&local_258;
      bVar6 = ICEndpoint::InitVersionNegotiation
                        (*(ICEndpoint **)(this + 0x18),(uint)lpSystemTime,(bool *)pwVar11,pbVar12);
      bVar5 = local_257[0];
      if (bVar6) {
        if ((local_258 == false) || (local_257[0] == false)) {
          lVar2 = *(longlong *)(this + 0x18);
          lpCriticalSection = (LPCRITICAL_SECTION)(lVar2 + 0xa8);
          EnterCriticalSection(lpCriticalSection);
          uVar9 = *(uint *)(lVar2 + 0x108);
          local_254 = uVar9;
          LeaveCriticalSection(lpCriticalSection);
          lVar2 = *(longlong *)(this + 0x18);
          EnterCriticalSection((LPCRITICAL_SECTION)(lVar2 + 0xa8));
          local_250 = 3;
          LeaveCriticalSection((LPCRITICAL_SECTION)(lVar2 + 0xa8));
          local_278 = local_250 >> 0x10;
          local_280._0_4_ = 3;
          local_288._0_4_ = local_254 >> 0x10;
          StringCchPrintfW(&local_138,0x80,(ushort *)L"Negotiated (%d.%d) - Expected (%d.%d)",
                           (ulonglong)(uVar9 & 0xffff));
          uVar9 = 0;
          local_254 = 0;
          local_250 = 0;
          ICEndpoint::GetNegotiatedMessageVersion
                    (*(ICEndpoint **)(this + 0x18),(_IC_VERSION *)&local_254);
          lVar2 = *(longlong *)(this + 0x18);
          EnterCriticalSection((LPCRITICAL_SECTION)(lVar2 + 0xa8));
          if (*(ushort *)(lVar2 + 0xf8) != 0) {
            uVar9 = *(uint *)(*(longlong *)(lVar2 + 0x100) + -4 +
                             (ulonglong)*(ushort *)(lVar2 + 0xf8) * 4);
            local_250 = uVar9;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)(lVar2 + 0xa8));
          local_278 = local_250 >> 0x10;
          pwVar11 = L"Negotiated (%d.%d) - Expected (%d.%d)";
          pbVar12 = (bool *)(ulonglong)(ushort)local_254;
          local_280 = CONCAT44(local_280._4_4_,uVar9) & 0xffffffff0000ffff;
          local_288 = (ushort *)CONCAT44(local_288._4_4_,local_254 >> 0x10);
          StringCchPrintfW(&local_238,0x80,(ushort *)L"Negotiated (%d.%d) - Expected (%d.%d)");
        }
        if (local_258 != false) {
          if (bVar5 == false) {
            uVar8 = 2;
          }
          else {
            if ((*(longlong *)(this + 0x68) != 0) &&
               (uVar4 = VmlIsDebugTraceEnabled(0xc100), (int)CONCAT71(extraout_var_02,uVar4) != 0))
            {
              VmlDebugTrace(0xc100,
                            L"[ICParent::ConnectSafe] Protocol version is negotiated to the most recent version\n"
                            ,pwVar11,pbVar12);
            }
            uVar8 = 1;
          }
          *(undefined4 *)(this + 0x5c) = uVar8;
          *(undefined2 *)(this + 0x58) = 0x101;
          return true;
        }
        puVar3 = *(undefined8 **)(this + 0x68);
        if (puVar3 != (undefined8 *)0x0) {
          local_288 = &local_238;
          local_280 = 0;
          (**(code **)*puVar3)(puVar3,&MSWVMIC_VERSION_MISMATCH,0,&local_138);
        }
        *(undefined4 *)(this + 0x5c) = 3;
        break;
      }
      DVar7 = GetLastError();
    } while (DVar7 == 0x102);
    ICEndpoint::Disconnect(*(ICEndpoint **)(this + 0x18),false);
  }
  return false;
}

