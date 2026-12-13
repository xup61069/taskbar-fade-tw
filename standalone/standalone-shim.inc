// --- STANDALONE CONFIG SHIM ---
// 讓 Windhawk 模組邏輯直接沿用：設定值來自內建預設值，並可被同目錄的
// TaskbarFade.ini（[TaskbarFade] 區段，鍵名與 Windhawk 設定相同）覆寫。
// 沒有 ini 檔時直接使用預設值，exe 本身即是單檔版。
struct StandaloneConfig {
    std::unordered_map<std::wstring, int> ints;
    std::wstring customProcesses;
    bool loaded = false;
};
static StandaloneConfig g_saConfig;

static std::wstring SaExePath() {
    WCHAR path[MAX_PATH] = {};
    GetModuleFileNameW(NULL, path, ARRAYSIZE(path));
    return path;
}

static std::pair<int, int> SaDefault(const WCHAR* key) {
    struct Entry { const WCHAR* key; int value; };
    static const Entry kDefaults[] = {
        {L"DimTransparency", 50},     {L"HoverFadeDelay", 0},
        {L"PerMonitorHover", 0},      {L"EnableIdleFade", 1},
        {L"SmartIdle", 0},            {L"HideDesktopIcons", 0},
        {L"IdleTimeout", 15},         {L"FadeDuration", 250},
        {L"IdleFadeDuration", 2000},  {L"TargetFPS", 60},
        {L"EnableBrowserFade", 1},    {L"BrowserTargetMode", 0},
        {L"BrowserDimDarkness", 50},  {L"BrowserStripSize", 0},
        {L"BrowserStripPosition", 0}, {L"BrowserWakeMargin", 16},
        {L"BrowserHoverFadeDelay", -1}, {L"BrowserFadeDuration", -1},
        {L"WakeWhenCursorInBrowserWindow", 0},
        {L"OnlyWhenMaximized", 0},    {L"DimBackgroundBrowsers", 0},
        {L"SuspendWhilePopupOpen", 1}, {L"BrowserIdleToBlack", 1},
        {L"BrowserFeatherEdge", 1},   {L"BrowserOverlayColor", 0},
    };
    for (const auto& e : kDefaults) {
        if (wcscmp(key, e.key) == 0) {
            return {e.value, 1};
        }
    }
    return {0, 0};
}

static void SaLoadConfig() {
    if (g_saConfig.loaded) {
        return;
    }
    g_saConfig.loaded = true;
    g_saConfig.ints.clear();

    std::wstring exePath = SaExePath();
    size_t slash = exePath.find_last_of(L"\\/");
    std::wstring iniPath = slash != std::wstring::npos ? exePath.substr(0, slash + 1) : L"";
    iniPath += L"TaskbarFade.ini";

    static const WCHAR* kIntKeys[] = {
        L"DimTransparency", L"HoverFadeDelay", L"PerMonitorHover",
        L"EnableIdleFade", L"SmartIdle", L"HideDesktopIcons", L"IdleTimeout",
        L"FadeDuration", L"IdleFadeDuration", L"TargetFPS",
        L"EnableBrowserFade", L"BrowserTargetMode", L"BrowserDimDarkness",
        L"BrowserStripSize", L"BrowserStripPosition", L"BrowserWakeMargin",
        L"BrowserHoverFadeDelay", L"BrowserFadeDuration",
        L"WakeWhenCursorInBrowserWindow", L"OnlyWhenMaximized",
        L"DimBackgroundBrowsers", L"SuspendWhilePopupOpen",
        L"BrowserIdleToBlack", L"BrowserFeatherEdge", L"BrowserOverlayColor",
    };
    for (const WCHAR* key : kIntKeys) {
        int def = SaDefault(key).first;
        int value = GetPrivateProfileIntW(L"TaskbarFade", key, def, iniPath.c_str());
        g_saConfig.ints[key] = value;
    }

    WCHAR buf[1024] = {};
    GetPrivateProfileStringW(L"TaskbarFade", L"CustomBrowserProcesses", L"msedge.exe",
                             buf, ARRAYSIZE(buf), iniPath.c_str());
    g_saConfig.customProcesses = buf;
}

static void SaReloadConfig() {
    g_saConfig.loaded = false;
    SaLoadConfig();
}

inline int Wh_GetIntSetting(PCWSTR valueName, ...) {
    SaLoadConfig();
    auto it = g_saConfig.ints.find(valueName);
    return it != g_saConfig.ints.end() ? it->second : SaDefault(valueName).first;
}

inline PCWSTR Wh_GetStringSetting(PCWSTR valueName, ...) {
    SaLoadConfig();
    if (wcscmp(valueName, L"CustomBrowserProcesses") == 0) {
        return g_saConfig.customProcesses.c_str();
    }
    static const WCHAR* kEmpty = L"";
    return kEmpty;
}

inline void Wh_FreeStringSetting(PCWSTR) {}
