ps_1_3
tex t0
texdp3 t1, t0
texreg2rgb t2, t1
texreg2ar t3, t0
mov r0, t2
mul r0.rgb, r0, t1
add r0, r0, t3
