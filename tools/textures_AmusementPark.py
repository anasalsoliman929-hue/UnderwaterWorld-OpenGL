# خامات قسم AmusementPark (الأدوات المشتركة من make_textures.py). التشغيل: python tools/textures_AmusementPark.py
from make_textures import *

def tiles(n=256):
    x, y = grid(n)
    cx = (np.floor(x * 8) + np.floor(y * 8)) % 2
    base = mix((0.93, 0.36, 0.56), (0.36, 0.64, 0.94), cx)
    fx = (x * 8) % 1; fy = (y * 8) % 1
    line = smooth(0.0, 0.05, np.minimum(np.minimum(fx, 1 - fx), np.minimum(fy, 1 - fy)))
    base = base * (0.62 + 0.38 * line)[..., None] * (0.95 + 0.1 * noise(n, 1.0, seed=77))[..., None]
    return base

# ---------- شاشات ألعاب الأركيد (بكسل آرت) ----------

def arcade(name, kind, w=128, h=96):
    im = Image.new('RGB', (w, h), (6, 6, 20)); d = ImageDraw.Draw(im)
    rng = np.random.default_rng(kind)
    for _ in range(40): d.point((int(rng.integers(0, w)), int(rng.integers(0, h))), fill=(200, 200, 255))
    if kind == 1:                                   # غزاة الفضاء
        inv = ["00100000100", "00010001000", "00111111100", "01101110110", "11111111111", "10111111101", "10100000101", "00011011000"]
        for r in range(3):
            for c in range(5):
                ox, oy = 12 + c * 22, 10 + r * 18
                col = [(80, 255, 120), (255, 120, 220), (255, 230, 80)][r]
                for yy, row in enumerate(inv):
                    for xx, ch in enumerate(row):
                        if ch == '1': d.rectangle([ox + xx * 1.6, oy + yy * 1.6, ox + xx * 1.6 + 1.5, oy + yy * 1.6 + 1.5], fill=col)
        d.rectangle([58, 84, 70, 90], fill=(80, 200, 255)); d.rectangle([62, 80, 66, 84], fill=(80, 200, 255))
        d.line([(64, 78), (64, 60)], fill=(255, 255, 255), width=1)
    else:                                           # لعبة متاهة وكرة صفراء
        for i in range(6): d.rectangle([8 + i * 20, 12, 18 + i * 20, 14], fill=(40, 80, 255)); d.rectangle([8 + i * 20, 80, 18 + i * 20, 82], fill=(40, 80, 255))
        d.rectangle([8, 12, 10, 82], fill=(40, 80, 255)); d.rectangle([116, 12, 118, 82], fill=(40, 80, 255))
        d.rectangle([30, 34, 98, 36], fill=(40, 80, 255)); d.rectangle([30, 56, 98, 58], fill=(40, 80, 255))
        for x in range(16, 112, 8): d.ellipse([x, 45, x + 2, 47], fill=(255, 240, 200))
        d.pieslice([30, 40, 52, 62], 30, 330, fill=(255, 225, 40))
        d.ellipse([84, 40, 100, 62], fill=(255, 80, 120)); d.rectangle([84, 52, 100, 62], fill=(255, 80, 120))
        d.ellipse([88, 46, 92, 51], fill=(255, 255, 255)); d.ellipse([94, 46, 98, 51], fill=(255, 255, 255))
    im.save(os.path.join(OUT, name))

# ---------- خريطة الميناء (رق قديم) ----------

if __name__ == '__main__':
    save(tiles(), 'tiles.bmp'); arcade('arcade1.bmp', 1); arcade('arcade2.bmp', 2)
    make_sign('sign_park.tga', 'JELLYFISH FIELDS', (170, 40, 120), (255, 210, 90), (255, 240, 250), size=52)
    make_sign('sign_arcade.tga', 'ARCADE', (30, 20, 70), (80, 220, 255), (255, 120, 220), w=384, h=140, size=64)
