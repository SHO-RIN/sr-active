"""Frequency-response measurements for Prototype A / B (analytic, from the real coefficient code)."""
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
print('Product voicing C4: knob values below are NOMINAL (±12 / ±13 = full rotation = ±19.2 / ±20.8 dB effective)')
def fr(fs,b,t,proto,depth=-9,q=2.0):
    r=subprocess.run([H,'fr',str(fs),str(b),str(t),'--proto',str(proto),'--depth',str(depth),'--q',str(q)],capture_output=True,text=True).stdout
    a=np.array([[float(x) for x in l.split(',')] for l in r.strip().split('\n')]); return a[:,0],a[:,1],a[:,2]
def at(f,m,x): return float(np.interp(np.log(x),np.log(f),m))
pts=[20,21.83,30.87,41.2,50,100,200,500,1000,2000,6000,10000,16000,20000]
res={}
for proto,name in ((0,'A'),(1,'B')):
    fig,ax=plt.subplots(1,2,figsize=(14,5)); rows=[]
    for b in (-12,0,12):
        for t in (-13,0,13):
            f,m,p=fr(48000,b,t,proto); ax[0].semilogx(f,m,label=f'B{b:+d} T{t:+d}'); ax[1].semilogx(f,p)
            rows.append(dict(bass=b,treble=t,**{f'{x:g}Hz':round(at(f,m,x),2) for x in pts}))
            mid=(f>200)&(f<1500); rows[-1]['mid_min_Hz']=round(float(f[mid][np.argmin(m[mid])]),1); rows[-1]['mid_min_dB']=round(float(m[mid].min()),2)
    for a,l in ((ax[0],'Magnitude dB'),(ax[1],'Phase deg')): a.set_xlim(10,24000); a.grid(True,which='both',alpha=.3); a.set_ylabel(l); a.set_xlabel('Hz')
    ax[0].set_ylim(-20,20); ax[0].legend(fontsize=7,ncol=3); fig.suptitle(f'Prototype {name}: BASS/TREBLE min/center/max (MID -9 dB, Q 2.0, 48 kHz)')
    for x in (50,500,6000): ax[0].axvline(x,color='k',lw=.5,ls=':')
    fig.savefig(f'{OUT}/fr_proto{name}_9combos.png',dpi=110); plt.close(fig)
    res[name]=rows
# mid candidates
fig,ax=plt.subplots(1,2,figsize=(14,5))
for i,(proto,name) in enumerate(((0,'A'),(1,'B'))):
    for d in (-3,-6,-9):
        for q in (1.5,2.0,3.0):
            f,m,_=fr(48000,0,0,proto,d,q); ax[i].semilogx(f,m,label=f'{d} dB Q{q}')
    ax[i].set_xlim(100,3000); ax[i].set_ylim(-12,2); ax[i].grid(True,which='both',alpha=.3); ax[i].legend(fontsize=7); ax[i].set_title(f'Prototype {name}: internal MID candidates (BASS/TREBLE 0)')
fig.savefig(f'{OUT}/fr_mid_candidates.png',dpi=110); plt.close(fig)
# sample-rate consistency
fig,ax=plt.subplots(1,2,figsize=(14,5)); srdev={}
for i,(proto,name) in enumerate(((0,'A'),(1,'B'))):
    ref=None; srdev[name]={}
    for fs in (44100,48000,88200,96000,176400,192000):
        f,m,_=fr(fs,12,13,proto); ax[i].semilogx(f,m,label=f'{fs}')
        if ref is None: ref=(f,m)
        else:
            g=np.geomspace(20,16000,300); srdev[name][fs]=round(float(np.max(np.abs(np.interp(g,f,m)-np.interp(g,*ref)))),3)
    ax[i].set_xlim(10,24000); ax[i].set_ylim(-5,20); ax[i].grid(True,which='both',alpha=.3); ax[i].legend(); ax[i].set_title(f'Prototype {name}: B+12/T+13 at each sample rate')
fig.savefig(f'{OUT}/fr_samplerates.png',dpi=110); plt.close(fig)
json.dump(dict(combos=res,samplerate_maxdev_vs_44k1_20Hz_16kHz=srdev),open(f'{OUT}/fr_results.json','w'),indent=1)
for name in res:
    print('Proto',name)
    print('  B   T  |'+''.join(f'{x:>8g}' for x in pts)+'  midmin@Hz')
    for r in res[name]: print(f"{r['bass']:+3d} {r['treble']:+3d} |"+''.join(f"{r[f'{x:g}Hz']:8.2f}" for x in pts)+f"  {r['mid_min_dB']:.1f}@{r['mid_min_Hz']:.0f}")
print('SR deviation (dB, 20Hz-16kHz, vs 44.1k):',srdev)
