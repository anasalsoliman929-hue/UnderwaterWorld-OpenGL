# make_textures.py : يولّد كل الخامات والصور التي يستعملها المشروع (مجلد textures)
#   التشغيل (من مجلد المشروع):   python tools/make_textures.py        (يحتاج: pip install pillow numpy)
#   كل الصور مرسومة/مولّدة بالكود هنا (لا صور جاهزة): خشب، رمل، صخر، قشرة الأناناس، لوحات، لافتة، قائمة الطعام، خط الواجهة
import os, math, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'textures')
os.makedirs(OUT, exist_ok=True)

def save(arr, name):
    Image.fromarray((np.clip(arr, 0, 1) * 255).astype(np.uint8)).save(os.path.join(OUT, name))

# ---------- ضجيج قابل للتكرار (tileable) ----------
def noise(n, sx, sy=None, seed=0):
    """ضجيج ناعم 0..1 قابل للتكرار؛ sx, sy = نصف قطر التنعيم بالبكسل (غير متساوٍ = خيوط)"""
    sy = sx if sy is None else sy
    r = np.random.default_rng(seed).random((n, n))
    fx = np.fft.fftfreq(n)[None, :]; fy = np.fft.fftfreq(n)[:, None]
    g = np.exp(-2 * np.pi ** 2 * ((sx * fx) ** 2 + (sy * fy) ** 2))
    o = np.real(np.fft.ifft2(np.fft.fft2(r) * g))
    return (o - o.min()) / (o.max() - o.min() + 1e-9)

def fbm(n, seed, base=24, octaves=4):
    t = np.zeros((n, n)); a = 1.0; tot = 0
    for o in range(octaves):
        t += a * noise(n, max(base / (2 ** o), 0.8), seed=seed + o); tot += a; a *= 0.5
    return t / tot

def grid(n):
    y, x = np.mgrid[0:n, 0:n] / n
    return x, y

def smooth(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t)

def mix(c0, c1, t):
    return np.array(c0)[None, None, :] * (1 - t[..., None]) + np.array(c1)[None, None, :] * t[..., None]

# ---------- رمل بتموجات ----------
def sand(n=512):
    x, y = grid(n)
    w = fbm(n, 11, 40, 3)
    rip = 0.5 + 0.5 * np.sin(2 * np.pi * (7 * x + 3 * y) + 7 * w)
    rip2 = 0.5 + 0.5 * np.sin(2 * np.pi * (3 * x - 8 * y) + 9 * fbm(n, 17, 30, 3))
    grain = noise(n, 0.7, seed=5)
    base = mix((0.80, 0.70, 0.50), (0.90, 0.82, 0.62), w)
    shade = 0.90 + 0.10 * rip + 0.06 * rip2 + 0.10 * (grain - 0.5)
    img = base * shade[..., None]
    speck = np.random.default_rng(3).random((n, n)) > 0.9985
    img[speck] *= 0.55
    return img

# ---------- صخر ----------
def rock(n=256):
    f = fbm(n, 21, 30, 5)
    ridge = 1 - np.abs(2 * fbm(n, 31, 24, 4) - 1)
    crack = smooth(0.90, 0.99, ridge)
    base = mix((0.38, 0.34, 0.31), (0.66, 0.62, 0.57), f)
    base *= (1 - 0.28 * crack)[..., None]
    base *= (0.9 + 0.2 * noise(n, 0.8, seed=9))[..., None]
    return base

# ---------- خشب بألواح ----------
def wood(n, planks, base, var, vertical=True, seed=1, nails=True, seam=0.35):
    rng = np.random.default_rng(seed)
    img = np.zeros((n, n, 3))
    w = n // planks
    for p in range(planks):
        tone = 1 + (rng.random() - 0.5) * var
        g = noise(n, 1.2, 38, seed + p)                       # خيوط الخشب (طويلة على المحور الرأسي)
        g2 = noise(n, 3, 9, seed + 50 + p)
        ring = 0.5 + 0.5 * np.sin(2 * np.pi * (3 + p % 3) * g + 6 * g2)
        col = np.array(base)[None, None, :] * (tone * (0.78 + 0.22 * ring + 0.18 * (g2 - 0.5)))[..., None]
        x0, x1 = p * w, (p + 1) * w
        img[:, x0:x1, :] = col[:, x0:x1, :]
        img[:, x0:x0 + 2, :] *= seam                            # فاصل بين الألواح
        if nails:
            for yy in (n // 8, n - n // 8):
                for xx in (x0 + 6, x1 - 7):
                    yy_, xx_ = np.ogrid[:n, :n]
                    m = ((yy_ - yy) ** 2 + (xx_ - xx) ** 2) < 7
                    img[m] = (0.10, 0.08, 0.07)
    img = np.clip(img, 0, 1)
    return img if vertical else np.transpose(img, (1, 0, 2))

# ---------- قشرة الأناناس: معينات بشق داكن وعين صغيرة في المنتصف ----------
def wallpaper(n=256):
    x, y = grid(n)
    stripe = 0.5 + 0.5 * np.sin(2 * np.pi * 8 * x)
    motif = np.exp(-(((x * 8) % 1 - 0.5) ** 2 + ((y * 8) % 1 - 0.5) ** 2) * 40)      # نقاط زخرفية
    f = fbm(n, 61, 14, 3)
    base = np.array((0.96, 0.89, 0.66))[None, None, :]
    img = base * (0.93 + 0.05 * stripe + 0.04 * (f - 0.5))[..., None]
    img = img * (1 - 0.12 * motif[..., None]) + np.array((0.85, 0.55, 0.30))[None, None, :] * 0.12 * motif[..., None]
    return img

# ---------- أدوات رسم لللوحات ----------
FONT_B = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
FONT_M = '/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf'
FONT_P = '/usr/share/fonts/truetype/google-fonts/Poppins-Bold.ttf'
def font(path, size):
    for p in (path, FONT_B, 'C:/Windows/Fonts/arialbd.ttf'):      # الأخير لويندوز
        try: return ImageFont.truetype(p, size)
        except Exception: pass
    return ImageFont.load_default()

def gradient(w, h, top, bottom):
    t = np.linspace(0, 1, h)[:, None, None]
    img = np.array(top)[None, None, :] * (1 - t) + np.array(bottom)[None, None, :] * t
    return Image.fromarray((np.repeat(img, w, axis=1)).astype(np.uint8))

S = 2   # تنعيم: نرسم بضعف الحجم ثم نصغّر
def canvas(w, h, top, bottom):
    return gradient(w * S, h * S, top, bottom)
def done(im, w, h, name, border=None):
    im = im.resize((w, h), Image.LANCZOS)
    if border:
        ImageDraw.Draw(im).rectangle([0, 0, w - 1, h - 1], outline=border, width=3)
    im.save(os.path.join(OUT, name))

def paint_ship(w=256, h=192):
    im = canvas(w, h, (250, 200, 130), (255, 235, 190)); d = ImageDraw.Draw(im)
    d.ellipse([150 * S, 30 * S, 200 * S, 80 * S], fill=(255, 245, 200))
    d.rectangle([0, 105 * S, w * S, h * S], fill=(40, 90, 140))
    for i in range(7):
        y = (112 + i * 11) * S
        d.line([(0, y), (w * S, y + 4 * S)], fill=(70, 130, 180), width=2 * S)
    d.polygon([(70 * S, 120 * S), (190 * S, 120 * S), (170 * S, 145 * S), (90 * S, 145 * S)], fill=(90, 50, 25))
    d.line([(130 * S, 120 * S), (130 * S, 50 * S)], fill=(60, 35, 20), width=3 * S)
    d.polygon([(132 * S, 52 * S), (132 * S, 112 * S), (178 * S, 112 * S)], fill=(245, 240, 225))
    d.polygon([(128 * S, 60 * S), (128 * S, 112 * S), (90 * S, 112 * S)], fill=(235, 225, 205))
    done(im, w, h, 'paint_ship.bmp', (60, 35, 20))

def paint_fish(w=256, h=192):
    im = canvas(w, h, (150, 220, 215), (90, 170, 190)); d = ImageDraw.Draw(im)
    d.ellipse([60 * S, 55 * S, 190 * S, 140 * S], fill=(250, 140, 40))
    d.polygon([(185 * S, 97 * S), (235 * S, 60 * S), (235 * S, 135 * S)], fill=(240, 110, 30))
    d.polygon([(100 * S, 58 * S), (130 * S, 25 * S), (150 * S, 62 * S)], fill=(240, 110, 30))
    for x in (110, 135, 160): d.line([(x * S, 62 * S), ((x - 8) * S, 135 * S)], fill=(255, 235, 220), width=6 * S)
    d.ellipse([75 * S, 80 * S, 100 * S, 105 * S], fill=(255, 255, 255)); d.ellipse([84 * S, 88 * S, 98 * S, 102 * S], fill=(20, 30, 60))
    for (bx, by, r) in ((40, 60, 8), (30, 90, 5), (48, 30, 6)): d.ellipse([(bx - r) * S, (by - r) * S, (bx + r) * S, (by + r) * S], outline=(235, 250, 255), width=2 * S)
    done(im, w, h, 'paint_fish.bmp', (60, 35, 20))

def paint_dollar(w=256, h=192):
    im = canvas(w, h, (185, 205, 150), (150, 180, 125)); d = ImageDraw.Draw(im)
    d.rectangle([14 * S, 14 * S, (w - 14) * S, (h - 14) * S], outline=(60, 95, 60), width=3 * S)
    d.rectangle([24 * S, 24 * S, (w - 24) * S, (h - 24) * S], outline=(80, 120, 80), width=1 * S)
    d.ellipse([88 * S, 42 * S, 168 * S, 142 * S], fill=(205, 225, 185), outline=(60, 95, 60), width=2 * S)
    d.ellipse([112 * S, 60 * S, 144 * S, 92 * S], fill=(90, 120, 90)); d.pieslice([100 * S, 92 * S, 156 * S, 150 * S], 180, 360, fill=(90, 120, 90))
    f = font(FONT_B, 34 * S)
    d.text((32 * S, 30 * S), '1', font=f, fill=(50, 85, 50)); d.text(((w - 56) * S, (h - 70) * S), '1', font=f, fill=(50, 85, 50))
    f2 = font(FONT_B, 13 * S); d.text((78 * S, 148 * S), 'ONE DOLLAR', font=f2, fill=(50, 85, 50))
    done(im, w, h, 'paint_dollar.bmp', (200, 170, 60))

def paint_jelly(w=256, h=192):
    im = canvas(w, h, (60, 90, 190), (20, 30, 90)); d = ImageDraw.Draw(im)
    d.pieslice([70 * S, 25 * S, 186 * S, 125 * S], 180, 360, fill=(250, 150, 200))
    d.ellipse([70 * S, 70 * S, 186 * S, 100 * S], fill=(250, 150, 200))
    for i in range(7):
        x = (84 + i * 15) * S
        pts = [(x + int(8 * S * math.sin(j * 0.9 + i)), (95 + j * 7) * S) for j in range(11)]
        d.line(pts, fill=(255, 190, 225), width=3 * S)
    for (sx, sy) in ((100, 55), (130, 45), (155, 62), (120, 70)): d.ellipse([sx * S, sy * S, (sx + 10) * S, (sy + 10) * S], fill=(255, 215, 235))
    done(im, w, h, 'paint_jelly.bmp', (60, 35, 20))

# ---------- لافتة المطعم (RGBA) : سلطع أحمر + الاسم ----------
def font_atlas():
    cell = 32
    im = Image.new('RGBA', (512, 256), (255, 255, 255, 0)); d = ImageDraw.Draw(im)
    f = font(FONT_M, 28)
    for c in range(32, 128):
        i = c - 32; cx, cy = (i % 16) * cell, (i // 16) * cell
        bb = d.textbbox((0, 0), chr(c), font=f)
        d.text((cx + (cell - (bb[2] - bb[0])) / 2 - bb[0], cy + (cell - (bb[3] - bb[1])) / 2 - bb[1] - 1), chr(c), font=f, fill=(255, 255, 255, 255))
    im.save(os.path.join(OUT, 'font.tga'))



# ---------- أسفلت الطريق ----------
def road(n=256):
    f = fbm(n, 301, 14, 4)
    base = np.array((0.20, 0.21, 0.23))[None, None, :] * (0.85 + 0.30 * f)[..., None]
    rng = np.random.default_rng(302)
    grit = rng.random((n, n))
    base[grit > 0.985] += 0.18
    base[grit < 0.01] *= 0.6
    return base

# ---------- بلاط الرصيف ----------
def pavement(n=256):
    x, y = grid(n)
    fx = (x * 4) % 1; fy = (y * 4) % 1
    line = smooth(0.0, 0.035, np.minimum(np.minimum(fx, 1 - fx), np.minimum(fy, 1 - fy)))
    tone = 0.92 + 0.12 * noise(n, 6, seed=311)
    cell = np.floor(x * 4) * 4 + np.floor(y * 4)
    var = (np.sin(cell * 12.9898) * 43758.5453 % 1.0) * 0.1
    base = np.array((0.74, 0.72, 0.67))[None, None, :] * (tone + var)[..., None]
    base *= (0.6 + 0.4 * line)[..., None]
    return base

# ---------- صخر بني دافئ (صخرة باتريك) ----------
def make_sign(name, text, bg, edge, fg, w=512, h=192, size=58):
    im = Image.new('RGBA', (w * S, h * S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rounded_rectangle([6 * S, 6 * S, (w - 6) * S, (h - 6) * S], radius=24 * S, fill=bg + (255,), outline=edge + (255,), width=8 * S)
    d.rounded_rectangle([22 * S, 22 * S, (w - 22) * S, (h - 22) * S], radius=16 * S, outline=edge + (255,), width=2 * S)
    f = font(FONT_P, size * S)
    tw = d.textlength(text, font=f)
    while tw > (w - 70) * S and size > 20:
        size -= 2; f = font(FONT_P, size * S); tw = d.textlength(text, font=f)
    x = (w * S - tw) / 2; y = (h * S) / 2 - size * S * 0.62
    for ox, oy in ((-3, -3), (3, -3), (-3, 3), (3, 3), (0, 4), (0, -4), (4, 0), (-4, 0)):
        d.text((x + ox * S, y + oy * S), text, font=f, fill=(20, 20, 30, 255))
    d.text((x, y), text, font=f, fill=fg + (255,))
    im.resize((w, h), Image.LANCZOS).save(os.path.join(OUT, name))

# ============================================================ خامات الوحدات الجديدة (الإصدار 1.2.0)
# ---------- حجر المواي: أملس بحفر وشقوق خفيفة ----------
def metal(n=256):
    y, x = np.mgrid[0:n, 0:n]
    h = n // 2
    img = 0.80 + 0.10 * (noise(n, 26, 0.8, seed=241) - 0.5) + 0.12 * (fbm(n, 245, 30, 3) - 0.5)
    ex, ey = np.minimum(x % h, h - 1 - x % h), np.minimum(y % h, h - 1 - y % h)
    e = np.minimum(ex, ey)
    img = np.where(e < 2, img * 0.55, img); img = np.where((e >= 2) & (e < 4), img * 1.12, img)
    for cx in (12, h - 13):
        for cy in (12, h - 13):
            d = np.hypot(x % h - cx, y % h - cy)
            img = np.where(d < 5, 0.62 + 0.30 * smooth(5, 0, d), img)
    return np.stack([img * 0.98, img, img * 1.02], axis=-1)

# ---------- لحاء شجرة ----------
def bark(n=256):
    g = noise(n, 3, 26, seed=261); f = fbm(n, 265, 18, 4)
    ridge = np.abs(2 * ((g * 5 + 0.6 * f) % 1) - 1)
    return mix((0.30, 0.19, 0.11), (0.62, 0.44, 0.28), np.clip(ridge, 0, 1)) * (0.85 + 0.3 * f)[..., None]

# ---------- لوحة شفيق الشخصية ----------

if __name__ == '__main__':                               # الخامات المشتركة فقط ، وخامات كل قسم في textures_<القسم>.py
    save(sand(), 'sand.bmp'); save(rock(), 'rock.bmp')
    save(wood(256, 6, (0.40, 0.25, 0.12), 0.35, True, 3), 'wood_wall.bmp')                  # ألواح عمودية داكنة
    save(wood(256, 8, (0.66, 0.46, 0.26), 0.25, False, 8, False, 0.55), 'wood_floor.bmp')   # ألواح أفقية فاتحة
    save(wallpaper(), 'wallpaper.bmp'); save(metal(), 'metal.bmp'); save(bark(), 'bark.bmp')
    save(road(), 'road.bmp'); save(pavement(), 'pavement.bmp')
    paint_ship(); paint_fish(); paint_dollar(); paint_jelly(); font_atlas()
    make_sign('sign_street.tga', 'CONCH STREET', (18, 110, 72), (245, 245, 245), (255, 255, 255), size=58)
    print('textures written to', os.path.abspath(OUT))
