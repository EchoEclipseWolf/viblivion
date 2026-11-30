// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nixenonrenderer/nixenonrenderer.cpp).
// Xbox-only: FUNCTION annotations in this library are Xbox 360 addresses.
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9IBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDynamicGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiUnsharedGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SystemDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"

// Type location src: inferred.
// CLASS NiXenonShaderDeclaration. Name src: FNV PDB
class NiXenonShaderDeclaration : public NiD3DShaderDeclaration
{
};

// Drops one pending render fence once the GPU reaches the inserted callback.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B43E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static void __cdecl RenderFenceCallback(DWORD Context)
{
    InterlockedDecrement((volatile LONG*)&((NiXenonRenderer*)Context)->iRenderFence);
}

// Adds one pending render fence, retired by RenderFenceCallback.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B4360 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::AddRenderFence()
{
    InterlockedIncrement((volatile LONG*)&iRenderFence);
}

// Queues a callback that retires the pending render fence, when one is pending.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC780 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::RetireRenderFence()
{
    if (iRenderFence)
    {
        LockCriticalSection();
        m_pkD3DDevice9->InsertCallback(D3DCALLBACK_IMMEDIATE, RenderFenceCallback, (DWORD)this);
        UnlockCriticalSection();
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3790 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPixelData* NiXenonRenderer::TakeScreenShot(const NiRect<UInt32>* screenRect)
{
    NiOutputDebugString("NiXenonRenderer::TakeScreenShot> Not implemented.\n");
    return 0;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B37D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::PurgeAllTextures(bool bPurgeLocked)
{
    NiXenonTextureData::ClearTextureData(this);
    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3880 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::BatchedObject::Purge()
{
    BatchedObject* pkIterator = ms_pkFreeList;
    while (pkIterator)
    {
        BatchedObject* pkNext = pkIterator->m_pkNext;
        delete pkIterator;
        pkIterator = pkNext;
    }
    ms_pkFreeList = NULL;
}

NiXenonRenderer::FilterSettings NiXenonRenderer::ms_akD3DFilterMapping[NiTexturingProperty::FILTER_MAX_MODES];
NiXenonRenderer::AddressSettings NiXenonRenderer::ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_MAX_MODES];

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B38F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiXenonRenderer::AddressSettings NiXenonRenderer::GetD3DClampMode(NiTexturingProperty::ClampMode eClamp)
{
    return ms_akD3DAddressMapping[eClamp];
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3910 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiXenonRenderer::FilterSettings NiXenonRenderer::GetD3DFilterMode(NiTexturingProperty::FilterMode eFilter)
{
    return ms_akD3DFilterMapping[eFilter];
}

// Same source as the PC renderer's: the XDK defines D3DCREATE_PUREDEVICE and
// D3DCREATE_HARDWARE_VERTEXPROCESSING as 0 and has no multithreaded, mixed or software vertex
// processing flags, so only the two always-false tests remain.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiXenonRenderer::GetBehaviorString() const
{
    m_acBehavior[0] = '\0';

    if (m_uiBehaviorFlags & D3DCREATE_PUREDEVICE)
        NiStrcat(m_acBehavior, 32, "PURE");
    if (m_uiBehaviorFlags & D3DCREATE_HARDWARE_VERTEXPROCESSING)
        NiStrcat(m_acBehavior, 32, " HWVP");

    return m_acBehavior;
}

// The XDK has only the HAL device type (D3DDEVTYPE_REF and D3DDEVTYPE_SW are not defined).
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiXenonRenderer::GetDevTypeString() const
{
    switch (m_eDevType)
    {
    case D3DDEVTYPE_HAL:
        return "HAL";
    }

    return "???";
}

// GLOBAL PC1.2.1 ? XB1.2.1 0x82A84170 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: Gamebryo 2.3.0.1
UInt32 g_uiProjectedTextureFlags;

// GLOBAL PC1.2.1 - XB1.2.1 0x82A8416A PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool NiXenonRenderer::ms_bOwnershipHandedOff;
// GLOBAL PC1.2.1 - XB1.2.1 0x82A84178 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
UInt32 NiXenonRenderer::ms_uiHandOffThread;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3948 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiXenonRenderer::GetProjectedTextureFlags()
{
    return g_uiProjectedTextureFlags;
}

// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B4290 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::AddTask(NiXenonRendererTask* pkTask, NiTaskManager::TaskPriority ePriority)
{
    return m_pkRendererTaskManager->AddTask(pkTask, ePriority);
}

// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B4388 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::WaitRenderFinished(UInt32 aiMaxLoops)
{
    UInt32 i = 0;
    while (iRenderFence)
    {
        if (++i > aiMaxLoops)
            break;
        Sleep(0);
    }
    return iRenderFence == 0;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3958 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_Pos()
{
    if (!m_hDecl_Pos)
    {
        _D3DVERTEXELEMENT9 Pos_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            D3DDECL_END()
        };
        m_hDecl_Pos = CreateVertexDecl(Pos_VertexElements);
    }
    return m_hDecl_Pos;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B39E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosNorm()
{
    if (!m_hDecl_PosNorm)
    {
        _D3DVERTEXELEMENT9 PosNorm_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
            D3DDECL_END()
        };
        m_hDecl_PosNorm = CreateVertexDecl(PosNorm_VertexElements);
    }
    return m_hDecl_PosNorm;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3A98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosNormUV0()
{
    if (!m_hDecl_PosNormUV0)
    {
        _D3DVERTEXELEMENT9 PosNormUV0_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
            {0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            D3DDECL_END()
        };
        m_hDecl_PosNormUV0 = CreateVertexDecl(PosNormUV0_VertexElements);
    }
    return m_hDecl_PosNormUV0;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3B70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosNormColor()
{
    if (!m_hDecl_PosNormColor)
    {
        _D3DVERTEXELEMENT9 PosNormColor_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
            {0, 24, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
            D3DDECL_END()
        };
        m_hDecl_PosNormColor = CreateVertexDecl(PosNormColor_VertexElements);
    }
    return m_hDecl_PosNormColor;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3C48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosColor()
{
    if (!m_hDecl_PosColor)
    {
        _D3DVERTEXELEMENT9 PosColor_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
            D3DDECL_END()
        };
        m_hDecl_PosColor = CreateVertexDecl(PosColor_VertexElements);
    }
    return m_hDecl_PosColor;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3D00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosUV0()
{
    if (!m_hDecl_PosUV0)
    {
        _D3DVERTEXELEMENT9 PosUV0_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            D3DDECL_END()
        };
        m_hDecl_PosUV0 = CreateVertexDecl(PosUV0_VertexElements);
    }
    return m_hDecl_PosUV0;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosColorUV0()
{
    if (!m_hDecl_PosColorUV0)
    {
        _D3DVERTEXELEMENT9 PosColorUV0_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
            {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            D3DDECL_END()
        };
        m_hDecl_PosColorUV0 = CreateVertexDecl(PosColorUV0_VertexElements);
    }
    return m_hDecl_PosColorUV0;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3E98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_PosNormColorUV0()
{
    if (!m_hDecl_PosNormColorUV0)
    {
        _D3DVERTEXELEMENT9 PosNormColorUV0_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
            {0, 24, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
            {0, 28, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            D3DDECL_END()
        };
        m_hDecl_PosNormColorUV0 = CreateVertexDecl(PosNormColorUV0_VertexElements);
    }
    return m_hDecl_PosNormColorUV0;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B3F98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_SourceNormalVertex()
{
    if (!m_hDecl_SourceNormalVertex)
    {
        _D3DVERTEXELEMENT9 SourceNormalVertex_VertexElements[] =
        {
            {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, 12, D3DDECLTYPE_HEND3N, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
            {0, 16, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
            {0, 20, D3DDECLTYPE_USHORT2N, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            D3DDECL_END()
        };
        m_hDecl_SourceNormalVertex = CreateVertexDecl(SourceNormalVertex_VertexElements);
    }
    return m_hDecl_SourceNormalVertex;
}

// Only the fixed-function layouts with a cached declaration are recognised.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B40A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
D3DVertexDeclaration* NiXenonRenderer::GetDecl_FromFVF(UInt32 uiVertexFVF)
{
    D3DVertexDeclaration* pkDecl = NULL;
    switch (uiVertexFVF)
    {
    case D3DFVF_XYZ:
        pkDecl = GetDecl_Pos();
        break;
    case D3DFVF_XYZ | D3DFVF_NORMAL:
        pkDecl = GetDecl_PosNorm();
        break;
    case D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1:
        pkDecl = GetDecl_PosNormUV0();
        break;
    case D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE:
        pkDecl = GetDecl_PosNormColor();
        break;
    case D3DFVF_XYZ | D3DFVF_DIFFUSE:
        pkDecl = GetDecl_PosColor();
        break;
    case D3DFVF_XYZ | D3DFVF_TEX1:
        pkDecl = GetDecl_PosUV0();
        break;
    case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1:
        pkDecl = GetDecl_PosColorUV0();
        break;
    case D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX1:
        pkDecl = GetDecl_PosNormColorUV0();
        break;
    }
    return pkDecl;
}

// Name src: Gamebryo 2.2.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B4590 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::ReleaseVertexDecl(NiD3DVertexDeclaration hDecl)
{
    if (bInstantVertexDeclRelease)
        hDecl->Release();
    else
        GetRenderer()->AddTask(new NiXenonVertexDeclReleaseTask(hDecl), NiTaskManager::MEDIUM);
}

// Name src: inferred. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B7E58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::FreeGeometricData(NiGeometryData* pkData, NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition)
{
    if (!pkData || pkData->GetConsistency() != NiGeometryData::STATIC)
        return;

    UInt16 usVertices = pkData->GetVertexCount();
    UInt32 uiKeep = pkData->GetKeepFlags();
    if (uiKeep == 0)
    {
        pkData->Replace(usVertices, 0, 0, 0, 0, 0,
            pkData->GetNormalBinormalTangentMethod());
    }
    else
    {
        NiPoint3* pkVertex = 0;
        NiPoint3* pkNormal = 0;
        NiColorA* pkColor = 0;
        NiPoint2* pkTexture = 0;
        UInt32 uiSets = 0;
        if (uiKeep & 1)
            pkVertex = pkData->GetVertices();
        if (uiKeep & 2)
            pkNormal = pkData->GetNormals();
        if (uiKeep & 4)
            pkColor = pkData->GetColors();
        if (uiKeep & 8)
        {
            pkTexture = pkData->GetTextures();
            uiSets = pkData->GetTextureSets();
        }
        pkData->Replace(usVertices, pkVertex, pkNormal, pkColor,
            pkTexture, uiSets, pkData->GetNormalBinormalTangentMethod());
    }

    if (pkPartition)
    {
        if (!(uiKeep & 0x20))
            pkSkin->GetSkinData()->FreeBoneVertData();
    }
    else if (!(uiKeep & 0x10))
    {
        if (NiIsKindOf(NiTriShapeData, pkData))
        {
            NiTriShapeData* pkShape = (NiTriShapeData*)pkData;
            pkShape->Replace(pkShape->GetTriangleCount(), 0);
        }
        else if (NiIsKindOf(NiTriStripsData, pkData))
        {
            NiTriStripsData* pkStrips = (NiTriStripsData*)pkData;
            pkStrips->Replace(pkStrips->GetStripCount(), pkStrips->GetStripLengths(), 0);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B4628 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::ClearStreams()
{
    if (m_pkD3DDevice9)
    {
        for (UInt32 i = 0; i < m_uiMaxStreams; i++)
            m_pkD3DDevice9->SetStreamSource(i, NULL, 0, 0);
        m_pkD3DDevice9->SetIndices(NULL);
    }
}

// The replacement format is fixed to BGRA8888 on Xenon instead of the first usable default.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B73A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::InitializeTextureDefaults()
{
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_TEX], 0, D3DRTYPE_TEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_RENDERED_TEX], D3DUSAGE_RENDERTARGET,
        D3DRTYPE_TEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_CUBE], 0, D3DRTYPE_CUBETEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_RENDERED_CUBE], D3DUSAGE_RENDERTARGET,
        D3DRTYPE_CUBETEXTURE);
    CreatePixelFormatArray(m_aapkTextureFormats[TEXUSE_DYNAMIC_TEX], D3DUSAGE_CPU_CACHED_MEMORY,
        D3DRTYPE_TEXTURE);
    GenerateDefaultTextureData();
    NiTexture::RendererData::SetTextureReplacementFormat(NiPixelFormat::BGRA8888);
    m_eReplacementDataFormat = TEX_RGBA8888;
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B42A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiXenonRenderTargetGroupData* NiXenonRenderer::GetRenderTargetGroupData(NiRenderTargetGroup* pkTarget)
{
    NiXenonRenderTargetGroupData* pkData =
        (NiXenonRenderTargetGroupData*)pkTarget->GetRendererData();
    if (!pkData)
    {
        pkData = NiXenonRenderTargetGroupData::Create(pkTarget);
        if (!pkData)
        {
            (Error)("NiXenonRenderer::GetRenderTargetGroupData> Failed. Could not create "
                "renderer data for render target group.\n");
        }
        pkTarget->SetRendererData(pkData);
    }
    return pkData;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B7D38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::ValidateRenderTargetGroup(NiRenderTargetGroup* pkTarget)
{
    LockCriticalSection();
    NiXenonRenderTargetGroupData* pkData = GetRenderTargetGroupData(pkTarget);
    bool bValid = false;
    if (pkData)
        bValid = pkData->ValidateRenderTargetGroupData();
    UnlockCriticalSection();
    return bValid;
}

// Xenon compares the MSAA types of the two buffers instead of querying D3D for a match.
// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B7DD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::IsDepthBufferCompatible(Ni2DBuffer* pkBuffer, NiDepthStencilBuffer* pkDSBuffer)
{
    NiXenon2DBufferData* pkColorData = (NiXenon2DBufferData*)pkBuffer->GetRendererData();
    NiXenon2DBufferData* pkDepthData = (NiXenon2DBufferData*)pkDSBuffer->GetRendererData();
    if (pkColorData->GetMSAAType() != pkDepthData->GetMSAAType())
        return false;

    // Render target must be smaller than Depth Stencil
    if (pkBuffer->GetWidth() > pkDSBuffer->GetWidth() ||
        pkBuffer->GetHeight() > pkDSBuffer->GetHeight())
    {
        return false;
    }
    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B4D10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
const char* NiXenonRenderer::GetDriverInfo() const
{
    D3DADAPTER_IDENTIFIER9 kD3DAdapterIdentifier9;

    m_acDriverDesc[0] = 0;
    memset((void*)&kD3DAdapterIdentifier9, 0,
        sizeof(kD3DAdapterIdentifier9));

    if (SUCCEEDED(Direct3D::GetAdapterIdentifier(m_uiAdapter, 0,
        &kD3DAdapterIdentifier9)))
    {
        sprintf(m_acDriverDesc, "%s (%s-%s)",
            kD3DAdapterIdentifier9.Description, GetDevTypeString(),
            GetBehaviorString());
    }
    return m_acDriverDesc;
}

// Xenon has no rendered-texture buffer bookkeeping here: the renderer data is simply deleted.
// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B5258 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::PurgeTexture(NiTexture* pkIm)
{
    NiTexture::RendererData* pkData = pkIm->GetRendererData();
    if (pkData)
    {
        pkIm->SetRendererData(0);
        delete pkData;
    }
    return true;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B5BF0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgeSkinInstance(NiSkinInstance* pkSkinInstance)
{
    D3DMATRIX* pkMatrices = (D3DMATRIX*)pkSkinInstance->GetBoneMatrices();
    delete[] pkMatrices;
    pkSkinInstance->SetBoneMatrices(NULL, 0);

    float* pfS2WW2S =
        (float*)pkSkinInstance->GetSkinToWorldWorldToSkinMatrix();
    delete [] pfS2WW2S;
    pkSkinInstance->SetSkinToWorldWorldToSkinMatrix(NULL);
}

// Xenon hands the D3D release to the renderer task manager instead of releasing it here.
// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B5C48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgeVertexShader(NiD3DVertexShader* pkShader)
{
    NiD3DVertexShaderHandle hShader = pkShader->GetShaderHandle();
    if (hShader)
        AddTask(new NiXenonVertexShaderReleaseTask(hShader), NiTaskManager::MEDIUM);
    pkShader->SetShaderHandle(0);
}

// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B5CE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgePixelShader(NiD3DPixelShader* pkShader)
{
    NiD3DPixelShaderHandle hShader = pkShader->GetShaderHandle();
    if (hShader)
        AddTask(new NiXenonPixelShaderReleaseTask(hShader), NiTaskManager::MEDIUM);
    pkShader->SetShaderHandle(0);
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B5DA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::ReservePrepackedBufferSpace(NiGeometryBufferData* pkBuffData,
    NiGeometryData* pkData, NiSkinPartition::Partition* pkPartition,
    NiD3DShaderDeclaration* pkShaderDecl)
{
    UInt32 fvf = 0;
    NiD3DVertexDeclaration decl = 0;
    NiD3DVertexDeclaration hFVFDecl = 0;
    UInt32 streams = 0;
    UInt32 stride = 0;
    UInt32 positionOffset, indexOffset, blendOffset, normalOffset, colorOffset,
        textureOffset;
    _D3DVERTEXELEMENT9 akVertexElements[MAXD3DDECLLENGTH];
    bool bShaderDecl = false;
    if (pkShaderDecl)
        bShaderDecl = pkShaderDecl->GenerateVertexParameters(decl, streams);
    if (!bShaderDecl)
    {
        if (pkPartition && pkPartition->m_usBones > HW_BONE_LIMIT)
            return false;
        streams = 1;
        m_pkVBManager->GenerateVertexParameters(pkData, pkPartition, fvf, stride,
            positionOffset, indexOffset, blendOffset, normalOffset, colorOffset,
            textureOffset, akVertexElements);
        hFVFDecl = m_pkDeclCache->CreateVertexDecl(akVertexElements, m_pkD3DDevice9);
    }
    pkBuffData->SetStreamCount(streams);
    if (fvf)
    {
        pkBuffData->SetVertexStride(0, stride);
        pkBuffData->SetVertexDeclaration(hFVFDecl);
        ReleaseVertexDecl(hFVFDecl);
    }
    else
    {
        pkBuffData->SetVertexDeclaration(decl);
        for (UInt32 i = 0; i < streams; i++)
            pkBuffData->SetVertexStride(i, pkShaderDecl->GetVertexStride(i));
    }
    bool normals = pkData->GetNormals() != 0;
    bool colors = pkData->GetColors() != 0;
    UInt32 textureSets = pkData->GetTextureSets() & 0x3F;
    UInt32 flags = 0;
    if (colors)
        flags = 0x400000;
    if (normals)
        flags |= 0x800000;
    pkBuffData->SetFlags((textureSets << 24) | flags);
    if (pkShaderDecl && m_bSWVertexCapable)
        pkBuffData->SetSoftwareVP(pkShaderDecl->GetSoftwareVertexProcessing());
    for (UInt32 i = 0; i < streams; i++)
    {
        if (!m_pkVBManager->AllocateBufferSpace(pkBuffData, i))
        {
            while (i > 0)
                pkBuffData->GetGeometryGroup()->ReleaseChip(pkBuffData, i--);
            return false;
        }
    }
    return true;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B6038 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::CreateSourceCubeMapRendererData(NiSourceCubeMap* pkCubeMap)
{
    m_kSourceDataCriticalSection.Lock();
    NiTexture::RendererData* pkData = pkCubeMap->GetRendererData();
    if (!pkData)
        pkData = NiXenonSourceCubeMapData::Create(pkCubeMap, this);
    m_kSourceDataCriticalSection.Unlock();
    return pkData ? true : false;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B60C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::CreateDynamicTextureRendererData(NiDynamicTexture* pkTexture)
{
    NiXenonDynamicTextureData* pkDynTxtrData = NULL;

    NiXenonTextureData* pkTxtrData =
        (NiXenonTextureData*)(pkTexture->GetRendererData());
    if (pkTxtrData)
    {
        pkDynTxtrData = pkTxtrData->GetAsDynamicTexture();
        if (pkDynTxtrData)
            return true;
    }

    pkDynTxtrData = NiXenonDynamicTextureData::Create(pkTexture);
    if (!pkDynTxtrData)
        return false;

    m_kDynamicTextures.SetAt(pkTexture, pkDynTxtrData);

    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B6CE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::LockPrecacheCriticalSection()
{
    LockCriticalSection();
    m_kPrecacheCriticalSection.Lock();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B6D38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::UnlockPrecacheCriticalSection()
{
    m_kPrecacheCriticalSection.Unlock();
    UnlockCriticalSection();
}

// Xenon holds the renderer lock, has no lost device, and asks the render target group whether it has
// a depth/stencil buffer instead of querying the buffer data.
// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B7B38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::Do_ClearBuffer(const NiRect<float>* pkR,
    unsigned int uiMode)
{
    if (uiMode == CLEAR_NONE)
        return;

    LockCriticalSection();

    D3DRECT kClear;
    DWORD dwFlags = 0;

    //  If a rect is passed in, use it
    unsigned int uiBuffW = m_pkCurrRenderTargetGroup->GetWidth(0);
    unsigned int uiBuffH = m_pkCurrRenderTargetGroup->GetHeight(0);
    if (pkR)
    {
        float fW = (float)uiBuffW;
        float fH = (float)uiBuffH;
        // Clear the Back buffer
        kClear.x1 = (long)(fW * pkR->m_left);
        kClear.y1 = (long)(fH * (1.0f - pkR->m_top));
        kClear.x2 = (long)(fW * pkR->m_right); // Full window
        kClear.y2 = (long)(fH * (1.0f - pkR->m_bottom));
    }
    else
    {
        kClear.x1 = 0;
        kClear.y1 = 0;
        kClear.x2 = (long)uiBuffW;
        kClear.y2 = (long)uiBuffH;
    }

    dwFlags |= ((uiMode & NiRenderer::CLEAR_BACKBUFFER) ?
        D3DCLEAR_TARGET : 0);

    dwFlags |= (((uiMode & NiRenderer::CLEAR_ZBUFFER) &&
        m_pkCurrRenderTargetGroup->HasDepthStencil()) ? D3DCLEAR_ZBUFFER : 0);

    dwFlags |= (((uiMode & NiRenderer::CLEAR_STENCIL) &&
        m_pkCurrRenderTargetGroup->HasDepthStencil()) ? D3DCLEAR_STENCIL : 0);

    D3DVIEWPORT9 kSavedPort;
    m_pkD3DDevice9->GetViewport(&kSavedPort);

    m_kD3DPort.Width = m_pkCurrRenderTargetGroup->GetWidth(0);
    m_kD3DPort.Height = m_pkCurrRenderTargetGroup->GetHeight(0);
    m_pkD3DDevice9->SetViewport(&m_kD3DPort);

    m_pkD3DDevice9->Clear(1, &kClear, dwFlags, m_uiBackground, m_fZClear,
        m_uiStencilClear);

    m_pkD3DDevice9->SetViewport(&kSavedPort);

    UnlockCriticalSection();
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BABA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::RegisterD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    m_kD3DShaders.AddHead(pkD3DShader);
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC0B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::PrePackSkinnedGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, NiSkinInstance* pkSkin, NiD3DShaderDeclaration* pkShaderDecl, UInt32 uiBonesPerPartition, UInt32 uiBonesPerVertex)
{
    // Check for hardware skinning - should not prepack skinned if software
    assert(IsHardwareSkinned(pkGeom));

    //  Check partition for packing
    NiSkinPartition* pkSkinPartition = pkSkin->GetSkinPartition();
    assert(pkSkinPartition);
    NiSkinPartition::Partition* pkPartitionArray = 
        pkSkinPartition->GetPartitions();
    unsigned int uiNumPartitions = pkSkinPartition->GetPartitionCount();

    bool bReturn = true;
    for (unsigned int uiPartition = 0; uiPartition < uiNumPartitions; 
        uiPartition++)
    {
        NiSkinPartition::Partition* pkCurrPartition = 
            &pkPartitionArray[uiPartition];
        assert(pkCurrPartition);

        NiGeometryBufferData* pkBuffData = 
            (NiGeometryBufferData*)pkCurrPartition->m_pkBuffData;
        if (pkBuffData->IsVBChipValid())
        {
            //  Already packed?
            continue;
        }

        unsigned short usVertexCount = pkCurrPartition->m_usVertices;
        unsigned short usTriCount = pkCurrPartition->m_usTriangles;
        const unsigned short* pusIndexArray = 
            pkCurrPartition->m_pusTriList;
        const unsigned short* pusArrayLengths = 
            pkCurrPartition->m_pusStripLengths;
        unsigned short usArrayCount = pkCurrPartition->m_usStrips;

        pkBuffData->SetVertCount(usVertexCount, usVertexCount);
        pkBuffData->SetIndices(usTriCount, usTriCount, pusIndexArray, 
            pusArrayLengths, (usArrayCount == 0 ? 1 : usArrayCount));

        bool bSuccess = ReservePrepackedBufferSpace(pkBuffData, pkData, 
            pkCurrPartition, pkShaderDecl);

        if (bSuccess)
        {
            unsigned int uiNumStreams = pkBuffData->GetStreamCount();
            for (unsigned int i = 0; i < uiNumStreams; i++)
            {
                // Each stream gets its own PrePack object
                NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();

                PrePackObject* pkPrePack = new PrePackObject;
                pkPrePack->m_spData = pkData;
                pkPrePack->m_spSkin = pkSkin;
                pkPrePack->m_pkPartition = pkCurrPartition;
                pkPrePack->m_pkShaderDecl = pkShaderDecl;
                pkPrePack->m_uiBonesPerPartition = uiBonesPerPartition;
                pkPrePack->m_uiBonesPerVertex = uiBonesPerVertex;
                pkPrePack->m_pkNext = NULL;

                pkPrePack->m_pkBuffData = pkBuffData;
                pkPrePack->m_uiStream = i;

                PrePackObject* pkCurrentPrePack;
                if (m_kPrePackObjects.GetAt(pkBlock, pkCurrentPrePack))
                    pkPrePack->m_pkNext = pkCurrentPrePack;
                else
                    pkPrePack->m_pkNext = NULL;

                m_kPrePackObjects.SetAt(pkBlock, pkPrePack);
            }
        }
        else
        {
            bReturn = false;
        }
    }

    return bReturn;
}

// Xenon first tries to build the renderer data straight from the file (no source pixel data loaded yet),
// and loads the pixel data only when that fails.
// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC280 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::CreateSourceTextureRendererData(NiSourceTexture* pkTexture)
{
    if (!NiObject::IsKindOf(&NiSourceCubeMap::ms_RTTI, pkTexture) && !pkTexture->m_spSrcPixelData)
    {
        if (NiXenonSourceTextureData::Create(pkTexture, this))
            return true;
        pkTexture->LoadPixelDataFromFile();
    }

    m_kSourceDataCriticalSection.Lock();
    NiTexture::RendererData* pkData = pkTexture->GetRendererData();
    if (!pkData)
        pkData = NiXenonSourceTextureData::Create(pkTexture, this);
    m_kSourceDataCriticalSection.Unlock();
    return pkData ? true : false;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC370 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::CreateRenderedTextureRendererData(NiRenderedTexture* pkTexture)
{
    if (!pkTexture->GetRendererData())
    {
        NiXenonRenderedTextureData::Create(pkTexture, this);
        if (pkTexture->GetRendererData())
            m_kRenderedTextures.SetAt(pkTexture,
                (NiXenonRenderedTextureData*)pkTexture->GetRendererData());
    }
    return true;
}

// Xenon takes the renderer lock here, unlike CreateRenderedTextureRendererData.
// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC3D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::CreateRenderedCubeMapRendererData(NiRenderedCubeMap* pkCubeMap)
{
    LockCriticalSection();
    if (!pkCubeMap->GetRendererData())
    {
        NiXenonRenderedCubeMapData::Create(pkCubeMap, this);
        if (pkCubeMap->GetRendererData())
            m_kRenderedCubeMaps.SetAt(pkCubeMap,
                (NiXenonRenderedCubeMapData*)pkCubeMap->GetRendererData());
    }
    UnlockCriticalSection();
    return true;
}

// Xenon has no lost device and no BeginScene; it only flushes the precache and drops the queued buffer.
// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BD7E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::Do_BeginFrame()
{
    PerformPrecache();
    m_spLegacyDefaultShader->NextFrame();
    m_spBufferToUseAtDisplayFrame = 0;
    return true;
}

// Packs every queued pre-pack object; as NiDX9Renderer's, but under the renderer lock and with a
// vertex element scratch array for the manager packs.
// Name src: Gamebryo 2.2. Locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BD3A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PerformPrecache()
{
    LockCriticalSection();
    LockPrecacheCriticalSection();
    _D3DVERTEXELEMENT9 akVertexElements[MAXD3DDECLLENGTH];
    NiTMapIterator kIter = m_kPrePackObjects.GetFirstPos();
    PrePackObject* pkDeleteList = NULL;

    while (kIter)
    {
        NiVBBlock* pkVBBlock;
        PrePackObject* pkPrePack;
        m_kPrePackObjects.GetNext(kIter, pkVBBlock, pkPrePack);
        if (pkPrePack == NULL)
            continue;

        if (pkVBBlock)
        {
            unsigned int uiLockBegin = 0xffffffff;
            unsigned int uiLockEnd = 0;
            PrePackObject* pkIterator = pkPrePack;
            NiVBChip* pkChip = NULL;

            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;
                pkChip = pkIterator->m_pkBuffData->GetVBChip(pkIterator->m_uiStream);

                if (pkChip->GetOffset() < uiLockBegin)
                    uiLockBegin = pkChip->GetOffset();
                if (pkChip->GetSize() + pkChip->GetOffset() > uiLockEnd)
                    uiLockEnd = pkChip->GetSize() + pkChip->GetOffset();

                pkIterator = pkNext;
            }

            if (uiLockEnd <= uiLockBegin)
                continue;

            unsigned int uiLockSize = uiLockEnd - uiLockBegin;

            void* pvLockedBuff = m_pkVBManager->LockVB(pkChip->GetVB(),
                uiLockBegin, uiLockSize, pkChip->GetLockFlags());

            pkIterator = pkPrePack;
            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;
                NiGeometryBufferData* pkBuffData = pkIterator->m_pkBuffData;
                pkChip = pkBuffData->GetVBChip(pkIterator->m_uiStream);

                NiVBChip* pkNewChip = NULL;
                void* pvDest = (unsigned char*)pvLockedBuff + pkChip->GetOffset();

                if (pkIterator->m_pkShaderDecl)
                {
                    pkNewChip = pkIterator->m_pkShaderDecl->PackUntransformedVB(
                        pkIterator->m_spData, pkIterator->m_spSkin, pkIterator->m_pkPartition,
                        NiGeometryData::DIRTY_MASK, pkChip, pkIterator->m_uiStream, pvDest);
                }

                if (pkNewChip == NULL)
                {
                    if (pkIterator->m_pkPartition)
                    {
                        pkNewChip = m_pkVBManager->PackSkinnedVB(pkIterator->m_spData,
                            pkIterator->m_spSkin, pkIterator->m_pkPartition,
                            NiGeometryData::DIRTY_MASK, akVertexElements, pkChip, pvDest);
                    }
                    else
                    {
                        pkNewChip = m_pkVBManager->PackUntransformedVB(pkIterator->m_spData,
                            pkIterator->m_spSkin, NiGeometryData::DIRTY_MASK, akVertexElements,
                            pkChip, pvDest);
                    }
                }

                if (pkIterator->m_uiStream == 0)
                {
                    const unsigned short* pusIndexArray = pkBuffData->GetIndexArray();
                    if (pusIndexArray)
                    {
                        const unsigned short* pusIndexCount = pkBuffData->GetArrayLengths();
                        unsigned int uiIndexCount = 0;
                        unsigned int uiMaxIndexCount = 0;

                        if (pusIndexCount)
                        {
                            unsigned int uiNumArrays = pkBuffData->GetNumArrays();
                            while (uiNumArrays--)
                                uiIndexCount += pusIndexCount[uiNumArrays];
                            uiMaxIndexCount = uiIndexCount;
                        }
                        else
                        {
                            D3DPRIMITIVETYPE eType = pkBuffData->GetType();
                            if (eType == D3DPT_TRIANGLELIST)
                            {
                                uiIndexCount = 3 * pkBuffData->GetTriCount();
                                uiMaxIndexCount = 3 * pkBuffData->GetMaxTriCount();
                            }
                            else if (eType == D3DPT_TRIANGLESTRIP)
                            {
                                uiIndexCount = pkBuffData->GetTriCount() + 2;
                                uiMaxIndexCount = pkBuffData->GetMaxTriCount() + 2;
                            }
                        }

                        unsigned int uiIBSize = pkBuffData->GetIBSize();
                        LPDIRECT3DINDEXBUFFER9 pkIB = m_pkIBManager->PackBuffer(pusIndexArray,
                            uiIndexCount, uiMaxIndexCount, pkBuffData->GetIB(), uiIBSize,
                            D3DPOOL_MANAGED, pkBuffData->GetSoftwareVP() ? D3DUSAGE_SOFTWAREPROCESSING : 0);
                        pkBuffData->SetIB(pkIB, uiIndexCount, uiIBSize);
                    }
                }

                pkIterator->m_pkNext = pkDeleteList;
                pkDeleteList = pkIterator;

                pkIterator = pkNext;
            }

            m_pkVBManager->UnlockVB(pkChip->GetVB());
        }
        else
        {
            PrePackObject* pkIterator = pkPrePack;
            while (pkIterator)
            {
                PrePackObject* pkNext = pkIterator->m_pkNext;

                if (pkIterator->m_uiStream == 0)
                {
                    if (pkIterator->m_pkPartition)
                    {
                        PackSkinnedGeometryBuffer(pkIterator->m_pkBuffData, pkIterator->m_spData,
                            pkIterator->m_spSkin, pkIterator->m_pkPartition,
                            pkIterator->m_pkShaderDecl, true);
                    }
                    else
                    {
                        PackGeometryBuffer(pkIterator->m_pkBuffData, pkIterator->m_spData,
                            pkIterator->m_spSkin, pkIterator->m_pkShaderDecl, true);
                    }
                }

                pkIterator->m_pkNext = pkDeleteList;
                pkDeleteList = pkIterator;

                pkIterator = pkNext;
            }
        }
    }
    m_kPrePackObjects.RemoveAll();

    while (pkDeleteList)
    {
        PrePackObject* pkNext = pkDeleteList->m_pkNext;

        if (pkDeleteList->m_spData->GetConsistency() == NiGeometryData::STATIC)
        {
            if (pkDeleteList->m_uiStream == 0)
            {
                NiGeometryData* pkData = pkDeleteList->m_spData;
                pkData->ClearRevisionID();
                FreeGeometricData(pkData, pkDeleteList->m_spSkin, pkDeleteList->m_pkPartition);
            }
        }

        delete pkDeleteList;
        pkDeleteList = pkNext;
    }
    UnlockCriticalSection();
    UnlockPrecacheCriticalSection();
}

// Advances the vertex buffer frame and runs the queued renderer tasks.
// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B7FB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::Do_EndFrame()
{
    LockCriticalSection();
    m_pkVBManager->EndFrame();
    m_pkRendererTaskManager->DoTasks();
    UnlockCriticalSection();
    return true;
}

// Presents the buffer queued for this frame, if any.
// Name src: Gamebryo 2.2. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B8008 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::Do_DisplayFrame()
{
    LockCriticalSection();
    if (m_spBufferToUseAtDisplayFrame)
        m_spBufferToUseAtDisplayFrame->DisplayFrame();
    m_spBufferToUseAtDisplayFrame = 0;
    UnlockCriticalSection();
    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825B6B98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::Do_LockRenderer()
{
    if (ms_bOwnershipHandedOff && GetCurrentThreadId() == ms_uiHandOffThread)
    {
        ms_bOwnershipHandedOff = false;
        AcquireThreadOwnership();
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC658 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::Create2DBufferRendererData(Ni2DBuffer* pkBuffer, const NiPixelFormat* pkFormat)
{
    if (!pkBuffer || !pkFormat)
        return false;

    if (pkBuffer->IsKindOf(&NiDepthStencilBuffer::ms_RTTI))
    {
        NiDepthStencilBuffer* pkDSB = (NiDepthStencilBuffer*)pkBuffer;
        NiXenonAdditionalDepthStencilBufferData* pkData =
            NiXenonAdditionalDepthStencilBufferData::Create(m_pkD3DDevice9, pkDSB, pkFormat);
        return pkData ? true : false;
    }

    return false;
}

// Xenon holds the renderer lock around the lock/unlock, keeps no system-memory copy of a dynamic
// texture, and its LockRect/UnlockRect return nothing to check.
// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC488 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* NiXenonRenderer::LockDynamicTexture(const NiTexture::RendererData* pkRData, SInt32& iPitch)
{
    LockCriticalSection();

    // Discard the entire pixel buffer.  Caller will refill with pixels.

    iPitch = 0; // Initialize in case there's an error return.

    NiXenonTextureData* pkTxtrData = (NiXenonTextureData*)(pkRData);
    if (!pkTxtrData)
    {
        UnlockCriticalSection();
        return NULL;
    }

    // Call GetAsDynamicTexture() so app won't crash in case this function
    // gets called using a non-dynamic texture, accidentally.
    NiXenonDynamicTextureData* pkDynTxtrData = pkTxtrData->GetAsDynamicTexture();
    if (!pkDynTxtrData)
    {
        UnlockCriticalSection();
        return NULL;
    }

    // Sanity check - error return if dynamic texture is already locked.
    if (pkDynTxtrData->IsLocked())
    {
        UnlockCriticalSection();
        return NULL;
    }

    // The XDK has no D3DLOCK_DISCARD.
    D3DTexturePtr pkD3DTexture = NULL;
    if (IsDynamicTexturesCapable())
    {   // Get the video memory texture.
        pkD3DTexture = (D3DTexturePtr)(pkDynTxtrData->GetD3DTexture());
    }

    if (!pkD3DTexture)
    {
        UnlockCriticalSection();
        return NULL;
    }

    D3DLOCKED_RECT kLockedRect;
    pkD3DTexture->LockRect(0, &kLockedRect, NULL, 0);

    iPitch = kLockedRect.Pitch;
    void* pvBits = (void*)(kLockedRect.pBits);
    pkDynTxtrData->SetLocked(true);

    UnlockCriticalSection();

    return pvBits;
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC578 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::UnLockDynamicTexture(const NiTexture::RendererData* pkRData)
{
    LockCriticalSection();

    NiXenonTextureData* pkTxtrData = (NiXenonTextureData*)(pkRData);
    if (!pkTxtrData)
    {
        UnlockCriticalSection();
        return false;
    }

    // Call GetAsDynamicTexture() so app won't crash in case this function
    // gets called using a non-dynamic texture, accidentally.
    NiXenonDynamicTextureData* pkDynTxtrData =
        pkTxtrData->GetAsDynamicTexture();
    if (!pkDynTxtrData)
    {
        UnlockCriticalSection();
        return false;
    }

    // Sanity check - error return if dynamic texture is already unlocked.
    if (!pkDynTxtrData->IsLocked())
    {
        UnlockCriticalSection();
        return false;
    }

    D3DTexturePtr pkD3DTexture = NULL;
    if (IsDynamicTexturesCapable())
    {   // Get the video memory texture.
        pkD3DTexture = (D3DTexturePtr)(pkDynTxtrData->GetD3DTexture());
    }

    if (!pkD3DTexture)
    {
        UnlockCriticalSection();
        return false;
    }

    pkD3DTexture->UnlockRect(0);
    pkDynTxtrData->SetLocked(false);

    UnlockCriticalSection();

    return true;
}

// Xenon skins on the GPU whenever the renderer flag allows it: the DX9 vertex shader version and
// software vertex processing checks are gone, leaving the shader lookup without a use.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BC6D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::IsHardwareSkinned(const NiGeometry* pkGeometry,
    const NiD3DShaderInterface* pkShader)
{
    if (pkGeometry->GetModelData()->GetRendererData())
        return false;
    NiSkinInstance* pkSkin = pkGeometry->GetSkinInstance();
    if (!pkSkin)
        return false;
    NiSkinPartition* pkPartition = pkSkin->GetSkinPartition();
    if (!pkPartition)
        return false;
    if (pkPartition->GetPartitions()->m_pkBuffData)
        return true;
    if (!(GetFlags() & 2))
        return false;

    if (!pkShader)
        pkShader = NiDynamicCast(NiD3DShaderInterface, pkGeometry->GetShader());
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BE380 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::AddToBatch(NiGeometry* pkGeometry)
{
    NiGeometryData* pkData = pkGeometry->GetModelData();
    NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();

    if (m_spBatchedShader == NULL)
    {
        m_spBatchedShader = NiDynamicCast(NiD3DShaderInterface,
            pkGeometry->GetShader());

        // 2.0 has no materials: fall back to the legacy default shader.
        if (m_spBatchedShader == NULL)
            m_spBatchedShader = m_spLegacyDefaultShader;
    }

    if (pkData->GetActiveVertexCount() == 0)
        return;

    bool bHWSkinned = IsHardwareSkinned(pkGeometry, m_spBatchedShader);

    if (pkData->GetConsistency() == NiGeometryData::VOLATILE ||
        (pkSkinInstance != NULL && !bHWSkinned))
    {
        // Dynamic geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(
            static_cast<NiGeometryGroup*>(m_pkDynamicGroup), pkData,
            pkSkinInstance, bHWSkinned, 0, 0);
    }
    else
    {
        // Default geometry group
        m_pkGeometryGroupManager->AddObjectToGroup(
            static_cast<NiGeometryGroup*>(m_pkDefaultGroup), pkData,
            pkSkinInstance, bHWSkinned, 0, 0);
    }

    if (bHWSkinned)
    {
        // Place partitions in batch
        NiSkinPartition* pkSkinPartition = pkSkinInstance->GetSkinPartition();

        NiSkinPartition::Partition* pkPartitionArray =
            pkSkinPartition->GetPartitions();

        unsigned int uiNumPartitions = pkSkinPartition->GetPartitionCount();
        for (unsigned int i = 0; i < uiNumPartitions; i++)
        {
            BatchedObject* pkBatch = BatchedObject::GetNextAvailable();
            pkBatch->m_pkGeometry = pkGeometry;
            pkBatch->m_pkCurrPartition = &pkPartitionArray[i];
            pkBatch->m_pkBuffData =
                (NiGeometryBufferData*)pkPartitionArray[i].m_pkBuffData;

            pkBatch->m_pkNext = 0;

            if (m_pkBatchTail)
            {
                m_pkBatchTail->m_pkNext = pkBatch;
            }
            else
            {
                m_pkBatchHead = pkBatch;
            }

            m_pkBatchTail = pkBatch;
        }
    }
    else
    {
        // Place object in batch
        BatchedObject* pkBatch = BatchedObject::GetNextAvailable();
        pkBatch->m_pkGeometry = pkGeometry;
        pkBatch->m_pkCurrPartition = 0;
        pkBatch->m_pkBuffData = (NiGeometryBufferData*)
            pkData->GetRendererData();

        pkBatch->m_pkNext = 0;

        if (m_pkBatchTail)
        {
            m_pkBatchTail->m_pkNext = pkBatch;
        }
        else
        {
            m_pkBatchHead = pkBatch;
        }

        m_pkBatchTail = pkBatch;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BE598 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgeGeometryData(NiGeometryData* pkData)
{
    if (pkData)
    {
        NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
            pkData->GetRendererData();

        if (!pkBuffData)
            return;

        // Remove any PrePackObjects using this data
        if (pkBuffData->GetVBChip(0))
        {
            LockPrecacheCriticalSection();
            for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
            {
                NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();
                PrePackObject* pkPrePack = NULL;
                if (m_kPrePackObjects.GetAt(pkBlock, pkPrePack))
                {
                    PrePackObject* pkPreviousPrePack = NULL;
                    while (pkPrePack != NULL)
                    {
                        if (pkPrePack->m_spData == (const NiGeometryData*)pkData)
                        {
                            PrePackObject* pkDelete = pkPrePack;
                            PrePackObject* pkNext = NULL;
                            if (pkPreviousPrePack)
                            {
                                pkPreviousPrePack->m_pkNext = 
                                    pkPrePack->m_pkNext;
                                pkNext = pkPrePack->m_pkNext;
                            }
                            else if (pkPrePack->m_pkNext)
                            {
                                m_kPrePackObjects.SetAt(pkBlock, 
                                    pkPrePack->m_pkNext);
                                pkNext = pkPrePack->m_pkNext;
                            }
                            else
                            {
                                m_kPrePackObjects.RemoveAt(pkBlock);
                            }

                            pkDelete->m_pkNext = NULL;
                            delete pkDelete;

                            pkPrePack = pkNext;
                        }
                        else
                        {
                            pkPreviousPrePack = pkPrePack;
                            pkPrePack = pkPrePack->m_pkNext;
                        }
                    }
                }
            }
            UnlockPrecacheCriticalSection();
        }

        m_pkGeometryGroupManager->RemoveObjectFromGroup(pkData);
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BE710 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgeSkinPartitionRendererData(NiSkinPartition* pkSkinPartition)
{
    if (pkSkinPartition)
    {
        NiSkinPartition::Partition* pkPartitions = 
            pkSkinPartition->GetPartitions();

        if (pkPartitions == NULL)
            return;

        NiGeometryBufferData* pkBuffData = 
            (NiGeometryBufferData*)pkPartitions->m_pkBuffData;

        if (!pkBuffData)
            return;

        unsigned int uiPartitionCount = pkSkinPartition->GetPartitionCount();

        // Remove any PrePackObjects using this data
        for (unsigned int ui = 0; ui < uiPartitionCount; ui++)
        {
            pkBuffData = (NiGeometryBufferData*)pkPartitions[ui].m_pkBuffData;
            if (pkBuffData->GetVBChip(0))
            {
                LockPrecacheCriticalSection();
                for (unsigned int i = 0; i < pkBuffData->GetStreamCount(); i++)
                {
                    NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();
                    PrePackObject* pkPrePack = NULL;
                    if (m_kPrePackObjects.GetAt(pkBlock, pkPrePack))
                    {
                        PrePackObject* pkPreviousPrePack = NULL;
                        while (pkPrePack != NULL)
                        {
                            if (pkPrePack->m_pkPartition == &pkPartitions[ui])
                            {
                                PrePackObject* pkDelete = pkPrePack;
                                PrePackObject* pkNext = NULL;
                                if (pkPreviousPrePack)
                                {
                                    pkPreviousPrePack->m_pkNext = 
                                        pkPrePack->m_pkNext;
                                    pkNext = pkPrePack->m_pkNext;
                                }
                                else if (pkPrePack->m_pkNext)
                                {
                                    m_kPrePackObjects.SetAt(pkBlock, 
                                        pkPrePack->m_pkNext);
                                    pkNext = pkPrePack->m_pkNext;
                                }
                                else
                                {
                                    m_kPrePackObjects.RemoveAt(pkBlock);
                                }

                                pkDelete->m_pkNext = NULL;
                                delete pkDelete;

                                pkPrePack = pkNext;
                            }
                            else
                            {
                                pkPreviousPrePack = pkPrePack;
                                pkPrePack = pkPrePack->m_pkNext;
                            }
                        }
                    }
                }
                UnlockPrecacheCriticalSection();
            }
        }

        m_pkGeometryGroupManager->RemoveSkinPartitionFromGroup(
            pkSkinPartition);
    }
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BE8C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::ReleaseD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    pkD3DShader->SetD3DRenderer(0);

    m_kD3DShaders.Remove(pkD3DShader);
}

// As Gamebryo 1.2.2.6, under the renderer lock.
// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BE908 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgeD3DShader(NiD3DShaderInterface* pkD3DShader)
{
    LockCriticalSection();
    pkD3DShader->DestroyRendererData();
    pkD3DShader->SetD3DRenderer(0);

    m_kD3DShaders.Remove(pkD3DShader);
    UnlockCriticalSection();
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 - XB1.2.1 0x825BE9B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PurgeAllD3DShaders()
{
    while (!m_kD3DShaders.IsEmpty())
        PurgeD3DShader(m_kD3DShaders.GetHead());
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BEA10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiXenonRenderer::PackScreenTextureGeomBuffer(NiScreenTexture* pkScreenTexture)
{
    if (!pkScreenTexture)
        return;

    NiGeometryBufferData* buffer = pkScreenTexture->GetRendererData();
    bool valid = buffer->IsVBChipValid();
    buffer->SetFlags(0x1400000);
    buffer->SetStreamCount(1);
    UInt16 dirty = pkScreenTexture->GetDirtyFlags();
    NiGeometryGroup* group = buffer->GetGeometryGroup();
    if (!valid)
    {
        group->ReleaseChip(buffer, 0);
        buffer->SetBaseVertexIndex(0);
        dirty = 0xF;
    }
    else if (group->IsDynamic())
    {
        dirty = 0xF;
    }
    if (dirty)
        PackScreenTextureBuffer(pkScreenTexture, dirty);
    pkScreenTexture->MarkAsChanged(0);
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BEAD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::PrePackGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, UInt16 usTriCount, UInt16 usMaxTriCount, const UInt16* pusIndexArray, const UInt16* pusArrayLengths, UInt16 usArrayCount, NiD3DShaderDeclaration* pkShaderDecl)
{
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)
        pkData->GetRendererData();
    assert(pkBuffData);
    if (pkBuffData->IsVBChipValid())
    {
        // Already packed?
        return true;
    }

    unsigned short usVertexCount = pkData->GetActiveVertexCount();
    unsigned short usMaxVertexCount = pkData->GetVertexCount();

    pkBuffData->SetVertCount(usVertexCount, usMaxVertexCount);
    pkBuffData->SetIndices(usTriCount, usMaxTriCount, pusIndexArray, 
        pusArrayLengths, usArrayCount);

    bool bSuccess = ReservePrepackedBufferSpace(pkBuffData, pkData, NULL, 
        pkShaderDecl);

    if (bSuccess)
    {
        unsigned int uiNumStreams = pkBuffData->GetStreamCount();
        for (unsigned int i = 0; i < uiNumStreams; i++)
        {
            // Each stream gets its own PrePack object
            NiVBBlock* pkBlock = pkBuffData->GetVBChip(i)->GetBlock();

            PrePackObject* pkPrePack = new PrePackObject;
            pkPrePack->m_spData = pkData;
            pkPrePack->m_spSkin = NULL;
            pkPrePack->m_pkPartition = NULL;
            pkPrePack->m_pkShaderDecl = pkShaderDecl;
            pkPrePack->m_uiBonesPerPartition = 0;
            pkPrePack->m_uiBonesPerVertex = 0;

            pkPrePack->m_pkBuffData = pkBuffData;
            pkPrePack->m_uiStream = i;

            PrePackObject* pkCurrentPrePack;
            if (m_kPrePackObjects.GetAt(pkBlock, pkCurrentPrePack))
                pkPrePack->m_pkNext = pkCurrentPrePack;
            else
                pkPrePack->m_pkNext = NULL;

            m_kPrePackObjects.SetAt(pkBlock, pkPrePack);
        }
    }

    return bSuccess;
}

extern int NiD3DShaderSystemShutdown();

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825BECC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiXenonRenderer::~NiXenonRenderer()
{
    LockCriticalSection();
    if (m_pkD3DDevice9)
    {
        ClearStreams();
        ClearTextures();
    }

    for (UInt32 i = 0; i < 5; i++)
    {
        for (UInt32 j = 0; j < 21; j++)
            delete m_aapkTextureFormats[i][j];
        m_aspDefaultTextureData[i] = 0;
    }

    EmptyBatch();
    BatchedObject::Purge();

    NiTMapIterator kPos = m_kPrePackObjects.GetFirstPos();
    while (kPos)
    {
        NiVBBlock* pkBlock;
        PrePackObject* pkPrePack;
        m_kPrePackObjects.GetNext(kPos, pkBlock, pkPrePack);
        while (pkPrePack)
        {
            PrePackObject* pkNext = pkPrePack->m_pkNext;
            delete pkPrePack;
            pkPrePack = pkNext;
        }
    }

    m_spLegacyDefaultShader = 0;
    PurgeAllD3DShaders();
    NiD3DShaderSystemShutdown();

    m_kRenderedTextures.RemoveAll();
    m_kRenderedCubeMaps.RemoveAll();
    m_kDynamicTextures.RemoveAll();
    NiXenonTextureData::ClearTextureData(this);
    m_kRenderTargetMap.RemoveAll();
    m_spScreenTexturePropertyState = 0;

    delete m_pkVBManager;
    m_pkVBManager = 0;
    if (m_pkIBManager)
    {
        delete m_pkIBManager;
        m_pkIBManager = 0;
    }
    if (m_pkGeometryGroupManager)
    {
        m_pkGeometryGroupManager->DestroyGroup((NiGeometryGroup*)m_pkDefaultGroup);
        m_pkGeometryGroupManager->DestroyGroup((NiGeometryGroup*)m_pkDynamicGroup);
        delete m_pkGeometryGroupManager;
        m_pkGeometryGroupManager = 0;
    }
    delete m_pkD3DRenderState;
    m_pkD3DRenderState = 0;
    delete m_pkTextureManager;
    m_pkTextureManager = 0;

    for (UInt32 i = 0; i < 256; i++)
        ms_aspDeclarations[i] = 0;

    if (m_pkRendererTaskManager)
    {
        m_pkRendererTaskManager->Stop();
        delete m_pkRendererTaskManager;
        m_pkRendererTaskManager = 0;
    }

    if (m_hDecl_Pos)
        m_hDecl_Pos->Release();
    if (m_hDecl_PosNorm)
        m_hDecl_PosNorm->Release();
    if (m_hDecl_PosNormUV0)
        m_hDecl_PosNormUV0->Release();
    if (m_hDecl_PosNormColor)
        m_hDecl_PosNormColor->Release();
    if (m_hDecl_PosColor)
        m_hDecl_PosColor->Release();
    if (m_hDecl_PosUV0)
        m_hDecl_PosUV0->Release();
    if (m_hDecl_PosColorUV0)
        m_hDecl_PosColorUV0->Release();
    if (m_hDecl_PosNormColorUV0)
        m_hDecl_PosNormColorUV0->Release();

    delete m_pkDeclCache;

    if (m_pkD3DDevice9)
    {
        m_pkD3DDevice9->Release();
        m_pkD3DDevice9 = 0;
    }

    delete[] m_pkScreenTextureVerts;
    delete[] m_pkScreenTextureColors;
    delete[] m_pkScreenTextureTexCoords;
    delete[] m_pusScreenTextureIndices;

    delete m_pkAdapterDesc;
}

// FUNCTION PC1.2.1 - XB1.2.1 0x825BFB00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.

// TakeScreenShot: its real file is not known yet.
// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825D86D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::FastCopy(const Ni2DBuffer* pkSrc, Ni2DBuffer* pkDest,
    const NiRect<UInt32>* pkSrcRect, UInt32 uiDestX, UInt32 uiDestY) const
{
    NiOutputDebugString("NiXenonRenderer::FastCopy> Not implemented on Xenon.\n");
    return false;
}

NiXenonRenderer::BatchedObject* NiXenonRenderer::BatchedObject::ms_pkFreeList = NULL;
