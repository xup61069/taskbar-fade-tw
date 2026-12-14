// ==WindhawkMod==
// @id              taskbar-fade-fork
// @name            工作列與瀏覽器工具列自動變暗 - Fork
// @description     電腦閒置時自動變暗工作列，以及瀏覽器（Edge、Chrome、Firefox 等）上方的標籤列與網址列，減少畫面干擾並預防 OLED 螢幕燒屏。
// @version         2.5.1
// @author          Lukvbp
// @github          https://github.com/lukvbp
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32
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
* **效能最佳化：** 瀏覽器視窗只在背景每秒掃描一次（1Hz），畫面更新只在 alpha 變化時重填圖像，平常幾乎不耗 CPU；不注入瀏覽器處理序、不攔截任何訊息，瀏覽器本身完全不受影響。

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
#include <chrono>
#include <cmath>
#include <cwctype>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// --- MOD LOGIC ---

// Global Coordination
std::atomic<bool> g_stopThread(false);
[[clang::no_destroy]] std::optional<std::thread> g_workerThread;
std::mutex g_settingsMutex;
std::atomic<bool> g_weHidIcons(false); // Tracks if we were the ones who hid the icons

// State Machine
enum class FadeState {
    Active, // Mouse is hovering
    Dimmed, // Mouse away, but not yet idle (or idle hiding disabled)
    Idle    // Idle timeout reached (Overrides hover)
};

// 瀏覽器家族：決定自動工具列大小等預設值
enum class BrowserFamily {
    Chromium,
    Firefox,
};

// Runtime Settings Cache
struct {
    bool enableIdleFade;
    bool smartIdle;
    bool hideDesktopIcons;
    bool perMonitorHover;
    bool enableBrowserFade;
    int browserTargetMode; // 0=全部 1=Chromium 2=Firefox 3=僅 Edge 4=自訂清單
    std::shared_ptr<const std::vector<std::wstring>> customBrowserProcesses;
    DWORD idleTimeoutMs;
    int fadeDuration;
    int idleFadeDuration;
    int frameTimeMs;
    double targetDimAlpha;
    int hoverFadeDelayMs;
    int browserStripSize;             // Logical pixels at 96 DPI, 0 = auto
    int browserStripPosition;         // 0 = top, 1 = left
    int browserWakeMargin;            // Logical pixels at 96 DPI
    int browserHoverFadeDelay;        // -1 = follow global
    int browserFadeDuration;          // -1 = follow global
    bool wakeWhenCursorInBrowserWindow;
    bool onlyWhenMaximized;
    bool dimBackgroundBrowsers;
    bool suspendWhilePopupOpen;
    bool browserIdleToBlack;
    bool browserFeatherEdge;
    int browserOverlayColor;          // 0=black 1=dark gray 2=dark blue-gray
    double targetBrowserDimAlpha;     // Overlay alpha 0..255 when dimmed (0=clear)
} g_cache;

// 主迴圈每幀使用的一份設定快照（避免直接讀 g_cache 時與設定變更競態）
struct BrowserStripParams {
    int stripSize;      // 0 = auto by browser family
    int stripPosition;  // 0 = top, 1 = left
    bool onlyWhenMaximized;
};

// Window Tracking (Per-Monitor State)
struct TaskbarState {
    HWND hwnd;
    bool isLayered;     // CACHE
    bool isTransparent; // CACHE
    int lastAlpha;
    RECT rect;          // Cached geometry

    // Independent animation & hover state per taskbar
    double currentAlpha;
    double lastTarget;
    double animStartAlpha;
    ULONGLONG animStartTime;
    FadeState lastState;
    ULONGLONG lastHoverTime;
    bool hasHovered;
};

// Window Tracking (Per-Browser-window State)
// currentAlpha is the overlay alpha: 0 = clear, 255 = fully opaque overlay.
struct BrowserWindowState {
    HWND hwnd;
    HWND overlay;
    HDC memDC;
    HBITMAP bitmap;
    HGDIOBJ defaultBitmap; // Bitmap that was in memDC before our DIB
    void* bitmapBits;
    int bitmapW;
    int bitmapH;
    RECT windowRect;
    RECT topRect;
    RECT appliedRect;
    bool hasAppliedRect;
    int lastAppliedAlpha;
    int lastAppliedColorMode;
    bool lastAppliedFeather;
    int lastAppliedStripPosition;
    bool overlayVisible;
    DWORD pid;
    BrowserFamily family;
    UINT dpi;              // Cached, refreshed at 1 Hz
    bool usableCached;     // Last 1 Hz full check (incl. cloaked)
    bool occluded;         // Fully covered by another browser window
    int stripPosition;     // Mirror of current setting, for ApplyBrowserOverlay
    int overlayColorMode;  // Mirror of current setting, for ApplyBrowserOverlay
    bool featherEnabled;   // Mirror of current setting, for ApplyBrowserOverlay
    ULONGLONG keyboardWakeUntil;

    double currentAlpha;
    double lastTarget;
    double animStartAlpha;
    ULONGLONG animStartTime;
    FadeState lastState;
    ULONGLONG lastHoverTime;
    bool hasHovered;
};

// --- MATH HELPERS ---

template <typename T>
constexpr T ClampVal(T value, T minVal, T maxVal) {
    return (value < minVal) ? minVal : (value > maxVal ? maxVal : value);
}

int RoundAlpha(double alpha) {
    return ClampVal((int)std::lround(alpha), 0, 255);
}

// --- SETTINGS HELPERS ---
std::wstring ToLowerWide(const std::wstring& s) {
    std::wstring out = s;
    for (auto& c : out) {
        c = (WCHAR)std::towlower(c);
    }
    return out;
}

// 解析自訂處理序清單：以逗號/分號分隔，去除空白與路徑，只留小寫檔名
std::vector<std::wstring> ParseCustomBrowserProcesses(const WCHAR* text) {
    std::vector<std::wstring> result;
    if (!text) {
        return result;
    }
    std::wstring all(text);
    size_t start = 0;
    while (start <= all.size()) {
        size_t sep = all.find_first_of(L",;", start);
        std::wstring token = all.substr(start, sep == std::wstring::npos ? std::wstring::npos : sep - start);
        size_t b = token.find_first_not_of(L" \t\r\n\"'");
        size_t e = token.find_last_not_of(L" \t\r\n\"'");
        if (b != std::wstring::npos) {
            token = token.substr(b, e - b + 1);
            size_t slash = token.find_last_of(L"\\/");
            if (slash != std::wstring::npos) {
                token = token.substr(slash + 1);
            }
            token = ToLowerWide(token);
            if (!token.empty() &&
                std::find(result.begin(), result.end(), token) == result.end()) {
                result.push_back(token);
            }
        }
        if (sep == std::wstring::npos) {
            break;
        }
        start = sep + 1;
    }
    return result;
}

// --- SETTINGS ---
void LoadSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);

    bool enableIdle = Wh_GetIntSetting(L"EnableIdleFade") != 0;
    bool smartIdle = Wh_GetIntSetting(L"SmartIdle") != 0;
    bool hideIcons = Wh_GetIntSetting(L"HideDesktopIcons") != 0;
    bool perMonitorHover = Wh_GetIntSetting(L"PerMonitorHover") != 0;
    bool enableBrowser = Wh_GetIntSetting(L"EnableBrowserFade") != 0;

    // Clamp timeout to [1s, ~24.8 days] to stay within signed 32-bit tick difference
    int rawTimeout = ClampVal(Wh_GetIntSetting(L"IdleTimeout"), 1, 2147483);
    int rawTransp = ClampVal(Wh_GetIntSetting(L"DimTransparency"), 0, 100);
    int rawFPS = ClampVal(Wh_GetIntSetting(L"TargetFPS"), 15, 120);
    int rawHoverDelay = ClampVal(Wh_GetIntSetting(L"HoverFadeDelay"), 0, 10000);
    int rawBrowserDarkness = ClampVal(Wh_GetIntSetting(L"BrowserDimDarkness"), 0, 100);
    int rawBrowserStripSize = ClampVal(Wh_GetIntSetting(L"BrowserStripSize"), 0, 400);
    int rawBrowserTargetMode = ClampVal(Wh_GetIntSetting(L"BrowserTargetMode"), 0, 4);
    int rawBrowserStripPosition = ClampVal(Wh_GetIntSetting(L"BrowserStripPosition"), 0, 1);
    int rawBrowserWakeMargin = ClampVal(Wh_GetIntSetting(L"BrowserWakeMargin"), 0, 200);
    int rawBrowserHoverDelay = ClampVal(Wh_GetIntSetting(L"BrowserHoverFadeDelay"), -1, 10000);
    int rawBrowserFade = Wh_GetIntSetting(L"BrowserFadeDuration");
    if (rawBrowserFade < -1) {
        rawBrowserFade = -1;
    }
    if (rawBrowserFade > 10000) {
        rawBrowserFade = 10000;
    }
    int rawBrowserOverlayColor = ClampVal(Wh_GetIntSetting(L"BrowserOverlayColor"), 0, 2);

    std::vector<std::wstring> customList;
    {
        PCWSTR rawCustom = Wh_GetStringSetting(L"CustomBrowserProcesses");
        customList = ParseCustomBrowserProcesses(rawCustom);
        Wh_FreeStringSetting(rawCustom);
    }

    int calculatedFrameTime = 1000 / rawFPS;

    // Validate Durations
    int rawFade = Wh_GetIntSetting(L"FadeDuration");
    if (rawFade < calculatedFrameTime) {
        rawFade = calculatedFrameTime;
    }

    int rawIdleFade = Wh_GetIntSetting(L"IdleFadeDuration");
    if (rawIdleFade < calculatedFrameTime) {
        rawIdleFade = calculatedFrameTime;
    }
    if (rawBrowserFade >= 0 && rawBrowserFade < calculatedFrameTime) {
        rawBrowserFade = calculatedFrameTime;
    }

    g_cache.enableIdleFade = enableIdle;
    g_cache.smartIdle = smartIdle;
    g_cache.hideDesktopIcons = hideIcons;
    g_cache.perMonitorHover = perMonitorHover;
    g_cache.enableBrowserFade = enableBrowser;
    g_cache.browserTargetMode = rawBrowserTargetMode;
    g_cache.customBrowserProcesses =
        std::make_shared<const std::vector<std::wstring>>(std::move(customList));
    g_cache.browserStripSize = rawBrowserStripSize;
    g_cache.browserStripPosition = rawBrowserStripPosition;
    g_cache.browserWakeMargin = rawBrowserWakeMargin;
    g_cache.browserHoverFadeDelay = rawBrowserHoverDelay;
    g_cache.browserFadeDuration = rawBrowserFade;
    g_cache.wakeWhenCursorInBrowserWindow =
        Wh_GetIntSetting(L"WakeWhenCursorInBrowserWindow") != 0;
    g_cache.onlyWhenMaximized = Wh_GetIntSetting(L"OnlyWhenMaximized") != 0;
    g_cache.dimBackgroundBrowsers = Wh_GetIntSetting(L"DimBackgroundBrowsers") != 0;
    g_cache.suspendWhilePopupOpen = Wh_GetIntSetting(L"SuspendWhilePopupOpen") != 0;
    g_cache.browserIdleToBlack = Wh_GetIntSetting(L"BrowserIdleToBlack") != 0;
    g_cache.browserFeatherEdge = Wh_GetIntSetting(L"BrowserFeatherEdge") != 0;
    g_cache.browserOverlayColor = rawBrowserOverlayColor;
    g_cache.targetBrowserDimAlpha = (double)rawBrowserDarkness * 255.0 / 100.0;
    g_cache.idleTimeoutMs = (DWORD)rawTimeout * 1000;
    g_cache.fadeDuration = rawFade;
    g_cache.idleFadeDuration = rawIdleFade;
    g_cache.frameTimeMs = calculatedFrameTime;

    double opacityPercent = 100.0 - (double)rawTransp;
    g_cache.targetDimAlpha = (opacityPercent * 255.0) / 100.0;
    g_cache.hoverFadeDelayMs = rawHoverDelay;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

// --- WINDOW HELPERS ---

void RestoreTaskbarStyle(HWND hwnd) {
    if (!IsWindow(hwnd)) {
        return;
    }

    LONG_PTR exStyle = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_LAYERED) || (exStyle & WS_EX_TRANSPARENT)) {
        SetWindowLongPtr(hwnd, GWL_EXSTYLE, exStyle & ~(WS_EX_LAYERED | WS_EX_TRANSPARENT));
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

// Helper to find the Desktop Icons window (SysListView32)
// Handles both standard Progman and WorkerW (wallpaper engine / task view) cases
HWND GetDesktopListView() {
    HWND hProgman = FindWindowW(L"Progman", L"Program Manager");
    HWND hDefView = FindWindowExW(hProgman, NULL, L"SHELLDLL_DefView", NULL);

    if (!hDefView) {
        // Fallback: iterate WorkerW windows
        HWND hWorkerW = NULL;
        while ((hWorkerW = FindWindowExW(NULL, hWorkerW, L"WorkerW", NULL)) != NULL) {
            hDefView = FindWindowExW(hWorkerW, NULL, L"SHELLDLL_DefView", NULL);
            if (hDefView) {
                break;
            }
        }
    }

    if (hDefView) {
        return FindWindowExW(hDefView, NULL, L"SysListView32", L"FolderView");
    }
    return NULL;
}

// 5-Stage Pipeline: Safe Ordering for Style Changes
void UpdateBarOpacity(TaskbarState& bar, int alpha) {
    if (!IsWindow(bar.hwnd)) {
        return;
    }

    // Early-Out if state is already correct
    if (bar.lastAlpha == alpha) {
        return;
    }

    bool needLayered = (alpha < 255);
    bool needTransparent = (alpha == 0);

    // 1. PRE-CLEANUP: Remove Transparent
    if (bar.isTransparent && !needTransparent) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_TRANSPARENT);
        bar.isTransparent = false;
    }

    // 2. SETUP: Enable Layered
    if (!bar.isLayered && needLayered) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        bar.isLayered = true;
        // Force update on next step
        bar.lastAlpha = -1;
    }

    // 3. APPLY: Set Alpha (with self-healing if WS_EX_LAYERED was stripped externally)
    if (needLayered) {
        if (SetLayeredWindowAttributes(bar.hwnd, 0, (BYTE)alpha, LWA_ALPHA)) {
            bar.lastAlpha = alpha;
        } else {
            LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
            if (!(exStyle & WS_EX_LAYERED)) {
                SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
                if (SetLayeredWindowAttributes(bar.hwnd, 0, (BYTE)alpha, LWA_ALPHA)) {
                    bar.lastAlpha = alpha;
                }
            }
        }
    }

    // 4. POST-POLISH: Enable Transparent (only if alpha 0 actually succeeded)
    if (!bar.isTransparent && needTransparent && bar.lastAlpha == 0) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
        bar.isTransparent = true;
    }

    // 5. CLEANUP: Remove Layered
    if (bar.isLayered && !needLayered) {
        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
        SetWindowLongPtr(bar.hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
        bar.isLayered = false;
        SetWindowPos(bar.hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }

    if (!needLayered) {
        bar.lastAlpha = 255;
    }
}

void PruneInvalidTaskbars(std::vector<TaskbarState>& taskbars) {
    for (auto it = taskbars.begin(); it != taskbars.end(); ) {
        if (!IsWindow(it->hwnd)) {
            it = taskbars.erase(it);
        } else {
            ++it;
        }
    }
}

// Incrementally syncs tracked taskbars to handle monitor hot-plugging and delayed creation
void SyncTaskbars(std::vector<TaskbarState>& taskbars, ULONGLONG now) {
    PruneInvalidTaskbars(taskbars);

    auto TryAddTaskbar = [&](HWND h) {
        if (!h || !IsWindow(h)) {
            return;
        }

        for (const auto& bar : taskbars) {
            if (bar.hwnd == h) {
                return; // Already tracked
            }
        }

        RECT r = {0};
        // Ignore empty rectangles (e.g. native auto-hide active or mid-layout transition)
        if (GetWindowRect(h, &r) && !IsRectEmpty(&r)) {
            LONG_PTR style = GetWindowLongPtr(h, GWL_EXSTYLE);
            bool isLayered = (style & WS_EX_LAYERED) != 0;
            bool isTrans = (style & WS_EX_TRANSPARENT) != 0;

            TaskbarState newBar = {};
            newBar.hwnd = h;
            newBar.isLayered = isLayered;
            newBar.isTransparent = isTrans;
            newBar.lastAlpha = -1;
            newBar.rect = r;
            newBar.currentAlpha = 255.0;
            newBar.lastTarget = -1.0;
            newBar.animStartAlpha = 255.0;
            newBar.animStartTime = now;
            newBar.lastState = FadeState::Active;
            newBar.lastHoverTime = 0;
            newBar.hasHovered = false;

            taskbars.push_back(newBar);
        }
    };

    TryAddTaskbar(FindWindowW(L"Shell_TrayWnd", NULL));
    HWND hSec = NULL;
    while ((hSec = FindWindowExW(NULL, hSec, L"Shell_SecondaryTrayWnd", NULL)) != NULL) {
        TryAddTaskbar(hSec);
    }
}

// --- BROWSER TOOLBAR OVERLAY HELPERS ---
// Browsers paint their tab/address/toolbar strip inside a single top-level
// window (Chrome_WidgetWin_1 for Chromium browsers, MozillaWindowClass for
// Firefox browsers), so there is no child HWND to fade. Instead, a
// click-through (WS_EX_TRANSPARENT), per-pixel-alpha layered overlay is
// parked over the strip; its alpha is the dim amount. Clicks always pass
// through, and the overlay is hidden whenever the browser is not usable
// (minimized, cloaked on another virtual desktop, fullscreen, or covered
// by the foreground window), so it can never cover other applications.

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

bool IsWindowCloaked(HWND hwnd) {
    using DwmGetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    static const DwmGetWindowAttribute_t fn = []() -> DwmGetWindowAttribute_t {
        HMODULE m = GetModuleHandleW(L"dwmapi.dll");
        if (!m) {
            m = LoadLibraryW(L"dwmapi.dll");
        }
        return m ? reinterpret_cast<DwmGetWindowAttribute_t>(
                       GetProcAddress(m, "DwmGetWindowAttribute"))
                 : nullptr;
    }();
    if (!fn) {
        return false;
    }
    int cloaked = 0;
    // DWMWA_CLOAKED = 14
    return fn(hwnd, 14, &cloaked, sizeof(cloaked)) == S_OK && cloaked != 0;
}

UINT GetWindowDpiFast(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static const GetDpiForWindow_t fn = []() -> GetDpiForWindow_t {
        HMODULE m = GetModuleHandleW(L"user32.dll");
        return m ? reinterpret_cast<GetDpiForWindow_t>(GetProcAddress(m, "GetDpiForWindow"))
                 : nullptr;
    }();
    return fn ? fn(hwnd) : 96;
}

struct ProcessInfo {
    std::wstring exeLower;
    std::wstring pathLower;
};

// Worker-thread only cache; a stale entry is harmless because the window
// class/title checks still have to pass.
const ProcessInfo* GetProcessInfo(DWORD pid) {
    static std::unordered_map<DWORD, ProcessInfo> cache;
    auto it = cache.find(pid);
    if (it != cache.end()) {
        return &it->second;
    }
    ProcessInfo info;
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProcess) {
        WCHAR path[MAX_PATH];
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
            info.pathLower = ToLowerWide(path);
            const WCHAR* slash = wcsrchr(path, L'\\');
            info.exeLower = ToLowerWide(slash ? slash + 1 : path);
        }
        CloseHandle(hProcess);
    }
    auto inserted = cache.emplace(pid, std::move(info));
    return &inserted.first->second;
}

bool IsKnownChromiumProcess(const ProcessInfo& info) {
    static const WCHAR* const kExes[] = {
        L"msedge.exe",   L"chrome.exe",    L"brave.exe",     L"opera.exe",
        L"opera_gx.exe", L"vivaldi.exe",   L"chromium.exe",  L"arc.exe",
        L"thorium.exe",  L"supermium.exe", L"catsxp.exe",
    };
    for (const WCHAR* exe : kExes) {
        if (info.exeLower == exe) {
            return true;
        }
    }
    // Yandex Browser also uses the generic browser.exe name.
    return info.exeLower == L"browser.exe" &&
           info.pathLower.find(L"\\yandexbrowser\\") != std::wstring::npos;
}

bool IsKnownFirefoxProcess(const ProcessInfo& info) {
    static const WCHAR* const kExes[] = {
        L"firefox.exe", L"zen.exe",      L"librewolf.exe",
        L"waterfox.exe", L"floorp.exe",  L"mercury.exe",
    };
    for (const WCHAR* exe : kExes) {
        if (info.exeLower == exe) {
            return true;
        }
    }
    return false;
}

// mode: 0=全部支援 1=Chromium 2=Firefox 3=僅 Edge 4=自訂清單
bool IsTargetBrowserProcess(const ProcessInfo& info, int mode,
                            const std::vector<std::wstring>* customList) {
    if (info.exeLower.empty()) {
        return false;
    }
    switch (mode) {
        case 1:
            return IsKnownChromiumProcess(info);
        case 2:
            return IsKnownFirefoxProcess(info);
        case 3:
            return info.exeLower == L"msedge.exe";
        case 4:
            return customList &&
                   std::find(customList->begin(), customList->end(), info.exeLower) !=
                       customList->end();
        default:
            return IsKnownChromiumProcess(info) || IsKnownFirefoxProcess(info);
    }
}

bool IsBrowserFullscreen(HWND hwnd, const RECT& r) {
    // 注意：Chromium 全螢幕時 IsZoomed() 同樣回傳 true（樣式仍保留
    // WS_MAXIMIZE），不能用 IsZoomed 區分。實測差異：
    //   一般最大化：rect 超出螢幕約 8px（隱形邊框），且帶
    //     WS_CAPTION | WS_THICKFRAME。
    //   全螢幕（F11 / 影片全螢幕）：rect 恰等於螢幕，且樣式同時
    //     去掉 WS_CAPTION 與 WS_THICKFRAME（沉浸式無邊框）。
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    if (!mon) {
        return false;
    }
    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return false;
    }
    const RECT& m = mi.rcMonitor;
    bool coversMonitor = r.left <= m.left && r.top <= m.top &&
                         r.right >= m.right && r.bottom >= m.bottom;
    if (!coversMonitor) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtr(hwnd, GWL_STYLE);
    bool hasFrame = (style & WS_CAPTION) || (style & WS_THICKFRAME);
    if (!hasFrame) {
        return true; // 無邊框 + 蓋滿螢幕 = 全螢幕
    }
    // 有邊框時，只有「恰等於螢幕且未最大化」的貼齊視窗才算全螢幕
    bool exact = r.left == m.left && r.top == m.top &&
                 r.right == m.right && r.bottom == m.bottom;
    if (exact && !IsZoomed(hwnd)) {
        return true;
    }
    return false;
}

// fullCheck=true (1 Hz): owner/class/title/cloaked/process-family checks.
// fullCheck=false (per frame): only visibility/iconic/rect/fullscreen —
// the class of a HWND never changes, and the foreground gate covers the
// cases cloaked used to guard between 1 Hz checks.
bool TryGetUsableBrowserRect(HWND hwnd, RECT& out, bool fullCheck, int targetMode,
                             const std::vector<std::wstring>* customList,
                             BrowserFamily* familyOut, DWORD* pidOut) {
    out = RECT{0, 0, 0, 0};
    if (familyOut) {
        *familyOut = BrowserFamily::Chromium;
    }
    if (pidOut) {
        *pidOut = 0;
    }
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return false;
    }

    BrowserFamily family = BrowserFamily::Chromium;
    DWORD pid = 0;
    if (fullCheck) {
        // Owned windows are popups/menus, not the browser frame.
        if (GetWindow(hwnd, GW_OWNER) != NULL) {
            return false;
        }
        WCHAR className[64];
        if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
            return false;
        }
        bool isChromiumClass = wcscmp(className, L"Chrome_WidgetWin_1") == 0;
        bool isFirefoxClass = wcscmp(className, L"MozillaWindowClass") == 0;
        if (!isChromiumClass && !isFirefoxClass) {
            return false;
        }
        if (isFirefoxClass) {
            family = BrowserFamily::Firefox;
        }
        if (GetWindowTextLengthW(hwnd) <= 0) {
            return false;
        }
        if (IsWindowCloaked(hwnd)) {
            return false;
        }
        GetWindowThreadProcessId(hwnd, &pid);
        if (!pid) {
            return false;
        }
        const ProcessInfo* info = GetProcessInfo(pid);
        if (!info || !IsTargetBrowserProcess(*info, targetMode, customList)) {
            return false;
        }
        if (IsKnownFirefoxProcess(*info)) {
            family = BrowserFamily::Firefox;
        }
    }

    RECT r = {0};
    if (!GetWindowRect(hwnd, &r) || IsRectEmpty(&r)) {
        return false;
    }
    if (r.right - r.left < 200 || r.bottom - r.top < 150) {
        return false;
    }
    if (IsBrowserFullscreen(hwnd, r)) {
        return false;
    }
    out = r;
    if (familyOut) {
        *familyOut = family;
    }
    if (pidOut) {
        *pidOut = pid;
    }
    return true;
}

// 依瀏覽器家族與位置決定的自動工具列大小（96 DPI 邏輯像素）
int DefaultBrowserStripSize(BrowserFamily family, int stripPosition) {
    if (stripPosition == 1) {
        return 56; // 左側直式分頁/側邊欄
    }
    return family == BrowserFamily::Firefox ? 82 : 88;
}

bool UpdateBrowserStripRect(BrowserWindowState& browser, const BrowserStripParams& params) {
    RECT r = {0};
    if (!TryGetUsableBrowserRect(browser.hwnd, r, false, 0, nullptr, nullptr, nullptr)) {
        return false;
    }
    if (params.onlyWhenMaximized && !IsZoomed(browser.hwnd)) {
        return false;
    }
    browser.windowRect = r;
    UINT dpi = browser.dpi ? browser.dpi : GetWindowDpiFast(browser.hwnd);
    if (dpi == 0) {
        dpi = 96;
    }
    int logical = params.stripSize > 0
                      ? params.stripSize
                      : DefaultBrowserStripSize(browser.family, params.stripPosition);
    int sizePx = MulDiv(logical, (int)dpi, 96);
    if (sizePx < 1) {
        sizePx = 1;
    }
    // 小視窗保護（例如子母畫面 PiP）：工具列範圍超過視窗尺寸 1/3 就不套用，
    // 避免一條黑帶蓋住大半個小視窗畫面。
    int dim = (params.stripPosition == 1) ? (r.right - r.left) : (r.bottom - r.top);
    if (sizePx > dim / 3) {
        return false;
    }
    if (params.stripPosition == 1) {
        int right = r.left + sizePx;
        if (right > r.right) {
            right = r.right;
        }
        browser.topRect.left = r.left;
        browser.topRect.top = r.top;
        browser.topRect.right = right;
        browser.topRect.bottom = r.bottom;
    } else {
        int bottom = r.top + sizePx;
        if (bottom > r.bottom) {
            bottom = r.bottom;
        }
        browser.topRect.left = r.left;
        browser.topRect.top = r.top;
        browser.topRect.right = r.right;
        browser.topRect.bottom = bottom;
    }
    return !IsRectEmpty(&browser.topRect);
}

LRESULT CALLBACK BrowserOverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EnsureBrowserOverlayClass() {
    static const bool ok = []() {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = BrowserOverlayWndProc;
        wc.hInstance = GetModuleHandleW(NULL);
        wc.lpszClassName = L"TaskbarFadeBrowserOverlay";
        if (RegisterClassExW(&wc)) {
            return true;
        }
        return GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    }();
    return ok;
}

void DeselectBrowserBitmap(BrowserWindowState& edge) {
    if (edge.memDC && edge.bitmap && edge.defaultBitmap) {
        SelectObject(edge.memDC, edge.defaultBitmap);
    }
}

void DestroyBrowserOverlay(BrowserWindowState& edge) {
    if (edge.overlay) {
        if (IsWindow(edge.overlay)) {
            DestroyWindow(edge.overlay);
        }
        edge.overlay = NULL;
    }
    if (edge.bitmap) {
        DeselectBrowserBitmap(edge);
        DeleteObject(edge.bitmap);
        edge.bitmap = NULL;
        edge.bitmapBits = NULL;
        edge.bitmapW = 0;
        edge.bitmapH = 0;
    }
    if (edge.memDC) {
        DeleteDC(edge.memDC);
        edge.memDC = NULL;
    }
    edge.defaultBitmap = NULL;
    edge.lastAppliedAlpha = -1;
    edge.lastAppliedColorMode = -1;
    edge.lastAppliedFeather = false;
    edge.lastAppliedStripPosition = -1;
    edge.hasAppliedRect = false;
    edge.overlayVisible = false;
}

bool EnsureBrowserOverlayWindow(BrowserWindowState& edge) {
    if (edge.overlay && IsWindow(edge.overlay)) {
        return true;
    }
    edge.overlay = NULL;
    if (!EnsureBrowserOverlayClass()) {
        return false;
    }
    int w = edge.topRect.right - edge.topRect.left;
    int h = edge.topRect.bottom - edge.topRect.top;
    if (w <= 0 || h <= 0) {
        return false;
    }
    HWND hOverlay = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        L"TaskbarFadeBrowserOverlay", NULL, WS_POPUP,
        edge.topRect.left, edge.topRect.top, w, h,
        NULL, NULL, GetModuleHandleW(NULL), NULL);
    if (!hOverlay) {
        return false;
    }
    edge.overlay = hOverlay;
    return true;
}

bool EnsureBrowserBitmap(BrowserWindowState& edge, int w, int h) {
    if (edge.bitmap && edge.bitmapW == w && edge.bitmapH == h && edge.bitmapBits) {
        return true;
    }
    if (edge.bitmap) {
        DeselectBrowserBitmap(edge);
        DeleteObject(edge.bitmap);
        edge.bitmap = NULL;
        edge.bitmapBits = NULL;
        edge.bitmapW = 0;
        edge.bitmapH = 0;
    }
    if (!edge.memDC) {
        edge.memDC = CreateCompatibleDC(NULL);
        if (!edge.memDC) {
            return false;
        }
    }
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h; // Top-down DIB
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HBITMAP bmp = CreateDIBSection(edge.memDC, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!bmp || !bits) {
        if (bmp) {
            DeleteObject(bmp);
        }
        return false;
    }
    HGDIOBJ prevBitmap = SelectObject(edge.memDC, bmp);
    if (!edge.defaultBitmap) {
        edge.defaultBitmap = prevBitmap;
    }
    edge.bitmap = bmp;
    edge.bitmapBits = bits;
    edge.bitmapW = w;
    edge.bitmapH = h;
    edge.lastAppliedAlpha = -1;
    edge.lastAppliedColorMode = -1;
    edge.lastAppliedFeather = false;
    edge.lastAppliedStripPosition = -1;
    edge.hasAppliedRect = false;
    return true;
}

void ApplyBrowserOverlay(BrowserWindowState& edge, int alpha) {
    if (alpha <= 0) {
        if (edge.overlayVisible && edge.overlay && IsWindow(edge.overlay)) {
            ShowWindow(edge.overlay, SW_HIDE);
        }
        edge.overlayVisible = false;
        edge.lastAppliedAlpha = 0;
        edge.hasAppliedRect = false;
        return;
    }

    int w = edge.topRect.right - edge.topRect.left;
    int h = edge.topRect.bottom - edge.topRect.top;
    if (w <= 0 || h <= 0) {
        return;
    }

    bool rectChanged = !edge.hasAppliedRect || !RectsEqual(edge.appliedRect, edge.topRect);
    bool styleChanged = edge.lastAppliedColorMode != edge.overlayColorMode ||
                        edge.lastAppliedFeather != edge.featherEnabled ||
                        edge.lastAppliedStripPosition != edge.stripPosition;
    if (edge.overlayVisible && edge.lastAppliedAlpha == alpha && !rectChanged && !styleChanged) {
        return;
    }

    if (!EnsureBrowserOverlayWindow(edge) || !EnsureBrowserBitmap(edge, w, h)) {
        return;
    }

    if (edge.lastAppliedAlpha != alpha || styleChanged) {
        // Premultiplied color: pixel = B|G<<8|R<<16|A<<24 (little-endian BGRA).
        int cr = 0, cg = 0, cb = 0;
        if (edge.overlayColorMode == 1) {
            cr = cg = cb = 32; // 深灰
        } else if (edge.overlayColorMode == 2) {
            cr = 24; cg = 28; cb = 36; // 深藍灰
        }
        auto feederLimit = [](int extent, int featherPx) {
            int full = extent - featherPx;
            return full < 0 ? 0 : full;
        };
        auto premultPixel = [&](int a) -> DWORD {
            if (a <= 0) {
                return 0;
            }
            DWORD pB = (DWORD)((cb * a + 127) / 255);
            DWORD pG = (DWORD)((cg * a + 127) / 255);
            DWORD pR = (DWORD)((cr * a + 127) / 255);
            return pB | (pG << 8) | (pR << 16) | ((DWORD)(BYTE)a << 24);
        };
        DWORD* pixels = reinterpret_cast<DWORD*>(edge.bitmapBits);
        int featherPx = 0;
        if (edge.featherEnabled) {
            UINT dpi = edge.dpi ? edge.dpi : 96;
            featherPx = MulDiv(8, (int)dpi, 96);
            if (featherPx < 1) {
                featherPx = 1;
            }
        }
        if (edge.stripPosition == 1) {
            // 左側直條：由左到右羽化（最右 featherPx 欄漸淡）
            for (int y = 0; y < h; ++y) {
                DWORD* row = pixels + (size_t)y * (size_t)w;
                int fullW = feederLimit(w, featherPx);
                if (fullW > 0) {
                    std::fill(row, row + fullW, premultPixel(alpha));
                }
                for (int x = fullW; x < w; ++x) {
                    int remain = (w - 1 - x);
                    int a = featherPx > 0 ? (alpha * remain) / featherPx : alpha;
                    if (a > alpha) {
                        a = alpha;
                    }
                    row[x] = premultPixel(a);
                }
            }
        } else {
            // 上方橫條：由上到下羽化（最下 featherPx 列漸淡），完整列用快速填滿
            int fullH = feederLimit(h, featherPx);
            if (fullH > 0) {
                DWORD p = premultPixel(alpha);
                std::fill(pixels, pixels + (size_t)fullH * (size_t)w, p);
            }
            for (int y = fullH; y < h; ++y) {
                int remain = (h - 1 - y);
                int a = featherPx > 0 ? (alpha * remain) / featherPx : alpha;
                if (a > alpha) {
                    a = alpha;
                }
                DWORD p = premultPixel(a);
                DWORD* row = pixels + (size_t)y * (size_t)w;
                std::fill(row, row + w, p);
            }
        }
    }

    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    POINT dstPos = {edge.topRect.left, edge.topRect.top};
    SIZE srcSize = {w, h};
    POINT srcPos = {0, 0};
    bool wasVisible = edge.overlayVisible;
    if (UpdateLayeredWindow(edge.overlay, NULL, &dstPos, &srcSize, edge.memDC,
                            &srcPos, 0, &blend, ULW_ALPHA)) {
        if (!wasVisible) {
            ShowWindow(edge.overlay, SW_SHOWNOACTIVATE);
            SetWindowPos(edge.overlay, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        edge.overlayVisible = true;
        edge.lastAppliedAlpha = alpha;
        edge.lastAppliedColorMode = edge.overlayColorMode;
        edge.lastAppliedFeather = edge.featherEnabled;
        edge.lastAppliedStripPosition = edge.stripPosition;
        edge.appliedRect = edge.topRect;
        edge.hasAppliedRect = true;
        return;
    }

    // Fallback: constant-alpha layered window positioned/sized directly.
    if (SetWindowPos(edge.overlay, HWND_TOPMOST, edge.topRect.left, edge.topRect.top, w, h,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW) &&
        SetLayeredWindowAttributes(edge.overlay, 0, (BYTE)alpha, LWA_ALPHA)) {
        edge.overlayVisible = true;
        edge.lastAppliedAlpha = alpha;
        edge.lastAppliedColorMode = edge.overlayColorMode;
        edge.lastAppliedFeather = edge.featherEnabled;
        edge.lastAppliedStripPosition = edge.stripPosition;
        edge.appliedRect = edge.topRect;
        edge.hasAppliedRect = true;
    }
}

void PruneInvalidBrowserWindows(std::vector<BrowserWindowState>& edges) {
    for (auto it = edges.begin(); it != edges.end(); ) {
        if (!IsWindow(it->hwnd)) {
            DestroyBrowserOverlay(*it);
            it = edges.erase(it);
        } else {
            ++it;
        }
    }
}

struct BrowserEnumCtx {
    std::vector<BrowserWindowState>* edges;
    ULONGLONG now;
    BrowserStripParams stripParams;
    int targetMode;
    const std::vector<std::wstring>* customList;
};

BOOL CALLBACK EnumBrowserWindowProc(HWND hwnd, LPARAM lParam) {
    BrowserEnumCtx* ctx = reinterpret_cast<BrowserEnumCtx*>(lParam);
    RECT r = {0};
    BrowserFamily family = BrowserFamily::Chromium;
    DWORD pid = 0;
    if (!TryGetUsableBrowserRect(hwnd, r, true, ctx->targetMode, ctx->customList, &family, &pid)) {
        return TRUE;
    }
    for (const auto& edge : *ctx->edges) {
        if (edge.hwnd == hwnd) {
            return TRUE; // Already tracked
        }
    }
    BrowserWindowState edge = {};
    edge.hwnd = hwnd;
    edge.overlay = NULL;
    edge.memDC = NULL;
    edge.bitmap = NULL;
    edge.defaultBitmap = NULL;
    edge.bitmapBits = NULL;
    edge.bitmapW = 0;
    edge.bitmapH = 0;
    edge.lastAppliedAlpha = -1;
    edge.lastAppliedColorMode = -1;
    edge.lastAppliedFeather = false;
    edge.lastAppliedStripPosition = -1;
    edge.hasAppliedRect = false;
    edge.overlayVisible = false;
    edge.pid = pid;
    edge.family = family;
    edge.dpi = GetWindowDpiFast(hwnd);
    edge.usableCached = true;
    edge.occluded = false;
    edge.stripPosition = ctx->stripParams.stripPosition;
    edge.overlayColorMode = 0;
    edge.featherEnabled = true;
    edge.keyboardWakeUntil = 0;
    edge.currentAlpha = 0.0;
    edge.lastTarget = -1.0;
    edge.animStartAlpha = 0.0;
    edge.animStartTime = ctx->now;
    edge.lastState = FadeState::Active;
    edge.lastHoverTime = 0;
    edge.hasHovered = false;
    if (UpdateBrowserStripRect(edge, ctx->stripParams)) {
        ctx->edges->push_back(edge);
    }
    return TRUE;
}

void SyncBrowserWindows(std::vector<BrowserWindowState>& edges, ULONGLONG now,
                        const BrowserStripParams& stripParams, int targetMode,
                        const std::vector<std::wstring>* customList) {
    PruneInvalidBrowserWindows(edges);
    BrowserEnumCtx ctx = {&edges, now, stripParams, targetMode, customList};
    EnumWindows(EnumBrowserWindowProc, reinterpret_cast<LPARAM>(&ctx));
}

// 1 Hz 維護：淘汰不再符合適用模式的視窗、刷新 DPI/cloaked 快取、計算遮擋
void RefreshBrowserWindows(std::vector<BrowserWindowState>& browsers,
                           const BrowserStripParams& stripParams, int targetMode,
                           const std::vector<std::wstring>* customList) {
    for (auto it = browsers.begin(); it != browsers.end(); ) {
        const ProcessInfo* info = GetProcessInfo(it->pid);
        if (!info || !IsTargetBrowserProcess(*info, targetMode, customList)) {
            DestroyBrowserOverlay(*it);
            it = browsers.erase(it);
            continue;
        }
        UINT dpi = GetWindowDpiFast(it->hwnd);
        if (dpi != 0) {
            it->dpi = dpi;
        }
        bool lightOk = UpdateBrowserStripRect(*it, stripParams);
        it->usableCached = lightOk && !IsWindowCloaked(it->hwnd);
        if (!lightOk) {
            it->windowRect = RECT{0, 0, 0, 0};
        }
        ++it;
    }

    HWND hForeground = GetForegroundWindow();
    for (size_t i = 0; i < browsers.size(); ++i) {
        browsers[i].occluded = false;
        if (IsRectEmpty(&browsers[i].windowRect)) {
            continue;
        }
        LONGLONG areaI = (LONGLONG)(browsers[i].windowRect.right - browsers[i].windowRect.left) *
                         (LONGLONG)(browsers[i].windowRect.bottom - browsers[i].windowRect.top);
        for (size_t j = 0; j < browsers.size(); ++j) {
            if (j == i || IsRectEmpty(&browsers[j].windowRect)) {
                continue;
            }
            if (!RectContains(browsers[j].windowRect, browsers[i].windowRect)) {
                continue;
            }
            LONGLONG areaJ =
                (LONGLONG)(browsers[j].windowRect.right - browsers[j].windowRect.left) *
                (LONGLONG)(browsers[j].windowRect.bottom - browsers[j].windowRect.top);
            if (areaJ > areaI || (areaJ == areaI && browsers[j].hwnd == hForeground)) {
                browsers[i].occluded = true;
                break;
            }
        }
    }
}

// --- WORKER LOOP ---
void WorkerLoop() {
    std::vector<TaskbarState> taskbars;
    std::vector<BrowserWindowState> browserWindows;
    LASTINPUTINFO lii = { sizeof(LASTINPUTINFO) };

    // Global State
    bool isDesktopFocused = true; // Assumed true if smart idle is off
    bool wasGloballyIdle = false;
    bool wasComboHeld = false; // Ctrl+L / Alt+D 鍵盤喚醒的按住狀態（邊緣偵測）
    ULONGLONG lastMaintenanceUpdate = 0;

    // Local snapshot variables
    bool enableIdleFade;
    bool smartIdle;
    bool hideDesktopIcons;
    bool perMonitorHover;
    bool enableBrowserFade;
    DWORD idleTimeoutMs;
    int fadeDuration;
    int idleFadeDuration;
    int frameTimeMs;
    double targetDimAlpha;
    int hoverFadeDelayMs;
    int browserStripSize;
    int browserTargetMode;
    std::shared_ptr<const std::vector<std::wstring>> browserCustomProcesses;
    int browserStripPosition;
    int browserWakeMargin;
    int browserHoverFadeDelay;
    int browserFadeDuration;
    bool wakeWhenCursorInBrowserWindow;
    bool onlyWhenMaximized;
    bool dimBackgroundBrowsers;
    bool suspendWhilePopupOpen;
    bool browserIdleToBlack;
    bool browserFeatherEdge;
    int browserOverlayColor;
    double targetBrowserDimAlpha;

    while (!g_stopThread) {
        // 0. Settings Snapshot
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            enableIdleFade = g_cache.enableIdleFade;
            smartIdle = g_cache.smartIdle;
            hideDesktopIcons = g_cache.hideDesktopIcons;
            perMonitorHover = g_cache.perMonitorHover;
            idleTimeoutMs = g_cache.idleTimeoutMs;
            fadeDuration = g_cache.fadeDuration;
            idleFadeDuration = g_cache.idleFadeDuration;
            frameTimeMs = g_cache.frameTimeMs;
            targetDimAlpha = g_cache.targetDimAlpha;
            hoverFadeDelayMs = g_cache.hoverFadeDelayMs;
            enableBrowserFade = g_cache.enableBrowserFade;
            browserStripSize = g_cache.browserStripSize;
            browserTargetMode = g_cache.browserTargetMode;
            browserCustomProcesses = g_cache.customBrowserProcesses;
            browserStripPosition = g_cache.browserStripPosition;
            browserWakeMargin = g_cache.browserWakeMargin;
            browserHoverFadeDelay = g_cache.browserHoverFadeDelay;
            browserFadeDuration = g_cache.browserFadeDuration;
            wakeWhenCursorInBrowserWindow = g_cache.wakeWhenCursorInBrowserWindow;
            onlyWhenMaximized = g_cache.onlyWhenMaximized;
            dimBackgroundBrowsers = g_cache.dimBackgroundBrowsers;
            suspendWhilePopupOpen = g_cache.suspendWhilePopupOpen;
            browserIdleToBlack = g_cache.browserIdleToBlack;
            browserFeatherEdge = g_cache.browserFeatherEdge;
            browserOverlayColor = g_cache.browserOverlayColor;
            targetBrowserDimAlpha = g_cache.targetBrowserDimAlpha;
        }

        // If user turned off HideDesktopIcons while icons were hidden by us, restore immediately
        if (!hideDesktopIcons && g_weHidIcons) {
            HWND hIcons = GetDesktopListView();
            if (hIcons) {
                ShowWindow(hIcons, SW_SHOW);
            }
            g_weHidIcons = false;
        }

        ULONGLONG now = GetTickCount64();

        // 1. Discovery & Recovery
        // Prune disconnected/destroyed taskbars without disrupting remaining monitors
        PruneInvalidTaskbars(taskbars);

        if (taskbars.empty()) {
            SyncTaskbars(taskbars, now);

            if (taskbars.empty()) {
                // Prevent CPU spin if no taskbars found (e.g. Explorer restarting)
                std::this_thread::sleep_for(std::chrono::milliseconds(250));
                continue;
            }

            lastMaintenanceUpdate = now;
        }

        // 2. Maintenance: Hot-Plug Discovery, Geometry, Style Self-Healing & Smart Idle (1Hz Timer)
        if (now - lastMaintenanceUpdate >= 1000) {
            // Detect hot-plugged monitors or delayed secondary taskbars
            SyncTaskbars(taskbars, now);

            // Discover newly opened browser windows (and drop closed ones)
            PruneInvalidBrowserWindows(browserWindows);
            if (enableBrowserFade) {
                BrowserStripParams stripParams = {browserStripSize, browserStripPosition,
                                                  onlyWhenMaximized};
                SyncBrowserWindows(browserWindows, now, stripParams, browserTargetMode,
                                   browserCustomProcesses.get());
                RefreshBrowserWindows(browserWindows, stripParams, browserTargetMode,
                                      browserCustomProcesses.get());
            }

            for (auto& bar : taskbars) {
                if (IsWindow(bar.hwnd)) {
                    RECT r = {0};
                    if (GetWindowRect(bar.hwnd, &r) && !IsRectEmpty(&r)) {
                        bar.rect = r;
                    }

                    // Self-heal if Explorer or another mod stripped WS_EX_LAYERED while resting
                    if (bar.isLayered) {
                        LONG_PTR exStyle = GetWindowLongPtr(bar.hwnd, GWL_EXSTYLE);
                        if (!(exStyle & WS_EX_LAYERED)) {
                            bar.isLayered = false;
                            bar.isTransparent = (exStyle & WS_EX_TRANSPARENT) != 0;
                            bar.lastAlpha = -1;
                            UpdateBarOpacity(bar, RoundAlpha(bar.currentAlpha));
                        }
                    }
                }
            }

            // Only check foreground window if Smart Idle is enabled
            if (smartIdle) {
                HWND hForeground = GetForegroundWindow();
                if (hForeground) {
                    WCHAR szClass[64];
                    if (GetClassNameW(hForeground, szClass, 64)) {
                        // Check if focused window is the Desktop or any Taskbar
                        isDesktopFocused = (wcscmp(szClass, L"Progman") == 0 ||
                                            wcscmp(szClass, L"WorkerW") == 0 ||
                                            wcscmp(szClass, L"Shell_TrayWnd") == 0 ||
                                            wcscmp(szClass, L"Shell_SecondaryTrayWnd") == 0);
                    } else {
                        isDesktopFocused = true;
                    }
                } else {
                    isDesktopFocused = true;
                }
            } else {
                isDesktopFocused = true; // Always allow idle if smart check disabled
            }

            lastMaintenanceUpdate = now;
        }

        // 3. Global Input, Idle State & Desktop Icons
        DWORD idleTime = 0;
        if (GetLastInputInfo(&lii)) {
            // Read tick count after GetLastInputInfo and use signed 32-bit math
            // to safely handle both 49.7-day rollover and concurrent input races
            LONG elapsedInput = (LONG)(GetTickCount() - lii.dwTime);
            if (elapsedInput > 0) {
                idleTime = (DWORD)elapsedInput;
            }
        }

        bool isGloballyIdle = (enableIdleFade && idleTime > idleTimeoutMs && isDesktopFocused);

        // Hide / Restore Desktop Icons on global idle transitions
        if (isGloballyIdle != wasGloballyIdle) {
            if (isGloballyIdle) {
                if (hideDesktopIcons) {
                    HWND hIcons = GetDesktopListView();
                    if (hIcons) {
                        // Only hide them (and set the flag) if they are currently visible natively
                        if (IsWindowVisible(hIcons)) {
                            ShowWindow(hIcons, SW_HIDE);
                            g_weHidIcons = true;
                        } else {
                            g_weHidIcons = false;
                        }
                    }
                }
            } else if (g_weHidIcons) {
                // Waking up: Only show them if we were the ones who hid them
                HWND hIcons = GetDesktopListView();
                if (hIcons) {
                    ShowWindow(hIcons, SW_SHOW);
                }
                g_weHidIcons = false;
            }
            wasGloballyIdle = isGloballyIdle;
        }

        POINT pt = {0};
        GetCursorPos(&pt);

        bool anyHovering = false;
        if (!perMonitorHover) {
            for (const auto& bar : taskbars) {
                if (PtInRect(&bar.rect, pt)) {
                    anyHovering = true;
                    break;
                }
            }
        }

        // 4. Per-Taskbar State Machine & Animation (Stateful Cubic Ease-Out)
        bool anyAnimating = false;

        for (auto& bar : taskbars) {
            bool isBarHovering = perMonitorHover ? (PtInRect(&bar.rect, pt) != 0) : anyHovering;

            if (isBarHovering) {
                bar.lastHoverTime = now;
                bar.hasHovered = true;
            }

            FadeState targetState = FadeState::Dimmed;

            // Idle ALWAYS takes priority and is never delayed
            if (isGloballyIdle) {
                targetState = FadeState::Idle;
            } else if (isBarHovering) {
                targetState = FadeState::Active;
            } else if (bar.hasHovered && (now - bar.lastHoverTime) < (ULONGLONG)hoverFadeDelayMs) {
                // Cursor recently left this taskbar - hold at active until the
                // hover-fade delay elapses, then fall through to Dimmed
                targetState = FadeState::Active;
            }

            // Force geometry refresh on state change to ensure hover rect is accurate
            // (Does not reset lastMaintenanceUpdate so 1Hz discovery/SmartIdle cannot be starved)
            if (targetState != bar.lastState) {
                if (IsWindow(bar.hwnd)) {
                    RECT r = {0};
                    if (GetWindowRect(bar.hwnd, &r) && !IsRectEmpty(&r)) {
                        bar.rect = r;
                    }
                }
                bar.lastState = targetState;
            }

            // Target Alpha Calculation
            double target = 255.0;
            int duration = fadeDuration;

            switch (targetState) {
                case FadeState::Active:
                    target = 255.0;
                    duration = fadeDuration;
                    break;
                case FadeState::Idle:
                    target = 0.0;
                    duration = idleFadeDuration;
                    break;
                case FadeState::Dimmed:
                    target = targetDimAlpha;
                    duration = fadeDuration;
                    break;
            }

            // Exact float comparison (target only takes predefined values)
            if (target != bar.lastTarget) {
                bar.lastTarget = target;
                bar.animStartAlpha = bar.currentAlpha;
                bar.animStartTime = now;
            }

            double dist = std::abs(bar.currentAlpha - target);

            // SNAP THRESHOLD: 1.0 (Prevents sub-pixel CPU churn)
            if (dist >= 1.0) {
                anyAnimating = true;

                ULONGLONG elapsed = now - bar.animStartTime;

                if (elapsed >= (ULONGLONG)duration) {
                    bar.currentAlpha = target;
                } else {
                    double t = ClampVal((double)elapsed / (double)duration, 0.0, 1.0);
                    double invT = 1.0 - t;
                    double ease = 1.0 - (invT * invT * invT);

                    bar.currentAlpha = bar.animStartAlpha + ((target - bar.animStartAlpha) * ease);
                }

                UpdateBarOpacity(bar, RoundAlpha(bar.currentAlpha));
            } else {
                // Snap to exact target (also initializes opacity on newly discovered bars)
                if (bar.currentAlpha != target || bar.lastAlpha == -1) {
                    bar.currentAlpha = target;
                    UpdateBarOpacity(bar, RoundAlpha(bar.currentAlpha));
                }
            }
        }

        // 4b. Per-Browser-Window State Machine & Animation (same rules as the
        // taskbar, but the overlay alpha is inverted: 0 = clear, 255 = black)
        if (enableBrowserFade) {
            HWND hForeground = GetForegroundWindow();
            RECT fgRect = {0};
            bool hasFgRect = hForeground && GetWindowRect(hForeground, &fgRect) && !IsRectEmpty(&fgRect);

            // Keyboard wake edge (Ctrl+L / Alt+D focuses the address bar in
            // most browsers): hold the foreground browser clear for 15 s.
            bool comboHeld =
                ((GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState('L') & 0x8000)) ||
                ((GetAsyncKeyState(VK_MENU) & 0x8000) && (GetAsyncKeyState('D') & 0x8000));
            bool comboPressed = comboHeld && !wasComboHeld;
            wasComboHeld = comboHeld;

            for (auto& browser : browserWindows) {
                if (!IsWindow(browser.hwnd)) {
                    // Window closed while dimmed: take its overlay down now.
                    DestroyBrowserOverlay(browser);
                    continue;
                }

                BrowserStripParams stripParams = {browserStripSize, browserStripPosition,
                                                  onlyWhenMaximized};
                bool usable = UpdateBrowserStripRect(browser, stripParams) && browser.usableCached;

                const ProcessInfo* info = GetProcessInfo(browser.pid);
                bool isTarget = info && IsTargetBrowserProcess(*info, browserTargetMode,
                                                               browserCustomProcesses.get());
                bool isForeground =
                    hForeground &&
                    (hForeground == browser.hwnd || GetAncestor(hForeground, GA_ROOT) == browser.hwnd);
                bool isPopupForeground =
                    hForeground && hForeground != browser.hwnd && isForeground;

                bool fgBlocksStrip = hasFgRect && !isForeground &&
                                     RectsIntersect(fgRect, browser.topRect);
                bool showable =
                    usable && isTarget &&
                    (isForeground ||
                     (dimBackgroundBrowsers && !browser.occluded && !fgBlocksStrip));

                if (!showable) {
                    // Not shown / not usable: hide instantly so the overlay
                    // can never linger over another application.
                    browser.currentAlpha = 0.0;
                    browser.lastTarget = -1.0;
                    browser.hasHovered = false;
                    browser.lastState = FadeState::Active;
                    ApplyBrowserOverlay(browser, 0);
                    continue;
                }

                if (comboPressed && isForeground) {
                    browser.keyboardWakeUntil = now + 15000;
                }

                // Wake area: the strip expanded by the wake margin toward
                // the page content, optionally the whole window.
                RECT wakeRect = browser.topRect;
                int marginPx = MulDiv(browserWakeMargin, (int)browser.dpi, 96);
                if (marginPx > 0) {
                    if (browserStripPosition == 1) {
                        wakeRect.right += marginPx;
                    } else {
                        wakeRect.bottom += marginPx;
                    }
                    if (wakeRect.right > browser.windowRect.right) wakeRect.right = browser.windowRect.right;
                    if (wakeRect.bottom > browser.windowRect.bottom) wakeRect.bottom = browser.windowRect.bottom;
                }
                bool isHovering = PtInRect(&wakeRect, pt) != 0;
                if (wakeWhenCursorInBrowserWindow && PtInRect(&browser.windowRect, pt)) {
                    isHovering = true;
                }
                if (isHovering) {
                    browser.lastHoverTime = now;
                    browser.hasHovered = true;
                }

                int effectiveHoverDelay =
                    browserHoverFadeDelay < 0 ? hoverFadeDelayMs : browserHoverFadeDelay;
                int effectiveFadeDuration =
                    browserFadeDuration < 0 ? fadeDuration : browserFadeDuration;

                FadeState targetState = FadeState::Dimmed;
                if (isGloballyIdle) {
                    targetState = FadeState::Idle;
                } else if (suspendWhilePopupOpen && isPopupForeground) {
                    targetState = FadeState::Active;
                } else if (now < browser.keyboardWakeUntil) {
                    targetState = FadeState::Active;
                } else if (isHovering) {
                    targetState = FadeState::Active;
                } else if (browser.hasHovered &&
                           (now - browser.lastHoverTime) < (ULONGLONG)effectiveHoverDelay) {
                    targetState = FadeState::Active;
                }
                browser.lastState = targetState;

                double target = 0.0;
                int duration = effectiveFadeDuration;
                switch (targetState) {
                    case FadeState::Active:
                        target = 0.0;
                        duration = effectiveFadeDuration;
                        break;
                    case FadeState::Idle:
                        target = browserIdleToBlack ? 255.0 : targetBrowserDimAlpha;
                        duration = browserIdleToBlack ? idleFadeDuration : effectiveFadeDuration;
                        break;
                    case FadeState::Dimmed:
                        target = targetBrowserDimAlpha;
                        duration = effectiveFadeDuration;
                        break;
                }

                if (target != browser.lastTarget) {
                    browser.lastTarget = target;
                    browser.animStartAlpha = browser.currentAlpha;
                    browser.animStartTime = now;
                }

                double dist = std::abs(browser.currentAlpha - target);
                if (dist >= 1.0) {
                    anyAnimating = true;

                    ULONGLONG elapsed = now - browser.animStartTime;
                    if (elapsed >= (ULONGLONG)duration) {
                        browser.currentAlpha = target;
                    } else {
                        double t = ClampVal((double)elapsed / (double)duration, 0.0, 1.0);
                        double invT = 1.0 - t;
                        double ease = 1.0 - (invT * invT * invT);
                        browser.currentAlpha =
                            browser.animStartAlpha + ((target - browser.animStartAlpha) * ease);
                    }
                } else {
                    browser.currentAlpha = target;
                }

                browser.stripPosition = browserStripPosition;
                browser.overlayColorMode = browserOverlayColor;
                browser.featherEnabled = browserFeatherEdge;

                // Always apply: the helper early-outs when alpha and rect
                // are unchanged, and this keeps the overlay glued to the
                // browser window while it is moved/resized.
                ApplyBrowserOverlay(browser, RoundAlpha(browser.currentAlpha));
            }
        } else {
            for (auto& browser : browserWindows) {
                if (browser.overlayVisible) {
                    browser.currentAlpha = 0.0;
                    browser.lastTarget = -1.0;
                    browser.hasHovered = false;
                    ApplyBrowserOverlay(browser, 0);
                }
            }
        }

        // 5. Dynamic Sleep
        if (anyAnimating) {
            std::this_thread::sleep_for(std::chrono::milliseconds(frameTimeMs));
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(66));
        }
    }

    // The worker thread owns the overlay windows: destroy them here, on
    // this thread, before WhTool_ModUninit() joins us.
    for (auto& edge : browserWindows) {
        DestroyBrowserOverlay(edge);
    }
}

// --- ENTRY POINTS ---

BOOL WhTool_ModInit() {
    LoadSettings();
    g_stopThread = false;
    g_workerThread.emplace(WorkerLoop);
    return TRUE;
}

void WhTool_ModUninit() {
    g_stopThread = true;
    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();

    RestoreTaskbarStyle(FindWindowW(L"Shell_TrayWnd", NULL));
    HWND hSec = NULL;
    while ((hSec = FindWindowExW(NULL, hSec, L"Shell_SecondaryTrayWnd", NULL)) != NULL) {
        RestoreTaskbarStyle(hSec);
    }

    // Ensure desktop icons are visible when mod unloads,
    // but only if we were the ones who hid them!
    if (g_weHidIcons) {
        HWND hIcons = GetDesktopListView();
        if (hIcons && !IsWindowVisible(hIcons)) {
            ShowWindow(hIcons, SW_SHOW);
        }
        g_weHidIcons = false;
    }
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
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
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
