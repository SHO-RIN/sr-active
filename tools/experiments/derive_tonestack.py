"""Symbolic nodal analysis of the SR-ACTIVE interactive passive tone network.
Topology: generic 3-pot passive network (public textbook "FMV" topology,
Yeh & Smith, DAFx 2006). Component values are SR-ACTIVE's own (see fit_tonestack.py).
Outputs polynomial coefficients b0..b3 / a0..a3 in s as functions of t (treble),
l (bass), m (mid) pot positions, to be pasted into ToneStackCoeffs.h."""
import sympy as sp
s,t,l,m = sp.symbols('s t l m', positive=True)
R1,R2,R3,R4,C1,C2,C3 = sp.symbols('R1 R2 R3 R4 C1 C2 C3', positive=True)
# R1 treble pot, R2 bass pot (rheostat), R3 mid pot (rheostat), R4 slope resistor
VA,VT,VY,VZ,VO = sp.symbols('VA VT VY VZ VO')
Vin = 1
eq = [
 # node A (after slope resistor)
 (VA-Vin)/R4 + (VA-VY)*s*C2 + (VA-VZ)*s*C3,
 # node T (treble pot top)
 (VT-Vin)*s*C1 + (VT-VO)/((1-t)*R1),
 # output (unloaded wiper)
 (VO-VT)/((1-t)*R1) + (VO-VY)/(t*R1),
 # node Y (treble pot bottom / bass pot top)
 (VY-VO)/(t*R1) + (VY-VA)*s*C2 + (VY-VZ)/(l*R2),
 # node Z (mid cap / mid pot)
 (VZ-VY)/(l*R2) + (VZ-VA)*s*C3 + VZ/(m*R3),
]
sol = sp.solve(eq,[VA,VT,VY,VZ,VO],dict=True)[0]
H = sp.together(sol[VO])
num,den = sp.fraction(H)
num = sp.Poly(sp.expand(num), s); den = sp.Poly(sp.expand(den), s)
# normalise by den constant term
d0 = den.coeff_monomial(1)
out=[]
for name,P in (('b',num),('a',den)):
    for k in range(4):
        c = sp.factor(sp.expand(P.coeff_monomial(s**k)/d0))
        out.append((f'{name}{k}', sp.simplify(c)))
for n,c in out: print(n,'=',sp.ccode(c))
