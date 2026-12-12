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
