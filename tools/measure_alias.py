"""Aliasing (non-harmonic products) per round-3 candidate; no oversampling is used (zero latency)."""
import subprocess,numpy as np,os,glob
def _find_harness():
    # SR_DSP_HARNESS env var, else build/dsp_harness, else any dsp_harness(.exe) under build/ (MSVC: build/release/Release/)
    import glob
    if os.environ.get('SR_DSP_HARNESS'): return os.environ['SR_DSP_HARNESS']
    root=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','build')
    for c in [os.path.join(root,'dsp_harness'),os.path.join(root,'dsp_harness.exe')]+sorted(glob.glob(os.path.join(root,'**','dsp_harness*'),recursive=True)):
        if os.path.isfile(c) and not c.endswith(('.pdb','.ilk','.obj','.d')): return c
    raise SystemExit('dsp_harness not found: build it (cmake --build build/release --target dsp_harness) or set SR_DSP_HARNESS')
H=_find_harness(); fs=48000; t=np.arange(fs*2)/fs
for c in range(5):
  row=[]
  for f0,lvl,b,tr in ((5003,-30,6,6.5),(3001,-20,6,6.5),(5003,-6,6,6.5),(2003,-6,6,6.5)):
    x=10**(lvl/20)*np.sin(2*np.pi*f0*t)
    y=np.frombuffer(subprocess.run([H,'process',str(fs),str(b),str(tr),'0','--cand',str(c)],input=x.astype(np.float32).tobytes(),capture_output=True).stdout,dtype=np.float32)[fs:].astype(float)
    w=np.blackman(len(y)); S=np.abs(np.fft.rfft(y*w)); fr=np.fft.rfftfreq(len(y),1/fs); S/=S.max()
    mask=np.ones_like(S,bool)
    for k in range(1,40):
      fk=f0*k
      if fk<fs/2: mask&=np.abs(fr-fk)>6
    mask&=fr>20
    row.append(f'{f0}Hz{lvl} {"ctr" if b==0 else "75%"}: alias {20*np.log10(S[mask].max()):.0f} dB')
  print(['V1','C1','C2','C3','C4'][c],' | '.join(row))
