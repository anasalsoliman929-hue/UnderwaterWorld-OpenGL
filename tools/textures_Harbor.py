# خامات قسم Harbor (الأدوات المشتركة من make_textures.py). التشغيل: python tools/textures_Harbor.py
from make_textures import *

def harbor_map(w=384, h=256):
    im = canvas(w, h, (238, 214, 160), (222, 196, 140)); d = ImageDraw.Draw(im)
    d.rectangle([10 * S, 10 * S, (w - 10) * S, (h - 10) * S], outline=(110, 70, 30), width=3 * S)
    d.polygon([(30 * S, 40 * S), (190 * S, 30 * S), (260 * S, 90 * S), (230 * S, 170 * S), (120 * S, 210 * S), (40 * S, 160 * S)], fill=(120, 170, 205), outline=(70, 110, 150))
    d.polygon([(100 * S, 80 * S), (160 * S, 70 * S), (190 * S, 110 * S), (150 * S, 150 * S), (95 * S, 130 * S)], fill=(170, 195, 120), outline=(90, 120, 60))
    for i in range(14): d.ellipse([(110 + i * 4) * S, (95 + (i % 3) * 8) * S, (112 + i * 4) * S, (97 + (i % 3) * 8) * S], fill=(200, 60, 40))
    d.text((120 * S, 100 * S), 'X', font=font(FONT_B, 26 * S), fill=(190, 30, 20))
    cx, cy = 310 * S, 80 * S
    for a in range(0, 360, 90): d.polygon([(cx, cy), (cx + 16 * S * math.cos(math.radians(a - 12)), cy + 16 * S * math.sin(math.radians(a - 12))), (cx + 36 * S * math.cos(math.radians(a)), cy + 36 * S * math.sin(math.radians(a))), (cx + 16 * S * math.cos(math.radians(a + 12)), cy + 16 * S * math.sin(math.radians(a + 12)))], fill=(120, 70, 30))
    d.ellipse([cx - 8 * S, cy - 8 * S, cx + 8 * S, cy + 8 * S], fill=(238, 214, 160), outline=(120, 70, 30), width=2 * S)
    d.text((cx - 5 * S, cy - 58 * S), 'N', font=font(FONT_B, 16 * S), fill=(100, 55, 20))
    d.text((24 * S, 216 * S), 'BIKINI BOTTOM HARBOR', font=font(FONT_B, 17 * S), fill=(100, 55, 20))
    done(im, w, h, 'harbor_map.bmp', (110, 70, 30))

# ---------- لافتات (RGBA) ----------

if __name__ == '__main__':
    harbor_map()
    make_sign('sign_harbor.tga', 'BIKINI BOTTOM HARBOR', (20, 55, 110), (235, 190, 70), (255, 245, 200), size=44)
