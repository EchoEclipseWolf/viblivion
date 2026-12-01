// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DDefines.h).
#ifndef GAMEBRYO_NID3DDEFINES_H
#define GAMEBRYO_NID3DDEFINES_H

#if defined(_XENON)
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonDefines.h"
#else

#include "RHI/RHI.h"
#include "RHI/D3DXMath.h"

class NiDX9Renderer;
class NiDX9VertexBufferManager;
class NiDX9PaletteData;
class NiDX9TextureData;
class NiDX9SourceTextureData;
class NiDX9TextureManager;
class NiDX9MaterialManager;
class NiDX9PixelFormat;
class NiD3DShaderProgram;
class NiD3DShaderInterface;
class NiGeometry;
class NiSkinInstance;
class NiPropertyState;
class NiDynamicEffectState;
class NiGeometryBufferData;
class NiExtraData;
class NiTransform;
class NiBound;
class NiD3DRenderState;

typedef rhi::Device* D3DDevicePtr;
typedef rhi::Surface* D3DSurfacePtr;
typedef rhi::BaseTexture* D3DBaseTexturePtr;
typedef rhi::Texture* D3DTexturePtr;
typedef rhi::VertexBuffer* D3DVertexBufferPtr;
typedef rhi::IndexBuffer* D3DIndexBufferPtr;
typedef rhi::Resource* D3DResourcePtr;
#define NIMETRICS_DX9RENDERER_AGGREGATEVALUE(eMetric, iSize)
#define NIMETRICS_DX9RENDERER_ADDVALUE(eMetric, fValue)


typedef NiDX9Renderer NiD3DRenderer;
typedef NiDX9VertexBufferManager NiD3DVBManager;
typedef NiDX9PaletteData NiD3DPaletteData;
typedef NiDX9TextureData NiD3DTextureData;
typedef NiDX9SourceTextureData NiD3DSourceTextureData;
typedef NiDX9TextureManager NiD3DTextureManager;
typedef NiDX9MaterialManager NiD3DMaterialManager;
typedef NiDX9PixelFormat NiD3DPixelFormat;

typedef rhi::VertexDeclaration* NiD3DVertexDeclaration;
typedef rhi::VertexShader* NiD3DVertexShaderHandle;
typedef rhi::PixelShader* NiD3DPixelShaderHandle;

#ifndef D3DVECTOR4_DEFINED
// Type location src: inferred.
typedef struct _D3DVECTOR4
{
    float x;  // Name src: Gamebryo 1.2.2.6
    float y;  // Name src: Gamebryo 1.2.2.6
    float z;  // Name src: Gamebryo 1.2.2.6
    float w;  // Name src: Gamebryo 1.2.2.6
} D3DVECTOR4;
#define D3DVECTOR4_DEFINED
#endif

typedef __declspec(align(16)) D3DXMATRIX D3DXALIGNEDMATRIX;

// Release-build interface macros (NiD3DMacros.h).
#define D3D_POINTER_RELEASE(pInterface) pInterface->Release()
#define D3D_POINTER_REFERENCE(pInterface) pInterface->AddRef()
#define D3D_POINTER_CHECK(pInterface) {}

#endif  //#if defined(_XENON)

#endif
