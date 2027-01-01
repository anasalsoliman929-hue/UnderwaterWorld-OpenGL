# make_sounds.py : يولّد كل الأصوات (مجلد sounds) بالتخليق الرقمي: أصوات خلفية متكررة ومؤثرات قصيرة
#   التشغيل (من مجلد المشروع):   python tools/make_sounds.py        (يحتاج: pip install numpy)
#   كل الأصوات WAV أحادية 16 بت 22050 هرتز، مولّدة بالكود (لا ملفات جاهزة ولا حقوق نشر).
import os, wave
import numpy as np

SR = 22050
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'sounds')
os.makedirs(OUT, exist_ok=True)

def T(sec): return np.arange(int(sec * SR)) / SR
def noise(n, seed): return np.random.default_rng(seed).standard_normal(n)
def smoothstep(a, b, x):
    t = np.clip((x - a) / (b - a + 1e-9), 0, 1); return t * t * (3 - 2 * t)

def band(x, lo=0, hi=None, s=0.15):
    """مرشح تردد بالتحويل الفوريي (دوري: صالح للأصوات المتكررة). lo=0 → تمرير منخفض ، hi=None → تمرير مرتفع"""
    X = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1 / SR); g = np.ones_like(f)
    if lo > 0: g *= smoothstep(lo * (1 - s), lo * (1 + s), f)
    if hi: g *= 1 - smoothstep(hi * (1 - s), hi * (1 + s), f)
    return np.fft.irfft(X * g, len(x))

def make_loop(x, ms=30):
    """نمزج ذيل الصوت مع بدايته فلا تُسمع نقرة عند التكرار، ونزيل الإزاحة DC"""
    L = int(ms / 1000.0 * SR); x = x - x.mean()
    tail = x[-L:].copy(); y = x[:-L].copy(); w = np.linspace(0, 1, L)
    y[:L] = y[:L] * w + tail * (1 - w)
    return y

def save(name, x, peak=0.85):
    x = np.asarray(x, dtype=np.float64)
    if name.startswith('amb_') or name.startswith('loop_'): x = make_loop(x)
    m = np.max(np.abs(x)) + 1e-9
    x = x / m * peak
    with wave.open(os.path.join(OUT, name), 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR)
        w.writeframes((np.clip(x, -1, 1) * 32767).astype('<i2').tobytes())

def add(buf, snd, t0, gain=1.0, wrap=True):
    """نضيف صوتاً إلى buf عند الزمن t0 (مع التفاف دائري للأصوات المتكررة)"""
    i0 = int(t0 * SR); n = len(snd)
    idx = (np.arange(n) + i0)
    if wrap: buf[idx % len(buf)] += snd * gain
    else:
        ok = idx < len(buf); buf[idx[ok]] += snd[ok] * gain

def env(t, a, d):                      # صعود سريع ثم تلاشٍ أسي
    return np.minimum(t / max(a, 1e-4), 1) * np.exp(-t / d)

def freq_sweep(t, f0, f1, dur):
    f = f0 + (f1 - f0) * np.clip(t / dur, 0, 1)
    return np.sin(2 * np.pi * np.cumsum(f) / SR)

NOTE = {'C': 0, 'D': 2, 'E': 4, 'F': 5, 'G': 7, 'A': 9, 'B': 11}
def nf(name):                          # مثل "E5" أو "F#4"
    n = NOTE[name[0]]; o = int(name[-1]); s = 1 if '#' in name else 0
    return 440.0 * 2 ** ((n + s + 12 * (o - 4) - 9) / 12.0)

# ------------------------------------------------------------ أصوات الخلفية (متكررة)
def amb_water():
    n = 14 * SR; t = np.arange(n) / SR
    x = band(noise(n, 1), 0, 220) * 5.0 + band(noise(n, 2), 500, 2500) * 0.35
    x *= 0.8 + 0.2 * np.sin(2 * np.pi * t / 14 * 1)              # موجة بطيئة
    rng = np.random.default_rng(3)
    for _ in range(26):                                          # فقاعات بعيدة
        d = rng.uniform(0.08, 0.2); tt_ = T(d); f0 = rng.uniform(300, 700)
        add(x, freq_sweep(tt_, f0, f0 * 2.2, d) * env(tt_, 0.004, d / 3) * rng.uniform(0.08, 0.2), rng.uniform(0, 14))
    save('amb_water.wav', x, 0.5)

def amb_trench():
    n = 16 * SR; t = np.arange(n) / SR
    x = band(noise(n, 5), 0, 90) * 8.0 + band(noise(n, 6), 150, 700) * 0.25
    for t0, f0, f1 in ((2.0, 210, 105), (9.5, 160, 260)):        # نداء حوت (انزلاق ترددي)
        d = 3.2; tt_ = T(d)
        w = freq_sweep(tt_, f0, f1, d) * (1 + 0.1 * np.sin(2 * np.pi * 5.5 * tt_))
        add(x, w * np.sin(np.pi * tt_ / d) ** 2 * 0.35, t0)
    x *= 0.85 + 0.15 * np.sin(2 * np.pi * t / 16 * 2)
    save('amb_trench.wav', x, 0.5)

def radio_loop():                                                    # مسجّل البيوت: لحن أصلي هادئ (أوكوليلي وجهير)
    beat = 0.32; n = int(32 * beat * SR); x = np.zeros(n)
    chords = [('C4', 'E4', 'G4'), ('A3', 'C4', 'E4'), ('F3', 'A3', 'C4'), ('G3', 'B3', 'D4')]
    tune = ['G4', None, 'E4', 'G4', 'A4', None, 'G4', None, 'E4', None, 'C4', 'E4', 'A4', None, 'E4', None,
            'F4', None, 'A4', 'C5', 'A4', None, 'F4', None, 'G4', 'B4', 'D5', None, 'B4', None, 'G4', None]
    def pluck(f, d): t = T(d); return sum(np.sin(2 * np.pi * f * k * t) / k ** 1.6 * np.exp(-t * (2.5 + 1.8 * k)) for k in range(1, 6))
    for b in range(4):
        for s in (0, 3, 4, 6):
            for k, c in enumerate(chords[b]): add(x, pluck(nf(c), 0.7), (b * 8 + s) * beat + 0.012 * k, 0.22)
        for s in (0, 4): add(x, np.sin(2 * np.pi * nf(chords[b][0]) / 2 * T(0.5)) * env(T(0.5), 0.01, 0.22), (b * 8 + s) * beat, 0.45)
    for i, m in enumerate(tune):
        if m: add(x, pluck(nf(m), 0.8), i * beat, 0.55)
    save('loop_radio.wav', x, 0.6)

# ------------------------------------------------------------ المؤثرات القصيرة
def fx_steps():
    for i in range(3):                                           # خطوة على الرمل تحت الماء: خشخشة مكتومة
        d = 0.28; tt_ = T(d); r = np.random.default_rng(200 + i)
        s = band(noise(len(tt_), 200 + i), 150, 1100 + 150 * i) * env(tt_, 0.006, 0.07)
        s += np.sin(2 * np.pi * (70 + 5 * i) * tt_) * np.exp(-tt_ / 0.05) * 0.5
        grain = band(noise(len(tt_), 210 + i), 1500, 4000) * np.exp(-tt_ / 0.03) * 0.15
        save('fx_step_sand%d.wav' % (i + 1), s + grain, 0.7)
    for i in range(3):                                           # خطوة على الخشب: طَق
        d = 0.22; tt_ = T(d); f = 170 + 20 * i
        s = np.sin(2 * np.pi * f * tt_) * np.exp(-tt_ / 0.05) + 0.5 * np.sin(2 * np.pi * f * 2.1 * tt_) * np.exp(-tt_ / 0.03)
        s += band(noise(len(tt_), 220 + i), 800, 3500) * np.exp(-tt_ / 0.012) * 0.6
        save('fx_step_wood%d.wav' % (i + 1), s, 0.75)

def fx_bubbles():
    for i, f0 in enumerate((350, 460, 290)):
        d = 0.32; tt_ = T(d)
        s = freq_sweep(tt_, f0, f0 * 2.6, d * 0.8) * np.sin(np.pi * np.clip(tt_ / (d * 0.9), 0, 1)) ** 0.6 * np.exp(-tt_ / 0.12)
        save('fx_bubble%d.wav' % (i + 1), s, 0.6)

def fx_doors():
    # باب خشب: نقرة المزلاج + همسة هواء ناعمة + نقرة خشب خفيفة (بلا صرير مخيف)
    d = 0.6; tt_ = T(d); n = len(tt_)
    click = band(noise(n, 301), 2200, 6500) * np.exp(-tt_ / 0.006) * 0.8
    knock = (np.sin(2 * np.pi * 160 * tt_) * np.exp(-tt_ / 0.035)) * 0.45
    sw = np.clip((tt_ - 0.04) / 0.1, 0, 1) * np.clip((0.5 - tt_) / 0.2, 0, 1)
    swoosh = band(noise(n, 302), 350, 1500) * sw * 0.55
    squeak = np.sin(2 * np.pi * np.cumsum(620 + 120 * np.clip((tt_ - 0.08) / 0.2, 0, 1)) / SR) * np.exp(-((tt_ - 0.2) / 0.07) ** 2) * 0.05
    save('fx_door_open.wav', click + knock + swoosh + squeak, 0.7)
    d = 0.6; tt_ = T(d); n = len(tt_)
    thud = np.sin(2 * np.pi * (48 + 70 * np.exp(-tt_ * 28)) * tt_) * np.exp(-tt_ / 0.11) + band(noise(n, 303), 0, 650) * np.exp(-tt_ / 0.045) * 0.5
    latch = band(noise(n, 304), 1800, 6500) * np.exp(-(tt_ - 0.075).clip(0) / 0.008) * (tt_ > 0.075) * 0.55
    save('fx_door_close.wav', thud + latch, 0.8)
    # باب منزلق إلكتروني (صالة الألعاب): حفيف + صافرتان
    d = 0.7; tt_ = T(d); n = len(tt_); s_ = np.zeros(n)
    sw = np.clip(tt_ / 0.05, 0, 1) * np.clip((0.55 - tt_) / 0.3, 0, 1)
    s_ += band(noise(n, 305), 700, 4500) * sw * 0.5
    for t0, f in ((0.0, 1175.0), (0.58, 880.0)):
        tb = T(0.07); add(s_, np.sin(2 * np.pi * f * tb) * np.sin(np.pi * tb / 0.07), t0, 0.5, False)
    save('fx_door_slide.wav', s_, 0.55)

def fx_machines():
    tt_ = T(0.12); save('fx_switch.wav', band(noise(len(tt_), 310), 1500, 7000) * np.exp(-tt_ / 0.012) + np.sin(2 * np.pi * 700 * tt_) * np.exp(-tt_ / 0.02) * 0.4, 0.7)
    d = 0.9; tt_ = T(d)
    up = (((np.cumsum(60 + 220 * (tt_ / d) ** 1.5) / SR) % 1) * 2 - 1) * np.sin(np.pi * tt_ / d) ** 0.5
    save('fx_machine_on.wav', band(up, 80, 1800), 0.6)
    down = (((np.cumsum(280 - 220 * (tt_ / d) ** 0.7) / SR) % 1) * 2 - 1) * np.cos(np.pi * tt_ / d / 2) ** 1.5
    save('fx_machine_off.wav', band(down, 80, 1800), 0.6)

def fx_ui():
    d = 1.4; tt_ = T(d); s = np.zeros(len(tt_))
    for k, f in enumerate((1046.5, 1318.5, 1568.0)):
        tb = T(1.1); bell = sum(np.sin(2 * np.pi * f * m * tb) * a for m, a in ((1, 1.0), (2.76, 0.35), (5.4, 0.12))) * env(tb, 0.004, 0.35)
        add(s, bell, 0.11 * k, 1.0, False)
    save('fx_chime.wav', s, 0.6)

if __name__ == '__main__':
    amb_water(); amb_trench(); radio_loop()
    fx_steps(); fx_bubbles(); fx_doors(); fx_machines(); fx_ui()
    print('sounds written to', os.path.abspath(OUT))
