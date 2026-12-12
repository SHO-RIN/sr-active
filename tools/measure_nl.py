"""Nonlinear measurements: THD, THD+N, H2/H3 balance, DC, aliasing, oversampling comparison."""
import subprocess, numpy as np, json, os, sys
from scipy.signal import resample_poly
def _find_harness():
    # SR_DSP_HARNESS env var, else build/dsp_harness, else any dsp_harness(.exe) under build/ (MSVC: build/release/Release/)
    import glob
    if os.environ.get('SR_DSP_HARNESS'): return os.environ['SR_DSP_HARNESS']
    root=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','build')
    for c in [os.path.join(root,'dsp_harness'),os.path.join(root,'dsp_harness.exe')]+sorted(glob.glob(os.path.join(root,'**','dsp_harness*'),recursive=True)):
        if os.path.isfile(c) and not c.endswith(('.pdb','.ilk','.obj','.d')): return c
    raise SystemExit('dsp_harness not found: build it (cmake --build build/release --target dsp_harness) or set SR_DSP_HARNESS')
H=_find_harness()
OUT=sys.argv[1] if len(sys.argv)>1 else 'docs/measurements'
def run(x,fs,b=0,t=0,vol=0,proto=1,sat=1):
    p=subprocess.run([H,'process',str(fs),str(b),str(t),str(vol),'--proto',str(proto),'--sat',str(sat)],input=x.astype(np.float32).tobytes(),capture_output=True)
    return np.frombuffer(p.stdout,dtype=np.float32).astype(float)
def spectrum(y,fs):
    y=y[len(y)//2:]; w=np.blackman(len(y)); Y=np.abs(np.fft.rfft(y*w)); f=np.fft.rfftfreq(len(y),1/fs); return f,Y
def band(f,Y,f0,bw=2):
    i=np.abs(f-f0)<bw; return np.sqrt(np.sum(Y[i]**2))
def analyse(y,fs,f0):
    f,Y=spectrum(y,fs); fund=band(f,Y,f0)
    harm=[band(f,Y,k*f0) if k*f0<fs/2-50 else 0.0 for k in range(2,11)]
    tot=np.sqrt(np.sum(Y[(f>10)]**2)); noise_dist=np.sqrt(max(tot**2-fund**2,0))
    # non-harmonic (aliased) energy: everything except fundamental & its harmonics below Nyquist
    mask=(f>10)
    for k in range(1,60):
        if k*f0<fs/2: mask&=~(np.abs(f-k*f0)<2)
    alias=np.sqrt(np.sum(Y[mask]**2))
    db=lambda v:20*np.log10(max(v,1e-15)/fund)
    return dict(THD_dB=round(db(np.sqrt(sum(h*h for h in harm))),1),THDN_dB=round(db(noise_dist),1),
                H2_dB=round(db(harm[0]),1),H3_dB=round(db(harm[1]),1),H4_dB=round(db(harm[2]),1),H5_dB=round(db(harm[3]),1),
                nonharmonic_dB=round(db(alias),1),DC=float(np.mean(y[len(y)//2:])))
fs=48000; N=fs*4; n=np.arange(N); res={}
for f0,b,t,label in ((41.0,0,0,'E1 ~41Hz neutral'),(41.0,12,0,'E1 ~41Hz BASS+12'),(1000,0,0,'1kHz neutral'),(1000,12,13,'1kHz B+12 T+13')):
    rows={}
    for lvl in (-40,-24,-18,-12,-6,0,3,6):
        x=10**(lvl/20)*np.sin(2*np.pi*f0*n/fs)
        rows[f'{lvl:+d} dBFS']=analyse(run(x,fs,b,t),fs,f0)
    res[label]=rows
# aliasing: 5 kHz, treble +13, +6 dBFS : native vs 4x oversampled
for lvl,tr in ((-6,13),(0,13),(0,0),(6,13)):
    f0=4987.0; x=10**(lvl/20)*np.sin(2*np.pi*f0*n/fs)
    native=analyse(run(x,fs,0,tr),fs,f0)
    xo=resample_poly(x,4,1); yo=resample_poly(run(xo,fs*4,0,tr),1,4)
    res[f'aliasing 4987Hz {lvl:+d}dBFS T{tr:+d}']={'native (0 latency)':native,'4x oversampled (reference)':analyse(yo,fs,f0)}
# bass DI-like test: E1 + harmonics
json.dump(res,open(f'{OUT}/nl_results.json','w'),indent=1)
for k,v in res.items():
    print('==',k)
    for l,r in v.items(): print(f'  {l:28s}',{a:(round(b,7) if a=='DC' else float(b)) for a,b in r.items()})
