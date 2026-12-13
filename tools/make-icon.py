#!/usr/bin/env python3
"""產生 TaskbarFade.ico（與預覽圖 preview.png）。

設計：深藍圓角底 + 淺色瀏覽器視窗，頂部是標籤/網址列，
右下角的月亮代表「變暗 / OLED 保護」。
需要 Pillow。用法: python tools/make-icon.py
"""
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
OUT_ICO = ROOT / "standalone" / "TaskbarFade.ico"
OUT_PNG = ROOT / "standalone" / "icon-preview.png"

S = 256


def rounded(draw, box, radius, **kw):
    draw.rounded_rectangle(box, radius=radius, **kw)


def main() -> None:
    img = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)

    # 深藍圓角底
    rounded(d, [6, 6, 250, 250], 54, fill=(30, 38, 53, 255))
    # 底部極淡的水平線（象徵工作列）
    rounded(d, [52, 214, 204, 224], 5, fill=(110, 126, 160, 255))

    # 瀏覽器視窗本體（淺色，圓角）
    win = [38, 52, 218, 206]
    rounded(d, win, 16, fill=(220, 228, 242, 255))
    # 上方標籤/網址列（蓋掉本體上緣，下緣切齊）
    strip = [38, 52, 218, 104]
    rounded(d, strip, 16, fill=(104, 126, 168, 255))
    d.rectangle([38, 88, 218, 104], fill=(104, 126, 168, 255))
    # 網址列膠囊
    rounded(d, [86, 66, 204, 90], 12, fill=(242, 245, 250, 255))
    # 左側小圓點（標籤頁圖示示意）
    for cx in (54, 70):
        d.ellipse([cx - 5, 73, cx + 5, 83], fill=(235, 240, 248, 255))

    # 月亮（右下）
    d.ellipse([156, 128, 208, 180], fill=(255, 201, 77, 255))
    d.ellipse([170, 120, 216, 166], fill=(220, 228, 242, 255))

    # 左下兩條漸淡短線（象徵變暗的內容）
    rounded(d, [56, 132, 128, 142], 5, fill=(150, 164, 192, 255))
    rounded(d, [56, 152, 104, 162], 5, fill=(178, 190, 212, 255))

    img.save(OUT_PNG)
    img.save(
        OUT_ICO,
        format="ICO",
        sizes=[(256, 256), (128, 128), (64, 64), (48, 48), (32, 32), (16, 16)],
    )
    print(f"wrote {OUT_ICO} and {OUT_PNG}")


if __name__ == "__main__":
    main()
