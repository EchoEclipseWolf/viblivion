// Fixed-function emulation for the Vulkan backend: GLSL vertex and pixel shaders generated from the D3D9
// fixed-function state (transforms, lighting, texture coordinate generation, texture stage blending), used when
// the engine draws with no vertex shader and/or no pixel shader set (Gamebryo's NiD3DDefaultShader, UI, ...).
//
// The generated shaders follow the same binding/linking contract as translated shaders (VkShaderInterface.h):
// the same 11 varyings, the D3DRenderState block (fog, alpha test, clip planes) and the d3d_* helpers, so a
// fixed-function vertex shader links with a translated pixel shader and vice versa. Fixed-function constants
// live in the FFState uniform block (binding kBindingFFState), filled by FillFFStateBlock.
// D3D9 semantics follow DXVK's d3d9_fixed_function.cpp (zlib licence, see VkShaderInterface.h).
#pragma once

#include "RHI/Vulkan/DxsoTranslator.h"

#include <windows.h>
#include "RHI/D3DXMath.h"

#include <stdint.h>
#include <string>
#include <vector>

namespace rhi
{
namespace vk
{

// Vertex input locations used by fixed-function vertex shaders (reported through DxsoShaderInfo::vsInputs so
// the backend matches them to the vertex declaration exactly like translated shaders).
enum : uint32_t
{
    kFFLocPosition = 0,      // D3DDECLUSAGE_POSITION 0 or POSITIONT 0
    kFFLocBlendWeight = 1,
    kFFLocBlendIndices = 2,
    kFFLocNormal = 3,
    kFFLocPSize = 4,
    kFFLocColor0 = 5,
    kFFLocColor1 = 6,
    kFFLocTexcoord0 = 7,     // TEXCOORD n -> 7 + n, n = 0..7
};

// Snapshot of the D3D9 state the fixed-function pipeline depends on. Arrays are indexed by the D3D9 enums.
struct FFInputs
{
    const DWORD* renderStates;               // [256], D3DRENDERSTATETYPE
    const DWORD (*textureStages)[33];         // [8][33], D3DTEXTURESTAGESTATETYPE
    const D3DMATRIX* world;                  // D3DTS_WORLD
    const D3DMATRIX* view;                   // D3DTS_VIEW
    const D3DMATRIX* projection;             // D3DTS_PROJECTION
    const D3DMATRIX* textureTransforms;      // [8], D3DTS_TEXTURE0..7
    const D3DMATERIAL9* material;
    const D3DLIGHT9* lights;                 // [8] = the lights that are enabled, in index order
    uint32_t enabledLightCount;              // <= 8
    const D3DVERTEXELEMENT9* vertexElements; // the current declaration (FVFs are converted to one), D3DDECL_END
    DxsoSamplerType textureTypes[8];         // type of the texture bound to stage n (None = no texture)
    D3DVIEWPORT9 viewport;
    bool vertexShaderBound;                  // a programmable vertex shader is set (only the pixel side is FF)
};

// Everything that changes the generated vertex shader. Plain data: compare and hash with memcmp.
struct FFVSKey
{
    uint8_t data[64];
};

// Everything that changes the generated pixel shader. Plain data: compare and hash with memcmp.
struct FFPSKey
{
    uint8_t data[128];
};

// FFState uniform block, std140; mirrors the GLSL declared by the generators.
struct FFLight
{
    float diffuse[4];
    float specular[4];
    float ambient[4];
    float position[4];   // view space
    float direction[4];  // view space, normalised, pointing from the light
    float params[4];     // range, falloff, attenuation0, attenuation1
    float params2[4];    // attenuation2, cos(theta / 2), cos(phi / 2), type (D3DLIGHTTYPE)
};

struct FFStateBlock
{
    float worldView[16];      // column-major for GLSL (= D3D row-major matrix memory, used as M * v)
    float normalMatrix[16];   // inverse-transpose of worldView (upper 3x3 used)
    float projection[16];
    float worldViewProj[16];
    float textureTransforms[8][16];
    float materialDiffuse[4];
    float materialAmbient[4];
    float materialSpecular[4];
    float materialEmissive[4];
    float materialPower[4];   // x = power
    float globalAmbient[4];   // D3DRS_AMBIENT
    float textureFactor[4];   // D3DRS_TEXTUREFACTOR
    float stageConstants[8][4];  // D3DTSS_CONSTANT
    float viewportInvScale[4];   // POSITIONT -> clip space: x = 2 / width, y = -2 / height
    float viewportInvOffset[4];  // x = -1 - 2 * X / width, y = 1 + 2 * Y / height
    FFLight lights[8];
};

void BuildFFVSKey(const FFInputs& in, FFVSKey& key);
void BuildFFPSKey(const FFInputs& in, FFPSKey& key);
void FillFFStateBlock(const FFInputs& in, FFStateBlock& block);

// GLSL for the key. info receives vsInputs (locations above), outputMask etc. like a translated shader.
std::string GenerateFFVertexShader(const FFVSKey& key, DxsoShaderInfo& info);
std::string GenerateFFPixelShader(const FFPSKey& key, DxsoShaderInfo& info);

}  // namespace vk
}  // namespace rhi
