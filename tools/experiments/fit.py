import numpy as np
from scipy.optimize import minimize, brentq
from tonestack_model import mag_db
fg=np.geomspace(150,2000,120)
def analyse(comp,m,t0=0.5):
    g=lambda l: mag_db(50,t0,l,m,comp)-mag_db(6000,t0,l,m,comp)
    try: l0=brentq(g,1e-4,1.0)
    except ValueError: return None
    ref=mag_db(50,t0,l0,m,comp)
    bup=mag_db(50,t0,1.0,m,comp)-ref; bdn=mag_db(50,t0,1e-3,m,comp)-ref
    tup=mag_db(6000,1.0,l0,m,comp)-ref; tdn=mag_db(6000,1e-3,l0,m,comp)-ref
    r=mag_db(fg,t0,l0,m,comp)-ref; fn=fg[np.argmin(r)]; depth=r.min()
    return dict(l0=l0,ref=ref,bup=bup,bdn=bdn,tup=tup,tdn=tdn,fn=fn,depth=depth,d500=mag_db(500,t0,l0,m,comp)-ref)
def cost(x):
    comp=tuple(np.exp(x[:7])); m=1/(1+np.exp(-x[7]))
    a=analyse(comp,m)
    if a is None: return 1e3
    c=0
    c+=max(0,13.0-a['bup'])**2+max(0,13.0+a['bdn'])**2
    c+=max(0,14.0-a['tup'])**2+max(0,14.0+a['tdn'])**2
    c+=20*np.log2(a['fn']/500)**2
    c+=0.05*(a['depth']+6)**2
    # stay near realistic values
    c+=0.01*sum((x[:7]-np.log(np.array([250e3,1e6,10e3,100e3,470e-12,47e-9,22e-9])))**2)
    return c
x0=np.r_[np.log([250e3,1e6,10e3,100e3,470e-12,47e-9,22e-9]),0.0]
best=None
for seed in range(6):
    xs=x0+np.random.default_rng(seed).normal(0,0.4,8)*(seed>0)
    r=minimize(cost,xs,method='Nelder-Mead',options=dict(maxiter=4000,xatol=1e-4,fatol=1e-7))
    if best is None or r.fun<best.fun: best=r
comp=tuple(np.exp(best.x[:7])); m=1/(1+np.exp(-best.x[7]))
print('cost',best.fun); print('comp',[f'{c:.4g}' for c in comp],'m',m)
print(analyse(comp,m))
for mm in [0.02,0.05,0.1,0.2,0.4,0.7,1.0]:
    a=analyse(comp,mm); print('m',mm, None if a is None else {k:round(v,2) for k,v in a.items()})
np.save('fit_result.npy',np.r_[comp,m])
