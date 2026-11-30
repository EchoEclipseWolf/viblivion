// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DHLSLPixelShader.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include <intrin.h>
#include <string.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00783270 XB1.2.1 0x825ECF38 PC1.2 0x008C3D40 PC1.1 0x006E8030 PC1.0 0x006E8190 XB1.0 ?.
void NiD3DHLSLPixelShader::DestroyRendererData()
{
    if (m_pkConstantTable)
    {
        m_pkConstantTable->Release();
        m_pkConstantTable = NULL;
    }

    NiD3DPixelShader::DestroyRendererData();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00780E50 XB1.2.1 ? PC1.2 F0x00810450 PC1.1 F0x0061B8C0 PC1.0 F0x0061BB40 XB1.0 ?.
const char* NiD3DHLSLPixelShader::GetEntryPoint() const
{ return m_pcEntryPoint; }
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00780E60 XB1.2.1 0x825DCC10 PC1.2 0x008C1F20 PC1.1 0x006E5CD0 PC1.0 0x006E5E30 XB1.0 ?.
void NiD3DHLSLPixelShader::SetEntryPoint(const char* pcEntryPoint)
{
    if (m_pcEntryPoint == pcEntryPoint)
        return;

    NiFree(m_pcEntryPoint);
    if (pcEntryPoint && pcEntryPoint[0] != '\0')
    {
        unsigned int uiLen = strlen(pcEntryPoint) + 1;
        char* pcNewEntryPoint = NiAlloc(char, uiLen);
        assert(pcNewEntryPoint);
        NiStrcpy(pcNewEntryPoint, uiLen, pcEntryPoint);
        m_pcEntryPoint = pcNewEntryPoint;
    }
    else
    {
        m_pcEntryPoint = NULL;
    }
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
const char* NiD3DHLSLPixelShader::GetShaderTarget() const
{ return m_pcShaderTarget; }
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00780EC0 XB1.2.1 0x825DCCA8 PC1.2 0x008C1F80 PC1.1 0x006E5D30 PC1.0 0x006E5E90 XB1.0 ?.
void NiD3DHLSLPixelShader::SetShaderTarget(const char* pcShaderTarget)
{
    if (m_pcShaderTarget == pcShaderTarget)
        return;

    NiFree(m_pcShaderTarget);
    if (pcShaderTarget && pcShaderTarget[0] != '\0')
    {
        unsigned int uiLen = strlen(pcShaderTarget) + 1;
        char* pcNewShaderTarget = NiAlloc(char, uiLen);
        assert(pcNewShaderTarget);
        NiStrcpy(pcNewShaderTarget, uiLen, pcShaderTarget);
        m_pcShaderTarget = pcNewShaderTarget;
    }
    else
    {
        pcShaderTarget = NULL;
    }
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x004EF1E0 XB1.2.1 ? PC1.2 F0x00643390 PC1.1 F0x00630A90 PC1.0 F0x00630CB0 XB1.0 ?.
void* NiD3DHLSLPixelShader::GetConstantTable() const
{ return m_pkConstantTable; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00780F20 XB1.2.1 0x825DCD38 PC1.2 0x008C1FE0 PC1.1 0x006E5D90 PC1.0 0x006E5EF0 XB1.0 ?.
void NiD3DHLSLPixelShader::SetConstantTable(void* pkTable)
{
    if (m_pkConstantTable == pkTable)
        return;

    if (m_pkConstantTable)
        m_pkConstantTable->Release();

    m_pkConstantTable = static_cast<LPD3DXCONSTANTTABLE>(pkTable);

    if (m_pkConstantTable)
        m_pkConstantTable->AddRef();
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00783230 XB1.2.1 0x825ECEC8 PC1.2 0x008C3D00 PC1.1 0x006E7FF0 PC1.0 0x006E8150 XB1.0 ?.
__declspec(nothrow) NiD3DHLSLPixelShader::~NiD3DHLSLPixelShader()
{
    NiFree(m_pcEntryPoint);
    NiFree(m_pcShaderTarget);

    if (m_pkConstantTable)
    {
        m_pkConstantTable->Release();
        m_pkConstantTable = NULL;
    }
}
