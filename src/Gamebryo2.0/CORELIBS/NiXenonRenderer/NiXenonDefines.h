// File src: Gamebryo 2.3.0.1.
#ifndef GAMEBRYO_NIXENONDEFINES_H
#define GAMEBRYO_NIXENONDEFINES_H

#include <d3d9.h>
#include <d3d9types.h>
#include <d3dx9math.h>

#if !defined(_XENON)
    #error This header is for Xenon builds only!
#endif

class NiXenonRenderer;
class NiXenonTextureData;
class NiXenonSourceTextureData;
class NiXenonTextureManager;
class NiDX9VertexBufferManager;
class NiDX9PaletteData;
class NiDX9MaterialManager;
class NiDX9PixelFormat;
class NiD3DShaderProgram;
class NiD3DShaderInterface;
class NiD3DDefaultShader;
class NiGeometry;
class NiSkinInstance;
class NiPropertyState;
class NiDynamicEffectState;
class NiGeometryBufferData;
class NiExtraData;
class NiTransform;
class NiBound;
class NiD3DRenderState;

typedef LPDIRECT3DDEVICE9 D3DDevicePtr;
typedef LPDIRECT3DSURFACE9 D3DSurfacePtr;
typedef LPDIRECT3DBASETEXTURE9 D3DBaseTexturePtr;
typedef LPDIRECT3DTEXTURE9 D3DTexturePtr;
typedef LPDIRECT3DVERTEXBUFFER9 D3DVertexBufferPtr;
typedef LPDIRECT3DINDEXBUFFER9 D3DIndexBufferPtr;
typedef LPDIRECT3DRESOURCE9 D3DResourcePtr;
#define NIMETRICS_DX9RENDERER_AGGREGATEVALUE(eMetric, iSize)
#define NIMETRICS_DX9RENDERER_ADDVALUE(eMetric, fValue)

typedef NiXenonRenderer NiD3DRenderer;
typedef NiXenonTextureData NiD3DTextureData;
typedef NiXenonSourceTextureData NiD3DSourceTextureData;
typedef NiXenonTextureManager NiD3DTextureManager;
typedef NiDX9VertexBufferManager NiD3DVBManager;
typedef NiDX9PaletteData NiD3DPaletteData;
typedef NiDX9MaterialManager NiD3DMaterialManager;
typedef NiDX9PixelFormat NiD3DPixelFormat;

typedef LPDIRECT3DVERTEXDECLARATION9 NiD3DVertexDeclaration;
typedef LPDIRECT3DVERTEXSHADER9 NiD3DVertexShaderHandle;
typedef LPDIRECT3DPIXELSHADER9 NiD3DPixelShaderHandle;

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

#define D3D_POINTER_RELEASE(pInterface) pInterface->Release()
#define D3D_POINTER_REFERENCE(pInterface) pInterface->AddRef()
#define D3D_POINTER_CHECK(pInterface) {}

#endif
