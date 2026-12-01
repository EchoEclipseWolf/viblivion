; ps_1_3: texbem/texbeml/texreg2gb, co-issue, cnd ordering, modifiers, result shifts
ps_1_3
def c0, 0.5, 0.5, 0.5, 0.5
tex t0
texbem t1, t0
texbeml t2, t0
texreg2gb t3, t1
mul r0, t1, t2
+mov r0.a, t3.a
cnd r1, r0.a, t0, t3
+cnd r1.a, r0.a, c0.a, t0.a
lrp_sat r0, c0, r0, r1
mad_x2 r0.rgb, 1-r0, t0_bx2, -v0_bias
dp3_x4 r1, t0_bx2, v1_bx2
sub_d2 r0.a, r1.b, c1
