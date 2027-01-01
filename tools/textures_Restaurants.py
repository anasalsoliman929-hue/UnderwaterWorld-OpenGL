# خامات قسم Restaurants (الأدوات المشتركة من make_textures.py). التشغيل: python tools/textures_Restaurants.py
from make_textures import *

def sign(w=512, h=256):
    im = Image.new('RGBA', (w * S, h * S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rounded_rectangle([6 * S, 6 * S, (w - 6) * S, (h - 6) * S], radius=26 * S, fill=(120, 20, 15, 255), outline=(235, 190, 70, 255), width=8 * S)
    d.rounded_rectangle([22 * S, 22 * S, (w - 22) * S, (h - 22) * S], radius=18 * S, outline=(235, 190, 70, 255), width=2 * S)
    cx, cy = w // 2 * S, 92 * S                                           # السلطع
    red, dark = (225, 45, 30, 255), (150, 20, 15, 255)
    for sgn in (-1, 1):
        for k in range(3):                                                # الأرجل
            d.line([(cx + sgn * 40 * S, cy + (14 + 10 * k) * S), (cx + sgn * (95 + 8 * k) * S, cy + (30 + 18 * k) * S)], fill=dark, width=6 * S)
        d.line([(cx + sgn * 50 * S, cy - 4 * S), (cx + sgn * 100 * S, cy - 40 * S)], fill=red, width=12 * S)        # الذراع
        d.pieslice([cx + sgn * 100 * S - 36 * S, cy - 78 * S, cx + sgn * 100 * S + 36 * S, cy - 6 * S], 0, 360, fill=red)   # المخلب
        d.polygon([(cx + sgn * 100 * S, cy - 42 * S), (cx + sgn * 128 * S, cy - 74 * S), (cx + sgn * 118 * S, cy - 36 * S)], fill=(120, 20, 15, 255))
    d.ellipse([cx - 56 * S, cy - 36 * S, cx + 56 * S, cy + 40 * S], fill=red, outline=dark, width=3 * S)
    for sgn in (-1, 1):                                                   # العينان
        d.line([(cx + sgn * 18 * S, cy - 30 * S), (cx + sgn * 20 * S, cy - 52 * S)], fill=red, width=5 * S)
        d.ellipse([cx + sgn * 20 * S - 10 * S, cy - 66 * S, cx + sgn * 20 * S + 10 * S, cy - 46 * S], fill=(255, 255, 255, 255), outline=dark, width=2 * S)
        d.ellipse([cx + sgn * 20 * S - 4 * S, cy - 60 * S, cx + sgn * 20 * S + 4 * S, cy - 52 * S], fill=(20, 20, 20, 255))
    d.arc([cx - 30 * S, cy - 6 * S, cx + 30 * S, cy + 26 * S], 20, 160, fill=(90, 10, 10, 255), width=3 * S)
    f = font(FONT_P, 62 * S)
    txt = 'KRUSTY KRAB'
    tw = d.textlength(txt, font=f)
    x = (w * S - tw) / 2; y = 150 * S
    for ox, oy in ((-3, -3), (3, -3), (-3, 3), (3, 3), (0, 4), (0, -4), (4, 0), (-4, 0)):
        d.text((x + ox * S, y + oy * S), txt, font=f, fill=(70, 10, 5, 255))
    d.text((x, y), txt, font=f, fill=(255, 235, 140, 255))
    im.resize((w, h), Image.LANCZOS).save(os.path.join(OUT, 'sign_krab.tga'))

# ---------- لوحة القائمة ----------

def menu(w=512, h=320):
    im = canvas(w, h, (45, 28, 18), (30, 18, 12)); d = ImageDraw.Draw(im)
    d.rectangle([8 * S, 8 * S, (w - 8) * S, (h - 8) * S], outline=(225, 180, 70), width=4 * S)
    ft = font(FONT_P, 44 * S); d.text(((w // 2) * S - d.textlength('MENU', font=ft) / 2, 18 * S), 'MENU', font=ft, fill=(255, 215, 100))
    items = [('Krabby Patty', '$1.25'), ('Double Krabby Patty', '$2.00'), ('Triple Krabby Patty', '$3.00'), ('Kelp Fries', '$0.99'), ('Coral Bits', '$0.75'), ('Krusty Cola', '$0.99')]
    fi = font(FONT_B, 22 * S)
    for i, (n_, p_) in enumerate(items):
        y = (84 + i * 38) * S
        d.text((38 * S, y), n_, font=fi, fill=(250, 235, 205))
        pw = d.textlength(p_, font=fi)
        d.text(((w - 38) * S - pw, y), p_, font=fi, fill=(255, 215, 100))
        nw = d.textlength(n_, font=fi)
        for xx in range(int(38 * S + nw + 10 * S), int((w - 38) * S - pw - 10 * S), 10 * S):
            d.ellipse([xx, y + 24 * S, xx + 3 * S, y + 27 * S], fill=(160, 130, 80))
    done(im, w, h, 'menu.bmp')

# ---------- أطلس الخط (RGBA) : ASCII 32..127 ، خلية 32 بكسل ، 16 عموداً ----------

def karen_screen(w=192, h=144):
    im = canvas(w, h, (8, 44, 34), (4, 26, 22)); d = ImageDraw.Draw(im)
    for x in range(0, w, 16): d.line([(x * S, 0), (x * S, h * S)], fill=(16, 74, 56), width=1)
    for y in range(0, h, 16): d.line([(0, y * S), (w * S, y * S)], fill=(16, 74, 56), width=1)
    pts = [(x * S, (h / 2 - 34 * math.sin(x * 0.115) * math.exp(-((x - w / 2) / 62.0) ** 2) - 7 * math.sin(x * 0.42)) * S) for x in range(8, w - 8)]
    d.line(pts, fill=(40, 150, 90), width=8 * S); d.line(pts, fill=(120, 255, 160), width=3 * S)
    done(im, w, h, 'karen.bmp', (20, 24, 28))

# ---------- سبورة مدرسة القوارب: قواعد القيادة ورسم قارب ----------

if __name__ == '__main__':
    sign(); menu(); karen_screen()
    make_sign('sign_chum.tga', 'CHUM BUCKET', (70, 78, 92), (205, 60, 50), (235, 80, 70), w=512, h=164, size=62)
