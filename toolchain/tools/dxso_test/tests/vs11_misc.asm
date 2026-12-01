; vs_1_1: a0 floor, relative constants, matrix macros, expp/logp/lit/dst, all SM1 outputs
vs_1_1
dcl_position v0
dcl_normal v3
dcl_texcoord0 v7
def c95, 0.5, 1.0, 2.0, 3.0
mov a0.x, v7.z
m4x4 oPos, v0, c[a0.x + 10]
m3x3 r0.xyz, v3, c4
m3x2 r1.xy, v3, c4
m4x3 r2.xyz, v0, c4
m3x4 r3, v3, c4
expp r4, v7.x
logp r5, v7.y
exp r6, v7.x
log r7.x, v7.x
lit r8, r0
dst r9, r1, r2
sge r10, r0, r1
slt r10.yw, r0, c95.x
mov oD0, r8
mov oD1.xyz, c[a0.x]
mov oT0, v7
mov oT1.xy, r9
mov oFog, r10.w
mov oPts, c95.y
frc r11.xy, v7
mov oT7, r11
