; vs_2_x: loop/rep/if/ifc/breakc/breakp/setp/predication/call/callnz/label/ret, sincos (SM2 form), sgn, crs, nrm
vs_2_x
dcl_position v0
dcl_texcoord v1
defi i0, 4, 2, 3, 0
defb b1, true
def c90, 0, 1, 2, 3
mov r0, c90.x
loop aL, i0
add r0, r0, c[aL + 4]
loop aL, i1
add r0.z, r0.z, c[aL + 30].x
endloop
breakc_gt r0.x, c90.w
endloop
rep i1
add r0.y, r0.y, c90.y
setp_lt p0, r0, c90.z
(p0) add r0, r0, c90.y
(!p0.y) mov r1, v1
breakp p0.x
endrep
if b1
call l0
else
callnz l1, b2
endif
ifc_ge r0.w, c90.y
callnz l1, !p0.z
endif
if !b3
mov r2, c0
endif
if p0.w
mov r2.x, c1.x
endif
sincos r3.xy, r0.x, c40, c41
sgn r4, r0, r5, r6
crs r5.xyz, r0, r1
nrm r6, r1
pow r7.x, r0.x, c90.z
abs r8, r0
mov oPos, r0
mov oT0, r1
mov oT1, r2
mov oT2, r3
add oT3, r4, r5
mul oT4, r6, r7.x
mov oT5, r8
ret
label l0
mul r1, r1, c90.z
ret
label l1
add r1, r1, c90.y
mova a0.x, r1.x
mov r2, c[a0.x + 2]
ret
