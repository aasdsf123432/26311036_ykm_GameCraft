# UI 이미지 생성 스크립트 -> Texture/ui/*.png
# 실행: python tools/make_ui.py  (Pillow 필요)
# 이미지를 직접 그려 교체하고 싶으면 같은 파일 이름/크기로 덮어쓰면 된다.
import os
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "Texture", "ui")
os.makedirs(OUT, exist_ok=True)
FD = "/usr/share/fonts/truetype/dejavu/"
BOLD = FD + "DejaVuSans-Bold.ttf"
MONO = FD + "DejaVuSansMono-Bold.ttf"

def font(path, size): return ImageFont.truetype(path, size)

def text_img(name, w, h, lines, align="center"):
    """lines: [(text, fontpath, size, color, y_center)] — 그림자 포함"""
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    for text, fp, size, color, yc in lines:
        f = font(fp, size)
        tw = d.textlength(text, font=f)
        x = (w - tw) / 2 if align == "center" else 2
        y = yc - size * 0.6
        d.text((x + 3, y + 3), text, font=f, fill=(0, 0, 0, 200))
        d.text((x, y), text, font=f, fill=color)
    img.save(os.path.join(OUT, name))

GOLD = (255, 216, 74, 255); WHITE = (255, 255, 255, 255); PALE = (221, 230, 255, 255)
YEL = (255, 224, 102, 255); GRAY = (170, 187, 221, 255)

# ---- 타이틀 화면 ----
text_img("title.png",       600, 110, [("METEOR RUN", BOLD, 80, GOLD, 55)])
text_img("subtitle.png",    720, 34,  [("Dodge the meteors, grab the coins, survive 75 seconds!", BOLD, 22, PALE, 17)])
text_img("press_enter.png", 460, 48,  [("PRESS ENTER TO START", BOLD, 34, WHITE, 24)])
text_img("controls.png",    720, 32,  [("Move: Arrow keys / WASD     Pause: P     Quit: ESC", BOLD, 20, GRAY, 16)])

# ---- 스테이지 시작 배너 (640x130) ----
subs = ["Dodge the meteors!", "Meteors are coming from the sides!", "Homing comets and meteor showers!"]
for i, s in enumerate(subs, 1):
    text_img(f"stage{i}.png", 640, 130, [(f"STAGE {i}", BOLD, 72, YEL, 50), (s, BOLD, 30, WHITE, 110)])

# ---- HUD ----
Image.new("RGBA", (800, 44), (0, 0, 0, 153)).save(os.path.join(OUT, "hud_top.png"))
for name, label, col in [("lbl_stage", "STAGE", YEL), ("lbl_time", "TIME", WHITE), ("lbl_coin", "COIN", GOLD), ("lbl_score", "SCORE", WHITE)]:
    text_img(name + ".png", 84, 24, [(label, BOLD, 18, col, 12)], align="left")
Image.new("RGBA", (760, 8), (255, 255, 255, 102)).save(os.path.join(OUT, "progress_bg.png"))
Image.new("RGBA", (760, 8), (102, 204, 255, 255)).save(os.path.join(OUT, "progress_fill.png"))

# ---- 숫자 스프라이트 시트: 0~9 (셀 16x24) ----
DW, DH = 16, 24
sheet = Image.new("RGBA", (DW * 10, DH), (0, 0, 0, 0))
d = ImageDraw.Draw(sheet); f = font(MONO, 22)
for n in range(10):
    t = str(n); tw = d.textlength(t, font=f)
    x = n * DW + (DW - tw) / 2
    d.text((x + 1, 1 + 1), t, font=f, fill=(0, 0, 0, 200))
    d.text((x, 1), t, font=f, fill=(255, 255, 255, 255))
sheet.save(os.path.join(OUT, "digits.png"))

# ---- 일시정지 (800x600 전체 화면 오버레이) ----
ov = Image.new("RGBA", (800, 600), (0, 0, 0, 136))
d = ImageDraw.Draw(ov)
for text, size, yc, col in [("PAUSED", 72, 270, WHITE), ("Press P to resume", 22, 345, (221, 221, 221, 255))]:
    f = font(BOLD, size); tw = d.textlength(text, font=f)
    d.text(((800 - tw) / 2 + 3, yc - size * 0.6 + 3), text, font=f, fill=(0, 0, 0, 200))
    d.text(((800 - tw) / 2, yc - size * 0.6), text, font=f, fill=col)
ov.save(os.path.join(OUT, "pause.png"))

# ---- 결과 패널 (500x340): 제목 + 항목 이름이 그려져 있고, 값은 숫자 이미지로 채운다 ----
def panel(name, title, tcol):
    img = Image.new("RGBA", (500, 340), (0, 0, 0, 170))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 499, 339], outline=(255, 255, 255, 90), width=2)
    f = font(BOLD, 72); tw = d.textlength(title, font=f)
    d.text(((500 - tw) / 2 + 3, 20 + 3), title, font=f, fill=(0, 0, 0, 200))
    d.text(((500 - tw) / 2, 20), title, font=f, fill=tcol)
    for label, yc, size, col in [("SCORE", 150, 34, WHITE), ("BEST", 205, 24, GOLD), ("COINS", 245, 24, PALE), ("SURVIVED (sec)", 285, 24, PALE)]:
        f2 = font(BOLD, size)
        d.text((50, yc - size * 0.6), label, font=f2, fill=col)
    img.save(os.path.join(OUT, name))
panel("panel_clear.png", "CLEAR!", (102, 255, 153, 255))
panel("panel_over.png", "GAME OVER", (255, 102, 102, 255))
text_img("play_again.png", 420, 36, [("Press ENTER to play again", BOLD, 22, WHITE, 18)])
print("ui done:", sorted(os.listdir(OUT)))
