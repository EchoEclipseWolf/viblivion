// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderConstantManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782A70 XB1.2.1 ? PC1.2 0x008C3B80 PC1.1 0x006E77F0 PC1.0 0x006E7950 XB1.0 ?.
NiD3DShaderConstantManager::NiD3DShaderConstantManager(NiD3DRenderer* pkD3DRenderer) :
    m_pkD3DRenderer(pkD3DRenderer),
    m_pfFloatVSConstantData(NULL),
    m_pfSavedFloatVSConstantData(NULL),
    m_pfFloatPSConstantData(NULL),
    m_pfSavedFloatPSConstantData(NULL),
    m_uiFirstDirtyFloatVSReg(0),
    m_uiFirstCleanFloatVSReg(0),
    m_uiFirstDirtyFloatPSReg(0),
    m_uiFirstCleanFloatPSReg(0),
    m_uiNumFloatVSConstants(0),
    m_uiNumFloatPSConstants(0),
    m_piIntVSConstantData(NULL),
    m_piSavedIntVSConstantData(NULL),
    m_piIntPSConstantData(NULL),
    m_piSavedIntPSConstantData(NULL),
    m_uiFirstDirtyIntVSReg(0),
    m_uiFirstCleanIntVSReg(0),
    m_uiFirstDirtyIntPSReg(0),
    m_uiFirstCleanIntPSReg(0),
    m_uiNumIntVSConstants(0),
    m_uiNumIntPSConstants(0),
    m_pbBoolVSConstantData(NULL),
    m_pbSavedBoolVSConstantData(NULL),
    m_pbBoolPSConstantData(NULL),
    m_pbSavedBoolPSConstantData(NULL),
    m_uiFirstDirtyBoolVSReg(0),
    m_uiFirstCleanBoolVSReg(0),
    m_uiFirstDirtyBoolPSReg(0),
    m_uiFirstCleanBoolPSReg(0),
    m_uiNumBoolVSConstants(0),
    m_uiNumBoolPSConstants(0)
{
    if (m_pkD3DRenderer)
        m_pkD3DDevice = pkD3DRenderer->GetD3DDevice();
    if (m_pkD3DDevice)
        D3D_POINTER_REFERENCE(m_pkD3DDevice);
}

// Args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00780A40 XB1.2.1 ? PC1.2 0x008C1DB0 PC1.1 0x006E58D0 PC1.0 0x006E5A60 XB1.0 ?.
NiDX9ShaderConstantManager::NiDX9ShaderConstantManager(
    NiD3DRenderer* pkD3DRenderer, const D3DCAPS9& kD3DCaps9) :
    NiD3DShaderConstantManager(pkD3DRenderer)
{
    m_uiNumFloatVSConstants = kD3DCaps9.MaxVertexShaderConst;
    unsigned int uiVertexShaderVersion = kD3DCaps9.VertexShaderVersion;

    unsigned int uiMajorVSVersion =
        D3DSHADER_VERSION_MAJOR(uiVertexShaderVersion);

    if (uiMajorVSVersion == 1)
    {
        m_uiNumBoolVSConstants = 0;
        m_uiNumIntVSConstants = 0;
    }
    else if (uiMajorVSVersion == 2)
    {
        // This is an absolutely awful way for DirectX to operate.
        if (kD3DCaps9.VS20Caps.DynamicFlowControlDepth == 0)
            m_uiNumBoolPSConstants = 0;
        else
            m_uiNumBoolPSConstants = 16;

        m_uiNumIntVSConstants = 16;
    }
    else if (uiMajorVSVersion == 3)
    {
        m_uiNumBoolVSConstants = 16;
        m_uiNumIntVSConstants = 16;
    }

    if (m_uiNumFloatVSConstants == 0 && pkD3DRenderer->m_bSWVertexCapable)
    {
        m_bSoftwareOnlyVP = true;
        m_uiNumFloatVSConstants = 8192;
    }
    else
    {
        m_bSoftwareOnlyVP = false;
    }

    unsigned int uiPixelShaderVersion = kD3DCaps9.PixelShaderVersion;

    unsigned int uiMajorPSVersion =
        D3DSHADER_VERSION_MAJOR(uiPixelShaderVersion);

    // Keep this updated as future shader versions are released
    if (uiMajorPSVersion == 1)
    {
        m_uiNumFloatPSConstants = 8;
        m_uiNumBoolPSConstants = 0;
        m_uiNumIntPSConstants = 0;
    }
    else if (uiMajorPSVersion == 2)
    {
        m_uiNumFloatPSConstants = 32;

        if (kD3DCaps9.PS20Caps.DynamicFlowControlDepth == 0)
            m_uiNumBoolPSConstants = 0;
        else
            m_uiNumBoolPSConstants = 16;

        if (kD3DCaps9.PS20Caps.StaticFlowControlDepth == 0)
            m_uiNumIntPSConstants = 16;
        else
            m_uiNumIntPSConstants = 16;
    }
    else if (uiMajorPSVersion == 3)
    {
        m_uiNumFloatPSConstants = 224;
        m_uiNumBoolPSConstants = 16;
        m_uiNumIntPSConstants = 16;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780B30 XB1.2.1 ? PC1.2 0x008C1EA0 PC1.1 0x006E59C0 PC1.0 0x006E5B50 XB1.0 ?.
NiDX9ShaderConstantManager* NiDX9ShaderConstantManager::Create(
    NiD3DRenderer* pkRenderer, const D3DCAPS9& kD3DCaps9)
{
    return new NiDX9ShaderConstantManager(pkRenderer, kD3DCaps9);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782B20 XB1.2.1 ? PC1.2 0x008C3C30 PC1.1 0x006E78A0 PC1.0 0x006E7A00 XB1.0 ?.
__declspec(nothrow) NiD3DShaderConstantManager::~NiD3DShaderConstantManager()
{
    delete[] m_pfFloatVSConstantData;
    delete[] m_pfSavedFloatVSConstantData;
    delete[] m_pfFloatPSConstantData;
    delete[] m_pfSavedFloatPSConstantData;
    delete[] m_piIntVSConstantData;
    delete[] m_piSavedIntVSConstantData;
    delete[] m_piIntPSConstantData;
    delete[] m_piSavedIntPSConstantData;
    delete[] m_pbBoolVSConstantData;
    delete[] m_pbSavedBoolVSConstantData;
    delete[] m_pbBoolPSConstantData;
    delete[] m_pbSavedBoolPSConstantData;

    if (m_pkD3DDevice)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice);
        m_pkD3DDevice = NULL;
    }
}

// FUNCTION PC1.2.1 0x00782BD0 XB1.2.1 ? PC1.2 0x008C3CE0 PC1.1 0x006E7950 PC1.0 0x006E7AB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00780B60 XB1.2.1 ? PC1.2 0x008C1ED0 PC1.1 0x006E59F0 PC1.0 0x006E5B80 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiDX9ShaderConstantManager::CommitChanges(void)
{
}
