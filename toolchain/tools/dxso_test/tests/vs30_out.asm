; vs_3_0: packed outputs, relative output and input addressing, vertex texture fetch, fog + psize in one register
vs_3_0
dcl_position v0
dcl_texcoord0 v1
dcl_texcoord1 v2
dcl_texcoord2 v3
dcl_position o0
dcl_texcoord0 o1.xy
dcl_texcoord1 o1.zw
dcl_texcoord2 o2
dcl_texcoord3 o3
dcl_color0 o4
dcl_fog o5.x
dcl_psize o5.y
dcl_2d s0
defi i0, 2, 2, 1, 0
mov o0, v0
mov o1, v1
loop aL, i0
mov o[aL], v[aL]
endloop
texldl r1, v1, s0
mov o4, r1
mov o5.x, r1.x
mov o5.y, c1.x
