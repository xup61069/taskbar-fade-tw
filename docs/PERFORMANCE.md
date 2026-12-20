# 效能與架構（v3）

## 重寫目標

v2 的主要成本不是睡眠時間，而是每次醒來後做的工作：即使畫面完全靜止，仍約每 66ms 對每個瀏覽器視窗查詢矩形、樣式、螢幕與全螢幕狀態；動畫時還會逐幀重填覆蓋層 DIB。v3 保留原有設定與行為，但把工作分成「事件」、「低速維護」、「輸入取樣」與「動畫」四種期限，避免在動畫幀重複做視窗探索。

## 執行模型

- 單一工作執行緒擁有隱藏控制視窗、所有 overlay、GDI 資源及 WinEvent hooks。
- 工作執行緒平常阻塞在 `GetMessageW`，不使用 `sleep_for` 忙碌迴圈。
- 一個動態主 timer 取最近期限：輸入安全取樣、2 秒維護，或動畫的 `TargetFPS` 幀間隔。
- Raw Input 滑鼠通知以 33ms 合併；註冊成功時一般輸入安全取樣降為 250ms，註冊失敗則退回 50ms。位置事件以 66ms 合併，且拖曳時會一併讀取輸入，避免重複喚醒。
- 鍵盤有獨立 50ms 輕量期限，並利用 `GetAsyncKeyState` 的 pressed-since-last-call 位元捕捉短按 Ctrl+L／Alt+D；鍵盤喚醒與 hover delay 的到期時間也會納入主 timer，不需等待下一次一般輸入取樣。
- 兩個 coalescing timer 都是單次排程；過期訊息若沒有 dirty、設定版本未變且期限未到，會直接忽略。
- `EVENT_SYSTEM_FOREGROUND`、視窗位置、建立／摧毀、顯示／隱藏、最小化與 cloaked 事件只做 dirty 標記並合併更新；已追蹤視窗的 hide／cloak 也會立即進入完整更新。視窗名稱由建立事件及低速維護處理，避免分頁標題更新造成密集掃描。
- `TaskbarCreated`、`WM_DISPLAYCHANGE` 與低速維護提供自我修復，因此漏掉單一事件也不會永久失效。
- overlay 只由擁有它的工作執行緒建立與銷毀；暫停、設定重載與結束都透過同一條關閉路徑釋放資源並還原工作列。

## 熱路徑不做什麼

在沒有視窗事件、設定變更或維護期限時，更新不會執行：

- `EnumWindows`
- `OpenProcess` / `QueryFullProcessImageNameW`
- `GetDpiForWindow`
- `DwmGetWindowAttribute`
- 全螢幕與 monitor 查詢
- 工作列或瀏覽器的矩形重新查詢

輸入取樣只更新游標、系統閒置時間與必要的快捷鍵狀態。設定使用版本化快照：每輪只讀一個 atomic revision，真正變更時才進入 mutex 並複製設定。

## Overlay 像素與 alpha

覆蓋層使用 top-down、premultiplied BGRA DIB，並以 `UpdateLayeredWindow` / `AC_SRC_ALPHA` 合成。像素只會在下列情況重寫：

- bitmap 尺寸改變
- DPI、位置、顏色或羽化設定改變
- 整數 alpha 實際改變

單純移動視窗但 alpha 不變時不會重填像素；靜止時若 alpha、矩形及樣式都相同，則完全不呼叫 `UpdateLayeredWindow`。開發期間曾實測以 `SourceConstantAlpha` 分離遮罩與動畫 alpha，但其雙重 alpha 路徑在測試機上成本較高，因此正式版使用單一 per-pixel alpha 路徑。

羽化寬度會限制在 strip 實際尺寸內，1px strip 不會因羽化而完全透明。若 ULW 失敗，constant-attribute fallback 會鎖存，避免後續每幀呼叫必然失敗的 ULW；顯示失敗也會立即隱藏回滾。

## 所有權與恢復

- 每個瀏覽器狀態以 `unique_ptr` 持有，overlay 的 HWND、HDC 與 HBITMAP 採 RAII 生命週期，避免 vector 搬移造成資源雙重擁有。
- 工作列記錄追蹤開始時的 `WS_EX_LAYERED` / `WS_EX_TRANSPARENT` 與 layered color key／alpha／flags；結束時只還原這些自有狀態，不抹掉其他 extended style。
- style 寫入會檢查 `SetLastError` / 回傳值，失敗不會被快取成成功，後續更新可重試。
- 桌面圖示只有在本程式實際隱藏時才會由本程式復原；閒置中變更設定也會立即重新協調。
- PID 查詢結果只在程序探索路徑使用；失敗結果不會被當成永久快取，十分鐘未再出現的成功項目會被淘汰。成功項目保有 query-only process handle，並以 `GetExitCodeProcess` 辨識原處理序是否結束，避免 PID reuse 誤用舊身分。
- 啟動有 handshake，控制視窗建立失敗會回報給托盤程式；停止時若視窗訊息失敗，會改用 thread message，避免無等待。

## 建置最佳化

`standalone/build.ps1` 預設使用：

- C++23、`-O3`、`-DNDEBUG`
- LTO（`-flto`）
- function/data sections 與 linker `--gc-sections`
- 靜態 C++ runtime，執行檔只依賴 Windows 系統 DLL
- `-Wall -Wextra -Wpedantic` 警告檢查

不使用 `-march=native`，Release 二進位檔仍可於其他 x64 Windows 機器執行。

## 量測方式

請在沒有其他 TaskbarFade 實例時，對相同機器、相同視窗配置分別執行：

```powershell
powershell -ExecutionPolicy Bypass -File tools/benchmark.ps1 `
  -ExePath <舊版 exe 路徑> -Label v2 -Seconds 30

powershell -ExecutionPolicy Bypass -File tools/benchmark.ps1 `
  -ExePath standalone/TaskbarFade.exe -Label v3 -Seconds 30
```

腳本以 `--no-autostart` 啟動，暖機後量測 process CPU time，最後用 `--quit` 優雅還原。`CpuMsPerSecond` 是平均每秒消耗的一個 CPU core 毫秒數，越小越好；此測試不包含一次性的視窗拖曳、動畫或 Explorer 重啟成本。建議至少跑三次取中位數，並另外觀察拖曳視窗及多螢幕情境。

開發時另以單一自訂瀏覽器 fixture 產生 60Hz 位置事件，排除其他瀏覽器與現有 Windhawk 模組。最終一次插桩對照中，舊版為 222 次主迴圈／173 次 ULW，新版為 217 次更新／179 次 ULW；新版同時移除這些更新中的程序、DPI 與全螢幕重查。Windows process CPU time 有 15.6ms 量化與背景負載誤差，因此不把單次 CPU 百分比當成跨機器保證。
