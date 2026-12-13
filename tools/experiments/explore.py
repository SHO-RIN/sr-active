# --- SR-ACTIVE development experiment (NOT part of any product build) ---------------------------------
# Source of the method: D. T. Yeh and J. O. Smith, "Discretization of the '59 Fender Bassman Tone Stack",
#   Proc. DAFx-06, 2006 -- https://www.dafx.de/paper-archive/2006/papers/p_001.pdf
#   (the generic 3-knob passive "FMV" tone-network topology and its symbolic nodal analysis).
# The equations and all component values here were derived independently by SR-AUDIO from that public
# textbook topology. Nothing is copied from any manufacturer's schematic, firmware or code. This was an early,
# abandoned exploration for Prototype B: the Prototype B in Source/dsp uses its own interactive shelf rules, not
# these equations. Nothing here is compiled into the VST3 / AU or shipped.
# Trademarks named in the reference title belong to their owners; SR-AUDIO is not affiliated with them.
# -----------------------------------------------------------------------------------------------------
import numpy as np, itertools
from tonestack_model import mag_db
def evalc(comp, m):
    L=np.linspace(1e-3,1,60); T=np.linspace(1e-3,1,60)
    # bass range at 50Hz with t=0.5, treble range at 6k with l=0.5
    b=[mag_db(50,0.5,l,m,comp) for l in L]; tr=[mag_db(6000,t,0.5,m,comp) for t in T]
    f=np.geomspace(100,3000,200); r=mag_db(f,0.5,0.5,m,comp)
    return max(b)-min(b), max(tr)-min(tr), f[np.argmin(r)]
best=[]
for R1,R2,R3,R4,C1,C2,C3,m in itertools.product([250e3,500e3],[250e3,500e3,1e6],[10e3,25e3,50e3],[22e3,47e3,100e3],
        [470e-12,1e-9,2.2e-9],[22e-9,47e-9,100e-9],[10e-9,22e-9,47e-9],[0.2,0.5]):
    comp=(R1,R2,R3,R4,C1,C2,C3)
    br,tr,fn=evalc(comp,m)
    if br>=26 and tr>=28: best.append((abs(np.log2(fn/500)),br,tr,fn,comp,m))
best.sort(key=lambda x:x[0])
for x in best[:15]: print(np.round(x[0],3),round(x[1],1),round(x[2],1),round(x[3]),x[4],x[5])
print(len(best))
