# أصوات قسم Harbor (الأدوات المشتركة من make_sounds.py). التشغيل: python tools/sounds_Harbor.py
from make_sounds import *

def amb_harbor():
    n = 12 * SR; t = np.arange(n) / SR
    lap = band(noise(n, 8), 0, 400) * 6.0
    lap *= 0.55 + 0.45 * np.cos(2 * np.pi * t / 12 * 4) ** 2     # ملامسة الموج للرصيف كل 3 ثوانٍ
    x = lap + band(noise(n, 9), 800, 3000) * 0.12
    for t0 in (2.5, 7.4):                                        # صرير الخشب والحبال
        d = 0.9; tt_ = T(d)
        saw = (((np.cumsum(95 + 70 * tt_ / d + 6 * np.sin(2 * np.pi * 9 * tt_)) / SR) % 1) * 2 - 1)
        add(x, band(saw, 200, 1800) * np.sin(np.pi * tt_ / d) * 0.5, t0)
    tb = T(3.0)                                                  # جرس العوّامة
    bell = sum(np.sin(2 * np.pi * f * tb) * a for f, a in ((523, 1.0), (1480, 0.5), (2200, 0.3), (3100, 0.15))) * np.exp(-tb / 0.9)
    add(x, bell * 0.18, 5.0)
    save('amb_harbor.wav', x, 0.5)

def sub_loop():
    n = 6 * SR; t = np.arange(n) / SR
    x = np.sin(2 * np.pi * 66 * t) * 0.5 * (1 + 0.3 * np.sin(2 * np.pi * 2 * t)) + band(noise(n, 90), 60, 500) * (0.5 + 0.5 * np.cos(2 * np.pi * 12 * t)) * 0.9
    tp = T(1.6); ping = np.sin(2 * np.pi * 1050 * tp) * np.exp(-tp / 0.35)
    add(x, ping * 0.35, 3.0)
    save('loop_sub.wav', x, 0.5)

def rocket_loop():
    n = 4 * SR; t = np.arange(n) / SR
    x = band(noise(n, 110), 120, 3500) * 1.0 + band(noise(n, 111), 25, 150) * 3.0
    x *= 1 + 0.2 * np.sin(2 * np.pi * 8 * t)
    save('loop_rocket.wav', x, 0.8)

def fx_rocket():
    d = 4.0; tt_ = T(d)
    beeps = np.zeros(len(tt_))
    for k in range(3):
        tb = T(0.2); add(beeps, np.sin(2 * np.pi * 880 * tb) * np.sin(np.pi * tb / 0.2) ** 0.5, float(k), 1.0, False)
    tb = T(0.55); add(beeps, np.sin(2 * np.pi * 1320 * tb) * np.minimum(tb / 0.01, 1) * np.exp(-tb / 0.4), 3.0, 1.0, False)
    save('fx_countdown.wav', beeps, 0.6)
    d = 1.6; tt_ = T(d)
    s = band(noise(len(tt_), 320), 80, 2800) * np.minimum(tt_ / 0.12, 1) * np.exp(-(tt_ - 0.12).clip(0) / 0.6)
    s += np.sin(2 * np.pi * (60 - 20 * tt_) * tt_) * np.exp(-tt_ / 0.4) * 1.2
    save('fx_ignite.wav', s, 0.9)
    d = 3.2; tt_ = T(d)
    horn = sum(np.sin(2 * np.pi * k * 98 * tt_) / k for k in range(1, 7)) + 0.8 * sum(np.sin(2 * np.pi * k * 123.5 * tt_) / k for k in range(1, 5))
    horn = band(horn, 0, 1300) * (smoothstep(0, 0.35, tt_) * (1 - smoothstep(1.7, 2.9, tt_)))
    echo = horn.copy(); echo[int(0.3 * SR):] += horn[:-int(0.3 * SR)] * 0.35; echo[int(0.6 * SR):] += horn[:-int(0.6 * SR)] * 0.15
    save('fx_foghorn.wav', echo, 0.8)

if __name__ == '__main__':
    amb_harbor(); sub_loop(); rocket_loop(); fx_rocket()
