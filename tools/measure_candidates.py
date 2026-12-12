"""Round-3 candidates: knob law, frequency response at knob positions, harmonic density.
usage: python3 tools/measure_candidates.py [outdir]   (default docs/measurements)"""
import subprocess, numpy as np, sys, os, json
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
def _find_harness():
    # SR_DSP_HARNESS env var, else build/dsp_harness, else any dsp_harness(.exe) under build/ (MSVC: build/release/Release/)
    import glob
    if os.environ.get('SR_DSP_HARNESS'): return os.environ['SR_DSP_HARNESS']
    root=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','build')
    for c in [os.path.join(root,'dsp_harness'),os.path.join(root,'dsp_harness.exe')]+sorted(glob.glob(os.path.join(root,'**','dsp_harness*'),recursive=True)):
        if os.path.isfile(c) and not c.endswith(('.pdb','.ilk','.obj','.d')): return c
    raise SystemExit('dsp_harness not found: build it (cmake --build build/release --target dsp_harness) or set SR_DSP_HARNESS')
H=_find_harness()
OUT=sys.argv[1] if len(sys.argv)>1 else 'docs/measurements'; os.makedirs(OUT,exist_ok=True)
NAMES=['V1','C1 (release)','C2','C3','C4']
def knob_db(pct,mx):  # knob rotation % -> parameter value (effective dB), same curve as Parameters.cpp toneRange (c=0.6)
    n=2*pct/100-1; return mx*n*(1+0.6*(1-abs(n)))
def fr(c,b,t,fs=48000):
    r=subprocess.run([H,'fr',str(fs),str(b),str(t),'--cand',str(c)],capture_output=True,text=True).stdout
    a=np.array([[float(x) for x in l.split(',')] for l in r.strip().split('\n')]); return a[:,0],a[:,1]
def at(f,m,x): return float(np.interp(np.log(x),np.log(f),m))
def proc(c,x,b=0,t=0,fs=48000):
    p=subprocess.run([H,'process',str(fs),str(b),str(t),'0','--cand',str(c)],input=x.astype(np.float32).tobytes(),capture_output=True)
    return np.frombuffer(p.stdout,dtype=np.float32).astype(float)
def harmonics(y,f0,fs=48000):
    y=y[len(y)//2:]; n=len(y); w=np.hanning(n); S=np.abs(np.fft.rfft(y*w)); fr_=np.fft.rfftfreq(n,1/fs)
    amp=lambda f: S[np.argmin(np.abs(fr_-f))]
    h=[amp(f0*k) for k in range(1,9)]; thd=np.sqrt(sum(a*a for a in h[1:]))/h[0]
    return 20*np.log10(thd+1e-12), [20*np.log10(a/h[0]+1e-12) for a in h[1:5]]
res={}
bass_pts=[50,100,200,400]; treb_pts=[1000,2000,3000,6000,10000]
fig,ax=plt.subplots(2,5,figsize=(24,8),sharey='row')
for c in range(5):
    r=dict(bass={},treble={},thd={})
    for pct in (0,25,40,60,75,100):
        f,m=fr(c,knob_db(pct,12),0); r['bass'][pct]={f'{x}Hz':round(at(f,m,x)-at(f,fr(c,0,0)[1],x),2) for x in bass_pts}
        f,m=fr(c,0,knob_db(pct,13)); r['treble'][pct]={f'{x}Hz':round(at(f,m,x)-at(f,fr(c,0,0)[1],x),2) for x in treb_pts}
    for pct in (0,25,50,75,100):
        f,m=fr(c,knob_db(pct,12),0); ax[0,c].semilogx(f,m,label=f'BASS {pct}%')
        f,m=fr(c,0,knob_db(pct,13)); ax[1,c].semilogx(f,m,label=f'TREBLE {pct}%')
    for a in ax[:,c]: a.set_xlim(20,20000); a.set_ylim(-22,22); a.grid(True,which='both',alpha=.3); a.legend(fontsize=7)
    ax[0,c].set_title(NAMES[c].replace('確定版v1','current'))
    fs=48000; t=np.arange(fs*2)/fs
    for lvl in (-18,-12,-6):
        x=10**(lvl/20)*np.sin(2*np.pi*100*t)
        for label,b in (('neutral',0),('BASS75%',knob_db(75,12))):
            thd,hs=harmonics(proc(c,x,b),100); r['thd'][f'{lvl}dBFS_{label}']=dict(THD_dB=round(thd,1),H2_H5_dB=[round(v,1) for v in hs])
    res[NAMES[c]]=r
fig.suptitle('Round-3 candidates: response at knob positions (MID -9 dB Q2 included, 48 kHz)'); fig.tight_layout()
fig.savefig(f'{OUT}/fr_candidates_knobs.png',dpi=100); plt.close(fig)
json.dump(res,open(f'{OUT}/candidates_results.json','w'),indent=1,ensure_ascii=False)
L=[]
for n,r in res.items():
    L.append(f'== {n}')
    L.append('  BASS knob %  -> boost vs center at '+'/'.join(f'{x}' for x in bass_pts)+' Hz')
    for p,v in r['bass'].items(): L.append(f'    {p:>3}%: '+'  '.join(f'{x:+6.1f}' for x in v.values()))
    L.append('  TREBLE knob % -> boost vs center at '+'/'.join(f'{x}' for x in treb_pts)+' Hz')
    for p,v in r['treble'].items(): L.append(f'    {p:>3}%: '+'  '.join(f'{x:+6.1f}' for x in v.values()))
    L.append('  THD (100 Hz sine): '+'  '.join(f"{k} {v['THD_dB']:.1f}dB" for k,v in r['thd'].items()))
open(f'{OUT}/candidates_table.txt','w').write('\n'.join(L)+'\n'); print('\n'.join(L))
