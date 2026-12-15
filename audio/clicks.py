# Key-down and key-up share the UI frame grid. Times are in seconds.
import array
import math as m
import random
import wave
sr = 48000
cues = [('Scan', 7.55, 0.84, 0.069),
        ('Projects', 15.67, 0.88, 0.072),
        ('Expedition', 20.64, 0.86, 0.062),
        ('Command-K', 24.25, 0.84, 0.085),
        ('Find', 24 + 2.34 / 0.83, 1, 0.082),
        ('SSH', 39 + 2.07 / 0.74, 1, 0.073),
        ('Rules', 50, 0.86, 0.064),
        ('Registry', 1341 / 24, 0.98, 14 / 24),
        ('Repository', 1503 / 24, 0.98, 14 / 24),
        ('To delete', 65.23, 0.81, 0.068),
        ('Delete', 67.2, 1.04, 0.27),
        ('Age', 92.16, 0.93, 0.062),
        ('Night', 96.93, 0.89, 0.073)]
samples = array.array('h', [0]) * (sr * 120 * 2)
for j, (name, at, level, release) in enumerate(cues):
    r = random.Random(500 + j)
    start = m.ceil(at * 24 - 1e-05) * 2000
    print('%-12s frame %d  %.3fs' % (name, start // 2000, start / sr))
    for up in (0, 1):
        pitch = (1.19 if up else 1) * r.uniform(0.963, 1.035)
        pos = start + up * round(release * sr)
        amp = level * (0.38 if up else 1)
        f1 = f2 = 0
        for i in range(4100):
            t = i / sr
            f1 += 0.3 * (r.uniform(-1, 1) - f1)
            f2 += 0.08 * (f1 - f2)
            a = 2 * m.pi * t * pitch
            reson = 0.7 * m.sin(569 * a) * m.exp(-127 * t) + 0.47 * m.sin(1134 * a + 0.24) * m.exp(-221 * t) + 0.36 * m.sin(302 * a) * m.exp(-88 * t)
            z = (1 - m.exp(-2080 * t)) * (reson + 2.5 * (f1 - f2) * m.exp(-198 * t))
            val = round(3000 * amp * z)
            for ch in range(2):
                k = 2 * (pos + i) + ch
                samples[k] += val
                samples[k + 2 * (571 + ch * 193)] += round(val * 0.09)
                samples[k + 2 * (1204 - ch * 145)] += round(val * 0.043)
with wave.open('clicks.wav', 'wb') as w:
    w.setparams((2, 2, sr, 0, 'NONE', ''))
    w.writeframes(samples.tobytes())
