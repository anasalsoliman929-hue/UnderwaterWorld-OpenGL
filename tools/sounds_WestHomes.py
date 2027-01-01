# أصوات قسم WestHomes (الأدوات المشتركة من make_sounds.py). التشغيل: python tools/sounds_WestHomes.py
from make_sounds import *

def amb_pine():
    n = 8 * SR; t = np.arange(n) / SR
    x = np.sin(2 * np.pi * 110 * t) * 0.05 + band(noise(n, 50), 0, 300) * 0.8 + band(noise(n, 51), 1500, 5000) * 0.015
    for k in range(8):                                           # ساعة: tick-tock كل ثانية
        d = 0.12; tt_ = T(d)
        f = 1500 if k % 2 == 0 else 1000
        tick = (band(noise(len(tt_), 60 + k), 2000, 6000) * np.exp(-tt_ / 0.008) + np.sin(2 * np.pi * f * tt_) * np.exp(-tt_ / 0.02)) * 0.5
        add(x, tick, float(k))
    save('amb_pine.wav', x, 0.45)

def fx_rock():
    # رفع صخرة باتريك: خشخشة حجر ثقيل + هدير منخفض وحصى يتساقط
    d = 2.0; tt_ = T(d); n = len(tt_)
    rumble = band(noise(n, 340), 30, 260) * np.sin(np.pi * tt_ / d) ** 0.6 * 2.2
    grind = band(noise(n, 341), 300, 1300) * (0.5 + 0.5 * np.sin(2 * np.pi * 17 * tt_)) * np.sin(np.pi * tt_ / d) * 0.5
    rng = np.random.default_rng(342); gravel = np.zeros(n)
    for _ in range(28):
        tb = T(0.04); add(gravel, band(noise(len(tb), int(rng.integers(0, 1e6))), 1500, 6000) * np.exp(-tb / 0.01), rng.uniform(0.1, 1.8), rng.uniform(0.1, 0.4), False)
    save('fx_rock_lift.wav', rumble + grind + gravel, 0.8)
    d = 1.2; tt_ = T(d); n = len(tt_)
    boom = np.sin(2 * np.pi * (36 + 50 * np.exp(-tt_ * 14)) * tt_) * np.exp(-tt_ / 0.3) * 1.2 + band(noise(n, 343), 60, 600) * np.exp(-tt_ / 0.12) * 0.7
    dust = band(noise(n, 344), 2500, 7000) * np.exp(-tt_ / 0.4) * 0.12
    save('fx_rock_down.wav', boom + dust, 0.9)

if __name__ == '__main__':
    amb_pine(); fx_rock()
