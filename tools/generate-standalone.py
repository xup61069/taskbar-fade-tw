#!/usr/bin/env python3
"""從 Windhawk 模組原始碼產生單檔版 TaskbarFade.cpp。

以 taskbar-fade-fork.wh.cpp 的核心邏輯為基礎，插入 standalone-shim.inc
（設定 shim）並在結尾加上 standalone-main.inc（托盤/自啟/WinMain），
去掉 Windhawk 專用樣板。請勿直接改產生的 TaskbarFade.cpp；
改模組原始碼後重新執行本腳本。

用法: python tools/generate-standalone.py
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MOD = ROOT / "taskbar-fade-fork.wh.cpp"
SHIM = ROOT / "standalone" / "standalone-shim.inc"
MAIN = ROOT / "standalone" / "standalone-main.inc"
OUT = ROOT / "standalone" / "TaskbarFade.cpp"

HEADER = """// 工作列與瀏覽器工具列自動變暗（單檔開機自啟版）
// 本檔案由 tools/generate-standalone.py 自 taskbar-fade-fork.wh.cpp 及
// standalone/*.inc 產生，請勿直接編輯；修改請回到模組原始碼再重新產生。
// 編譯方式見 standalone/build.ps1。
"""

BOILERPLATE_MARKER = "// --- WINDHAWK TOOL BOILERPLATE (DO NOT EDIT) ---"
LOGIC_MARKER = "// --- MOD LOGIC ---"


def main() -> None:
    source = MOD.read_text(encoding="utf-8")
    start = source.index("#include <windows.h>")
    end = source.index(BOILERPLATE_MARKER)
    core = source[start:end].rstrip() + "\n"

    shim = SHIM.read_text(encoding="utf-8").rstrip() + "\n"
    if LOGIC_MARKER not in core:
        raise SystemExit("找不到 MOD LOGIC 標記，模組原始碼格式可能已改變")
    core = core.replace(LOGIC_MARKER, shim + "\n" + LOGIC_MARKER, 1)

    main_inc = MAIN.read_text(encoding="utf-8").rstrip() + "\n"
    OUT.write_text(HEADER + core + "\n" + main_inc, encoding="utf-8", newline="\n")
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
