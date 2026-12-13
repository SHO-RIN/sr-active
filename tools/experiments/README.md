# tools/experiments — development experiments (not shipped)

These scripts were an early, abandoned exploration for **Prototype B**: a passive tone network modelled by
nodal analysis. The Prototype B in `Source/dsp/SRActiveDSP.h` (DEV builds only) does not use these equations.
It uses its own interactive shelf rules. The product uses Prototype A (DSP_Design_JA.md §0, §10). Nothing here
is compiled into the VST3 / AU or included in any package.

- Method source: D. T. Yeh and J. O. Smith, "Discretization of the '59 Fender Bassman Tone Stack",
  Proc. DAFx-06, 2006, https://www.dafx.de/paper-archive/2006/papers/p_001.pdf. It covers the generic 3-knob
  passive "FMV" topology and its symbolic nodal analysis.
- The equations and component values were derived independently by SR-AUDIO from that public textbook
  topology, with targets taken from the published nominal figures (DSP_Design_JA.md §0). No manufacturer
  schematic, firmware or code was used.
- Trademarks in the cited paper's title belong to their owners. SR-AUDIO is not affiliated with them.
