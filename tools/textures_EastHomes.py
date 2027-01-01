# خامات قسم EastHomes (الأدوات المشتركة من make_textures.py). التشغيل: python tools/textures_EastHomes.py
from make_textures import *

def grass(n=256):
    f = fbm(n, 221, 30, 4); blades = noise(n, 0.7, 2.6, seed=225)
    img = mix((0.20, 0.44, 0.13), (0.42, 0.68, 0.24), np.clip(0.55 * f + 0.45 * blades, 0, 1))
    return img * (0.82 + 0.34 * blades)[..., None]

# ---------- ألواح معدنية ببراغي ----------

def chalkboard(w=384, h=192):
    im = canvas(w, h, (34, 84, 66), (26, 66, 52)); d = ImageDraw.Draw(im); c = (232, 240, 232)
    d.text((22 * S, 12 * S), 'BOATING RULES', font=font(FONT_B, 24 * S), fill=(250, 236, 150))
    for i, t in enumerate(('1. Seat belt', '2. Go slow', '3. Look both ways')): d.text((22 * S, (54 + 36 * i) * S), t, font=font(FONT_B, 19 * S), fill=c)
    d.line([(250 * S, 120 * S), (268 * S, 146 * S), (338 * S, 146 * S), (358 * S, 114 * S), (250 * S, 120 * S)], fill=c, width=3 * S)
    d.rectangle([286 * S, 92 * S, 322 * S, 117 * S], outline=c, width=3 * S)
    for x in (274, 318): d.ellipse([x * S, 140 * S, (x + 20) * S, 160 * S], outline=c, width=3 * S)
    d.arc([244 * S, 26 * S, 364 * S, 86 * S], 200, 340, fill=(250, 170, 150), width=3 * S)
    done(im, w, h, 'chalkboard.bmp', (108, 70, 38))

if __name__ == '__main__':
    save(grass(), 'grass.bmp'); chalkboard()
    make_sign('sign_puff.tga', 'BOATING SCHOOL', (24, 60, 120), (240, 200, 70), (250, 250, 250), w=512, h=112, size=44)
