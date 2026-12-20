# 工作列與瀏覽器工具列自動變暗

滑鼠閒置時，自動變暗 Windows 工作列，並可同時變暗瀏覽器上方的**標籤列、網址列與工具列圖示**，減少視覺干擾、預防 OLED 螢幕燒屏。滑鼠移回工具列立刻喚醒，點擊永遠穿透覆蓋層到達瀏覽器。

![Windhawk 設定頁面（台灣繁中版）](docs/windhawk-settings.png)

*上圖：Windhawk 設定頁面，所有設定皆有台灣繁體中文說明。*

## 功能特色

* **工作列閒置變暗 / 閒置隱藏**：可設定透明程度、逾時秒數與淡出速度；也可讓桌面圖示在閒置時一起消失。
* **立即喚醒**：滑鼠移到工作列或瀏覽器工具列、接近螢幕邊緣，或按下瀏覽器定位網址列的快捷鍵（`Ctrl+L` / `Alt+D`）都會立即恢復亮度。
* **多瀏覽器支援**：
  * Chromium 家族：Microsoft Edge、Google Chrome、Brave、Opera、Opera GX、Vivaldi、Arc、Thorium、Supermium、CatsXP、Yandex Browser 等
  * Firefox 家族：Mozilla Firefox、Zen Browser、LibreWolf、Waterfox、Floorp、Mercury 等
  * 也可只套用 Edge，或以自訂處理序清單套用到任何瀏覽器（含其他 Chromium 衍生版）。
* **左側直式工具列**：垂直分頁或側邊欄在左側時，可改變暗左側直條。
* **彈窗保護**：瀏覽器選單、擴充功能彈窗等子視窗在前景時自動暫停變暗。
* **背景瀏覽器也可變暗**：第二台螢幕上可見的瀏覽器視窗也能套用（含遮擋檢查，不會蓋到前景程式）。
* **喚醒邊距、專用延遲/速度、僅最大化、游標在視窗內喚醒、閒置不全黑、邊緣羽化、覆蓋顏色（純黑/深灰/深藍灰）** 等細部設定。
* **事件驅動高效能核心**：以 WinEvent 追蹤前景、位置、顯示、隱藏、最小化與虛擬桌面狀態；低速維護掃描只作自我修復。靜止與動畫期間不再反覆列舉視窗、開啟處理序或查詢 DPI／cloaked。Raw Input 與位置事件會合併更新，覆蓋層只在尺寸、樣式或 alpha 實際改變時寫入像素。不注入瀏覽器處理序、不攔截訊息，瀏覽器本身不受影響。
* **設定 UI（單檔版）**：托盤右鍵選「設定...」即可在圖形介面調整全部工作列與瀏覽器設定，套用後立即生效（寫入同目錄 `TaskbarFade.ini`）。

## 兩種用法

### A. Windhawk 模組版

1. 安裝 [Windhawk](https://windhawk.net/)。
2. 在 Windhawk 中以「從檔案安裝」（Install from file）選擇本倉庫的 `taskbar-fade-fork.wh.cpp`，或貼到模組編輯器後套用（Apply）。
3. 在模組設定頁調整：工作列透明度、閒置逾時、瀏覽器變暗程度、工具列範圍大小（0=依瀏覽器家族自動）、適用瀏覽器模式等。所有設定的中文說明都顯示在 Windhawk UI 上。

> 注意：此 fork 的模組 id（`taskbar-fade-fork`）與原版 `taskbar-fade` 不同，兩者不要同時啟用。

### B. 單檔開機自啟版（推薦，無需 Windhawk）

到 [Releases](https://github.com/xup61069/taskbar-fade-tw/releases) 下載最新的 `TaskbarFade.exe`（單一檔案、靜態連結，無任何相依 DLL）。

1. 直接執行 `TaskbarFade.exe`：會註冊「開機自動啟動」（登錄機碼 `HKCU\...\Run\TaskbarFadeTW`），並在系統托盤常駐。
2. 托盤圖示操作：
   * 左鍵雙擊：暫停 / 繼續變暗
   * 右鍵選單：暫停或繼續、設定...、重新載入設定、勾選/取消「開機自動啟動」、結束
3. 命令列參數：
   * `--no-autostart`：本次不註冊開機自動啟動
   * `--uninstall-autostart`：取消開機自動啟動後結束
   * `--quit`：優雅結束正在常駐的實例（還原工作列與覆蓋層）
   * `--settings`：啟動後直接開啟設定視窗
   * `--help`：顯示說明
4. 設定：托盤右鍵「設定...」開啟圖形介面（工作列與瀏覽器全部設定），點「套用設定」即寫入同目錄 `TaskbarFade.ini` 並立即生效；也可手動編輯 ini（`[TaskbarFade]` 區段鍵名與 Windhawk 設定相同，見 `standalone/TaskbarFade.ini.example`）後在托盤點「重新載入設定」。沒有 ini 時使用內建預設值。

解除安裝：執行 `TaskbarFade.exe --quit` 結束常駐，再執行 `TaskbarFade.exe --uninstall-autostart` 取消自啟，或在托盤右鍵取消勾選「開機自動啟動」，最後刪除 exe 即可。

## 支援的瀏覽器與工具列範圍

瀏覽器的標籤列+網址列是瀏覽器自己畫的，沒有獨立視窗可直接變暗，本專案用一層可穿透點擊的黑色覆蓋層達成，原理適用於所有以單一頂層視窗繪製工具列的瀏覽器：

* Chromium 系：視窗類別 `Chrome_WidgetWin_1`，上方工具列自動高度 88px（@96 DPI）
* Firefox 系：視窗類別 `MozillaWindowClass`，上方自動高度 82px
* 左側模式自動寬度 56px

若有顯示收藏列，請把「工具列範圍大小」再加約 28；PWA/安裝式應用視窗只有一列工具列，請調小到約 48。全螢幕（F11）、最小化、其他虛擬桌面的視窗都不會套用。

## 注意事項

* 預設只有前景瀏覽器視窗會反應；開啟「背景瀏覽器也變暗」後，第二台螢幕等可見視窗也會套用，但被完全遮住的視窗不會顯示覆蓋層。
* 單檔版的預設值與 Windhawk 版相同（工作列透明度 50%、閒置 15 秒全黑、瀏覽器變暗 50% 等），要調整請用同目錄的 `TaskbarFade.ini`。

## 從原始碼建置

需求：Python 3、MinGW-w64 的 clang++（若已安裝 Windhawk，會自動使用其內附的編譯器）；圖示資源編譯需要 `windres` 或 Windows SDK 的 `rc.exe`（找不到時 build.ps1 會略過圖示仍可建置）。

```powershell
# （選用）重新產生圖示 TaskbarFade.ico（需要 Pillow）
python tools/make-icon.py

# 自動重新產生原始碼並編譯單檔 TaskbarFade.exe
# O3 + LTO、靜態連結，僅相依系統 DLL，含圖示資源
powershell -ExecutionPolicy Bypass -File standalone/build.ps1
```

`build.ps1` 會先執行 `tools/generate-standalone.py`，避免誤用舊的產生碼。產生的 `standalone/TaskbarFade.cpp` 由 `taskbar-fade-fork.wh.cpp` 核心邏輯 + `standalone/standalone-shim.inc`（設定 shim）+ `standalone/standalone-main.inc`（托盤/自啟/入口）組成；修改功能請改模組原始碼，請勿直接改產生的檔案。

## 高效能架構

v3 核心不再使用固定週期的忙碌輪詢。單一工作執行緒擁有控制視窗、全部覆蓋層與 WinEvent hooks，並以單一動態計時器協調輸入、維護與動畫期限；沒有工作時會阻塞在系統訊息迴圈。設定採版本化快照，只有設定變更時才複製與鎖定。詳見 [效能與架構說明](docs/PERFORMANCE.md)。

## 授權與致謝

MIT 授權，見 [LICENSE](LICENSE)。

原始 Windhawk 模組 [Taskbar Fade](https://github.com/lukvbp) 作者為 Lukvbp；本專案為其 fork 的台灣繁體中文版並擴充多瀏覽器支援與單檔自啟版，特此致謝原作者。
