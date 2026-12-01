; ps_1_4: texld/texcrd with _dz/_dw, bem, phase, texdepth, texkill, cmp
ps_1_4
def c0, 0.5, 0.5, 0.5, 0.5
texld r0, t0
texcrd r1.xyz, t1_dz
texld r2, t2_dw.xyw
bem r3.xy, r1, r0
phase
texld r4, r3
texdepth r5
texkill t3
mul r0, r4, r2
cmp r0.a, r0, c0, r1
