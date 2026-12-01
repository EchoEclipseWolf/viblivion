; ps_3_0: packed inputs, centroid, vPos/vFace, cube/volume samplers, setp + predication, ifc, texkill mask, MRT, depth
ps_3_0
dcl_texcoord0 v0.xy
dcl_texcoord1 v0.zw
dcl_texcoord2_centroid v1
dcl_color1 v2
dcl vPos.xy
dcl vFace
dcl_cube s0
dcl_volume s1
def c0, 0, 0.5, 1, 2
texld r0, v1, s0
texldl r1, v1, s1
add r0, r0, v0
add r0, r0, v2
cmp r0.w, vFace, c0.z, c0.x
setp_ne p0, r0, c0.y
(p0.x) mov r0.x, vPos.x
(!p0) mov_sat r1, r0
ifc_gt r0.x, c0.w
texkill r0.xy
endif
mov oC0, r0
mov oC2, r1
mov oDepth, r1.z
