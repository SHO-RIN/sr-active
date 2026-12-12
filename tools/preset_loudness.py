"""Preset VOLUME = loudness compensation vs Default (BS.1770 K-weighting, ungated, mean over the
synthetic test basses), rounded to 0.5 dB.  usage: python3 tools/preset_loudness.py [--cand N]"""
import sys, os, subprocess, numpy as np
sys.path.insert(0, os.path.dirname(__file__))
from synth_bass import make_all, fs  # noqa: E402
src = open(os.path.join(os.path.dirname(__file__), 'measure_fr.py')).read()
exec(src[src.index('def _find_harness'):src.index('H=_find_harness()')])
H = _find_harness()  # noqa: F821
extra = sys.argv[1:]
PRESETS = [('Default', 0, 0), ('Studio Clean', 1.5, 1.0), ('Vintage Warm', 5, -4), ('Classic Slap', 6, 7), ('Modern Slap', 8, 10),
           ('Finger Style', 3, -1.5), ('Pick Attack', 1, 6), ('Deep Bass', 10, -5), ('Low Tuning', 2.5, 4), ('Mix Ready', 3, 3.5)]
def lufs(x):
    from scipy.signal import lfilter
    y = lfilter([1, -2, 1], [1, -1.99004745483398, 0.99007225036621],
                lfilter([1.53512485958697, -2.69169618940638, 1.19839281085285], [1, -1.69065929318241, 0.73248077421585], x))
    return -0.691 + 10 * np.log10(np.mean(y * y) + 1e-20)
sigs = make_all()
def loud(b, t):
    v = []
    for x in sigs.values():
        p = subprocess.run([H, 'process', str(fs), str(b), str(t), '0'] + extra, input=x.astype(np.float32).tobytes(), capture_output=True)
        v.append(lufs(np.frombuffer(p.stdout, dtype=np.float32).astype(float)))
    return np.mean(v)
ref = loud(0, 0)
for n, b, t in PRESETS:
    d = loud(b, t) - ref
    print(f'{n:14s} bass {b:+5.1f} treble {t:+5.1f}: {d:+5.2f} LU vs Default -> VOLUME {-round(d * 2) / 2:+.1f}')
