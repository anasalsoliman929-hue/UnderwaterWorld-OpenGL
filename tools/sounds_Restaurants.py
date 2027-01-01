# أصوات قسم Restaurants (الأدوات المشتركة من make_sounds.py). التشغيل: python tools/sounds_Restaurants.py
from make_sounds import *

def amb_krab():
    n = 10 * SR; t = np.arange(n) / SR
    rng = np.random.default_rng(11); x = np.zeros(n)
    for k, (lo, hi) in enumerate(((250, 700), (400, 1100), (600, 1500))):             # همهمة زبائن
        v = band(noise(n, 20 + k), lo, hi)
        am = np.abs(band(noise(n, 30 + k), 0, 5)); am /= am.max()
        x += v * (0.3 + 0.9 * am) * 1.2
    sizzle = band(noise(n, 40), 3500, 9000)
    crack = np.zeros(n)
    for _ in range(140): crack[rng.integers(0, n)] = rng.uniform(0.3, 1.0)
    crack = np.convolve(crack, np.exp(-np.arange(300) / 40.0), mode='same')
    x += sizzle * (0.12 + 0.5 * crack / (crack.max() + 1e-9)) * 0.9
    for _ in range(9):                                                                # ارتطام ملاعق
        d = 0.25; tt_ = T(d); f = rng.uniform(2200, 3400)
        add(x, np.sin(2 * np.pi * f * tt_) * np.exp(-tt_ / 0.05) * rng.uniform(0.05, 0.12), rng.uniform(0, 10))
    pad = (np.sin(2 * np.pi * 220 * t) + 0.7 * np.sin(2 * np.pi * 330 * t) + 0.5 * np.sin(2 * np.pi * 262 * t)) * (0.5 + 0.5 * np.sin(2 * np.pi * t / 10 * 3)) * 0.03
    save('amb_krab.wav', x + pad, 0.5)

def tug_loop():
    n = 4 * SR; t = np.arange(n) / SR
    pulse = np.zeros(n)
    for k in range(16):                                          # بوم-بوم ديزل 4 مرات في الثانية
        d = 0.12; tt_ = T(d)
        add(pulse, (np.sin(2 * np.pi * 58 * tt_) + 0.5 * np.sin(2 * np.pi * 116 * tt_)) * np.exp(-tt_ / 0.035), k * 0.25)
    x = pulse + band(noise(n, 95), 80, 700) * 0.7 * (0.4 + 0.6 * np.abs(np.sin(np.pi * t * 4)))
    save('loop_tug.wav', x, 0.5)

def fx_bell():
    # جرس باب المحل (للمطعم): رنّتان مشرقتان
    d = 1.1; tt_ = T(d); s_ = np.zeros(len(tt_))
    for k, f in enumerate((2093.0, 2637.0)):
        tb = T(0.9); bell = sum(np.sin(2 * np.pi * f * m * tb) * a for m, a in ((1, 1.0), (2.4, 0.35), (4.1, 0.12))) * env(tb, 0.002, 0.28)
        add(s_, bell, 0.0 + 0.16 * k, 1.0, False)
    save('fx_door_bell.wav', s_, 0.45)

if __name__ == '__main__':
    amb_krab(); tug_loop(); fx_bell()
