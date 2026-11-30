# 게임 리소스(스프라이트 시트, 효과음, BGM) 생성 스크립트
# 실행: python tools/make_assets.py  (Pillow, numpy 필요)
import math, random, wave, struct, os
from PIL import Image, ImageDraw, ImageFilter
import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TEX = os.path.join(ROOT, "Texture")
SND = os.path.join(ROOT, "sound")
random.seed(7)
SS = 4  # supersample

def sheet(frames, fw, fh, fn, name):
    img = Image.new("RGBA", (fw * frames, fh), (0, 0, 0, 0))
    for i in range(frames):
        big = Image.new("RGBA", (fw * SS, fh * SS), (0, 0, 0, 0))
        fn(ImageDraw.Draw(big), i, fw * SS, fh * SS)
        img.paste(big.resize((fw, fh), Image.LANCZOS), (i * fw, 0))
    img.save(os.path.join(TEX, name))

# ---------- player (ship, flame flicker 4 frames) ----------
def player(d, i, w, h):
    cx = w // 2
    flame = [0.55, 0.85, 0.65, 1.0][i]
    fl = int(h * 0.30 * flame)
    d.polygon([(cx - w*0.12, h*0.70), (cx + w*0.12, h*0.70), (cx, h*0.70 + fl)], fill=(255, 150, 40, 255))
    d.polygon([(cx - w*0.06, h*0.70), (cx + w*0.06, h*0.70), (cx, h*0.70 + fl*0.6)], fill=(255, 240, 150, 255))
    d.polygon([(cx - w*0.40, h*0.78), (cx - w*0.10, h*0.40), (cx - w*0.10, h*0.72)], fill=(70, 110, 200, 255))
    d.polygon([(cx + w*0.40, h*0.78), (cx + w*0.10, h*0.40), (cx + w*0.10, h*0.72)], fill=(70, 110, 200, 255))
    d.polygon([(cx, h*0.08), (cx + w*0.18, h*0.62), (cx + w*0.12, h*0.74), (cx - w*0.12, h*0.74), (cx - w*0.18, h*0.62)], fill=(215, 225, 240, 255), outline=(60, 70, 100, 255), width=SS)
    d.ellipse([cx - w*0.08, h*0.28, cx + w*0.08, h*0.50], fill=(60, 200, 255, 255), outline=(20, 80, 140, 255), width=SS)
sheet(4, 64, 64, player, "player.png")

# ---------- meteor (3 variants in one row, 64x64) ----------
def meteor(d, i, w, h):
    cx, cy = w / 2, h / 2
    n = 11 + i * 2
    r0 = w * (0.40 - i * 0.03)
    pts = []
    for k in range(n):
        a = 2 * math.pi * k / n
        r = r0 * random.uniform(0.82, 1.08)
        pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
    base = [(140, 100, 70), (120, 110, 105), (150, 85, 60)][i]
    d.polygon(pts, fill=base + (255,), outline=(60, 40, 30, 255), width=SS)
    for _ in range(4):
        x = cx + random.uniform(-r0 * 0.5, r0 * 0.5)
        y = cy + random.uniform(-r0 * 0.5, r0 * 0.5)
        rr = random.uniform(w * 0.05, w * 0.10)
        d.ellipse([x - rr, y - rr, x + rr, y + rr], fill=tuple(int(c * 0.6) for c in base) + (255,))
sheet(3, 64, 64, meteor, "meteor.png")

# ---------- coin (6 frames spin) ----------
def coin(d, i, w, h):
    k = abs(math.cos(math.pi * i / 6.0))
    k = max(k, 0.12)
    cx, cy = w / 2, h / 2
    rx, ry = w * 0.42 * k, h * 0.42
    d.ellipse([cx - rx, cy - ry, cx + rx, cy + ry], fill=(255, 205, 40, 255), outline=(150, 100, 10, 255), width=SS)
    if k > 0.35:
        rx2, ry2 = rx * 0.55, ry * 0.55
        d.ellipse([cx - rx2, cy - ry2, cx + rx2, cy + ry2], outline=(200, 140, 20, 255), width=SS)
sheet(6, 32, 32, coin, "coin.png")

# ---------- explosion (8 frames) ----------
def boom(d, i, w, h):
    t = i / 7.0
    cx, cy = w / 2, h / 2
    r = w * (0.12 + 0.38 * t)
    a = int(255 * (1 - t * 0.85))
    rnd = random.Random(100 + i)
    for _ in range(14):
        ang = rnd.uniform(0, 2 * math.pi)
        dist = r * rnd.uniform(0.2, 1.0)
        rr = w * rnd.uniform(0.06, 0.14) * (1 - 0.4 * t)
        x, y = cx + dist * math.cos(ang), cy + dist * math.sin(ang)
        col = rnd.choice([(255, 90, 30), (255, 170, 40), (255, 230, 120), (200, 60, 30)])
        d.ellipse([x - rr, y - rr, x + rr, y + rr], fill=col + (a,))
    d.ellipse([cx - r * 0.5, cy - r * 0.5, cx + r * 0.5, cy + r * 0.5], fill=(255, 255, 220, int(a * (1 - t))))
sheet(8, 64, 64, boom, "explosion.png")

# ---------- comet (homing enemy, 2 frames) ----------
def comet(d, i, w, h):
    cx, cy = w / 2, h * 0.42
    tail = [0.9, 1.15][i]
    d.polygon([(cx - w*0.22, cy), (cx + w*0.22, cy), (cx, h * (0.45 + 0.5 * tail * 0.5) + h*0.05)], fill=(190, 60, 220, 200))
    d.ellipse([cx - w*0.30, cy - h*0.28, cx + w*0.30, cy + h*0.28], fill=(230, 70, 110, 255), outline=(90, 20, 60, 255), width=SS)
    ey = cy - h * 0.03
    for sx in (-1, 1):
        d.ellipse([cx + sx*w*0.12 - w*0.07, ey - h*0.08, cx + sx*w*0.12 + w*0.07, ey + h*0.08], fill=(255, 255, 255, 255))
        d.ellipse([cx + sx*w*0.12 - w*0.03, ey - h*0.03, cx + sx*w*0.12 + w*0.03, ey + h*0.05], fill=(30, 0, 30, 255))
sheet(2, 48, 48, comet, "comet.png")

# ---------- heart / warning ----------
def heart(d, i, w, h):
    d.ellipse([w*0.08, h*0.10, w*0.52, h*0.55], fill=(240, 60, 80, 255))
    d.ellipse([w*0.48, h*0.10, w*0.92, h*0.55], fill=(240, 60, 80, 255))
    d.polygon([(w*0.10, h*0.40), (w*0.90, h*0.40), (w*0.5, h*0.92)], fill=(240, 60, 80, 255))
sheet(1, 28, 28, heart, "heart.png")

def warn(d, i, w, h):
    d.polygon([(w*0.5, h*0.06), (w*0.95, h*0.92), (w*0.05, h*0.92)], fill=(255, 210, 40, 255), outline=(120, 70, 0, 255), width=SS)
    d.rectangle([w*0.46, h*0.34, w*0.54, h*0.64], fill=(80, 30, 0, 255))
    d.ellipse([w*0.45, h*0.72, w*0.55, h*0.83], fill=(80, 30, 0, 255))
sheet(1, 32, 32, warn, "warning.png")

# ---------- background (far/near star layers, vertically tileable) ----------
def stars(name, count, rmin, rmax, seed, tint):
    rnd = random.Random(seed)
    W, H = 800, 600
    big = Image.new("RGBA", (W * 2, H * 2), (0, 0, 0, 0))
    d = ImageDraw.Draw(big)
    for _ in range(count):
        x, y = rnd.uniform(0, W * 2), rnd.uniform(0, H * 2)
        r = rnd.uniform(rmin, rmax) * 2
        b = rnd.randint(150, 255)
        col = (min(255, b + tint[0]), min(255, b + tint[1]), min(255, b + tint[2]), rnd.randint(150, 255))
        d.ellipse([x - r, y - r, x + r, y + r], fill=col)
    big.resize((W, H), Image.LANCZOS).save(os.path.join(TEX, name))
stars("bg_far.png", 130, 0.5, 1.0, 1, (0, 0, 20))
stars("bg_near.png", 45, 1.2, 2.2, 2, (20, 10, 0))

# vertical gradient backgrounds per stage (opaque)
def gradient(name, top, bot):
    W, H = 800, 600
    arr = np.zeros((H, W, 4), dtype=np.uint8)
    for y in range(H):
        t = y / (H - 1)
        arr[y, :, 0] = int(top[0] * (1 - t) + bot[0] * t)
        arr[y, :, 1] = int(top[1] * (1 - t) + bot[1] * t)
        arr[y, :, 2] = int(top[2] * (1 - t) + bot[2] * t)
        arr[y, :, 3] = 255
    Image.fromarray(arr, "RGBA").save(os.path.join(TEX, name))
gradient("sky1.png", (4, 6, 28), (18, 30, 80))
gradient("sky2.png", (20, 4, 30), (80, 24, 70))
gradient("sky3.png", (30, 4, 8), (110, 20, 30))

# ---------- sound ----------
SR = 22050
def write_wav(name, samples):
    s = np.clip(samples, -1, 1)
    data = (s * 32000).astype("<i2").tobytes()
    with wave.open(os.path.join(SND, name), "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR)
        w.writeframes(data)

def tone(freq, dur, vol=0.5, shape="sq", decay=4.0):
    t = np.arange(int(SR * dur)) / SR
    ph = 2 * np.pi * freq * t
    if shape == "sq": w = np.sign(np.sin(ph))
    elif shape == "tri": w = 2 * np.abs(2 * ((freq * t) % 1) - 1) - 1
    else: w = np.sin(ph)
    return w * np.exp(-decay * t / dur) * vol

def seq(parts):
    return np.concatenate(parts)

write_wav("coin.wav", seq([tone(988, 0.07, 0.45), tone(1319, 0.18, 0.45, decay=5)]))
noise = np.random.RandomState(3).uniform(-1, 1, int(SR * 0.35))
write_wav("hit.wav", noise * np.exp(-9 * np.arange(len(noise)) / len(noise)) * 0.7 + tone(90, 0.35, 0.5, "sin", 6))
write_wav("stage.wav", seq([tone(f, 0.1, 0.4, "tri", 2) for f in (523, 659, 784, 1046)]))
write_wav("clear.wav", seq([tone(f, d, 0.45, "tri", 2.5) for f, d in ((523, .14), (659, .14), (784, .14), (1046, .5))]))
write_wav("gameover.wav", seq([tone(f, 0.2, 0.45, "tri", 2) for f in (392, 330, 262, 196)]))
write_wav("select.wav", tone(660, 0.09, 0.4))

# BGM: 4-chord loop, bass + arpeggio (~16 s)
def note(n): return 440.0 * 2 ** ((n - 69) / 12.0)
chords = [(57, 60, 64), (53, 57, 60), (48, 52, 55), (55, 59, 62)]
bars = []
for rep in range(2):
    for ch in chords:
        bar = np.zeros(int(SR * 2.0))
        for k in range(8):
            n = ch[k % 3] + 12
            seg = tone(note(n), 0.25, 0.18, "tri", 3.0)
            s0 = int(k * SR * 0.25)
            bar[s0:s0 + len(seg)] += seg[:len(bar) - s0]
        bass = tone(note(ch[0] - 12), 2.0, 0.22, "sin", 1.2)
        bar += bass[:len(bar)]
        bars.append(bar)
write_wav("bgm.wav", np.concatenate(bars))
print("assets done")

