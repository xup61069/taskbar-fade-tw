// --- STANDALONE APP ENTRY (托盤常駐 + 開機自啟) ---
#include <shellapi.h>

#define WM_TRAYICON (WM_APP + 1)
#define ID_TRAY_PAUSE 1001
#define ID_TRAY_RELOAD 1002
#define ID_TRAY_AUTOSTART 1003
#define ID_TRAY_EXIT 1004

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

static void SaUpdateTrayTip() {
    const WCHAR* tip = g_paused ? L"工作列與瀏覽器工具列自動變暗（已暫停）"
                                : L"工作列與瀏覽器工具列自動變暗";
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
        WhTool_ModInit();
        g_workerRunning = true;
        g_paused = false;
    }
    SaUpdateTrayTip();
}

static void SaShowTrayMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING | (g_paused ? MF_UNCHECKED : MF_CHECKED),
                ID_TRAY_PAUSE, g_paused ? L"繼續變暗" : L"暫停變暗");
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
                case ID_TRAY_RELOAD:
                    if (g_workerRunning) {
                        WhTool_ModUninit();
                        SaReloadConfig();
                        WhTool_ModInit();
                        g_workerRunning = true;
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
    for (int i = 1; argv && i < argc; ++i) {
        if (wcscmp(argv[i], L"--no-autostart") == 0) {
            noAutostart = true;
        } else if (wcscmp(argv[i], L"--uninstall-autostart") == 0) {
            uninstallAutostart = true;
        } else if (wcscmp(argv[i], L"--quit") == 0) {
            quitRequested = true;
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
    g_nid.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    lstrcpynW(g_nid.szTip, L"工作列與瀏覽器工具列自動變暗", ARRAYSIZE(g_nid.szTip));
    Shell_NotifyIconW(NIM_ADD, &g_nid);

    WhTool_ModInit();
    g_workerRunning = true;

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
