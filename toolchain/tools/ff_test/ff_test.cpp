// ff_test: exercises the fixed-function GLSL generators (src/RHI/Vulkan/VkFixedFunction.cpp).
//
// Builds representative D3D9 fixed-function states (FVF-style declarations, lighting, texgen, texture transforms,
// every texture stage op / argument modifier, the stage setups Gamebryo's NiD3DDefaultShader and the Bink movie
// player use, ...), generates the vertex and pixel shader for each unique key, compiles them with ShaderCompiler
// (shaderc) and validates the SPIR-V with spirv-val. Also checks the FFStateBlock layout against the std140 offsets
// glslang assigns to the GLSL block, key determinism, and a few FillFFStateBlock values.
//
//   ff_test.exe [--out DIR]     (default DIR: E:\vk-work\ff_out; GLSL as <case>.vert/.frag, SPIR-V as .spv)
// Exit code 0 = everything compiled and validated.
#include "RHI/Vulkan/ShaderCompiler.h"
#include "RHI/Vulkan/VkFixedFunction.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace rhi::vk;
namespace fs = std::filesystem;

namespace
{

const char* kSdkBin = "C:\\VulkanSDK\\1.3.243.0\\Bin\\";

// ---- D3D9 state snapshot -----------------------------------------------------------------------------------------

struct State
{
    DWORD rs[256];
    DWORD ts[8][33];
    D3DMATRIX world, view, proj, tex[8];
    D3DMATERIAL9 material;
    D3DLIGHT9 lights[8];
    uint32_t lightCount = 0;
    std::vector<D3DVERTEXELEMENT9> decl;
    DxsoSamplerType types[8] = {};
    D3DVIEWPORT9 vp = {0, 0, 1280, 720, 0.0f, 1.0f};
    bool vsBound = false;

    FFInputs Inputs() const
    {
        FFInputs in;
        memset(&in, 0, sizeof(in));
        in.renderStates = rs;
        in.textureStages = ts;
        in.world = &world;
        in.view = &view;
        in.projection = &proj;
        in.textureTransforms = tex;
        in.material = &material;
        in.lights = lights;
        in.enabledLightCount = lightCount;
        in.vertexElements = decl.data();
        for (int i = 0; i < 8; i++)
            in.textureTypes[i] = types[i];
        in.viewport = vp;
        in.vertexShaderBound = vsBound;
        return in;
    }
};

D3DMATRIX Ident()
{
    D3DMATRIX m;
    memset(&m, 0, sizeof(m));
    m._11 = m._22 = m._33 = m._44 = 1.0f;
    return m;
}

DWORD FloatBits(float f)
{
    DWORD d;
    memcpy(&d, &f, 4);
    return d;
}

// D3D9 default device state (render states the FF pipeline looks at, texture stage defaults).
State Defaults()
{
    State s;
    memset(s.rs, 0, sizeof(s.rs));
    memset(s.ts, 0, sizeof(s.ts));
    s.rs[D3DRS_ZENABLE] = D3DZB_TRUE;
    s.rs[D3DRS_LIGHTING] = TRUE;
    s.rs[D3DRS_COLORVERTEX] = TRUE;
    s.rs[D3DRS_LOCALVIEWER] = TRUE;
    s.rs[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_COLOR1;
    s.rs[D3DRS_SPECULARMATERIALSOURCE] = D3DMCS_COLOR2;
    s.rs[D3DRS_AMBIENTMATERIALSOURCE] = D3DMCS_MATERIAL;
    s.rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_MATERIAL;
    s.rs[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFF;
    s.rs[D3DRS_FOGEND] = FloatBits(1.0f);
    s.rs[D3DRS_FOGDENSITY] = FloatBits(1.0f);
    for (int i = 0; i < 8; i++)
    {
        DWORD* t = s.ts[i];
        t[D3DTSS_COLOROP] = i == 0 ? D3DTOP_MODULATE : D3DTOP_DISABLE;
        t[D3DTSS_COLORARG1] = D3DTA_TEXTURE;
        t[D3DTSS_COLORARG2] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAOP] = i == 0 ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
        t[D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
        t[D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
        t[D3DTSS_COLORARG0] = D3DTA_CURRENT;
        t[D3DTSS_ALPHAARG0] = D3DTA_CURRENT;
        t[D3DTSS_RESULTARG] = D3DTA_CURRENT;
        t[D3DTSS_TEXCOORDINDEX] = i;
        t[D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_DISABLE;
        t[D3DTSS_CONSTANT] = 0xFF808080 + i;
        s.tex[i] = Ident();
    }
    s.world = Ident();
    s.view = Ident();
    s.proj = Ident();
    memset(&s.material, 0, sizeof(s.material));
    s.material.Diffuse = {0.8f, 0.7f, 0.6f, 1.0f};
    s.material.Ambient = {0.2f, 0.2f, 0.2f, 1.0f};
    s.material.Specular = {1.0f, 1.0f, 1.0f, 1.0f};
    s.material.Power = 16.0f;
    memset(s.lights, 0, sizeof(s.lights));
    return s;
}

// ---- declarations ------------------------------------------------------------------------------------------------

struct El
{
    BYTE usage, index, type;
};

const El XYZ = {D3DDECLUSAGE_POSITION, 0, D3DDECLTYPE_FLOAT3};
const El XYZRHW = {D3DDECLUSAGE_POSITIONT, 0, D3DDECLTYPE_FLOAT4};
const El NORMAL = {D3DDECLUSAGE_NORMAL, 0, D3DDECLTYPE_FLOAT3};
const El DIFFUSE = {D3DDECLUSAGE_COLOR, 0, D3DDECLTYPE_D3DCOLOR};
const El SPECULAR = {D3DDECLUSAGE_COLOR, 1, D3DDECLTYPE_D3DCOLOR};
const El PSIZE = {D3DDECLUSAGE_PSIZE, 0, D3DDECLTYPE_FLOAT1};
El TEX(int index, int comps = 2)
{
    return {D3DDECLUSAGE_TEXCOORD, BYTE(index), BYTE(D3DDECLTYPE_FLOAT1 + comps - 1)};
}

void SetDecl(State& s, std::initializer_list<El> els)
{
    s.decl.clear();
    WORD offset = 0;
    for (const El& e : els)
    {
        s.decl.push_back({0, offset, e.type, D3DDECLMETHOD_DEFAULT, e.usage, e.index});
        offset += 16;
    }
    s.decl.push_back({0xFF, 0, D3DDECLTYPE_UNUSED, 0, 0, 0});
}

D3DLIGHT9 Light(D3DLIGHTTYPE type, int i)
{
    D3DLIGHT9 l;
    memset(&l, 0, sizeof(l));
    l.Type = type;
    l.Diffuse = {1.0f, 0.9f, 0.8f, 1.0f};
    l.Specular = {1.0f, 1.0f, 1.0f, 1.0f};
    l.Ambient = {0.1f, 0.1f, 0.1f, 1.0f};
    l.Position = {float(i), 10.0f, -5.0f};
    l.Direction = {0.3f, -1.0f, 0.2f};
    l.Range = 100.0f;
    l.Falloff = 1.0f;
    l.Attenuation0 = 1.0f;
    l.Attenuation1 = 0.01f;
    l.Theta = 0.5f;
    l.Phi = 1.0f;
    return l;
}

void SetStage(State& s, int n, DWORD cop, DWORD c1, DWORD c2, DWORD aop, DWORD a1, DWORD a2)
{
    DWORD* t = s.ts[n];
    t[D3DTSS_COLOROP] = cop;
    t[D3DTSS_COLORARG1] = c1;
    t[D3DTSS_COLORARG2] = c2;
    t[D3DTSS_ALPHAOP] = aop;
    t[D3DTSS_ALPHAARG1] = a1;
    t[D3DTSS_ALPHAARG2] = a2;
}

struct Case
{
    std::string name;
    State s;
};

// ---- the cases ---------------------------------------------------------------------------------------------------

std::vector<Case> BuildCases()
{
    std::vector<Case> cases;
    auto add = [&](const std::string& name, const State& s) { cases.push_back({name, s}); };
    State base = Defaults();
    SetDecl(base, {XYZ, DIFFUSE, TEX(0)});
    base.types[0] = DxsoSamplerType::Tex2D;
    base.rs[D3DRS_LIGHTING] = FALSE;

    // --- Gamebryo NiD3DDefaultShader / game setups ---
    {
        // Base map, APPLY_MODULATE: MODULATE(TEXTURE, DIFFUSE) for colour and alpha.
        State s = base;
        SetStage(s, 0, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE);
        add("gb_basemap_modulate", s);
        // ... with a texture transform (PackTextureTransform: COUNT2)
        s.ts[0][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_COUNT2;
        add("gb_basemap_modulate_textransform", s);
        // ... lit, with the light manager's material source modes and a normal
        SetDecl(s, {XYZ, NORMAL, DIFFUSE, TEX(0)});
        s.rs[D3DRS_LIGHTING] = TRUE;
        s.lights[0] = Light(D3DLIGHT_DIRECTIONAL, 0);
        s.lights[1] = Light(D3DLIGHT_POINT, 1);
        s.lightCount = 2;
        s.rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_MATERIAL;
        s.rs[D3DRS_AMBIENTMATERIALSOURCE] = D3DMCS_COLOR1;
        s.rs[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_COLOR1;
        add("gb_lit_amb_diff", s);
        s.rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_COLOR1;
        s.rs[D3DRS_AMBIENTMATERIALSOURCE] = D3DMCS_MATERIAL;
        s.rs[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_MATERIAL;
        add("gb_lit_emissive", s);
        s.rs[D3DRS_EMISSIVEMATERIALSOURCE] = D3DMCS_MATERIAL;
        s.rs[D3DRS_SPECULARENABLE] = TRUE;  // NiSpecularProperty
        s.rs[D3DRS_NORMALIZENORMALS] = TRUE;  // SetModelTransform with scale != 1
        add("gb_lit_ignore_specular_normalize", s);
        // Base map, APPLY_REPLACE: SELECTARG1(TEXTURE), lighting off.
        s = base;
        SetStage(s, 0, D3DTOP_SELECTARG1, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG1, D3DTA_TEXTURE, D3DTA_CURRENT);
        add("gb_basemap_replace", s);
        // No base map: SELECTARG1(DIFFUSE), alpha SELECTARG2(CURRENT) / SELECTARG1(DIFFUSE).
        s = base;
        s.types[0] = DxsoSamplerType::None;
        SetStage(s, 0, D3DTOP_SELECTARG1, D3DTA_DIFFUSE, D3DTA_CURRENT, D3DTOP_SELECTARG2, D3DTA_DIFFUSE, D3DTA_CURRENT);
        add("gb_nomap_vertexcolor", s);
        s.ts[0][D3DTSS_ALPHAOP] = D3DTOP_SELECTARG1;
        add("gb_nomap_vertexalpha", s);
        // ClosePass base-alpha stage: stage 1 SELECTARG2(TEXTURE, CURRENT) colour, MODULATE(TEXTURE, DIFFUSE) alpha.
        s = base;
        SetDecl(s, {XYZ, DIFFUSE, TEX(0), TEX(1)});
        s.types[1] = DxsoSamplerType::Tex2D;
        SetStage(s, 0, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE, D3DTOP_SELECTARG2, D3DTA_TEXTURE, D3DTA_CURRENT);
        SetStage(s, 1, D3DTOP_SELECTARG2, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE);
        s.ts[1][D3DTSS_TEXCOORDINDEX] = 0;
        add("gb_basealpha_pass", s);
        // NiD3DShader projected light / shadow: CAMERASPACEPOSITION, COUNT3 | PROJECTED (or COUNT2), MODULATE.
        s = base;
        SetDecl(s, {XYZ, NORMAL, TEX(0)});
        s.types[1] = DxsoSamplerType::Tex2D;
        SetStage(s, 1, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG2, D3DTA_TEXTURE, D3DTA_CURRENT);
        s.ts[1][D3DTSS_TEXCOORDINDEX] = D3DTSS_TCI_CAMERASPACEPOSITION;
        s.ts[1][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_COUNT3 | D3DTTFF_PROJECTED;
        add("gb_projected_light", s);
        s.ts[1][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_COUNT2;
        add("gb_world_parallel", s);
        // Environment maps: CAMERASPACEREFLECTIONVECTOR COUNT3 (cube) / COUNT2 (sphere-ish 2D), CAMERASPACENORMAL.
        s.types[1] = DxsoSamplerType::Cube;
        s.ts[1][D3DTSS_TEXCOORDINDEX] = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR;
        s.ts[1][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_COUNT3;
        add("gb_envmap_cube", s);
        s.types[1] = DxsoSamplerType::Tex2D;
        s.ts[1][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_COUNT2;
        add("gb_envmap_2d", s);
        s.ts[1][D3DTSS_TEXCOORDINDEX] = D3DTSS_TCI_CAMERASPACENORMAL;
        s.ts[1][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_COUNT3;
        s.types[1] = DxsoSamplerType::Cube;
        add("gb_normalmap_cube", s);
        // Bink movie player: XYZRHW | TEX1, MODULATE(TEXTURE, CURRENT), alpha SELECTARG1(TEXTURE).
        s = base;
        SetDecl(s, {XYZRHW, TEX(0)});
        s.rs[D3DRS_ZENABLE] = FALSE;
        SetStage(s, 0, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG1, D3DTA_TEXTURE, D3DTA_CURRENT);
        add("movie_xyzrhw_tex1", s);
        SetDecl(s, {XYZ, TEX(0)});
        add("movie_xyz_tex1", s);
        // BSShader passes with a vertex shader and fixed-function blending of a disabled cascade.
        s = base;
        s.vsBound = true;
        SetStage(s, 0, D3DTOP_DISABLE, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_DISABLE, D3DTA_TEXTURE, D3DTA_CURRENT);
        add("vsbound_disabled", s);
        s.ts[0][D3DTSS_COLOROP] = D3DTOP_MODULATE;
        s.ts[0][D3DTSS_TEXTURETRANSFORMFLAGS] = D3DTTFF_PROJECTED;
        add("vsbound_projected", s);
    }

    // --- vertex formats ---
    {
        State s = base;
        add("xyz_diffuse_tex1", s);
        SetDecl(s, {XYZ});
        add("xyz_only", s);
        SetDecl(s, {XYZRHW, DIFFUSE, TEX(0)});
        add("xyzrhw_diffuse_tex1", s);
        SetDecl(s, {XYZRHW, DIFFUSE, SPECULAR, TEX(0), TEX(1)});
        s.types[1] = DxsoSamplerType::Tex2D;
        SetStage(s, 1, D3DTOP_ADD, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_DISABLE, 0, 0);
        s.rs[D3DRS_SPECULARENABLE] = TRUE;
        add("xyzrhw_diffuse_specular_tex2", s);
        s = base;
        SetDecl(s, {XYZ, PSIZE, DIFFUSE});
        add("xyz_psize_diffuse", s);
        SetDecl(s, {XYZ, NORMAL, TEX(0), TEX(1)});
        s.types[1] = DxsoSamplerType::Tex2D;
        s.ts[0][D3DTSS_TEXCOORDINDEX] = 1;
        s.ts[1][D3DTSS_TEXCOORDINDEX] = 0;
        SetStage(s, 1, D3DTOP_MODULATE2X, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG2, D3DTA_TEXTURE, D3DTA_CURRENT);
        add("xyz_normal_tex2_swapped", s);
    }

    // --- lighting ---
    {
        State s = base;
        SetDecl(s, {XYZ, NORMAL, TEX(0)});
        s.rs[D3DRS_LIGHTING] = TRUE;
        const D3DLIGHTTYPE types[3] = {D3DLIGHT_POINT, D3DLIGHT_SPOT, D3DLIGHT_DIRECTIONAL};
        const char* names[3] = {"point", "spot", "dir"};
        for (int t = 0; t < 3; t++)
            for (uint32_t n : {1u, 2u, 8u})
            {
                for (uint32_t i = 0; i < n; i++)
                    s.lights[i] = Light(types[t], int(i));
                s.lightCount = n;
                add("lit_" + std::string(names[t]) + "_" + std::to_string(n), s);
            }
        for (uint32_t i = 0; i < 8; i++)
            s.lights[i] = Light(types[i % 3], int(i));
        s.lightCount = 8;
        add("lit_mixed_8", s);
        s.lightCount = 0;
        add("lit_no_lights", s);
        s.lightCount = 3;
        s.rs[D3DRS_LOCALVIEWER] = FALSE;
        add("lit_mixed_3_nonlocal", s);
        s.rs[D3DRS_NORMALIZENORMALS] = TRUE;
        add("lit_mixed_3_normalize", s);
        // Material sources: every source for every material colour, with both vertex colours present.
        SetDecl(s, {XYZ, NORMAL, DIFFUSE, SPECULAR, TEX(0)});
        const DWORD srcStates[4] = {D3DRS_DIFFUSEMATERIALSOURCE, D3DRS_AMBIENTMATERIALSOURCE,
                                    D3DRS_SPECULARMATERIALSOURCE, D3DRS_EMISSIVEMATERIALSOURCE};
        for (int m = 0; m < 4; m++)
            for (DWORD src : {D3DMCS_MATERIAL, D3DMCS_COLOR1, D3DMCS_COLOR2})
            {
                State v = s;
                v.rs[srcStates[m]] = src;
                add("lit_src" + std::to_string(m) + "_" + std::to_string(src), v);
            }
        State v = s;
        v.rs[D3DRS_COLORVERTEX] = FALSE;
        add("lit_colorvertex_off", v);
        v = s;
        SetDecl(v, {XYZ, DIFFUSE, TEX(0)});
        add("lit_no_normal", v);
        v = s;
        v.rs[D3DRS_SPECULARENABLE] = TRUE;
        add("lit_specular", v);
    }

    // --- fog / specular interplay (fog itself is runtime state; the VS must still compile with all inputs) ---
    {
        State s = base;
        SetDecl(s, {XYZ, DIFFUSE, SPECULAR, TEX(0)});
        s.rs[D3DRS_FOGENABLE] = TRUE;
        s.rs[D3DRS_FOGVERTEXMODE] = D3DFOG_LINEAR;
        s.rs[D3DRS_RANGEFOGENABLE] = TRUE;
        add("fog_vertex_linear_range_specular", s);
        s.rs[D3DRS_SPECULARENABLE] = TRUE;
        add("fog_specular_enable", s);
    }

    // --- texture coordinates: passthru with every source size / transform flag combination ---
    {
        const DWORD flagSet[] = {D3DTTFF_DISABLE, D3DTTFF_COUNT1, D3DTTFF_COUNT2, D3DTTFF_COUNT3, D3DTTFF_COUNT4,
                                 D3DTTFF_PROJECTED, D3DTTFF_COUNT2 | D3DTTFF_PROJECTED,
                                 D3DTTFF_COUNT3 | D3DTTFF_PROJECTED, D3DTTFF_COUNT4 | D3DTTFF_PROJECTED};
        for (int comps = 1; comps <= 4; comps++)
            for (DWORD f : flagSet)
            {
                State s = base;
                SetDecl(s, {XYZ, DIFFUSE, TEX(0, comps)});
                s.ts[0][D3DTSS_TEXTURETRANSFORMFLAGS] = f;
                s.types[0] = comps == 3 ? DxsoSamplerType::Volume : DxsoSamplerType::Tex2D;
                add("tc_pass_c" + std::to_string(comps) + "_f" + std::to_string(f), s);
                if (comps == 3 && f == (D3DTTFF_COUNT3 | D3DTTFF_PROJECTED))
                {
                    SetDecl(s, {XYZRHW, DIFFUSE, TEX(0, comps)});
                    add("tc_pass_xyzrhw_c3_proj", s);
                }
            }
        // Texgen modes with every transform flag set.
        const DWORD tcis[4] = {D3DTSS_TCI_CAMERASPACENORMAL, D3DTSS_TCI_CAMERASPACEPOSITION,
                               D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR, D3DTSS_TCI_SPHEREMAP};
        for (int t = 0; t < 4; t++)
            for (DWORD f : flagSet)
            {
                State s = base;
                SetDecl(s, {XYZ, NORMAL, DIFFUSE});
                s.ts[0][D3DTSS_TEXCOORDINDEX] = tcis[t] | 1;
                s.ts[0][D3DTSS_TEXTURETRANSFORMFLAGS] = f;
                s.types[0] = t == 3 ? DxsoSamplerType::Tex2D : DxsoSamplerType::Cube;
                add("tc_gen" + std::to_string(t + 1) + "_f" + std::to_string(f), s);
            }
        State s = base;
        SetDecl(s, {XYZRHW, NORMAL, DIFFUSE});
        s.ts[0][D3DTSS_TEXCOORDINDEX] = D3DTSS_TCI_SPHEREMAP;
        add("tc_gen_sphere_xyzrhw", s);
        SetDecl(s, {XYZ, DIFFUSE});
        s.ts[0][D3DTSS_TEXCOORDINDEX] = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR;
        add("tc_gen_reflection_no_normal", s);
        // 8 texcoord sets, 8 stages.
        s = base;
        SetDecl(s, {XYZ, DIFFUSE, TEX(0, 1), TEX(1, 2), TEX(2, 3), TEX(3, 4), TEX(4, 2), TEX(5, 2), TEX(6, 2),
                    TEX(7, 2)});
        for (int i = 0; i < 8; i++)
        {
            s.types[i] = i == 2 ? DxsoSamplerType::Volume : i == 3 ? DxsoSamplerType::Cube : DxsoSamplerType::Tex2D;
            SetStage(s, i, i ? D3DTOP_MODULATE : D3DTOP_SELECTARG1, D3DTA_TEXTURE, D3DTA_CURRENT,
                     i ? D3DTOP_ADD : D3DTOP_SELECTARG1, D3DTA_TEXTURE, D3DTA_CURRENT);
            s.ts[i][D3DTSS_TEXCOORDINDEX] = 7 - i;
            s.ts[i][D3DTSS_TEXTURETRANSFORMFLAGS] = i & 1 ? D3DTTFF_COUNT2 : D3DTTFF_DISABLE;
        }
        add("stages_8", s);
    }

    // --- pixel side: every op as colour + alpha (fast path) and colour only (split path) ---
    for (DWORD op = D3DTOP_SELECTARG1; op <= D3DTOP_LERP; op++)
    {
        State s = base;
        SetDecl(s, {XYZ, DIFFUSE, SPECULAR, TEX(0), TEX(1)});
        s.ts[0][D3DTSS_COLOROP] = op;
        s.ts[0][D3DTSS_COLORARG0] = D3DTA_TFACTOR;
        s.ts[0][D3DTSS_COLORARG1] = D3DTA_TEXTURE;
        s.ts[0][D3DTSS_COLORARG2] = D3DTA_DIFFUSE;
        s.ts[0][D3DTSS_ALPHAOP] = op;
        s.ts[0][D3DTSS_ALPHAARG0] = D3DTA_TFACTOR;
        s.ts[0][D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
        s.ts[0][D3DTSS_ALPHAARG2] = D3DTA_DIFFUSE;
        // A second stage so bump ops have something to perturb.
        s.types[1] = DxsoSamplerType::Tex2D;
        SetStage(s, 1, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG2, D3DTA_TEXTURE, D3DTA_CURRENT);
        add("op_" + std::to_string(op) + "_same", s);
        s.ts[0][D3DTSS_ALPHAOP] = D3DTOP_SELECTARG2;
        s.ts[0][D3DTSS_ALPHAARG2] = D3DTA_SPECULAR | D3DTA_COMPLEMENT;
        add("op_" + std::to_string(op) + "_split", s);
        s.ts[0][D3DTSS_ALPHAOP] = op;
        s.ts[0][D3DTSS_COLOROP] = D3DTOP_MODULATE;
        add("op_" + std::to_string(op) + "_alpha", s);
    }

    // --- argument sources and modifiers ---
    for (DWORD src = D3DTA_DIFFUSE; src <= D3DTA_CONSTANT; src++)
        for (DWORD mod : {(DWORD)0, (DWORD)D3DTA_COMPLEMENT, (DWORD)D3DTA_ALPHAREPLICATE,
                          (DWORD)(D3DTA_COMPLEMENT | D3DTA_ALPHAREPLICATE)})
        {
            State s = base;
            SetDecl(s, {XYZ, DIFFUSE, SPECULAR, TEX(0)});
            SetStage(s, 0, D3DTOP_MODULATE, src | mod, D3DTA_DIFFUSE, D3DTOP_ADD, src | mod, D3DTA_CURRENT);
            add("arg_" + std::to_string(src) + "_" + std::to_string(mod), s);
        }

    // --- result register, bump mapping, texture types, projection, unbound textures, specular ---
    {
        State s = base;
        SetDecl(s, {XYZ, DIFFUSE, SPECULAR, TEX(0), TEX(1), TEX(2)});
        s.types[1] = s.types[2] = DxsoSamplerType::Tex2D;
        SetStage(s, 0, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE, D3DTOP_DISABLE, 0, 0);
        s.ts[0][D3DTSS_RESULTARG] = D3DTA_TEMP;  // stage 0 TEMP with alpha disabled -> alpha = diffuse
        SetStage(s, 1, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG1, D3DTA_TEXTURE, 0);
        SetStage(s, 2, D3DTOP_LERP, D3DTA_TEMP, D3DTA_CURRENT, D3DTOP_MULTIPLYADD, D3DTA_TEMP, D3DTA_CURRENT);
        s.ts[2][D3DTSS_COLORARG0] = D3DTA_TEXTURE | D3DTA_ALPHAREPLICATE;
        s.ts[2][D3DTSS_ALPHAARG0] = D3DTA_CONSTANT;
        s.ts[2][D3DTSS_RESULTARG] = D3DTA_TEMP;  // last stage: forced to CURRENT
        add("temp_chain", s);

        for (DWORD bop : {(DWORD)D3DTOP_BUMPENVMAP, (DWORD)D3DTOP_BUMPENVMAPLUMINANCE})
            for (DxsoSamplerType t : {DxsoSamplerType::Tex2D, DxsoSamplerType::Cube})
                for (DWORD proj : {(DWORD)0, (DWORD)(D3DTTFF_COUNT3 | D3DTTFF_PROJECTED)})
                {
                    State b = base;
                    SetDecl(b, {XYZ, DIFFUSE, TEX(0), TEX(1, 3)});
                    b.types[1] = t;
                    SetStage(b, 0, bop, D3DTA_TEXTURE, D3DTA_CURRENT, D3DTOP_SELECTARG1, D3DTA_DIFFUSE, 0);
                    SetStage(b, 1, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE, D3DTOP_SELECTARG1, D3DTA_CURRENT,
                             0);
                    b.ts[1][D3DTSS_TEXTURETRANSFORMFLAGS] = proj;
                    add("bump_" + std::to_string(bop) + "_" + std::to_string(int(t)) + "_" + std::to_string(proj), b);
                }

        for (DxsoSamplerType t : {DxsoSamplerType::Tex2D, DxsoSamplerType::Cube, DxsoSamplerType::Volume})
            for (DWORD f : {(DWORD)D3DTTFF_DISABLE, (DWORD)(D3DTTFF_COUNT3 | D3DTTFF_PROJECTED),
                            (DWORD)(D3DTTFF_COUNT4 | D3DTTFF_PROJECTED)})
            {
                State b = base;
                SetDecl(b, {XYZ, DIFFUSE, TEX(0, 4)});
                b.types[0] = t;
                b.ts[0][D3DTSS_TEXTURETRANSFORMFLAGS] = f;
                add("textype_" + std::to_string(int(t)) + "_" + std::to_string(f), b);
            }

        State u = base;
        u.types[0] = DxsoSamplerType::None;
        add("unbound_colorarg_ends_cascade", u);  // MODULATE(TEXTURE, CURRENT), nothing bound -> 0 stages
        SetStage(u, 0, D3DTOP_SELECTARG1, D3DTA_DIFFUSE, D3DTA_CURRENT, D3DTOP_MODULATE, D3DTA_TEXTURE, D3DTA_DIFFUSE);
        add("unbound_alphaarg_reads_one", u);
        SetStage(u, 0, D3DTOP_BLENDTEXTUREALPHA, D3DTA_DIFFUSE, D3DTA_TFACTOR, D3DTOP_SELECTARG1, D3DTA_DIFFUSE, 0);
        add("unbound_blendtexturealpha", u);

        State sp = base;
        SetDecl(sp, {XYZ, DIFFUSE, SPECULAR, TEX(0)});
        sp.rs[D3DRS_SPECULARENABLE] = TRUE;
        add("specular_add", sp);
        sp.ts[0][D3DTSS_COLOROP] = D3DTOP_DISABLE;
        add("specular_no_stages", sp);
    }
    return cases;
}

// ---- helpers -----------------------------------------------------------------------------------------------------

void WriteText(const fs::path& p, const std::string& s)
{
    std::ofstream f(p, std::ios::binary);
    f << s;
}

std::string ReadText(const fs::path& p)
{
    std::ifstream f(p, std::ios::binary);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void WriteSpv(const fs::path& p, const std::vector<uint32_t>& spv)
{
    std::ofstream f(p, std::ios::binary);
    f.write(reinterpret_cast<const char*>(spv.data()), std::streamsize(spv.size() * 4));
}

int g_failures = 0;

void Fail(const std::string& what)
{
    fprintf(stderr, "FAIL: %s\n", what.c_str());
    g_failures++;
}

bool Validate(const fs::path& spv, std::string& log)
{
    const fs::path valLog = fs::path(spv).replace_extension(".val.txt");
    const std::string cmd = std::string(kSdkBin) + "spirv-val.exe --target-env vulkan1.1 \"" + spv.string() +
                            "\" > \"" + valLog.string() + "\" 2>&1";
    const int rc = system(cmd.c_str());
    log = ReadText(valLog);
    std::error_code ec;
    fs::remove(valLog, ec);
    return rc == 0;
}

// Compiles + validates one generated shader. Returns false on failure.
bool CompileAndValidate(ShaderCompiler& compiler, const fs::path& dir, const std::string& name, const std::string& glsl,
                        bool isPixel)
{
    const fs::path src = dir / (name + (isPixel ? ".frag" : ".vert"));
    WriteText(src, glsl);
    std::vector<uint32_t> spv;
    std::string log;
    if (!compiler.Compile(glsl, isPixel, src.string().c_str(), spv, log))
    {
        Fail(name + (isPixel ? " PS" : " VS") + " compile:\n" + log);
        return false;
    }
    const fs::path spvPath = dir / (name + (isPixel ? ".frag.spv" : ".vert.spv"));
    WriteSpv(spvPath, spv);
    if (!Validate(spvPath, log))
    {
        Fail(name + (isPixel ? " PS" : " VS") + " spirv-val:\n" + log);
        return false;
    }
    return true;
}

// FFStateBlock layout vs. what glslang assigns to the GLSL block (unoptimised compile, spirv-dis).
void CheckLayout(const fs::path& dir, const std::string& vsGlsl)
{
    const fs::path src = dir / "layout_check.vert", spv = dir / "layout_check.spv", dis = dir / "layout_check.spvasm";
    WriteText(src, vsGlsl);
    std::string cmd = std::string(kSdkBin) + "glslangValidator.exe -V --target-env vulkan1.1 -o \"" + spv.string() +
                      "\" \"" + src.string() + "\" > \"" + (dir / "layout_check.log").string() + "\" 2>&1";
    if (system(cmd.c_str()) != 0)
        return Fail("layout check: glslangValidator failed: " + ReadText(dir / "layout_check.log"));
    cmd = std::string(kSdkBin) + "spirv-dis.exe \"" + spv.string() + "\" -o \"" + dis.string() + "\"";
    if (system(cmd.c_str()) != 0)
        return Fail("layout check: spirv-dis failed");
    const std::string text = ReadText(dis);

    const size_t stateOffsets[] = {
        offsetof(FFStateBlock, worldView),         offsetof(FFStateBlock, normalMatrix),
        offsetof(FFStateBlock, projection),        offsetof(FFStateBlock, worldViewProj),
        offsetof(FFStateBlock, textureTransforms), offsetof(FFStateBlock, materialDiffuse),
        offsetof(FFStateBlock, materialAmbient),   offsetof(FFStateBlock, materialSpecular),
        offsetof(FFStateBlock, materialEmissive),  offsetof(FFStateBlock, materialPower),
        offsetof(FFStateBlock, globalAmbient),     offsetof(FFStateBlock, textureFactor),
        offsetof(FFStateBlock, stageConstants),    offsetof(FFStateBlock, viewportInvScale),
        offsetof(FFStateBlock, viewportInvOffset), offsetof(FFStateBlock, lights)};
    const size_t lightOffsets[] = {offsetof(FFLight, diffuse),   offsetof(FFLight, specular),
                                   offsetof(FFLight, ambient),   offsetof(FFLight, position),
                                   offsetof(FFLight, direction), offsetof(FFLight, params),
                                   offsetof(FFLight, params2)};
    auto check = [&](const char* type, const size_t* offs, size_t n) {
        size_t found = 0;
        std::istringstream in(text);
        std::string line;
        const std::string prefix = std::string("OpMemberDecorate %") + type + " ";
        while (std::getline(in, line))
        {
            const size_t p = line.find(prefix);
            const size_t o = line.find(" Offset ");
            if (p == std::string::npos || o == std::string::npos)
                continue;
            const size_t member = strtoul(line.c_str() + p + prefix.size(), nullptr, 10);
            const size_t offset = strtoul(line.c_str() + o + 8, nullptr, 10);
            if (member >= n || offs[member] != offset)
                Fail(std::string("layout: ") + type + " member " + std::to_string(member) + " at " +
                     std::to_string(offset) + ", C++ has " + (member < n ? std::to_string(offs[member]) : "-"));
            found++;
        }
        if (found != n)
            Fail(std::string("layout: ") + type + " has " + std::to_string(found) + " members, expected " +
                 std::to_string(n));
    };
    check("FFState", stateOffsets, 16);
    check("FFLight", lightOffsets, 7);
    for (const char* stride : {"ArrayStride 64", "ArrayStride 16", "ArrayStride 112"})
        if (text.find(stride) == std::string::npos)
            Fail(std::string("layout: missing ") + stride);
    printf("layout: FFStateBlock (%zu bytes) matches the std140 GLSL block\n", sizeof(FFStateBlock));
}

bool Near(float a, float b, float eps = 1e-4f)
{
    return fabsf(a - b) <= eps;
}

// A few numeric checks of FillFFStateBlock.
void CheckStateBlock()
{
    State s = Defaults();
    SetDecl(s, {XYZ, NORMAL});
    // World: non-uniform scale + translation; view: rotation about Y + translation (D3D row-vector matrices).
    s.world = Ident();
    s.world._11 = 2.0f;
    s.world._22 = 0.5f;
    s.world._41 = 3.0f;
    const float a = 0.5f, c = cosf(a), sn = sinf(a);
    s.view = Ident();
    s.view._11 = c, s.view._13 = -sn, s.view._31 = sn, s.view._33 = c;
    s.view._43 = 10.0f;
    s.lights[0] = Light(D3DLIGHT_SPOT, 0);
    s.lightCount = 1;
    s.rs[D3DRS_TEXTUREFACTOR] = 0x80FF4000;
    s.vp = {100, 50, 800, 600, 0.0f, 1.0f};
    FFStateBlock b;
    FFInputs in = s.Inputs();
    FillFFStateBlock(in, b);

    // GLSL M * v with column-major M = D3D memory.
    auto mulGlsl = [](const float* m, const float v[4], float out[4], int n) {
        for (int r = 0; r < n; r++)
        {
            out[r] = 0;
            for (int col = 0; col < n; col++)
                out[r] += m[col * 4 + r] * v[col];
        }
    };
    // Normal stays perpendicular to a tangent: t' = t * worldView (3x3), n' = mat3(normalMatrix) * n.
    const float n0[4] = {1.0f, 1.0f, 0.5f, 0.0f}, t0[4] = {1.0f, -1.0f, 0.0f, 0.0f};
    float n1[4], t1[4];
    mulGlsl(b.normalMatrix, n0, n1, 3);
    mulGlsl(b.worldView, t0, t1, 3);
    if (!Near(n1[0] * t1[0] + n1[1] * t1[1] + n1[2] * t1[2], 0.0f))
        Fail("state: normal matrix does not keep normals perpendicular");
    // A point: worldViewProj * p == projection * (worldView * p) with identity projection.
    const float p0[4] = {1.0f, 2.0f, 3.0f, 1.0f};
    float p1[4];
    mulGlsl(b.worldView, p0, p1, 4);
    // D3D: p * World = (2 + 3, 1, 3), * View: x' = 5c + 3s, z' = -5s + 3c + 10.
    if (!Near(p1[0], 5.0f * c + 3.0f * sn) || !Near(p1[1], 1.0f) || !Near(p1[2], -5.0f * sn + 3.0f * c + 10.0f))
        Fail("state: worldView * p mismatch");
    // Light: view-space position / direction (normalised).
    const D3DLIGHT9& l = s.lights[0];
    const float lx = l.Position.x * c + l.Position.z * sn, lz = -l.Position.x * sn + l.Position.z * c + 10.0f;
    if (!Near(b.lights[0].position[0], lx) || !Near(b.lights[0].position[2], lz) || !Near(b.lights[0].position[3], 1.0f))
        Fail("state: light position");
    const float* d = b.lights[0].direction;
    if (!Near(d[0] * d[0] + d[1] * d[1] + d[2] * d[2], 1.0f) || !Near(d[3], 0.0f))
        Fail("state: light direction not normalised");
    if (!Near(b.lights[0].params2[1], cosf(0.25f)) || !Near(b.lights[0].params2[2], cosf(0.5f)) ||
        !Near(b.lights[0].params2[3], float(D3DLIGHT_SPOT)))
        Fail("state: light params2");
    // Colours: D3DCOLOR ARGB -> RGBA.
    if (!Near(b.textureFactor[0], 1.0f) || !Near(b.textureFactor[1], 64.0f / 255.0f) ||
        !Near(b.textureFactor[2], 0.0f) || !Near(b.textureFactor[3], 128.0f / 255.0f))
        Fail("state: texture factor");
    // Viewport: screen (X, Y) -> (-1, 1), (X + W, Y + H) -> (1, -1).
    const float sx0 = 100 * b.viewportInvScale[0] + b.viewportInvOffset[0];
    const float sy0 = 50 * b.viewportInvScale[1] + b.viewportInvOffset[1];
    const float sx1 = 900 * b.viewportInvScale[0] + b.viewportInvOffset[0];
    const float sy1 = 650 * b.viewportInvScale[1] + b.viewportInvOffset[1];
    if (!Near(sx0, -1.0f) || !Near(sy0, 1.0f) || !Near(sx1, 1.0f) || !Near(sy1, -1.0f))
        Fail("state: viewport mapping");
    printf("state: FillFFStateBlock checks done\n");
}

}  // namespace

int main(int argc, char** argv)
{
    fs::path out = "E:\\vk-work\\ff_out";
    for (int i = 1; i + 1 < argc; i++)
        if (!strcmp(argv[i], "--out"))
            out = argv[++i];
    fs::create_directories(out);

    ShaderCompiler compiler;
    std::string err;
    if (!compiler.Init("", err))
    {
        fprintf(stderr, "ShaderCompiler::Init failed: %s\n", err.c_str());
        return 2;
    }

    const std::vector<Case> cases = BuildCases();
    std::map<std::string, std::string> vsSeen, psSeen;  // key bytes -> first case name
    int vsCompiled = 0, psCompiled = 0;
    std::string layoutVs;
    for (const Case& c : cases)
    {
        const FFInputs in = c.s.Inputs();

        // Keys must be deterministic regardless of what the key arrays held before.
        FFVSKey vk1, vk2;
        FFPSKey pk1, pk2;
        memset(&vk1, 0xCD, sizeof(vk1));
        memset(&pk1, 0xCD, sizeof(pk1));
        memset(&vk2, 0x11, sizeof(vk2));
        memset(&pk2, 0x11, sizeof(pk2));
        BuildFFPSKey(in, pk1);
        BuildFFPSKey(in, pk2);
        if (memcmp(&pk1, &pk2, sizeof(pk1)))
            Fail(c.name + ": PS key not deterministic");

        if (!c.s.vsBound)
        {
            BuildFFVSKey(in, vk1);
            BuildFFVSKey(in, vk2);
            if (memcmp(&vk1, &vk2, sizeof(vk1)))
                Fail(c.name + ": VS key not deterministic");
            const std::string kb(reinterpret_cast<const char*>(vk1.data), sizeof(vk1.data));
            if (!vsSeen.count(kb))
            {
                vsSeen[kb] = c.name;
                DxsoShaderInfo info;
                const std::string glsl = GenerateFFVertexShader(vk1, info);
                if (info.isPixel || info.outputMask != 0x7FF || info.vsInputs.empty() || info.vsInputs[0].reg != 0)
                    Fail(c.name + ": VS info");
                for (size_t i = 1; i < info.vsInputs.size(); i++)
                    if (info.vsInputs[i].reg <= info.vsInputs[i - 1].reg)
                        Fail(c.name + ": VS inputs not sorted");
                if (layoutVs.empty())
                    layoutVs = glsl;
                vsCompiled += CompileAndValidate(compiler, out, c.name, glsl, false);
            }
        }
        const std::string kb(reinterpret_cast<const char*>(pk1.data), sizeof(pk1.data));
        if (!psSeen.count(kb))
        {
            psSeen[kb] = c.name;
            DxsoShaderInfo info;
            const std::string glsl = GenerateFFPixelShader(pk1, info);
            if (!info.isPixel || info.outputMask != 1)
                Fail(c.name + ": PS info");
            psCompiled += CompileAndValidate(compiler, out, c.name, glsl, true);
        }
    }

    CheckLayout(out, layoutVs);
    CheckStateBlock();

    printf("%zu cases: %zu unique vertex shaders (%d ok), %zu unique pixel shaders (%d ok); key sizes VS %zu, PS %zu "
           "bytes, FFStateBlock %zu bytes\n",
           cases.size(), vsSeen.size(), vsCompiled, psSeen.size(), psCompiled, sizeof(FFVSKey), sizeof(FFPSKey),
           sizeof(FFStateBlock));
    printf("GLSL / SPIR-V written to %s\n", out.string().c_str());
    if (g_failures)
    {
        printf("%d FAILURE(S)\n", g_failures);
        return 1;
    }
    printf("all OK\n");
    return 0;
}
