# خامات قسم WestHomes (الأدوات المشتركة من make_textures.py). التشغيل: python tools/textures_WestHomes.py
from make_textures import *

def pineapple(n=256):
    x, y = grid(n)
    k = 2
    a = (k * (x + y)) % 1.0; b = (k * (x - y)) % 1.0
    da = np.minimum(a, 1 - a); db = np.minimum(b, 1 - b)
    d = np.minimum(da, db) * 2                                # 0 عند الشق ... 1 في وسط المعين
    groove = smooth(0.0, 0.16, d)
    dome = 0.62 + 0.50 * d ** 0.6
    f = fbm(n, 41, 20, 3)
    col = mix((0.96, 0.52, 0.08), (1.0, 0.80, 0.26), np.clip(d * 1.2, 0, 1))
    col = col * (dome * (0.88 + 0.24 * f))[..., None]
    brown = np.array((0.42, 0.20, 0.04))[None, None, :]
    col = col * groove[..., None] + brown * (1 - groove[..., None])
    cd = np.sqrt((a - 0.5) ** 2 + (b - 0.5) ** 2)             # عين صغيرة داكنة
    eye = smooth(0.13, 0.05, cd)
    col = col * (1 - 0.55 * eye[..., None]) + np.array((0.30, 0.14, 0.03))[None, None, :] * 0.55 * eye[..., None]
    return col

# ---------- ورق جدران ----------

def rock_brown(n=256):
    f = fbm(n, 321, 28, 5)
    ridge = 1 - np.abs(2 * fbm(n, 331, 22, 4) - 1)
    crack = smooth(0.90, 0.985, ridge)
    base = mix((0.50, 0.36, 0.25), (0.80, 0.62, 0.44), f)
    base *= (1 - 0.20 * crack)[..., None]
    base *= (0.92 + 0.16 * noise(n, 0.8, seed=19))[..., None]
    return base

# ---------- بلاط ملون لصالة الألعاب ----------

def moai(n=256):
    f = fbm(n, 201, 34, 4); g = noise(n, 1.4, seed=205)
    pits = smooth(0.70, 0.86, noise(n, 3.0, seed=209))
    v = 0.74 + 0.22 * (f - 0.5) + 0.10 * (g - 0.5) - 0.20 * pits
    return np.stack([v, v, v * 1.01], axis=-1)

# ---------- عشب ----------

def paint_squid(w=192, h=240):
    im = canvas(w, h, (150, 110, 170), (70, 50, 100)); d = ImageDraw.Draw(im)
    skin, dark = (130, 205, 195), (75, 140, 135)
    d.rectangle([60 * S, 185 * S, 132 * S, 240 * S], fill=(165, 105, 45))
    d.rectangle([84 * S, 160 * S, 108 * S, 192 * S], fill=skin)
    d.ellipse([38 * S, 25 * S, 154 * S, 125 * S], fill=skin, outline=dark, width=2 * S)
    d.ellipse([54 * S, 95 * S, 138 * S, 172 * S], fill=skin)
    for x in (72, 98):
        d.ellipse([x * S, 78 * S, (x + 24) * S, 114 * S], fill=(248, 245, 190), outline=dark, width=2 * S)
        d.rectangle([(x + 5) * S, 96 * S, (x + 19) * S, 102 * S], fill=(140, 30, 30))
        d.pieslice([x * S, 78 * S, (x + 24) * S, 110 * S], 180, 360, fill=dark)
    d.ellipse([82 * S, 104 * S, 110 * S, 160 * S], fill=skin, outline=dark, width=2 * S)
    d.arc([66 * S, 150 * S, 126 * S, 176 * S], 200, 340, fill=(40, 80, 78), width=3 * S)
    done(im, w, h, 'paint_squid.bmp', (212, 170, 60))

# ---------- شاشة كارين: موجة خضراء على شبكة ----------

if __name__ == '__main__':
    save(pineapple(), 'pineapple.bmp'); save(rock_brown(), 'rock_brown.bmp'); save(moai(), 'moai.bmp'); paint_squid()
