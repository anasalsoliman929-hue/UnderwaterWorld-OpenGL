# أصوات قسم AmusementPark (الأدوات المشتركة من make_sounds.py). التشغيل: python tools/sounds_AmusementPark.py
from make_sounds import *

def carousel():
    q = 0.40                                                     # ربع نوتة (3/4)
    mel = [('E5', 1), ('G5', 1), ('E5', 1), ('D5', 1), ('F5', 1), ('D5', 1), ('C5', 1), ('E5', 1), ('G5', 1), ('C6', 3),
           ('A5', 1), ('C6', 1), ('A5', 1), ('G5', 1), ('B5', 1), ('G5', 1), ('F5', 1), ('A5', 1), ('D5', 1), ('C5', 3)]
    bass = ['C3', 'G2', 'C3', 'C3', 'F2', 'C3', 'F2', 'C3']
    n = int(len(bass) * 3 * q * SR); x = np.zeros(n); t0 = 0.0
    def organ(f, d):
        tt_ = T(d); ph = 2 * np.pi * f * tt_ + 0.02 * np.sin(2 * np.pi * 5.5 * tt_)
        w = np.sin(ph) + 0.5 * np.sin(2 * ph) + 0.33 * np.sin(3 * ph) + 0.2 * np.sin(4 * ph)
        return w * np.minimum(tt_ / 0.01, 1) * np.minimum((d - tt_) / 0.04, 1) * np.clip(1.0 - 0.15 * tt_ / d, 0, 1)
    for name, beats in mel:
        d = beats * q * 0.96; add(x, organ(nf(name), d), t0, 0.5); t0 += beats * q
    for b in range(len(bass)):                                   # أوم-باه-باه
        r = nf(bass[b]); root = organ(r, q * 0.8)
        chord = organ(r * 2, q * 0.5) + organ(r * 2.5, q * 0.5) + organ(r * 3, q * 0.5)
        add(x, root, b * 3 * q, 0.55)
        add(x, chord, (b * 3 + 1) * q, 0.18); add(x, chord, (b * 3 + 2) * q, 0.18)
    save('loop_carousel.wav', x, 0.7)

def wheel():
    n = 6 * SR; t = np.arange(n) / SR
    x = np.sin(2 * np.pi * 54 * t) * 0.35 + band(noise(n, 70), 60, 500) * 1.2
    for k in range(24):                                          # نقرات التروس كل ربع ثانية
        d = 0.05; tt_ = T(d)
        add(x, band(noise(len(tt_), 80 + k), 800, 3500) * np.exp(-tt_ / 0.01) * 0.3, k * 0.25)
    x += band(noise(n, 71), 300, 900) * (0.3 + 0.3 * np.sin(2 * np.pi * t / 6)) * 0.4      # صرير خفيف
    save('loop_wheel.wav', x, 0.55)

def arcade():
    beat = 0.40; chords = [('A', [0, 3, 7]), ('F', [0, 4, 7]), ('C', [0, 4, 7]), ('G', [0, 4, 7])] * 2
    n = int(len(chords) * 4 * beat * SR); x = np.zeros(n)
    def pulse(f, d, duty=0.25, vol=1.0):
        tt_ = T(d); ph = (f * tt_) % 1.0
        return ((ph < duty) * 2.0 - 1.0) * np.minimum(tt_ / 0.003, 1) * np.exp(-tt_ / (d * 0.8)) * vol
    def tri(f, d):
        tt_ = T(d); ph = (f * tt_) % 1.0
        return (np.abs(ph * 4 - 2) - 1) * np.minimum(tt_ / 0.003, 1) * np.minimum((d - tt_) / 0.01, 1)
    root_midi = {'A': 57, 'F': 53, 'C': 48, 'G': 55}
    for c, (name, iv) in enumerate(chords):
        base = root_midi[name]; t0 = c * 4 * beat
        for s in range(16):                                      # أربيجيو 16 جزء
            m = base + 12 + iv[s % 3] + (12 if (s // 3) % 2 else 0)
            add(x, pulse(440 * 2 ** ((m - 69) / 12), 0.095, 0.25, 0.45), t0 + s * beat / 4)
        add(x, tri(440 * 2 ** ((base - 24 - 69) / 12), beat * 0.9) * 0.9, t0)
        add(x, tri(440 * 2 ** ((base - 24 - 69) / 12), beat * 0.9) * 0.9, t0 + 2 * beat)
        mel = [0, 7, 12, 7, 10, 7, 12, 14]                      # لحن علوي بسيط
        for k in range(8):
            if (c + k) % 2 == 0: add(x, pulse(440 * 2 ** ((base + 24 + mel[k] - 69) / 12), beat * 0.45, 0.5, 0.35), t0 + k * beat / 2)
        for k in range(8):                                       # طبول
            hat = band(noise(int(0.04 * SR), 100 + c * 8 + k), 5000, None) * np.exp(-T(0.04) / 0.01) * 0.25
            add(x, hat, t0 + k * beat / 2)
        kick = np.sin(2 * np.pi * (140 * np.exp(-T(0.15) * 22) + 40) * T(0.15)) * np.exp(-T(0.15) / 0.05)
        add(x, kick * 0.9, t0); add(x, kick * 0.9, t0 + 2 * beat)
    save('loop_arcade.wav', x, 0.6)

def fx_arcade():
    d = 0.5; tt_ = T(d); s = np.zeros(len(tt_))
    add(s, np.sign(np.sin(2 * np.pi * 988 * T(0.08))) * np.exp(-T(0.08) / 0.1), 0.0, 1.0, False)
    add(s, np.sign(np.sin(2 * np.pi * 1319 * T(0.42))) * np.exp(-T(0.42) / 0.12), 0.08, 1.0, False)
    save('fx_coin.wav', s, 0.5)
    s = np.zeros(int(0.4 * SR))
    for k, f in enumerate((880, 740, 622, 523, 392)):
        tb = T(0.07); add(s, (((f * tb) % 1) < 0.5) * 2.0 - 1.0, 0.07 * k, 1.0, False)
    save('fx_bleep.wav', s * 0.8, 0.45)
    d = 1.6; tt_ = T(d)
    saw = (((np.cumsum(170 + 90 * np.sin(2 * np.pi * 1.2 * tt_)) / SR) % 1) * 2 - 1)
    claw = band(saw, 250, 2600) * np.sin(np.pi * tt_ / d) ** 0.4
    for k in range(6): claw += band(noise(int(0.03 * SR), 330 + k), 1500, 5000).repeat(1)[:0].sum() if False else 0
    save('fx_claw.wav', claw, 0.6)
    d = 0.7; tt_ = T(d)
    boop = np.sin(2 * np.pi * np.cumsum(230 - 120 * np.clip(tt_ / 0.35, 0, 1) + 25 * np.sin(2 * np.pi * 14 * tt_)) / SR) * np.exp(-tt_ / 0.2)
    save('fx_jelly.wav', boop, 0.6)

if __name__ == '__main__':
    carousel(); wheel(); arcade(); fx_arcade()
