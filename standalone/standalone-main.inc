// --- STANDALONE APP ENTRY (托盤常駐 + 開機自啟) ---
#include <shellapi.h>

#define WM_TRAYICON (WM_APP + 1)
#define ID_TRAY_PAUSE 1001
#define ID_TRAY_RELOAD 1002
#define ID_TRAY_AUTOSTART 1003
#define ID_TRAY_EXIT 1004
#define ID_TRAY_SETTINGS 1005
#define ID_SET_SAVE 2001
#define ID_SET_RESET 2002
#define ID_SET_CLOSE 2003

static HWND g_trayHwnd = NULL;
static NOTIFYICONDATAW g_nid = {};
static bool g_workerRunning = false;
static bool g_paused = false;
static const WCHAR* kRunValueName = L"TaskbarFadeTW";
static const WCHAR* kTrayClassName = L"TaskbarFadeTrayWindow";

static bool SaIsAutostartRegistered() {
    HKEY hKey = NULL;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                      0, KEY_QUERY_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    WCHAR value[MAX_PATH * 2] = {};
    DWORD size = sizeof(value);
    LONG result = RegQueryValueExW(hKey, kRunValueName, NULL, NULL, (LPBYTE)value, &size);
    RegCloseKey(hKey);
    if (result != ERROR_SUCCESS) {
        return false;
    }
    std::wstring expected = L"\"" + SaExePath() + L"\"";
    return std::wstring(value) == expected;
}

static bool SaSetAutostart(bool enable) {
    HKEY hKey = NULL;
    if (RegCreateKeyExW(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                        0, NULL, REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, NULL,
                        &hKey, NULL) != ERROR_SUCCESS) {
        return false;
    }
    LONG result;
    if (enable) {
        std::wstring value = L"\"" + SaExePath() + L"\"";
        result = RegSetValueExW(hKey, kRunValueName, 0, REG_SZ,
                                (const BYTE*)value.c_str(),
                                (DWORD)((value.size() + 1) * sizeof(WCHAR)));
    } else {
        result = RegDeleteValueW(hKey, kRunValueName);
    }
    RegCloseKey(hKey);
    return result == ERROR_SUCCESS;
}

static HICON SaLoadAppIcon() {
    HICON hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(1));
    return hIcon ? hIcon : LoadIconW(NULL, IDI_APPLICATION);
}

static void SaUpdateTrayTip() {
    const WCHAR* tip = g_paused ? L"工作列與瀏覽器工具列自動變暗（已暫停）"
                                : L"工作列與瀏覽器工具列自動變暗";
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    lstrcpynW(g_nid.szTip, tip, ARRAYSIZE(g_nid.szTip));
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

static void SaTogglePause() {
    if (g_workerRunning) {
        WhTool_ModUninit();
        g_workerRunning = false;
        g_paused = true;
    } else {
        SaReloadConfig();
        g_workerRunning = WhTool_ModInit() != 0;
        g_paused = !g_workerRunning;
    }
    SaUpdateTrayTip();
}

// --- 設定 UI ---
enum SaSettingKind { SaKindBool, SaKindInt, SaKindCombo, SaKindString };
struct SaSettingDef {
    const WCHAR* key;
    const WCHAR* label;
    int kind;
    const WCHAR* const* options;
    int optionCount;
};
static const WCHAR* const kSaTargetModeOptions[] = {
    L"全部支援", L"僅 Chromium 家族", L"僅 Firefox 家族", L"僅 Edge", L"自訂清單"};
static const WCHAR* const kSaPositionOptions[] = {L"上方", L"左側"};
static const WCHAR* const kSaColorOptions[] = {L"純黑（OLED）", L"深灰", L"深藍灰"};

static const SaSettingDef kSaTaskbarDefs[] = {
    {L"DimTransparency", L"工作列透明度 (%)", SaKindInt, nullptr, 0},
    {L"HoverFadeDelay", L"離開延遲（毫秒）", SaKindInt, nullptr, 0},
    {L"PerMonitorHover", L"逐螢幕喚醒", SaKindBool, nullptr, 0},
    {L"EnableIdleFade", L"啟用閒置隱藏", SaKindBool, nullptr, 0},
    {L"SmartIdle", L"智慧閒置", SaKindBool, nullptr, 0},
    {L"HideDesktopIcons", L"閒置隱藏桌面圖示", SaKindBool, nullptr, 0},
    {L"IdleTimeout", L"閒置逾時（秒）", SaKindInt, nullptr, 0},
    {L"FadeDuration", L"喚醒速度（毫秒）", SaKindInt, nullptr, 0},
    {L"IdleFadeDuration", L"閒置淡出速度（毫秒）", SaKindInt, nullptr, 0},
    {L"TargetFPS", L"動畫流暢度 FPS", SaKindInt, nullptr, 0},
};
static const SaSettingDef kSaBrowserDefs[] = {
    {L"EnableBrowserFade", L"啟用瀏覽器工具列變暗", SaKindBool, nullptr, 0},
    {L"BrowserTargetMode", L"適用瀏覽器", SaKindCombo, kSaTargetModeOptions, 5},
    {L"CustomBrowserProcesses", L"自訂處理序", SaKindString, nullptr, 0},
    {L"BrowserDimDarkness", L"變暗程度 (%)", SaKindInt, nullptr, 0},
    {L"BrowserStripSize", L"範圍大小 px（0=自動）", SaKindInt, nullptr, 0},
    {L"BrowserStripPosition", L"工具列位置", SaKindCombo, kSaPositionOptions, 2},
    {L"BrowserWakeMargin", L"喚醒邊距 px", SaKindInt, nullptr, 0},
    {L"BrowserHoverFadeDelay", L"離開延遲（-1=跟隨）", SaKindInt, nullptr, 0},
    {L"BrowserFadeDuration", L"變暗速度（-1=跟隨）", SaKindInt, nullptr, 0},
    {L"WakeWhenCursorInBrowserWindow", L"游標在視窗內就喚醒", SaKindBool, nullptr, 0},
    {L"OnlyWhenMaximized", L"僅最大化時變暗", SaKindBool, nullptr, 0},
    {L"DimBackgroundBrowsers", L"背景瀏覽器也變暗", SaKindBool, nullptr, 0},
    {L"SuspendWhilePopupOpen", L"彈窗開啟時暫停", SaKindBool, nullptr, 0},
    {L"BrowserIdleToBlack", L"閒置時全黑", SaKindBool, nullptr, 0},
    {L"BrowserFeatherEdge", L"邊緣羽化", SaKindBool, nullptr, 0},
    {L"BrowserOverlayColor", L"覆蓋顏色", SaKindCombo, kSaColorOptions, 3},
};

struct SaCtrl {
    HWND hwnd;
    const SaSettingDef* def;
};
static std::vector<SaCtrl> g_saCtrls;
static HWND g_settingsHwnd = NULL;
static int g_saDpi = 96;
static const WCHAR* kSaSettingsClass = L"TaskbarFadeSettingsWindow";

static int SaScale(int v) {
    return MulDiv(v, g_saDpi, 96);
}

static std::wstring SaIniPath() {
    std::wstring exePath = SaExePath();
    size_t slash = exePath.find_last_of(L"\\/");
    std::wstring dir = slash != std::wstring::npos ? exePath.substr(0, slash + 1) : L"";
    return dir + L"TaskbarFade.ini";
}

static void SaSetCtrlFromInt(SaCtrl& ctrl, int value) {
    switch (ctrl.def->kind) {
        case SaKindBool:
            SendMessageW(ctrl.hwnd, BM_SETCHECK, value ? BST_CHECKED : BST_UNCHECKED, 0);
            break;
        case SaKindCombo: {
            int idx = value;
            if (idx < 0) idx = 0;
            if (idx >= ctrl.def->optionCount) idx = ctrl.def->optionCount - 1;
            SendMessageW(ctrl.hwnd, CB_SETCURSEL, idx, 0);
            break;
        }
        default: {
            WCHAR buf[32] = {};
            swprintf_s(buf, L"%d", value);
            SetWindowTextW(ctrl.hwnd, buf);
            break;
        }
    }
}

static void SaPopulateSettingsCtrls() {
    SaLoadConfig();
    for (auto& ctrl : g_saCtrls) {
        if (ctrl.def->kind == SaKindString) {
            SetWindowTextW(ctrl.hwnd, Wh_GetStringSetting(ctrl.def->key));
        } else {
            SaSetCtrlFromInt(ctrl, Wh_GetIntSetting(ctrl.def->key));
        }
    }
}

static void SaResetSettingsCtrls() {
    for (auto& ctrl : g_saCtrls) {
        if (ctrl.def->kind == SaKindString) {
            SetWindowTextW(ctrl.hwnd, L"msedge.exe");
        } else {
            SaSetCtrlFromInt(ctrl, SaDefault(ctrl.def->key).first);
        }
    }
}

static void SaSaveSettingsFromUI() {
    std::wstring iniPath = SaIniPath();
    for (auto& ctrl : g_saCtrls) {
        WCHAR buf[1024] = {};
        const WCHAR* value = buf;
        WCHAR numBuf[32] = {};
        switch (ctrl.def->kind) {
            case SaKindBool:
                value = (SendMessageW(ctrl.hwnd, BM_GETCHECK, 0, 0) == BST_CHECKED) ? L"1" : L"0";
                break;
            case SaKindCombo: {
                LRESULT idx = SendMessageW(ctrl.hwnd, CB_GETCURSEL, 0, 0);
                if (idx < 0) idx = 0;
                swprintf_s(numBuf, L"%d", (int)idx);
                value = numBuf;
                break;
            }
            case SaKindString:
                GetWindowTextW(ctrl.hwnd, buf, ARRAYSIZE(buf));
                value = buf;
                break;
            default:
                GetWindowTextW(ctrl.hwnd, buf, ARRAYSIZE(buf));
                swprintf_s(numBuf, L"%d", _wtoi(buf));
                value = numBuf;
                break;
        }
        WritePrivateProfileStringW(L"TaskbarFade", ctrl.def->key, value, iniPath.c_str());
    }

    SaReloadConfig();
    if (g_workerRunning) {
        WhTool_ModUninit();
        g_workerRunning = WhTool_ModInit() != 0;
        g_paused = !g_workerRunning;
    }

    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_INFO;
    lstrcpynW(g_nid.szInfoTitle, L"設定已套用", ARRAYSIZE(g_nid.szInfoTitle));
    lstrcpynW(g_nid.szInfo, L"TaskbarFade 已使用新設定運作中。", ARRAYSIZE(g_nid.szInfo));
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
    SaUpdateTrayTip();
}

static HWND SaCreateCtrl(HWND parent, const WCHAR* cls, const WCHAR* text, DWORD style,
                         int x, int y, int width, int height, HMENU id) {
    HWND h = CreateWindowExW(0, cls, text, style, SaScale(x), SaScale(y), SaScale(width),
                             SaScale(height), parent, id, GetModuleHandleW(NULL), NULL);
    SendMessageW(h, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return h;
}

static LRESULT CALLBACK SaSettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            struct GroupInfo {
                const WCHAR* title;
                int x;
                const SaSettingDef* defs;
                int count;
            };
            const GroupInfo groups[] = {
                {L"工作列設定", 20, kSaTaskbarDefs, (int)ARRAYSIZE(kSaTaskbarDefs)},
                {L"瀏覽器設定", 420, kSaBrowserDefs, (int)ARRAYSIZE(kSaBrowserDefs)},
            };
            for (const auto& group : groups) {
                SaCreateCtrl(hwnd, L"BUTTON", group.title,
                             WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
                             group.x, 14, 386, 602, (HMENU)NULL);
                for (int i = 0; i < group.count; ++i) {
                    const SaSettingDef& def = group.defs[i];
                    int y = 48 + i * 32;
                    HWND ctrl = NULL;
                    if (def.kind == SaKindBool) {
                        ctrl = SaCreateCtrl(hwnd, L"BUTTON", def.label,
                                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
                                            group.x + 16, y, 350, 24, (HMENU)NULL);
                    } else {
                        SaCreateCtrl(hwnd, L"STATIC", def.label,
                                     WS_CHILD | WS_VISIBLE | SS_LEFT,
                                     group.x + 16, y + 3, 176, 20, (HMENU)NULL);
                        if (def.kind == SaKindCombo) {
                            ctrl = SaCreateCtrl(hwnd, L"COMBOBOX", L"",
                                                WS_CHILD | WS_VISIBLE | WS_TABSTOP |
                                                    CBS_DROPDOWNLIST | WS_VSCROLL,
                                                group.x + 196, y, 172, 130, (HMENU)NULL);
                            for (int o = 0; o < def.optionCount; ++o) {
                                SendMessageW(ctrl, CB_ADDSTRING, 0, (LPARAM)def.options[o]);
                            }
                        } else {
                            ctrl = SaCreateCtrl(hwnd, L"EDIT", L"",
                                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER |
                                                    ES_AUTOHSCROLL,
                                                group.x + 196, y, 172, 24, (HMENU)NULL);
                        }
                    }
                    if (ctrl) {
                        g_saCtrls.push_back({ctrl, &def});
                    }
                }
            }
            SaCreateCtrl(hwnd, L"BUTTON", L"還原預設值",
                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                         446, 632, 110, 30, (HMENU)(INT_PTR)ID_SET_RESET);
            SaCreateCtrl(hwnd, L"BUTTON", L"套用設定",
                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                         566, 632, 110, 30, (HMENU)(INT_PTR)ID_SET_SAVE);
            SaCreateCtrl(hwnd, L"BUTTON", L"關閉",
                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                         686, 632, 110, 30, (HMENU)(INT_PTR)ID_SET_CLOSE);
            SaPopulateSettingsCtrls();
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_SET_SAVE) {
                SaSaveSettingsFromUI();
            } else if (LOWORD(wParam) == ID_SET_RESET) {
                SaResetSettingsCtrls();
            } else if (LOWORD(wParam) == ID_SET_CLOSE) {
                DestroyWindow(hwnd);
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_saCtrls.clear();
            g_settingsHwnd = NULL;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void SaOpenSettings() {
    if (g_settingsHwnd && IsWindow(g_settingsHwnd)) {
        if (IsIconic(g_settingsHwnd)) {
            ShowWindow(g_settingsHwnd, SW_RESTORE);
        }
        SetForegroundWindow(g_settingsHwnd);
        return;
    }

    using GetDpiForSystem_t = UINT(WINAPI*)();
    static const GetDpiForSystem_t getDpiForSystem = []() -> GetDpiForSystem_t {
        HMODULE m = GetModuleHandleW(L"user32.dll");
        return m ? reinterpret_cast<GetDpiForSystem_t>(GetProcAddress(m, "GetDpiForSystem"))
                 : nullptr;
    }();
    g_saDpi = getDpiForSystem ? (int)getDpiForSystem() : 96;
    if (g_saDpi <= 0) {
        g_saDpi = 96;
    }

    static const bool registered = []() {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = SaSettingsWndProc;
        wc.hInstance = GetModuleHandleW(NULL);
        wc.lpszClassName = kSaSettingsClass;
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        return RegisterClassExW(&wc) != 0;
    }();
    if (!registered) {
        return;
    }

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    RECT rc = {0, 0, SaScale(820), SaScale(682)};
    AdjustWindowRect(&rc, style, FALSE);
    int winW = rc.right - rc.left;
    int winH = rc.bottom - rc.top;

    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int x = work.left + ((work.right - work.left) - winW) / 2;
    int y = work.top + ((work.bottom - work.top) - winH) / 2;
    if (x < work.left) x = work.left;
    if (y < work.top) y = work.top;

    g_settingsHwnd = CreateWindowExW(WS_EX_DLGMODALFRAME, kSaSettingsClass,
                                     L"TaskbarFade 設定", style, x, y, winW, winH,
                                     NULL, NULL, GetModuleHandleW(NULL), NULL);
    if (!g_settingsHwnd) {
        return;
    }
    HICON hIcon = SaLoadAppIcon();
    SendMessageW(g_settingsHwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
    SendMessageW(g_settingsHwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
    ShowWindow(g_settingsHwnd, SW_SHOW);
    UpdateWindow(g_settingsHwnd);
}

static void SaShowTrayMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING | (g_paused ? MF_UNCHECKED : MF_CHECKED),
                ID_TRAY_PAUSE, g_paused ? L"繼續變暗" : L"暫停變暗");
    AppendMenuW(menu, MF_STRING, ID_TRAY_SETTINGS, L"設定...");
    AppendMenuW(menu, MF_STRING, ID_TRAY_RELOAD, L"重新載入設定（TaskbarFade.ini）");
    AppendMenuW(menu, MF_STRING | (SaIsAutostartRegistered() ? MF_CHECKED : MF_UNCHECKED),
                ID_TRAY_AUTOSTART, L"開機自動啟動");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, ID_TRAY_EXIT, L"結束");

    POINT pt = {};
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
}

static UINT SaQuitMessage() {
    static const UINT msg = RegisterWindowMessageW(L"TaskbarFadeTW_Quit");
    return msg;
}

static LRESULT CALLBACK SaTrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == SaQuitMessage()) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
        return 0;
    }
    switch (msg) {
        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP) {
                SaShowTrayMenu(hwnd);
            } else if (lParam == WM_LBUTTONDBLCLK) {
                SaTogglePause();
            }
            return 0;
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_TRAY_PAUSE:
                    SaTogglePause();
                    return 0;
                case ID_TRAY_SETTINGS:
                    SaOpenSettings();
                    return 0;
                case ID_TRAY_RELOAD:
                    if (g_workerRunning) {
                        WhTool_ModUninit();
                        SaReloadConfig();
                        g_workerRunning = WhTool_ModInit() != 0;
                        g_paused = !g_workerRunning;
                        SaUpdateTrayTip();
                    } else {
                        SaReloadConfig();
                    }
                    return 0;
                case ID_TRAY_AUTOSTART:
                    SaSetAutostart(!SaIsAutostartRegistered());
                    return 0;
                case ID_TRAY_EXIT:
                    PostMessageW(hwnd, WM_CLOSE, 0, 0);
                    return 0;
            }
            break;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    // DPI 設定（Per-Monitor V2）：座標必須與其他程式一致，覆蓋層才會對齊。
    {
        using SetDpi_t = BOOL(WINAPI*)(HANDLE);
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (user32) {
            auto fn = reinterpret_cast<SetDpi_t>(GetProcAddress(user32, "SetProcessDpiAwarenessContext"));
            if (fn) {
                fn((HANDLE)(LONG_PTR)-4); // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
            }
        }
    }

    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    bool noAutostart = false;
    bool uninstallAutostart = false;
    bool showHelp = false;
    bool quitRequested = false;
    bool openSettings = false;
    for (int i = 1; argv && i < argc; ++i) {
        if (wcscmp(argv[i], L"--no-autostart") == 0) {
            noAutostart = true;
        } else if (wcscmp(argv[i], L"--uninstall-autostart") == 0) {
            uninstallAutostart = true;
        } else if (wcscmp(argv[i], L"--quit") == 0) {
            quitRequested = true;
        } else if (wcscmp(argv[i], L"--settings") == 0) {
            openSettings = true;
        } else if (wcscmp(argv[i], L"--help") == 0 || wcscmp(argv[i], L"-h") == 0) {
            showHelp = true;
        }
    }
    if (argv) {
        LocalFree(argv);
    }

    if (showHelp) {
        MessageBoxW(NULL,
                    L"工作列與瀏覽器工具列自動變暗（單檔自啟版）\n\n"
                    L"直接執行：啟動常駐程式並註冊開機自動啟動（托盤圖示可暫停/結束）\n"
                    L"--no-autostart        本次不註冊開機自動啟動\n"
                    L"--uninstall-autostart 取消開機自動啟動後結束\n"
                    L"--quit                結束正在常駐的實例（優雅還原畫面）\n"
                    L"--settings            啟動後直接開啟設定視窗\n"
                    L"--help                顯示本說明\n\n"
                    L"設定：把 TaskbarFade.ini 放在 exe 同目錄（範例見專案 standalone 目錄），"
                    L"或在托盤選單點「重新載入設定」。沒有 ini 時使用內建預設值。",
                    L"TaskbarFade 說明", MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    if (quitRequested) {
        // 通知正在常駐的實例優雅結束（同步還原工作列/覆蓋層）：
        // 命名事件為主（message-only 視窗不一定收得到廣播），註冊訊息為輔
        HANDLE hQuitEvent = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\TaskbarFadeTW_QuitEvent");
        if (hQuitEvent) {
            SetEvent(hQuitEvent);
            CloseHandle(hQuitEvent);
        }
        PostMessageW(HWND_BROADCAST, SaQuitMessage(), 0, 0);
        return 0;
    }

    if (uninstallAutostart) {
        SaSetAutostart(false);
        MessageBoxW(NULL, L"已取消開機自動啟動。", L"TaskbarFade", MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    // 單例鎖：已在執行就不重複啟動（開機自啟與手動執行並存也安全）
    HANDLE hMutex = CreateMutexW(NULL, FALSE, L"Local\\TaskbarFadeTW_SingleInstance");
    if (hMutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        return 0;
    }

    SaLoadConfig();

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = SaTrayWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kTrayClassName;
    RegisterClassExW(&wc);
    g_trayHwnd = CreateWindowExW(0, kTrayClassName, L"TaskbarFadeTW", 0, 0, 0, 0, 0,
                                 HWND_MESSAGE, NULL, hInstance, NULL);
    if (!g_trayHwnd) {
        return 1;
    }

    if (!noAutostart) {
        SaSetAutostart(true);
    }

    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_trayHwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = SaLoadAppIcon();
    lstrcpynW(g_nid.szTip, L"工作列與瀏覽器工具列自動變暗", ARRAYSIZE(g_nid.szTip));
    Shell_NotifyIconW(NIM_ADD, &g_nid);

    if (!WhTool_ModInit()) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        DestroyWindow(g_trayHwnd);
        if (hMutex) {
            CloseHandle(hMutex);
        }
        MessageBoxW(NULL, L"無法初始化背景工作執行緒。", L"TaskbarFade", MB_OK | MB_ICONERROR);
        return 1;
    }
    g_workerRunning = true;

    if (openSettings) {
        SaOpenSettings();
    }

    // 主迴圈同時等命名事件（--quit）與視窗訊息（托盤）
    HANDLE hQuitEvent = CreateEventW(NULL, TRUE, FALSE, L"Local\\TaskbarFadeTW_QuitEvent");
    bool quitLoop = false;
    while (!quitLoop) {
        DWORD waitResult = MsgWaitForMultipleObjects(1, &hQuitEvent, FALSE, INFINITE, QS_ALLINPUT);
        if (waitResult == WAIT_OBJECT_0) {
            break; // --quit
        }
        if (waitResult == WAIT_OBJECT_0 + 1) {
            MSG msg;
            while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    quitLoop = true;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else {
            break; // WAIT_FAILED 或其他
        }
    }
    if (hQuitEvent) {
        CloseHandle(hQuitEvent);
    }

    Shell_NotifyIconW(NIM_DELETE, &g_nid);
    if (g_workerRunning) {
        WhTool_ModUninit();
        g_workerRunning = false;
    }
    if (hMutex) {
        CloseHandle(hMutex);
    }
    return 0;
}
