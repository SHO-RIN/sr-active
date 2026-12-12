"""Render comparison files.
usage: python3 tools/render_compare.py [outdir] [--round2] [--knobs [25,50,75]] [--cands C1,C3,C4] [--no-synth] [--input your_di.wav ...]
  --cands : with --knobs, render only these candidates (names: V1 C1 C2 C3 C4)
  --knobs : round 3. Candidates V1/C1/C2/C3 at knob positions (default 25,50,75 % of rotation; 50 % = centre).
            NOT loudness-matched (so the knob's level change is audible); one common gain per input file
            keeps the loudest render at -1 dBFS peak, so relative levels between all files are preserved."""
import sys, os, subprocess, numpy as np, soundfile as sf
from scipy.signal import lfilter, resample_poly
sys.path.insert(0,os.path.dirname(__file__)); from synth_bass import make_all, fs
def _find_harness():
    # SR_DSP_HARNESS env var, else build/dsp_harness, else any dsp_harness(.exe) under build/ (MSVC: build/release/Release/)
    import glob
    if os.environ.get('SR_DSP_HARNESS'): return os.environ['SR_DSP_HARNESS']
    root=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','build')
    for c in [os.path.join(root,'dsp_harness'),os.path.join(root,'dsp_harness.exe')]+sorted(glob.glob(os.path.join(root,'**','dsp_harness*'),recursive=True)):
        if os.path.isfile(c) and not c.endswith(('.pdb','.ilk','.obj','.d')): return c
    raise SystemExit('dsp_harness not found: build it (cmake --build build/release --target dsp_harness) or set SR_DSP_HARNESS')
H=_find_harness()
args=sys.argv[1:]; out='renders'
inputs=[]
# --round2 : only the follow-up set (Prototype A with internal MID 6/9/12 dB, Q2.0; B at 9 dB for reference)
ROUND2='--round2' in args
args=[a for a in args if a!='--round2']
NO_SYNTH='--no-synth' in args
args=[a for a in args if a!='--no-synth']
KNOBS=None; CANDS=None
if '--cands' in args:
    i=args.index('--cands'); CANDS=args[i+1].split(','); del args[i:i+2]
if '--knobs' in args:
    i=args.index('--knobs'); KNOBS=[25,50,75]
    if i+1<len(args) and args[i+1][0].isdigit(): KNOBS=[float(v) for v in args[i+1].split(',')]; del args[i+1]
    del args[i]
if '--input' in args:
    i=args.index('--input'); inputs=args[i+1:]; args=args[:i]
if args: out=args[0]
os.makedirs(out,exist_ok=True)
def run(x,b,t,proto,depth=-3,q=2.0,vol=0):
    p=subprocess.run([H,'process',str(fs),str(b),str(t),str(vol),'--proto',str(proto),'--depth',str(depth),'--q',str(q)],input=x.astype(np.float32).tobytes(),capture_output=True)
    return np.frombuffer(p.stdout,dtype=np.float32).astype(float)
def run_cand(x,cand,b,t,vol=0):
    p=subprocess.run([H,'process',str(fs),str(b),str(t),str(vol),'--cand',str(cand)],input=x.astype(np.float32).tobytes(),capture_output=True)
    return np.frombuffer(p.stdout,dtype=np.float32).astype(float)
CAND=['V1','C1','C2','C3','C4']   # harness --cand index = position in this list
def knob_db(pct,mx):  # knob rotation % -> parameter value (effective dB), same curve as Parameters.cpp toneRange (c=0.6)
    n=2*pct/100-1; return mx*n*(1+0.6*(1-abs(n)))
def knob_settings(knobs):
    out={}
    for p in knobs:
        if abs(p-50)<1e-9: out['knobs50_center']=(0.0,0.0); continue
        tag=f'{p:g}'
        out[f'BASS{tag}']=(knob_db(p,12),0.0); out[f'TREBLE{tag}']=(0.0,knob_db(p,13)); out[f'BOTH{tag}']=(knob_db(p,12),knob_db(p,13))
    return out
def lufs(x):  # ITU-R BS.1770 K-weighting (48 kHz coefficients), ungated mean square
    b1=[1.53512485958697,-2.69169618940638,1.19839281085285]; a1=[1,-1.69065929318241,0.73248077421585]
    b2=[1,-2,1]; a2=[1,-1.99004745483398,0.99007225036621]
    y=lfilter(b2,a2,lfilter(b1,a1,x)); return -0.691+10*np.log10(np.mean(y*y)+1e-20)
def match(y,ref_l): return y*10**((ref_l-lufs(y))/20)
sigs={} if NO_SYNTH else make_all()
for p in inputs:
    x,sr=sf.read(p,always_2d=True); x=x.mean(axis=1)
    if sr!=fs: x=resample_poly(x,fs,sr)
    sigs['user_'+os.path.splitext(os.path.basename(p))[0]]=x
settings={'neutral':(0,0),'bass+8':(8,0),'treble+8':(0,8),'smile_B+8_T+6':(8,6),'bass+12_treble-6':(12,-6)}
log=[]
if KNOBS is not None:
    ks=knob_settings(KNOBS)
    for name,x in sigs.items():
        d=os.path.join(out,name); os.makedirs(d,exist_ok=True)
        renders={'00_dry':x}
        for ci,cn in enumerate(CAND):
            if CANDS and cn not in CANDS: continue
            for sname,(b,t) in ks.items(): renders[f'R3_{cn}_{sname}']=run_cand(x,ci,b,t)
        g=10**(-1/20)/max(np.max(np.abs(y)) for y in renders.values())
        for fn,y in renders.items(): sf.write(f'{d}/{fn}.wav',y*g,fs,subtype='PCM_24')
        log.append(f'{name}: common gain {20*np.log10(g):+.1f} dB; '+', '.join(f'{fn} {lufs(y*g):.1f}' for fn,y in renders.items() if fn.endswith(('center','00_dry')) or 'BOTH75' in fn)+' (LUFS ungated)')
    open(os.path.join(out,'README_round3.txt'),'w').write('Candidates '+' / '.join(CANDS or CAND)+' at knob positions '+','.join(f'{k:g}' for k in KNOBS)+' % of rotation.\n'
     'BASSxx = only BASS moved, TREBLExx = only TREBLE, BOTHxx = both; knobs50_center = both at centre; VOLUME 0 dB.\n'
     'Not loudness-matched: one common gain per source keeps the loudest file at -1 dBFS, so level differences are real.\n'
     'Candidates: see docs/measurements/candidates_table.txt\nSource signals are SYNTHETIC unless prefixed user_.\n\n'+'\n'.join(log)+'\n')
    print('\n'.join(log)); print('files:',sum(len(f) for _,_,f in os.walk(out))); sys.exit(0)
for name,x in sigs.items():
    d=os.path.join(out,name); os.makedirs(d,exist_ok=True)
    sf.write(f'{d}/00_dry.wav',x,fs,subtype='PCM_24'); ref=lufs(x)
    # Round 2: Prototype A + internal MID candidates at every knob setting (B @ -9 dB for reference).
    # Note: at neutral knobs A and B are identical (both reduce to the same 500 Hz cut); they differ once BASS/TREBLE move.
    for sname,(b,t) in settings.items():
        for depth in (-6,-9,-12):
            y=match(run(x,b,t,0,depth,2.0),ref); sf.write(f'{d}/R2_{sname}_protoA_MID{-depth}dB_Q2.0.wav',y,fs,subtype='PCM_24')
        y=match(run(x,b,t,1,-9,2.0),ref); sf.write(f'{d}/R2_{sname}_protoB_MID9dB_Q2.0.wav',y,fs,subtype='PCM_24')
    if ROUND2:
        log.append(f'{name}: dry {ref:.1f} LUFS(ungated); round-2 renders matched to this'); continue
    for sname,(b,t) in settings.items():
        for proto,pn in ((0,'A'),(1,'B')):
            y=match(run(x,b,t,proto),ref); sf.write(f'{d}/AB_{sname}_proto{pn}.wav',y,fs,subtype='PCM_24')
    for depth in (-3,-6,-9):
        y=match(run(x,0,0,1,depth,2.0),ref); sf.write(f'{d}/MID_protoB_{-depth}dB_Q2.0.wav',y,fs,subtype='PCM_24')
    for q in (1.5,3.0):
        y=match(run(x,0,0,1,-6,q),ref); sf.write(f'{d}/MID_protoB_6dB_Q{q}.wav',y,fs,subtype='PCM_24')
    log.append(f'{name}: dry {ref:.1f} LUFS(ungated); all renders matched to this')
open(os.path.join(out,'README.txt'),'w').write('Loudness-matched renders (BS.1770 K-weighted, ungated) at 48 kHz/24-bit.\n'
 'R2_*: Prototype A with internal MID 6/9/12 dB (Q2.0) at each knob setting, plus B with MID 9 dB for reference.\n'
 'AB_*: Prototype A vs B at the same knob settings, MID -3 dB Q2.0.\nMID_*: Prototype B at neutral knobs with internal MID candidates.\n'
 'Source signals are SYNTHETIC (Karplus-Strong) unless prefixed user_.\n\n'+'\n'.join(log)+'\n')
print('\n'.join(log)); print('files:',sum(len(f) for _,_,f in os.walk(out)))
