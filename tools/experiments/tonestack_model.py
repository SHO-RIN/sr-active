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
import numpy as np
def coeffs(t,l,m,R1,R2,R3,R4,C1,C2,C3):
    b1 = C1*R1*t + C1*R2*l + C1*R3*m + C2*R2*l + C2*R3*m + C3*R3*m
    b2 = (C1*C2*R1*R2*l + C1*C2*R1*R3*m + C1*C2*R1*R4*t + C1*C2*R2*R4*l + C1*C2*R3*R4*m + C1*C3*R1*R3*m
          + C1*C3*R1*R4*t + C1*C3*R2*R3*l*m + C1*C3*R2*R4*l + C1*C3*R3*R4*m + C2*C3*R2*R3*l*m)
    b3 = C1*C2*C3*R2*l*(R1*R3*m + R1*R4*t + R3*R4*m)
    a1 = C1*R1 + C1*R2*l + C1*R3*m + C2*R2*l + C2*R3*m + C2*R4 + C3*R3*m + C3*R4
    a2 = (C1*C2*R1*R2*l + C1*C2*R1*R3*m + C1*C2*R1*R4 + C1*C2*R2*R4*l + C1*C2*R3*R4*m + C1*C3*R1*R3*m
          + C1*C3*R1*R4 + C1*C3*R2*R3*l*m + C1*C3*R2*R4*l + C1*C3*R3*R4*m + C2*C3*R2*R3*l*m + C2*C3*R2*R4*l)
    a3 = C1*C2*C3*R2*l*(R1*R3*m + R1*R4 + R3*R4*m)
    return np.array([0,b1,b2,b3]), np.array([1,a1,a2,a3])
def mag_db(f,t,l,m,comp):
    b,a = coeffs(t,l,m,*comp)
    s = 2j*np.pi*np.asarray(f,float)
    H = np.polyval(b[::-1],s)/np.polyval(a[::-1],s)
    return 20*np.log10(np.abs(H)+1e-30)
