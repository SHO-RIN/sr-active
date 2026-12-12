"""Synthetic bass DI test signals (Karplus-Strong string + pluck position + pickup comb).
NOTE: synthetic — useful for A/B direction checks only. Real DI recordings should be used
for final voicing decisions (render_compare.py accepts any WAV)."""
import numpy as np
fs=48000
def string(f0,dur,bright,pluck_pos,decay,pickup_pos=0.18,slap=0.0,rng=None,tone_fc=3000):
    rng=rng or np.random.default_rng(0)
    N=int(fs*dur); P=fs/f0; Pi=int(P); frac=P-Pi
    # excitation: shaped noise burst / pulse
    exc=rng.standard_normal(Pi)
    a=np.exp(-2*np.pi*(150+bright*5000)/fs)   # 1-pole LP for softness
    for i in range(1,Pi): exc[i]=(1-a)*exc[i]+a*exc[i-1]
    k=int(pluck_pos*Pi); exc=exc-np.roll(exc,k)      # pluck-position comb
    buf=np.zeros(N+Pi+2); buf[:Pi]=exc
    g=decay; lp=0.45-0.35*bright
    for n in range(Pi,N+Pi):
        x0=buf[n-Pi]; x1=buf[n-Pi-1] if n-Pi-1>=0 else 0
        d=(1-frac)*x0+frac*x1
        buf[n]+=g*((1-lp)*d+lp*buf[n-1]) if n>Pi else g*d
    y=buf[Pi:Pi+N]
    kp=max(1,int(pickup_pos*P)); y=y-0.45*np.concatenate([np.zeros(kp),y[:-kp]])   # pickup position comb
    # pickup inductance / cable: 2nd-order resonant low-pass (passive pickup character)
    from scipy.signal import butter, lfilter
    b,a=butter(2,min(0.45,tone_fc/(fs/2))); y=lfilter(b,a,y)
    if slap>0:  # thumb impact / fret click: short broadband transient
        t=np.arange(int(0.012*fs)); click=rng.standard_normal(len(t))*np.exp(-t/(0.0015*fs))
        y[:len(t)]+=slap*click*np.max(np.abs(y))
    env=np.ones(N); r=int(0.02*fs); env[-r:]=np.linspace(1,0,r)
    return y*env
def riff(notes,style,bpm=96,seed=1):
    rng=np.random.default_rng(seed); beat=60/bpm; out=np.zeros(int(fs*(beat*len(notes)*0.5+1.5)))
    prm=dict(finger=dict(bright=0.1,pluck_pos=0.25,decay=0.9992,slap=0,tone_fc=1800),
             pick=dict(bright=0.7,pluck_pos=0.1,decay=0.999,slap=0.1,tone_fc=4500),
             slap=dict(bright=0.95,pluck_pos=0.04,decay=0.998,slap=0.5,tone_fc=7000))[style]
    for i,f0 in enumerate(notes):
        if f0<=0: continue
        s=string(f0,beat*0.5*1.4,rng=rng,**prm)*(0.8+0.2*rng.random())
        st=int(i*beat*0.5*fs); out[st:st+len(s)]+=s[:len(out)-st]
    return out
NOTE=lambda m:440*2**((m-69)/12)
def make_all():
    E1,A1,D2,G2,B0,F0=28,33,38,43,23,17
    sigs={
     'finger_4str_E':riff([NOTE(x) for x in [E1,E1,G2-12+12,A1,E1,E1,D2,A1, E1,0,E1,G2,A1,D2,E1,E1]],'finger'),
     'pick_4str_E':riff([NOTE(x) for x in [E1]*6+[A1,A1]+[E1]*6+[D2,G2]],'pick',bpm=120),
     'slap_4str_E':riff([NOTE(x) for x in [E1,E1+12,0,E1,A1,A1+12,0,E1, E1,E1+12,D2,E1+12,A1,0,E1+12,E1]],'slap',bpm=100),
     'finger_5str_lowB':riff([NOTE(x) for x in [B0,B0,D2-12,E1,B0,0,B0,A1]*2],'finger',bpm=80),
     'pick_6str_lowB_high':riff([NOTE(x) for x in [B0,B0+12,B0+19,B0+24,B0+31,B0+24,B0+19,B0+12]*2],'pick',bpm=110),
     'finger_dropF':riff([NOTE(x) for x in [F0,F0,0,F0,F0+3,F0,F0+5,F0]*2],'finger',bpm=70),
    }
    for k in sigs: sigs[k]=sigs[k]/np.max(np.abs(sigs[k]))*10**(-9/20)   # DI peaks at -9 dBFS
    return sigs
