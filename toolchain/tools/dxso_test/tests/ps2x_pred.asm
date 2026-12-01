; ps_2_x: predicated texld, texldp/texldb/texldd, dp2add, oC1
ps_2_x
dcl t0
dcl_centroid t1.xy
dcl v1
dcl_2d s0
dcl_2d s1
def c0, 0, 1, 2, 0.5
texld r0, t0, s0
setp_gt p0, r0, c0.w
(p0) texld r1, t0, s1
(!p0.x) mov r1, c0.y
texldp r2, t0, s1
texldb r3, t1, s0
texldd r4, t0, s0, c1, c2
dp2add r5.x, r0, r1, c0.z
mad r1, r1, r5.x, v1
add r1, r1, r3
mov oC0, r1
add oC1, r2, r4
