// ==WindhawkMod==
// @id              taskbar-fade-fork
// @name            工作列與瀏覽器工具列自動變暗 - Fork
// @description     電腦閒置時自動變暗工作列，以及瀏覽器（Edge、Chrome、Firefox 等）上方的標籤列與網址列，減少畫面干擾並預防 OLED 螢幕燒屏。
// @version         3.0.0
// @author          Lukvbp
// @github          https://github.com/lukvbp
// @include         windhawk.exe
// @compilerOptions -O3 -DNDEBUG -luser32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# 工作列與瀏覽器工具列自動變暗

電腦閒置時自動變暗工作列，並可同時變暗瀏覽器上方的標籤列、網址列與工具列圖示，減少視覺干擾、預防 OLED 螢幕燒屏。

## 功能特色
* **閒置變暗：** 滑鼠離開後，工作列淡化到設定的透明程度。
* **閒置隱藏：** 可設定閒置逾時後完全隱藏（淡出），也可讓桌面圖示一起消失，畫面更乾淨。
* **立即喚醒：** 滑鼠移到工作列、瀏覽器工具列，或接近螢幕邊緣時，立刻恢復亮度。
* **變暗延遲：** 滑鼠離開後可等待一段時間才變暗，避免短暫離開誤觸。
* **逐螢幕喚醒：** 可選擇只喚醒滑鼠停留的那一台螢幕的工作列。
* **智慧閒置：** 只在桌面沒有開啟視窗時才完全隱藏，有視窗時保持變暗。
* **瀏覽器工具列變暗：** 標籤列、網址列、擴充功能圖示所在的工具列，在前景瀏覽器視窗中可用一層可穿透點擊的覆蓋層變暗，滑鼠移回工具列立即喚醒，點擊永遠不會被擋。
* **支援多種瀏覽器：** Chromium 家族（Microsoft Edge、Google Chrome、Brave、Opera、Vivaldi、Arc、Thorium 等）與 Firefox 家族（Firefox、Zen Browser、LibreWolf、Waterfox、Floorp 等），也可只套用 Edge，或自訂處理序清單套用到任何瀏覽器。
* **左側直式工具列：** 垂直分頁或側邊欄在左側時，可改為變暗左側直條。
* **彈窗保護：** 瀏覽器選單、擴充功能彈窗等子視窗在前景時自動暫停變暗。
* **鍵盤喚醒：** 按 Ctrl+L 或 Alt+D（瀏覽器定位網址列的快捷鍵）時，工具列保持清楚 15 秒，方便輸入。
* **背景瀏覽器也可變暗：** 第二台螢幕上可見的瀏覽器視窗也能變暗，被前景視窗遮住的部分不會誤蓋。
* **邊緣羽化與顏色：** 工具列內側邊緣可羽化漸變，覆蓋顏色可選純黑、深灰或深藍灰。
* **事件驅動核心：** 視窗列舉、程序查詢、DPI 與 cloaked 檢查只在 WinEvent 或低速維護時執行；靜止及動畫期間不重查。Raw Input 與位置事件會合併更新，覆蓋層只在尺寸、樣式或 alpha 實際改變時寫入像素。不注入瀏覽器處理序、不攔截任何訊息。

## 設定說明
* **預設透明度：** 工作列變暗時的透明程度（0%=完全不透明，100%=完全看不見）。
* **滑鼠離開延遲：** 滑鼠離開工作列後，過幾毫秒才開始變暗。
* **逐螢幕喚醒：** 勾選後只喚醒滑鼠停留的那一台螢幕的工作列。
* **啟用閒置隱藏：** 勾選後，離開一段時間工作列會完全消失。
* **智慧閒置：** 勾選後，只要有視窗（例如瀏覽器）開啟或在前景，工作列就不會完全隱藏，只會變暗。
* **閒置時隱藏桌面圖示：** 工作列完全隱藏時，桌面圖示一起消失。
* **閒置逾時：** 閒置幾秒後進入完全隱藏（若已啟用）。
* **喚醒／變暗速度、閒置淡出速度、動畫流暢度（FPS）：** 各種淡入淡出動畫的時間與流暢程度。
* **啟用瀏覽器工具列變暗：** 是否同時變暗瀏覽器的標籤列與網址列。
* **適用瀏覽器：** 0=全部支援的瀏覽器；1=僅 Chromium 家族；2=僅 Firefox 家族；3=僅 Edge；4=自訂處理序清單。
* **自訂瀏覽器處理序：** 模式 4 時要套用的處理序檔名，以逗號或分號分隔，例如 `msedge.exe;chrome.exe`，不分大小寫，不需完整路徑。
* **瀏覽器變暗程度：** 工具列變暗的程度（0%=不變，100%=全黑）；閒置隱藏時可淡出到全黑。
* **工具列範圍大小：** 工具列的高度（上方模式）或寬度（左側模式），單位為 96 DPI 的像素，會依螢幕 DPI 縮放；設為 0 表示依瀏覽器家族自動判斷（Chromium 上方 88、Firefox 上方 82、左側 56）。若有顯示收藏列請調大約 28，垂直分頁展開時請依實際寬度調整。
* **工具列位置：** 0=上方（水平標籤列與網址列）；1=左側（垂直分頁或側邊欄）。
* **喚醒邊距：** 滑鼠還沒碰到工具列、只要接近到這個距離（像素）就先喚醒，避免瞄準網址列時閃爍。
* **瀏覽器離開延遲、瀏覽器喚醒／變暗速度：** 瀏覽器專用設定；設為 -1 表示跟隨全域設定。
* **游標在瀏覽器視窗內就喚醒：** 勾選後，滑鼠在瀏覽器視窗任意位置都不變暗，只有離開瀏覽器視窗才變暗。
* **僅最大化時變暗：** 勾選後只有最大化的瀏覽器視窗才會變暗。
* **背景瀏覽器也變暗：** 背景但可見的瀏覽器視窗（例如另一台螢幕）也套用變暗。
* **選單／彈窗開啟時暫停：** 瀏覽器跳出選單或擴充功能彈窗時不變暗。
* **閒置時瀏覽器工具列全黑：** 閒置隱藏時工具列是否跟著淡出到全黑（關閉時只維持一般變暗程度）。
* **工具列邊緣羽化：** 工具列內側邊緣以漸層淡出，看起來更自然。
* **覆蓋顏色：** 變暗覆蓋層的顏色，0=純黑（最適合 OLED）、1=深灰、2=深藍灰。

## 注意事項
* PWA 或安裝式應用程式視窗沒有標籤列，工具列只有一列高，請把「工具列範圍大小」調小到約 48。
* 只有前景的瀏覽器視窗會立刻反應；「背景瀏覽器也變暗」開啟後，第二台螢幕等可見視窗也會套用，但被其他視窗完全遮住的視窗不會顯示覆蓋層。
* 全螢幕（F11）、最小化、或在其他虛擬桌面的視窗都不會套用。

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DimTransparency: 50
  $name: 工作列預設透明度 (%)
  $description: 工作列變暗時有多透明。（0=完全不透明，100=完全看不見）
- HoverFadeDelay: 0
  $name: 滑鼠離開後變暗延遲（毫秒）
  $description: 滑鼠離開工作列後，要等待多久才開始變暗。
- PerMonitorHover: false
  $name: 逐螢幕喚醒工作列
  $description: 勾選後，滑鼠停在哪一台螢幕的工作列就只喚醒那一列，其他螢幕維持變暗。
- EnableIdleFade: true
  $name: 啟用閒置隱藏
  $description: 勾選後，閒置一段時間工作列會完全消失。
- SmartIdle: false
  $name: 智慧閒置（僅桌面無視窗時隱藏）
  $description: 勾選後，只要有視窗（例如瀏覽器）開啟或在前景，就避免工作列完全隱藏。
- HideDesktopIcons: false
  $name: 閒置時隱藏桌面圖示
  $description: 工作列完全隱藏時，桌面圖示一起消失，畫面更乾淨。
- IdleTimeout: 15
  $name: 閒置逾時（秒）
  $description: 閒置幾秒後進入完全隱藏（需啟用閒置隱藏）。
- FadeDuration: 250
  $name: 喚醒／變暗速度（毫秒）
  $description: 平常操作時淡入淡出的速度。
- IdleFadeDuration: 2000
  $name: 閒置淡出速度（毫秒）
  $description: 進入閒置隱藏時淡出的速度。
- TargetFPS: 60
  $name: 動畫流暢度（FPS）
  $description: 每秒幀數越高越流暢，但也越耗 CPU。（範圍 15 到 120）
- EnableBrowserFade: true
  $name: 啟用瀏覽器工具列變暗
  $description: 滑鼠離開時，同時變暗瀏覽器上方的標籤列、網址列與工具列圖示（可穿透點擊的覆蓋層，不會擋住點擊）。全螢幕或最小化的視窗不會套用。
- BrowserTargetMode: 0
  $name: 適用瀏覽器
  $description: 0=全部支援的瀏覽器（Chromium 家族＋Firefox 家族）；1=僅 Chromium 家族（Edge、Chrome、Brave、Opera、Vivaldi 等）；2=僅 Firefox 家族（Firefox、Zen、LibreWolf 等）；3=僅 Edge；4=自訂處理序清單。
- CustomBrowserProcesses: msedge.exe
  $name: 自訂瀏覽器處理序
  $description: 模式 4 時要套用的處理序檔名，以逗號或分號分隔，例如 msedge.exe;chrome.exe。不分大小寫，不需完整路徑；其他模式會忽略此設定。
- BrowserDimDarkness: 50
  $name: 瀏覽器工具列變暗程度 (%)
  $description: 工具列變暗的程度。（0=不變，100=全黑）閒置隱藏時可淡出到全黑。
- BrowserStripSize: 0
  $name: 工具列範圍大小（px @96 DPI）
  $description: 要變暗的工具列高度（上方模式）或寬度（左側模式），會依螢幕 DPI 縮放。0=自動（Chromium 上方 88、Firefox 上方 82、左側 56）。有顯示收藏列請再加約 28。
- BrowserStripPosition: 0
  $name: 工具列位置
  $description: 0=上方（水平標籤列與網址列）；1=左側（垂直分頁或側邊欄）。
- BrowserWakeMargin: 16
  $name: 喚醒邊距（px）
  $description: 滑鼠接近工具列到這個距離就先喚醒，避免瞄準時閃爍。0=只有碰到工具列範圍才喚醒。
- BrowserHoverFadeDelay: -1
  $name: 瀏覽器離開延遲（毫秒）
  $description: 瀏覽器專用的變暗延遲。-1=跟隨全域「滑鼠離開後變暗延遲」；0=立刻變暗。
- BrowserFadeDuration: -1
  $name: 瀏覽器喚醒／變暗速度（毫秒）
  $description: 瀏覽器專用的淡入淡出速度。-1=跟隨全域「喚醒／變暗速度」。
- WakeWhenCursorInBrowserWindow: false
  $name: 游標在瀏覽器視窗內就喚醒
  $description: 勾選後，滑鼠在瀏覽器視窗任意位置都不變暗；只有離開瀏覽器視窗才變暗。
- OnlyWhenMaximized: false
  $name: 僅最大化時變暗
  $description: 勾選後，只有最大化的瀏覽器視窗才會套用工具列變暗。
- DimBackgroundBrowsers: false
  $name: 背景瀏覽器也變暗
  $description: 背景但仍可見的瀏覽器視窗（例如另一台螢幕）也套用變暗；被前景視窗遮住的範圍不會被覆蓋。
- SuspendWhilePopupOpen: true
  $name: 選單／彈窗開啟時暫停變暗
  $description: 瀏覽器的選單、擴充功能彈窗、右鍵選單等子視窗在前景時，暫停變暗以免蓋住彈窗。
- BrowserIdleToBlack: true
  $name: 閒置時瀏覽器工具列全黑
  $description: 閒置進入隱藏時，瀏覽器工具列是否跟著淡出到全黑。關閉時只維持一般變暗程度。
- BrowserFeatherEdge: true
  $name: 工具列邊緣羽化
  $description: 工具列內側邊緣以漸層淡出，銜接更自然。
- BrowserOverlayColor: 0
  $name: 覆蓋顏色
  $description: 0=純黑（最適合 OLED）；1=深灰；2=深藍灰。
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

// --- MOD LOGIC ---

namespace taskbarfade {
namespace {

using Tick = ULONGLONG;
constexpr Tick kNever = ~static_cast<Tick>(0);
constexpr DWORD kFallbackInputIntervalMs = 50;
constexpr DWORD kKeyboardIntervalMs = 50;
constexpr DWORD kRawInputIntervalMs = 250;
constexpr DWORD kMouseCoalesceIntervalMs = 33;
constexpr DWORD kGeometryCoalesceIntervalMs = 66;
constexpr DWORD kMaintenanceIntervalMs = 2000;
constexpr UINT_PTR kEngineTimer = 1;
constexpr UINT_PTR kCoalesceTimer = 2;
constexpr UINT_PTR kGeometryTimer = 3;
constexpr UINT kMsgUpdate = WM_APP + 41;

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

enum class FadeState { Active, Dimmed, Idle };
enum class BrowserFamily { Chromium, Firefox };
enum DirtyFlags : UINT {
    DirtyNone = 0,
    DirtyGeometry = 1u << 0,
    DirtyDiscovery = 1u << 1,
    DirtyForeground = 1u << 2,
    DirtyInput = 1u << 3,
    DirtyAll = DirtyGeometry | DirtyDiscovery | DirtyForeground | DirtyInput,
};

template <typename T>
constexpr T ClampVal(T value, T low, T high) {
    return value < low ? low : (value > high ? high : value);
}

int RoundAlpha(double value) {
    return ClampVal(static_cast<int>(std::lround(value)), 0, 255);
}

bool RectsEqual(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

bool RectsIntersect(const RECT& a, const RECT& b) {
    return a.left < b.right && b.left < a.right && a.top < b.bottom && b.top < a.bottom;
}

bool RectContains(const RECT& outer, const RECT& inner) {
    return inner.left >= outer.left && inner.top >= outer.top &&
           inner.right <= outer.right && inner.bottom <= outer.bottom;
}

std::wstring ToLower(std::wstring_view value) {
    std::wstring result(value);
    for (WCHAR& c : result) {
        c = static_cast<WCHAR>(std::towlower(c));
    }
    return result;
}

std::vector<std::wstring> ParseProcessList(PCWSTR text) {
    std::vector<std::wstring> result;
    if (!text) {
        return result;
    }
    std::wstring_view all(text);
    size_t start = 0;
    while (start <= all.size()) {
        size_t end = all.find_first_of(L",;", start);
        std::wstring token(all.substr(start, end == std::wstring_view::npos
                                               ? std::wstring_view::npos
                                               : end - start));
        const size_t first = token.find_first_not_of(L" \t\r\n\"'");
        const size_t last = token.find_last_not_of(L" \t\r\n\"'");
        if (first != std::wstring::npos) {
            token = token.substr(first, last - first + 1);
            const size_t slash = token.find_last_of(L"\\/");
            if (slash != std::wstring::npos) {
                token.erase(0, slash + 1);
            }
            token = ToLower(token);
            if (!token.empty()) {
                result.push_back(std::move(token));
            }
        }
        if (end == std::wstring_view::npos) {
            break;
        }
        start = end + 1;
    }
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    return result;
}

struct Settings {
    bool enableIdleFade = true;
    bool smartIdle = false;
    bool hideDesktopIcons = false;
    bool perMonitorHover = false;
    bool enableBrowserFade = true;
    int browserTargetMode = 0;
    std::vector<std::wstring> customBrowserProcesses;
    DWORD idleTimeoutMs = 15000;
    int fadeDuration = 250;
    int idleFadeDuration = 2000;
    int frameTimeMs = 16;
    int targetDimAlpha = 128;
    int hoverFadeDelayMs = 0;
    int browserStripSize = 0;
    int browserStripPosition = 0;
    int browserWakeMargin = 16;
    int browserHoverFadeDelay = -1;
    int browserFadeDuration = -1;
    bool wakeWhenCursorInBrowserWindow = false;
    bool onlyWhenMaximized = false;
    bool dimBackgroundBrowsers = false;
    bool suspendWhilePopupOpen = true;
    bool browserIdleToBlack = true;
    bool browserFeatherEdge = true;
    int browserOverlayColor = 0;
    int targetBrowserDimAlpha = 128;
};

std::mutex g_settingsMutex;
Settings g_settings;
std::atomic<UINT32> g_settingsRevision{1};
std::atomic<bool> g_stopThread{false};
std::atomic<HWND> g_engineWindow{nullptr};
std::atomic<DWORD> g_workerThreadId{0};
#if defined(__clang__)
[[clang::no_destroy]]
#endif
std::optional<std::thread> g_workerThread;

void LoadSettings() {
    Settings next;
    next.enableIdleFade = Wh_GetIntSetting(L"EnableIdleFade") != 0;
    next.smartIdle = Wh_GetIntSetting(L"SmartIdle") != 0;
    next.hideDesktopIcons = Wh_GetIntSetting(L"HideDesktopIcons") != 0;
    next.perMonitorHover = Wh_GetIntSetting(L"PerMonitorHover") != 0;
    next.enableBrowserFade = Wh_GetIntSetting(L"EnableBrowserFade") != 0;

    const int timeoutSeconds = ClampVal(Wh_GetIntSetting(L"IdleTimeout"), 1, 2147483);
    const int transparency = ClampVal(Wh_GetIntSetting(L"DimTransparency"), 0, 100);
    const int fps = ClampVal(Wh_GetIntSetting(L"TargetFPS"), 15, 120);
    next.idleTimeoutMs = static_cast<DWORD>(timeoutSeconds) * 1000;
    next.targetDimAlpha = ((100 - transparency) * 255 + 50) / 100;
    next.frameTimeMs = 1000 / fps;
    next.hoverFadeDelayMs = ClampVal(Wh_GetIntSetting(L"HoverFadeDelay"), 0, 10000);
    next.fadeDuration = std::max(Wh_GetIntSetting(L"FadeDuration"), next.frameTimeMs);
    next.idleFadeDuration = std::max(Wh_GetIntSetting(L"IdleFadeDuration"), next.frameTimeMs);

    next.browserTargetMode = ClampVal(Wh_GetIntSetting(L"BrowserTargetMode"), 0, 4);
    next.browserStripSize = ClampVal(Wh_GetIntSetting(L"BrowserStripSize"), 0, 400);
    next.browserStripPosition = ClampVal(Wh_GetIntSetting(L"BrowserStripPosition"), 0, 1);
    next.browserWakeMargin = ClampVal(Wh_GetIntSetting(L"BrowserWakeMargin"), 0, 200);
    next.browserHoverFadeDelay = ClampVal(Wh_GetIntSetting(L"BrowserHoverFadeDelay"), -1, 10000);
    next.browserFadeDuration = ClampVal(Wh_GetIntSetting(L"BrowserFadeDuration"), -1, 10000);
    if (next.browserFadeDuration >= 0) {
        next.browserFadeDuration = std::max(next.browserFadeDuration, next.frameTimeMs);
    }
    next.wakeWhenCursorInBrowserWindow =
        Wh_GetIntSetting(L"WakeWhenCursorInBrowserWindow") != 0;
    next.onlyWhenMaximized = Wh_GetIntSetting(L"OnlyWhenMaximized") != 0;
    next.dimBackgroundBrowsers = Wh_GetIntSetting(L"DimBackgroundBrowsers") != 0;
    next.suspendWhilePopupOpen = Wh_GetIntSetting(L"SuspendWhilePopupOpen") != 0;
    next.browserIdleToBlack = Wh_GetIntSetting(L"BrowserIdleToBlack") != 0;
    next.browserFeatherEdge = Wh_GetIntSetting(L"BrowserFeatherEdge") != 0;
    next.browserOverlayColor = ClampVal(Wh_GetIntSetting(L"BrowserOverlayColor"), 0, 2);
    const int darkness = ClampVal(Wh_GetIntSetting(L"BrowserDimDarkness"), 0, 100);
    next.targetBrowserDimAlpha = (darkness * 255 + 50) / 100;

    PCWSTR custom = Wh_GetStringSetting(L"CustomBrowserProcesses");
    next.customBrowserProcesses = ParseProcessList(custom);
    Wh_FreeStringSetting(custom);

    {
        std::lock_guard lock(g_settingsMutex);
        g_settings = std::move(next);
    }
    g_settingsRevision.fetch_add(1, std::memory_order_release);
}

Settings GetSettingsSnapshot() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

struct Animation {
    double current;
    double start;
    double target = -1.0;
    Tick started = 0;

    explicit Animation(double initial) : current(initial), start(initial) {}

    void Reset(double value) {
        current = start = value;
        target = -1.0;
        started = 0;
    }

    void SetTarget(double value, Tick now) {
        if (target == value) {
            return;
        }
        start = current;
        target = value;
        started = now;
    }

    bool Step(Tick now, int durationMs) {
        if (target < 0.0 || current == target) {
            return false;
        }
        const Tick elapsed = now - started;
        if (elapsed >= static_cast<Tick>(std::max(durationMs, 1))) {
            current = target;
        } else {
            const double t = ClampVal(static_cast<double>(elapsed) /
                                          static_cast<double>(std::max(durationMs, 1)),
                                      0.0, 1.0);
            const double inverse = 1.0 - t;
            const double ease = 1.0 - inverse * inverse * inverse;
            current = start + (target - start) * ease;
        }
        if (RoundAlpha(current) == RoundAlpha(target)) {
            current = target;
            return false;
        }
        return true;
    }
};

UINT GetWindowDpiFast(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static const auto fn = []() -> GetDpiForWindow_t {
        HMODULE module = GetModuleHandleW(L"user32.dll");
        return module ? reinterpret_cast<GetDpiForWindow_t>(
                            GetProcAddress(module, "GetDpiForWindow"))
                      : nullptr;
    }();
    const UINT dpi = fn ? fn(hwnd) : 96;
    return dpi ? dpi : 96;
}

bool IsWindowCloaked(HWND hwnd) {
    using DwmGetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    static const auto fn = []() -> DwmGetWindowAttribute_t {
        HMODULE module = GetModuleHandleW(L"dwmapi.dll");
        if (!module) {
            module = LoadLibraryW(L"dwmapi.dll");
        }
        return module ? reinterpret_cast<DwmGetWindowAttribute_t>(
                            GetProcAddress(module, "DwmGetWindowAttribute"))
                      : nullptr;
    }();
    int cloaked = 0;
    return fn && fn(hwnd, 14, &cloaked, sizeof(cloaked)) == S_OK && cloaked != 0;
}

struct ProcessInfo {
    std::wstring exe;
    std::wstring path;
    Tick lastSeen = 0;
    HANDLE process = nullptr;

    ProcessInfo() = default;
    ProcessInfo(const ProcessInfo&) = delete;
    ProcessInfo& operator=(const ProcessInfo&) = delete;
    ~ProcessInfo() {
        if (process) {
            CloseHandle(process);
        }
    }
};

class ProcessCache {
  public:
    const ProcessInfo* Get(DWORD pid, Tick now) {
        auto it = cache_.find(pid);
        if (it != cache_.end()) {
            ProcessInfo* info = it->second.get();
            DWORD exitCode = 0;
            if (GetExitCodeProcess(info->process, &exitCode) && exitCode == STILL_ACTIVE) {
                info->lastSeen = now;
                return info;
            }
            // The original process exited (or the handle became invalid). Drop
            // its identity before accepting a new process with the same PID.
            cache_.erase(it);
        }

        auto info = std::make_unique<ProcessInfo>();
        info->process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (info->process) {
            std::wstring path(512, L'\0');
            DWORD size = static_cast<DWORD>(path.size());
            BOOL queried = QueryFullProcessImageNameW(info->process, 0, path.data(), &size);
            while (!queried && GetLastError() == ERROR_INSUFFICIENT_BUFFER && path.size() < 32768) {
                path.resize(path.size() * 2);
                size = static_cast<DWORD>(path.size());
                queried = QueryFullProcessImageNameW(info->process, 0, path.data(), &size);
            }
            if (queried && size > 0) {
                path.resize(size);
                info->path = ToLower(path);
                const size_t slash = path.find_last_of(L"\\/");
                info->exe = ToLower(slash == std::wstring::npos
                                       ? std::wstring_view(path)
                                       : std::wstring_view(path).substr(slash + 1));
            }
        }
        // Negative entries are deliberately not cached: a transient permission or
        // process-start race must be retried by the next maintenance pass.
        if (info->exe.empty()) {
            return nullptr;
        }
        info->lastSeen = now;
        auto inserted = cache_.emplace(pid, std::move(info));
        return inserted.first->second.get();
    }

    void Prune(Tick now) {
        for (auto it = cache_.begin(); it != cache_.end();) {
            if (now - it->second->lastSeen > 600000) {
                it = cache_.erase(it);
            } else {
                ++it;
            }
        }
    }

  private:
    std::unordered_map<DWORD, std::unique_ptr<ProcessInfo>> cache_;
};

bool IsKnownChromium(const ProcessInfo& info) {
    static constexpr std::wstring_view exes[] = {
        L"msedge.exe", L"chrome.exe", L"brave.exe", L"opera.exe", L"opera_gx.exe",
        L"vivaldi.exe", L"chromium.exe", L"arc.exe", L"thorium.exe", L"supermium.exe",
        L"catsxp.exe",
    };
    if (std::find(std::begin(exes), std::end(exes), info.exe) != std::end(exes)) {
        return true;
    }
    return info.exe == L"browser.exe" &&
           info.path.find(L"\\yandexbrowser\\") != std::wstring::npos;
}

bool IsKnownFirefox(const ProcessInfo& info) {
    static constexpr std::wstring_view exes[] = {
        L"firefox.exe", L"zen.exe", L"librewolf.exe",
        L"waterfox.exe", L"floorp.exe", L"mercury.exe",
    };
    return std::find(std::begin(exes), std::end(exes), info.exe) != std::end(exes);
}

bool IsTargetProcess(const ProcessInfo& info, const Settings& settings) {
    if (info.exe.empty()) {
        return false;
    }
    switch (settings.browserTargetMode) {
        case 1:
            return IsKnownChromium(info);
        case 2:
            return IsKnownFirefox(info);
        case 3:
            return info.exe == L"msedge.exe";
        case 4:
            return std::binary_search(settings.customBrowserProcesses.begin(),
                                      settings.customBrowserProcesses.end(), info.exe);
        default:
            return IsKnownChromium(info) || IsKnownFirefox(info);
    }
}

enum class WindowKind { Other, Chromium, Firefox, Taskbar };

WindowKind GetWindowKind(HWND hwnd) {
    WCHAR className[64] = {};
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        return WindowKind::Other;
    }
    if (wcscmp(className, L"Chrome_WidgetWin_1") == 0) {
        return WindowKind::Chromium;
    }
    if (wcscmp(className, L"MozillaWindowClass") == 0) {
        return WindowKind::Firefox;
    }
    if (wcscmp(className, L"Shell_TrayWnd") == 0 ||
        wcscmp(className, L"Shell_SecondaryTrayWnd") == 0) {
        return WindowKind::Taskbar;
    }
    return WindowKind::Other;
}

bool IsBrowserFullscreen(HWND hwnd, const RECT& rect) {
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    if (!monitor) {
        return false;
    }
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    const RECT& bounds = info.rcMonitor;
    const bool covers = rect.left <= bounds.left && rect.top <= bounds.top &&
                        rect.right >= bounds.right && rect.bottom >= bounds.bottom;
    if (!covers) {
        return false;
    }
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (!(style & (WS_CAPTION | WS_THICKFRAME))) {
        return true;
    }
    const bool exact = RectsEqual(rect, bounds);
    return exact && !IsZoomed(hwnd);
}

bool GetUsableWindowRect(HWND hwnd, RECT& rect) {
    rect = RECT{};
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd) ||
        !GetWindowRect(hwnd, &rect) || IsRectEmpty(&rect)) {
        return false;
    }
    if (rect.right - rect.left < 200 || rect.bottom - rect.top < 150 ||
        IsBrowserFullscreen(hwnd, rect)) {
        rect = RECT{};
        return false;
    }
    return true;
}

HWND GetDesktopListView() {
    HWND progman = FindWindowW(L"Progman", L"Program Manager");
    HWND defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!defView) {
        HWND worker = nullptr;
        while ((worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr)) != nullptr) {
            defView = FindWindowExW(worker, nullptr, L"SHELLDLL_DefView", nullptr);
            if (defView) {
                break;
            }
        }
    }
    return defView ? FindWindowExW(defView, nullptr, L"SysListView32", L"FolderView") : nullptr;
}

struct OverlayStyle {
    int color = 0;
    int position = 0;
    UINT dpi = 96;
    bool feather = true;

    bool operator==(const OverlayStyle&) const = default;
};

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCHITTEST) {
        return HTTRANSPARENT;
    }
    if (message == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

bool EnsureOverlayClass() {
    static const bool registered = [] {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = OverlayWndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        wc.lpszClassName = L"TaskbarFadeBrowserOverlayV3";
        return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    }();
    return registered;
}

class Overlay {
  public:
    Overlay() = default;
    Overlay(const Overlay&) = delete;
    Overlay& operator=(const Overlay&) = delete;
    ~Overlay() { Destroy(); }

    void Hide() {
        if (window_ && (visible_ || showAttempted_)) {
            ShowWindow(window_, SW_HIDE);
        }
        visible_ = false;
        showAttempted_ = false;
        lastAlpha_ = 0;
    }

    void Show(const RECT& rect, const OverlayStyle& style, int alpha) {
        if (alpha <= 0) {
            Hide();
            return;
        }
        const int width = rect.right - rect.left;
        const int height = rect.bottom - rect.top;
        if (width <= 0 || height <= 0) {
            Hide();
            return;
        }
        const bool changed = !hasAppliedRect_ || !RectsEqual(rect, appliedRect_);
        const bool styleChanged = !hasAppliedStyle_ || !(style == appliedStyle_);
        if (visible_ && lastAlpha_ == alpha && !changed && !styleChanged) {
            return;
        }
        if (!EnsureWindow(rect)) {
            return;
        }
        if (!attributeFallback_ && !EnsureBitmap(width, height, style, alpha)) {
            // Attribute fallback does not present the DIB, so bitmap allocation
            // failure must not prevent the solid overlay from working.
            attributeFallback_ = true;
        }

        if (!attributeFallback_) {
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            POINT destination{rect.left, rect.top};
            SIZE size{width, height};
            POINT source{0, 0};
            const bool wasVisible = visible_;
            if (UpdateLayeredWindow(window_, nullptr, &destination, &size, memoryDC_, &source, 0,
                                    &blend, ULW_ALPHA)) {
                if (!wasVisible) {
                    showAttempted_ = true;
                    ShowWindow(window_, SW_SHOWNOACTIVATE);
                    SetWindowPos(window_, HWND_TOPMOST, 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
                visible_ = true;
                lastAlpha_ = alpha;
                appliedRect_ = rect;
                hasAppliedRect_ = true;
                appliedStyle_ = style;
                hasAppliedStyle_ = true;
                return;
            }
            // SetLayeredWindowAttributes and UpdateLayeredWindow are not
            // interchangeable on the same HWND. Latch the fallback instead of
            // issuing a guaranteed-failing ULW call on every later frame.
            attributeFallback_ = true;
        }

        if (!SetLayeredWindowAttributes(window_, 0, static_cast<BYTE>(alpha), LWA_ALPHA)) {
            Hide();
            return;
        }
        showAttempted_ = true;
        if (!SetWindowPos(window_, HWND_TOPMOST, rect.left, rect.top, width, height,
                          SWP_NOACTIVATE | SWP_SHOWWINDOW)) {
            Hide();
            return;
        }
        visible_ = true;
        lastAlpha_ = alpha;
        appliedRect_ = rect;
        hasAppliedRect_ = true;
        appliedStyle_ = style;
        hasAppliedStyle_ = true;
    }

    void Destroy() {
        if (window_) {
            if (IsWindow(window_)) {
                DestroyWindow(window_);
            }
            window_ = nullptr;
        }
        if (bitmap_) {
            if (memoryDC_ && defaultBitmap_) {
                SelectObject(memoryDC_, defaultBitmap_);
            }
            DeleteObject(bitmap_);
            bitmap_ = nullptr;
        }
        if (memoryDC_) {
            DeleteDC(memoryDC_);
            memoryDC_ = nullptr;
        }
        defaultBitmap_ = nullptr;
        bits_ = nullptr;
        bitmapWidth_ = bitmapHeight_ = 0;
        pixelsValid_ = false;
        pixelAlpha_ = -1;
        visible_ = false;
        showAttempted_ = false;
        attributeFallback_ = false;
        lastAlpha_ = -1;
        hasAppliedRect_ = hasAppliedStyle_ = false;
    }

  private:
    bool EnsureWindow(const RECT& rect) {
        if (window_) {
            return true;
        }
        if (!EnsureOverlayClass()) {
            return false;
        }
        window_ = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW |
                WS_EX_TOPMOST,
            L"TaskbarFadeBrowserOverlayV3", nullptr, WS_POPUP, rect.left, rect.top,
            rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr,
            GetModuleHandleW(nullptr), nullptr);
        return window_ != nullptr;
    }

    static DWORD PremultipliedPixel(int red, int green, int blue, int alpha) {
        if (alpha <= 0) {
            return 0;
        }
        const DWORD b = static_cast<DWORD>((blue * alpha + 127) / 255);
        const DWORD g = static_cast<DWORD>((green * alpha + 127) / 255);
        const DWORD r = static_cast<DWORD>((red * alpha + 127) / 255);
        return b | (g << 8) | (r << 16) | (static_cast<DWORD>(alpha) << 24);
    }

    bool EnsureBitmap(int width, int height, const OverlayStyle& style, int alpha) {
        if (!memoryDC_) {
            memoryDC_ = CreateCompatibleDC(nullptr);
            if (!memoryDC_) {
                return false;
            }
        }
        if (!bitmap_ || bitmapWidth_ != width || bitmapHeight_ != height) {
            if (bitmap_) {
                if (defaultBitmap_) {
                    SelectObject(memoryDC_, defaultBitmap_);
                }
                DeleteObject(bitmap_);
                bitmap_ = nullptr;
            }
            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            info.bmiHeader.biWidth = width;
            info.bmiHeader.biHeight = -height;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            HBITMAP bitmap = CreateDIBSection(memoryDC_, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (!bitmap || !bits) {
                if (bitmap) {
                    DeleteObject(bitmap);
                }
                return false;
            }
            HGDIOBJ previous = SelectObject(memoryDC_, bitmap);
            if (!previous || previous == HGDI_ERROR) {
                DeleteObject(bitmap);
                return false;
            }
            if (!defaultBitmap_) {
                defaultBitmap_ = previous;
            }
            bitmap_ = bitmap;
            bits_ = static_cast<DWORD*>(bits);
            bitmapWidth_ = width;
            bitmapHeight_ = height;
            pixelsValid_ = false;
        }

        if (pixelsValid_ && pixelStyle_ == style && pixelAlpha_ == alpha) {
            return true;
        }

        int red = 0;
        int green = 0;
        int blue = 0;
        if (style.color == 1) {
            red = green = blue = 32;
        } else if (style.color == 2) {
            red = 24;
            green = 28;
            blue = 36;
        }
        const int extent = style.position == 1 ? width : height;
        const int feather = style.feather && extent > 1
                                ? std::min(std::max(1, MulDiv(8, style.dpi, 96)), extent - 1)
                                : 0;
        const DWORD full = PremultipliedPixel(red, green, blue, alpha);
        if (style.position == 1) {
            const int fullWidth = std::max(0, width - feather);
            for (int y = 0; y < height; ++y) {
                DWORD* row = bits_ + static_cast<size_t>(y) * width;
                std::fill_n(row, fullWidth, full);
                for (int x = fullWidth; x < width; ++x) {
                    const int edgeAlpha = feather ? (alpha * (width - 1 - x)) / feather : alpha;
                    row[x] = PremultipliedPixel(red, green, blue, ClampVal(edgeAlpha, 0, alpha));
                }
            }
        } else {
            const int fullHeight = std::max(0, height - feather);
            std::fill_n(bits_, static_cast<size_t>(fullHeight) * width, full);
            for (int y = fullHeight; y < height; ++y) {
                const int edgeAlpha = feather ? (alpha * (height - 1 - y)) / feather : alpha;
                const DWORD pixel = PremultipliedPixel(red, green, blue,
                                                       ClampVal(edgeAlpha, 0, alpha));
                DWORD* row = bits_ + static_cast<size_t>(y) * width;
                std::fill_n(row, width, pixel);
            }
        }
        pixelStyle_ = style;
        pixelAlpha_ = alpha;
        pixelsValid_ = true;
        return true;
    }

    HWND window_ = nullptr;
    HDC memoryDC_ = nullptr;
    HBITMAP bitmap_ = nullptr;
    HGDIOBJ defaultBitmap_ = nullptr;
    DWORD* bits_ = nullptr;
    int bitmapWidth_ = 0;
    int bitmapHeight_ = 0;
    bool pixelsValid_ = false;
    int pixelAlpha_ = -1;
    OverlayStyle pixelStyle_{};
    bool visible_ = false;
    bool showAttempted_ = false;
    bool attributeFallback_ = false;
    int lastAlpha_ = -1;
    RECT appliedRect_{};
    bool hasAppliedRect_ = false;
    OverlayStyle appliedStyle_{};
    bool hasAppliedStyle_ = false;
};

struct TaskbarState {
    HWND hwnd = nullptr;
    LONG_PTR originalStyle = 0;
    COLORREF originalColorKey = 0;
    BYTE originalAlpha = 255;
    DWORD originalLayeredFlags = LWA_ALPHA;
    bool hasOriginalLayeredAttributes = false;
    bool layered = false;
    bool transparent = false;
    int lastAlpha = -1;
    RECT rect{};
    Animation animation{255.0};
    FadeState state = FadeState::Active;
    Tick lastHover = 0;
    bool hovered = false;
};

struct WorkerStartup {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    std::atomic<int> status{0};

    WorkerStartup() = default;
    WorkerStartup(const WorkerStartup&) = delete;
    WorkerStartup& operator=(const WorkerStartup&) = delete;
    ~WorkerStartup() {
        if (ready) {
            CloseHandle(ready);
        }
    }

    void Signal(bool success) {
        status.store(success ? 1 : -1, std::memory_order_release);
        if (ready) {
            SetEvent(ready);
        }
    }
};

struct BrowserState {
    HWND hwnd = nullptr;
    DWORD pid = 0;
    BrowserFamily family = BrowserFamily::Chromium;
    UINT dpi = 96;
    bool seen = false;
    bool usable = false;
    bool occluded = false;
    RECT windowRect{};
    RECT stripRect{};
    Overlay overlay;
    Animation animation{0.0};
    Tick lastHover = 0;
    bool hovered = false;
    Tick keyboardWakeUntil = 0;
};

class Engine {
  public:
    Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    bool Run(WorkerStartup& startup) {
        if (!EnsureControlClass()) {
            startup.Signal(false);
            return false;
        }
        control_ = CreateWindowExW(0, L"TaskbarFadeEngineWindowV3", L"TaskbarFade engine",
                                   WS_OVERLAPPED, 0, 0, 0, 0, nullptr, nullptr,
                                   GetModuleHandleW(nullptr), this);
        if (!control_) {
            startup.Signal(false);
            return false;
        }
        g_engineWindow.store(control_, std::memory_order_release);
        currentEngine_ = this;
        taskbarCreatedMessage_ = RegisterWindowMessageW(L"TaskbarCreated");
        InstallEventHooks();
        RegisterMouseInput();

        dirty_ = DirtyAll;
        nextInput_ = 0;
        nextMaintenance_ = 0;
        OnUpdate();
        startup.Signal(true);

        MSG message{};
        while (!g_stopThread.load(std::memory_order_acquire)) {
            const BOOL result = GetMessageW(&message, nullptr, 0, 0);
            if (result <= 0) {
                break;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        Cleanup();
        return true;
    }

    void RequestUpdate(UINT flags) {
        dirty_ |= flags;
        if (control_ && !updatePosted_) {
            updatePosted_ = PostMessageW(control_, kMsgUpdate, 0, 0) != 0;
        }
    }

    void OnEvent(DWORD event, HWND hwnd, LONG objectId, LONG childId) {
        if (!hwnd || objectId != OBJID_WINDOW || childId != CHILDID_SELF) {
            return;
        }
        if (event == EVENT_SYSTEM_FOREGROUND) {
            RequestUpdate(DirtyForeground);
            return;
        }

        const bool knownWindow = IsTracked(hwnd);
        const bool tracked = knownWindow || hwnd == foreground_ || hwnd == foregroundRoot_;
        const WindowKind kind = tracked ? WindowKind::Other : GetWindowKind(hwnd);
        if (event == EVENT_OBJECT_LOCATIONCHANGE) {
            if (tracked || kind == WindowKind::Taskbar) {
                OnGeometryEvent();
            }
            return;
        }
        if ((kind == WindowKind::Chromium || kind == WindowKind::Firefox) &&
            event != EVENT_OBJECT_DESTROY && GetWindow(hwnd, GW_OWNER)) {
            return; // Browser menus and extension popups are not top-level frames.
        }
        if (event == EVENT_SYSTEM_MINIMIZESTART || event == EVENT_SYSTEM_MINIMIZEEND) {
            if (tracked || kind == WindowKind::Chromium || kind == WindowKind::Firefox) {
                RequestUpdate(DirtyAll);
            }
            return;
        }
        if (kind == WindowKind::Taskbar || kind == WindowKind::Chromium ||
            kind == WindowKind::Firefox || knownWindow ||
            (event == EVENT_OBJECT_DESTROY && tracked)) {
            RequestUpdate(DirtyAll);
        }
    }

  private:
    static bool EnsureControlClass() {
        static const bool registered = [] {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = ControlWndProc;
            wc.hInstance = GetModuleHandleW(nullptr);
            wc.lpszClassName = L"TaskbarFadeEngineWindowV3";
            return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
        }();
        return registered;
    }

    static LRESULT CALLBACK ControlWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
        Engine* self = reinterpret_cast<Engine*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (message == WM_NCCREATE) {
            self = static_cast<Engine*>(reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        }
        if (self) {
            if (message == self->taskbarCreatedMessage_ && self->taskbarCreatedMessage_ != 0) {
                self->RequestUpdate(DirtyAll);
                return 0;
            }
            switch (message) {
                case kMsgUpdate:
                    self->updatePosted_ = false;
                    self->OnUpdate();
                    return 0;
                case WM_TIMER:
                    if (wParam == kEngineTimer) {
                        self->OnUpdate();
                        return 0;
                    }
                    if (wParam == kCoalesceTimer) {
                        KillTimer(hwnd, kCoalesceTimer);
                        self->coalesceScheduled_ = false;
                        self->nextMouseUpdate_ = GetTickCount64() + kMouseCoalesceIntervalMs;
                        self->RequestUpdate(DirtyInput);
                        return 0;
                    }
                    if (wParam == kGeometryTimer) {
                        KillTimer(hwnd, kGeometryTimer);
                        self->geometryScheduled_ = false;
                        self->nextGeometryUpdate_ = GetTickCount64() + kGeometryCoalesceIntervalMs;
                        self->RequestUpdate(DirtyGeometry | DirtyForeground | DirtyInput);
                        return 0;
                    }
                    break;
                case WM_INPUT:
                    self->OnRawInput();
                    return 0;
                case WM_DISPLAYCHANGE:
                case WM_SETTINGCHANGE:
                    self->RequestUpdate(DirtyAll);
                    return 0;
                case WM_CLOSE:
                    DestroyWindow(hwnd);
                    return 0;
                case WM_DESTROY:
                    PostQuitMessage(0);
                    return 0;
                case WM_NCDESTROY:
                    SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
                    break;
            }
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG objectId,
                                      LONG childId, DWORD, DWORD) {
        if (currentEngine_) {
            currentEngine_->OnEvent(event, hwnd, objectId, childId);
        }
    }

    void RegisterMouseInput() {
        RAWINPUTDEVICE device{};
        device.usUsagePage = 0x01;
        device.usUsage = 0x02;
        device.dwFlags = RIDEV_INPUTSINK;
        device.hwndTarget = control_;
        rawInputActive_ = RegisterRawInputDevices(&device, 1, sizeof(device)) != 0;
    }

    void UnregisterMouseInput() {
        if (!rawInputActive_) {
            return;
        }
        RAWINPUTDEVICE device{};
        device.usUsagePage = 0x01;
        device.usUsage = 0x02;
        device.dwFlags = RIDEV_REMOVE;
        RegisterRawInputDevices(&device, 1, sizeof(device));
        rawInputActive_ = false;
    }

    void OnRawInput() {
        // Geometry updates also sample input; do not wake the engine twice when
        // a drag and a high-polling-rate mouse produce events together.
        if (geometryScheduled_ || (dirty_ & DirtyGeometry)) {
            return;
        }
        const Tick now = GetTickCount64();
        if (now >= nextMouseUpdate_) {
            if (coalesceScheduled_ && control_) {
                KillTimer(control_, kCoalesceTimer);
                coalesceScheduled_ = false;
            }
            nextMouseUpdate_ = now + kMouseCoalesceIntervalMs;
            RequestUpdate(DirtyInput);
            return;
        }
        if (control_ && !coalesceScheduled_) {
            const Tick remaining = nextMouseUpdate_ - now;
            coalesceScheduled_ = SetTimer(control_, kCoalesceTimer,
                                          static_cast<UINT>(std::max<Tick>(remaining, 1)),
                                          nullptr) != 0;
        }
    }

    void OnGeometryEvent() {
        const Tick now = GetTickCount64();
        if (now >= nextGeometryUpdate_) {
            if (geometryScheduled_ && control_) {
                KillTimer(control_, kGeometryTimer);
                geometryScheduled_ = false;
            }
            nextGeometryUpdate_ = now + kGeometryCoalesceIntervalMs;
            RequestUpdate(DirtyGeometry | DirtyForeground | DirtyInput);
            return;
        }
        if (control_ && !geometryScheduled_) {
            const Tick remaining = nextGeometryUpdate_ - now;
            geometryScheduled_ = SetTimer(control_, kGeometryTimer,
                                          static_cast<UINT>(std::max<Tick>(remaining, 1)),
                                          nullptr) != 0;
        }
    }

    void InstallEventHooks() {
        struct HookRange {
            DWORD first;
            DWORD last;
        };
        static constexpr HookRange ranges[] = {
            {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
            {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
            {EVENT_OBJECT_CREATE, EVENT_OBJECT_DESTROY},
            {EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE},
            {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
            {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
        };
        for (const HookRange& range : ranges) {
            HWINEVENTHOOK hook = SetWinEventHook(range.first, range.last, nullptr, WinEventProc,
                                                 0, 0, WINEVENT_OUTOFCONTEXT);
            if (hook) {
                hooks_.push_back(hook);
            }
        }
    }

    void OnUpdate() {
        const Tick current = GetTickCount64();
        if (current >= nextKeyboard_) {
            ReadKeyboard(current);
        }
        if (dirty_ == DirtyNone &&
            g_settingsRevision.load(std::memory_order_acquire) == settingsRevision_ &&
            current < nextInput_ && current < nextMaintenance_ && current < nextAnimation_ &&
            current < nextStateChange_) {
            return; // A timer/message invalidated by a newer schedule is already stale.
        }
        if (control_) {
            KillTimer(control_, kEngineTimer);
        }
        Update();
        if (!control_ || g_stopThread.load(std::memory_order_acquire)) {
            return;
        }
        const Tick now = GetTickCount64();
        nextAnimation_ = animating_ ? now + static_cast<Tick>(settings_.frameTimeMs) : kNever;
        const Tick next = std::min({nextInput_, nextMaintenance_, nextAnimation_, nextStateChange_,
                                    nextKeyboard_});
        const Tick delay = next <= now ? 1 : std::min<Tick>(next - now, 60000);
        SetTimer(control_, kEngineTimer, static_cast<UINT>(std::max<Tick>(delay, 1)), nullptr);
    }

    bool IsTracked(HWND hwnd) const {
        for (const auto& browser : browsers_) {
            if (browser->hwnd == hwnd) {
                return true;
            }
        }
        for (const TaskbarState& bar : taskbars_) {
            if (bar.hwnd == hwnd) {
                return true;
            }
        }
        return false;
    }

    bool InspectBrowser(HWND hwnd, BrowserFamily& family, DWORD& pid, RECT& rect) {
        if (!hwnd || !IsWindowVisible(hwnd) || IsIconic(hwnd) || GetWindow(hwnd, GW_OWNER)) {
            return false;
        }
        const WindowKind kind = GetWindowKind(hwnd);
        if (kind != WindowKind::Chromium && kind != WindowKind::Firefox) {
            return false;
        }
        family = kind == WindowKind::Firefox ? BrowserFamily::Firefox : BrowserFamily::Chromium;
        if (GetWindowTextLengthW(hwnd) <= 0 || IsWindowCloaked(hwnd) ||
            !GetUsableWindowRect(hwnd, rect)) {
            return false;
        }
        GetWindowThreadProcessId(hwnd, &pid);
        if (!pid) {
            return false;
        }
        const ProcessInfo* info = processCache_.Get(pid, GetTickCount64());
        if (!info || !IsTargetProcess(*info, settings_)) {
            return false;
        }
        if (IsKnownFirefox(*info)) {
            family = BrowserFamily::Firefox;
        }
        return true;
    }

    static int DefaultStripSize(BrowserFamily family, int position) {
        if (position == 1) {
            return 56;
        }
        return family == BrowserFamily::Firefox ? 82 : 88;
    }

    void ApplyStripGeometry(BrowserState& browser, const RECT& rect) {
        browser.windowRect = rect;
        browser.stripRect = RECT{};
        browser.usable = false;
        if (settings_.onlyWhenMaximized && !IsZoomed(browser.hwnd)) {
            return;
        }
        const int logical = settings_.browserStripSize > 0
                                ? settings_.browserStripSize
                                : DefaultStripSize(browser.family, settings_.browserStripPosition);
        const int size = std::max(1, MulDiv(logical, browser.dpi, 96));
        const int extent = settings_.browserStripPosition == 1
                               ? rect.right - rect.left
                               : rect.bottom - rect.top;
        if (size > extent / 3) {
            return;
        }
        browser.stripRect = rect;
        if (settings_.browserStripPosition == 1) {
            browser.stripRect.right = std::min(rect.right, rect.left + size);
        } else {
            browser.stripRect.bottom = std::min(rect.bottom, rect.top + size);
        }
        browser.usable = !IsRectEmpty(&browser.stripRect);
    }

    void SyncTaskbars(Tick now) {
        taskbars_.erase(
            std::remove_if(taskbars_.begin(), taskbars_.end(), [](const TaskbarState& bar) {
                if (IsWindow(bar.hwnd)) {
                    return false;
                }
                return true;
            }),
            taskbars_.end());

        auto add = [&](HWND hwnd) {
            if (!hwnd || !IsWindow(hwnd)) {
                return;
            }
            for (const TaskbarState& bar : taskbars_) {
                if (bar.hwnd == hwnd) {
                    return;
                }
            }
            RECT rect{};
            if (!GetWindowRect(hwnd, &rect) || IsRectEmpty(&rect)) {
                return;
            }
            TaskbarState bar;
            bar.hwnd = hwnd;
            bar.originalStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
            bar.layered = (bar.originalStyle & WS_EX_LAYERED) != 0;
            bar.transparent = (bar.originalStyle & WS_EX_TRANSPARENT) != 0;
            if (bar.layered) {
                bar.hasOriginalLayeredAttributes =
                    GetLayeredWindowAttributes(hwnd, &bar.originalColorKey, &bar.originalAlpha,
                                               &bar.originalLayeredFlags) != 0;
            }
            bar.rect = rect;
            bar.animation.started = now;
            taskbars_.push_back(std::move(bar));
        };
        add(FindWindowW(L"Shell_TrayWnd", nullptr));
        HWND secondary = nullptr;
        while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr))) {
            add(secondary);
        }

        for (TaskbarState& bar : taskbars_) {
            RECT rect{};
            if (GetWindowRect(bar.hwnd, &rect) && !IsRectEmpty(&rect)) {
                bar.rect = rect;
            }
            const LONG_PTR style = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
            const bool layered = (style & WS_EX_LAYERED) != 0;
            if (bar.layered != layered || bar.lastAlpha < 255) {
                if (bar.layered && !layered) {
                    bar.lastAlpha = -1;
                }
                bar.layered = layered;
                bar.transparent = (style & WS_EX_TRANSPARENT) != 0;
            }
        }
    }

    struct BrowserEnumContext {
        Engine* engine;
    };

    static BOOL CALLBACK BrowserEnumProc(HWND hwnd, LPARAM lParam) {
        BrowserEnumContext& context = *reinterpret_cast<BrowserEnumContext*>(lParam);
        context.engine->AddOrRefreshBrowser(hwnd);
        return TRUE;
    }

    void AddOrRefreshBrowser(HWND hwnd) {
        BrowserFamily family = BrowserFamily::Chromium;
        DWORD pid = 0;
        RECT rect{};
        if (!InspectBrowser(hwnd, family, pid, rect)) {
            return;
        }
        BrowserState* browser = nullptr;
        for (auto& candidate : browsers_) {
            if (candidate->hwnd == hwnd) {
                browser = candidate.get();
                break;
            }
        }
        if (!browser) {
            auto created = std::make_unique<BrowserState>();
            created->hwnd = hwnd;
            browsers_.push_back(std::move(created));
            browser = browsers_.back().get();
        }
        browser->seen = true;
        browser->pid = pid;
        browser->family = family;
        browser->dpi = GetWindowDpiFast(hwnd);
        ApplyStripGeometry(*browser, rect);
    }

    void SyncBrowsers() {
        for (auto& browser : browsers_) {
            browser->seen = false;
        }
        BrowserEnumContext context{this};
        EnumWindows(BrowserEnumProc, reinterpret_cast<LPARAM>(&context));
        browsers_.erase(std::remove_if(browsers_.begin(), browsers_.end(),
                                       [](const auto& browser) { return !browser->seen; }),
                        browsers_.end());
        UpdateOcclusion();
    }

    void RefreshBrowserGeometry() {
        for (auto& browser : browsers_) {
            RECT rect{};
            if (GetUsableWindowRect(browser->hwnd, rect)) {
                ApplyStripGeometry(*browser, rect);
            } else {
                browser->usable = false;
                browser->stripRect = RECT{};
            }
        }
    }

    void UpdateOcclusion() {
        for (auto& browser : browsers_) {
            browser->occluded = false;
            if (!browser->usable) {
                continue;
            }
            const RECT& a = browser->windowRect;
            const LONGLONG areaA = static_cast<LONGLONG>(a.right - a.left) * (a.bottom - a.top);
            for (const auto& other : browsers_) {
                if (other == browser || !other->usable ||
                    !RectContains(other->windowRect, browser->windowRect)) {
                    continue;
                }
                const RECT& b = other->windowRect;
                const LONGLONG areaB = static_cast<LONGLONG>(b.right - b.left) * (b.bottom - b.top);
                if (areaB > areaA || (areaB == areaA && other->hwnd == foreground_)) {
                    browser->occluded = true;
                    break;
                }
            }
        }
    }

    void UpdateForeground() {
        foreground_ = GetForegroundWindow();
        foregroundRoot_ = foreground_ ? GetAncestor(foreground_, GA_ROOT) : nullptr;
        hasForegroundRect_ = foreground_ && GetWindowRect(foreground_, &foregroundRect_) &&
                             !IsRectEmpty(&foregroundRect_);
        foregroundIsDesktopShell_ = false;
        desktopFocused_ = true;
        if (foreground_) {
            WCHAR className[64] = {};
            if (GetClassNameW(foreground_, className, ARRAYSIZE(className))) {
                foregroundIsDesktopShell_ = wcscmp(className, L"Progman") == 0 ||
                                            wcscmp(className, L"WorkerW") == 0;
                if (settings_.smartIdle) {
                    desktopFocused_ = foregroundIsDesktopShell_ ||
                                      wcscmp(className, L"Shell_TrayWnd") == 0 ||
                                      wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
                }
            }
        }
    }

    void RestoreIconsIfNeeded() {
        if (!iconsHiddenByMe_) {
            return;
        }
        HWND icons = GetDesktopListView();
        if (icons) {
            ShowWindow(icons, SW_SHOW);
        }
        iconsHiddenByMe_ = false;
    }

    void ReadKeyboard(Tick now) {
        nextKeyboard_ = now + kKeyboardIntervalMs;
        if (!settings_.enableBrowserFade) {
            comboPressed_ = comboHeld_ = false;
            return;
        }
        const SHORT control = GetAsyncKeyState(VK_CONTROL);
        const SHORT menu = GetAsyncKeyState(VK_MENU);
        const SHORT lKey = GetAsyncKeyState('L');
        const SHORT dKey = GetAsyncKeyState('D');
        const bool held = ((control & 0x8000) && (lKey & 0x8000)) ||
                          ((menu & 0x8000) && (dKey & 0x8000));
        // The low bits preserve short chords that began and ended between two
        // samples; the high bits still provide the normal held-key edge.
        const bool pressedSinceLast = ((lKey & 1) && (control & 0x8001)) ||
                                      ((dKey & 1) && (menu & 0x8001));
        comboPressed_ = !comboHeld_ && (held || pressedSinceLast);
        comboHeld_ = held;
        if (comboPressed_) {
            dirty_ |= DirtyInput;
        }
    }

    void ReadInput(Tick now, bool reconcileIcons) {
        POINT point{};
        if (GetCursorPos(&point)) {
            cursor_ = point;
        }
        DWORD idleMs = 0;
        LASTINPUTINFO info{};
        info.cbSize = sizeof(info);
        if (GetLastInputInfo(&info)) {
            const LONG elapsed = static_cast<LONG>(GetTickCount() - info.dwTime);
            if (elapsed > 0) {
                idleMs = static_cast<DWORD>(elapsed);
            }
        }
        const bool idle = settings_.enableIdleFade && idleMs > settings_.idleTimeoutMs &&
                          desktopFocused_;
        const bool reconcileIconState = reconcileIcons || idle != wasIdle_;
        if (reconcileIconState) {
            if (idle && settings_.hideDesktopIcons && !iconsHiddenByMe_) {
                HWND icons = GetDesktopListView();
                if (icons && IsWindowVisible(icons)) {
                    ShowWindow(icons, SW_HIDE);
                    iconsHiddenByMe_ = true;
                }
            } else if (!idle || !settings_.hideDesktopIcons) {
                RestoreIconsIfNeeded();
            }
        }
        wasIdle_ = idle;

        nextInput_ = now + (rawInputActive_ ? kRawInputIntervalMs : kFallbackInputIntervalMs);
    }

    static bool WriteExStyle(HWND hwnd, LONG_PTR value) {
        SetLastError(ERROR_SUCCESS);
        const LONG_PTR previous = SetWindowLongPtrW(hwnd, GWL_EXSTYLE, value);
        return previous != 0 || GetLastError() == ERROR_SUCCESS;
    }

    static bool ApplyTaskbarAttributes(TaskbarState& bar, int alpha) {
        if (alpha == 255 && (bar.originalStyle & WS_EX_LAYERED) &&
            bar.hasOriginalLayeredAttributes) {
            return SetLayeredWindowAttributes(bar.hwnd, bar.originalColorKey, bar.originalAlpha,
                                              bar.originalLayeredFlags) != 0;
        }
        return SetLayeredWindowAttributes(bar.hwnd, 0, static_cast<BYTE>(alpha), LWA_ALPHA) != 0;
    }

    static void SetTaskbarOpacity(TaskbarState& bar, int alpha) {
        const bool needLayered = alpha < 255 || (bar.originalStyle & WS_EX_LAYERED);
        const bool needTransparent = alpha == 0 || (bar.originalStyle & WS_EX_TRANSPARENT);
        if (bar.lastAlpha == alpha && bar.layered == needLayered &&
            bar.transparent == needTransparent) {
            return;
        }
        if (!IsWindow(bar.hwnd)) {
            return;
        }

        if (bar.transparent && !needTransparent) {
            const LONG_PTR style = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
            if (!WriteExStyle(bar.hwnd, style & ~WS_EX_TRANSPARENT)) {
                return;
            }
            bar.transparent = false;
        }
        if (!bar.layered && needLayered) {
            const LONG_PTR style = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
            if (!WriteExStyle(bar.hwnd, style | WS_EX_LAYERED)) {
                return;
            }
            bar.layered = true;
            bar.lastAlpha = -1;
        }
        if (needLayered) {
            bool applied = ApplyTaskbarAttributes(bar, alpha);
            if (!applied) {
                const LONG_PTR style = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
                if (!(style & WS_EX_LAYERED) && WriteExStyle(bar.hwnd, style | WS_EX_LAYERED)) {
                    bar.layered = true;
                    applied = ApplyTaskbarAttributes(bar, alpha);
                }
            }
            if (!applied) {
                return;
            }
            bar.lastAlpha = alpha;
        }
        if (!bar.transparent && needTransparent) {
            const LONG_PTR style = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
            if (!WriteExStyle(bar.hwnd, style | WS_EX_TRANSPARENT)) {
                return;
            }
            bar.transparent = true;
        }
        if (bar.layered && !needLayered) {
            const LONG_PTR style = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
            if (!WriteExStyle(bar.hwnd, style & ~WS_EX_LAYERED)) {
                return;
            }
            bar.layered = false;
            SetWindowPos(bar.hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_FRAMECHANGED);
        }
        if (!needLayered) {
            bar.lastAlpha = 255;
        }
    }

    static void RestoreTaskbar(TaskbarState& bar) {
        if (!bar.hwnd || !IsWindow(bar.hwnd)) {
            return;
        }
        const LONG_PTR current = GetWindowLongPtrW(bar.hwnd, GWL_EXSTYLE);
        const LONG_PTR bits = WS_EX_LAYERED | WS_EX_TRANSPARENT;
        const LONG_PTR restored = (current & ~bits) | (bar.originalStyle & bits);
        if (restored != current && WriteExStyle(bar.hwnd, restored)) {
            SetWindowPos(bar.hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_FRAMECHANGED);
        }
        if (bar.originalStyle & WS_EX_LAYERED) {
            if (bar.hasOriginalLayeredAttributes) {
                SetLayeredWindowAttributes(bar.hwnd, bar.originalColorKey, bar.originalAlpha,
                                           bar.originalLayeredFlags);
            } else {
                SetLayeredWindowAttributes(bar.hwnd, 0, 255, LWA_ALPHA);
            }
        }
        bar.lastAlpha = -1;
    }

    void UpdateTaskbars(Tick now) {
        bool anyHover = false;
        if (!settings_.perMonitorHover) {
            for (const TaskbarState& bar : taskbars_) {
                if (PtInRect(&bar.rect, cursor_)) {
                    anyHover = true;
                    break;
                }
            }
        }
        for (TaskbarState& bar : taskbars_) {
            const bool hovering = settings_.perMonitorHover ? PtInRect(&bar.rect, cursor_) != 0
                                                            : anyHover;
            if (hovering) {
                bar.lastHover = now;
                bar.hovered = true;
            }
            const bool hoverDelayActive =
                !hovering && bar.hovered &&
                now - bar.lastHover < static_cast<Tick>(settings_.hoverFadeDelayMs);
            if (hoverDelayActive) {
                nextStateChange_ = std::min(nextStateChange_,
                                            bar.lastHover + settings_.hoverFadeDelayMs);
            }
            FadeState state = FadeState::Dimmed;
            if (wasIdle_) {
                state = FadeState::Idle;
            } else if (hovering || hoverDelayActive) {
                state = FadeState::Active;
            }
            bar.state = state;

            int target = 255;
            int duration = settings_.fadeDuration;
            if (state == FadeState::Idle) {
                target = 0;
                duration = settings_.idleFadeDuration;
            } else if (state == FadeState::Dimmed) {
                target = settings_.targetDimAlpha;
            }
            bar.animation.SetTarget(target, now);
            animating_ = bar.animation.Step(now, duration) || animating_;
            SetTaskbarOpacity(bar, RoundAlpha(bar.animation.current));
        }
    }

    void UpdateBrowsers(Tick now) {
        if (!settings_.enableBrowserFade) {
            if (!browsers_.empty()) {
                browsers_.clear();
            }
            comboPressed_ = false;
            return;
        }
        for (auto& browser : browsers_) {
            const bool foreground = foreground_ == browser->hwnd || foregroundRoot_ == browser->hwnd;
            const bool popup = foreground_ && foreground_ != browser->hwnd && foreground;
            const bool foregroundBlocks = hasForegroundRect_ && !foreground &&
                                          !foregroundIsDesktopShell_ &&
                                          RectsIntersect(foregroundRect_, browser->stripRect);
            const bool showable = browser->usable &&
                                  (foreground || (settings_.dimBackgroundBrowsers &&
                                                  !browser->occluded && !foregroundBlocks));
            if (!showable) {
                browser->animation.Reset(0.0);
                browser->hovered = false;
                browser->overlay.Hide();
                continue;
            }

            if (comboPressed_ && foreground) {
                browser->keyboardWakeUntil = now + 15000;
            }
            RECT wake = browser->stripRect;
            const int margin = MulDiv(settings_.browserWakeMargin, browser->dpi, 96);
            if (settings_.browserStripPosition == 1) {
                wake.right = std::min(browser->windowRect.right, wake.right + margin);
            } else {
                wake.bottom = std::min(browser->windowRect.bottom, wake.bottom + margin);
            }
            bool hovering = PtInRect(&wake, cursor_) != 0;
            if (settings_.wakeWhenCursorInBrowserWindow &&
                PtInRect(&browser->windowRect, cursor_)) {
                hovering = true;
            }
            if (hovering) {
                browser->lastHover = now;
                browser->hovered = true;
            }

            const int hoverDelay = settings_.browserHoverFadeDelay < 0
                                       ? settings_.hoverFadeDelayMs
                                       : settings_.browserHoverFadeDelay;
            if (now < browser->keyboardWakeUntil) {
                nextStateChange_ = std::min(nextStateChange_, browser->keyboardWakeUntil);
            }
            const bool hoverDelayActive =
                !hovering && browser->hovered &&
                now - browser->lastHover < static_cast<Tick>(hoverDelay);
            if (hoverDelayActive) {
                nextStateChange_ = std::min(nextStateChange_, browser->lastHover + hoverDelay);
            }
            FadeState state = FadeState::Dimmed;
            if (wasIdle_) {
                state = FadeState::Idle;
            } else if ((settings_.suspendWhilePopupOpen && popup) ||
                       now < browser->keyboardWakeUntil || hovering || hoverDelayActive) {
                state = FadeState::Active;
            }

            int target = 0;
            int duration = settings_.browserFadeDuration < 0 ? settings_.fadeDuration
                                                             : settings_.browserFadeDuration;
            if (state == FadeState::Dimmed) {
                target = settings_.targetBrowserDimAlpha;
            } else if (state == FadeState::Idle) {
                target = settings_.browserIdleToBlack ? 255 : settings_.targetBrowserDimAlpha;
                if (settings_.browserIdleToBlack) {
                    duration = settings_.idleFadeDuration;
                }
            }
            browser->animation.SetTarget(target, now);
            animating_ = browser->animation.Step(now, duration) || animating_;
            browser->overlay.Show(browser->stripRect,
                                  OverlayStyle{settings_.browserOverlayColor,
                                               settings_.browserStripPosition, browser->dpi,
                                               settings_.browserFeatherEdge},
                                  RoundAlpha(browser->animation.current));
        }
        comboPressed_ = false;
    }

    void Update() {
        const Tick now = GetTickCount64();
        const UINT32 revision = g_settingsRevision.load(std::memory_order_acquire);
        bool settingsChanged = false;
        if (revision != settingsRevision_) {
            settings_ = GetSettingsSnapshot();
            settingsRevision_ = revision;
            settingsChanged = true;
            dirty_ |= DirtyAll;
            if (!settings_.hideDesktopIcons) {
                RestoreIconsIfNeeded();
            }
        }

        const UINT dirty = std::exchange(dirty_, DirtyNone);
        const bool maintenance = now >= nextMaintenance_;
        const bool deep = maintenance || (dirty & DirtyDiscovery) || settingsChanged;
        if (deep) {
            SyncTaskbars(now);
            UpdateForeground();
            if (settings_.enableBrowserFade) {
                SyncBrowsers();
            }
            processCache_.Prune(now);
            nextMaintenance_ = now + kMaintenanceIntervalMs;
        } else {
            if (dirty & DirtyGeometry) {
                for (TaskbarState& bar : taskbars_) {
                    RECT rect{};
                    if (GetWindowRect(bar.hwnd, &rect) && !IsRectEmpty(&rect)) {
                        bar.rect = rect;
                    }
                }
                if (settings_.enableBrowserFade) {
                    RefreshBrowserGeometry();
                }
            }
            if (dirty & DirtyForeground) {
                UpdateForeground();
                UpdateOcclusion();
            }
        }

        if (now >= nextInput_ || (dirty & DirtyInput) || settingsChanged) {
            ReadInput(now, settingsChanged);
        }
        animating_ = false;
        nextStateChange_ = kNever;
        UpdateTaskbars(now);
        UpdateBrowsers(now);
    }

    void Cleanup() {
        if (control_) {
            KillTimer(control_, kEngineTimer);
            KillTimer(control_, kCoalesceTimer);
            KillTimer(control_, kGeometryTimer);
        }
        UnregisterMouseInput();
        for (HWINEVENTHOOK hook : hooks_) {
            UnhookWinEvent(hook);
        }
        hooks_.clear();
        browsers_.clear();
        for (TaskbarState& bar : taskbars_) {
            RestoreTaskbar(bar);
        }
        taskbars_.clear();
        RestoreIconsIfNeeded();
        currentEngine_ = nullptr;
        g_engineWindow.store(nullptr, std::memory_order_release);
        if (control_ && IsWindow(control_)) {
            DestroyWindow(control_);
        }
        control_ = nullptr;
    }

    inline static Engine* currentEngine_ = nullptr;
    HWND control_ = nullptr;
    UINT taskbarCreatedMessage_ = 0;
    std::vector<HWINEVENTHOOK> hooks_;
    std::vector<TaskbarState> taskbars_;
    std::vector<std::unique_ptr<BrowserState>> browsers_;
    ProcessCache processCache_;
    Settings settings_;
    UINT32 settingsRevision_ = 0;
    UINT dirty_ = DirtyNone;
    bool updatePosted_ = false;
    Tick nextInput_ = 0;
    Tick nextMaintenance_ = 0;
    Tick nextAnimation_ = kNever;
    Tick nextStateChange_ = kNever;
    Tick nextKeyboard_ = 0;
    bool animating_ = false;
    POINT cursor_{};
    HWND foreground_ = nullptr;
    HWND foregroundRoot_ = nullptr;
    RECT foregroundRect_{};
    bool hasForegroundRect_ = false;
    bool foregroundIsDesktopShell_ = false;
    bool desktopFocused_ = true;
    bool wasIdle_ = false;
    bool iconsHiddenByMe_ = false;
    bool comboHeld_ = false;
    bool comboPressed_ = false;
    bool rawInputActive_ = false;
    bool coalesceScheduled_ = false;
    Tick nextMouseUpdate_ = 0;
    bool geometryScheduled_ = false;
    Tick nextGeometryUpdate_ = 0;
};

void WorkerMain(const std::shared_ptr<WorkerStartup>& startup) {
    g_workerThreadId.store(GetCurrentThreadId(), std::memory_order_release);
    Engine engine;
    engine.Run(*startup);
    g_workerThreadId.store(0, std::memory_order_release);
}

void StopWorker();

bool StartWorker() {
    if (g_workerThread && g_workerThread->joinable()) {
        if (g_workerThreadId.load(std::memory_order_acquire) != 0) {
            return TRUE;
        }
        g_workerThread->join();
        g_workerThread.reset();
    }
    LoadSettings();
    g_stopThread.store(false, std::memory_order_release);
    auto startup = std::make_shared<WorkerStartup>();
    if (!startup->ready) {
        return FALSE;
    }
    g_workerThread.emplace([startup] { WorkerMain(startup); });
    const DWORD signaled = WaitForSingleObject(startup->ready, 5000);
    if (signaled != WAIT_OBJECT_0 || startup->status.load(std::memory_order_acquire) != 1) {
        StopWorker();
        return FALSE;
    }
    return TRUE;
}

void StopWorker() {
    g_stopThread.store(true, std::memory_order_release);
    HWND window = g_engineWindow.load(std::memory_order_acquire);
    const bool closePosted = window && PostMessageW(window, WM_CLOSE, 0, 0);
    if (!closePosted) {
        if (DWORD threadId = g_workerThreadId.load(std::memory_order_acquire)) {
            PostThreadMessageW(threadId, WM_QUIT, 0, 0);
        }
    }
    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();
}

}  // namespace
}  // namespace taskbarfade

void WhTool_ModSettingsChanged() {
    taskbarfade::LoadSettings();
    if (HWND window = taskbarfade::g_engineWindow.load(std::memory_order_acquire)) {
        PostMessageW(window, taskbarfade::kMsgUpdate, 0, 0);
    }
}

BOOL WhTool_ModInit() {
    return taskbarfade::StartWorker();
}

void WhTool_ModUninit() {
    taskbarfade::StopWorker();
}

// --- WINDHAWK TOOL BOILERPLATE (DO NOT EDIT) ---

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPCWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
