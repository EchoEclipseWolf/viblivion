// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DHLSLVertexShader.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include <intrin.h>
#include <string.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007837B0 XB1.2.1 0x825ED698 PC1.2 0x008C4130 PC1.1 0x006E8550 PC1.0 0x006E86B0 XB1.0 ?.
void NiD3DHLSLVertexShader::DestroyRendererData()
{
    if (m_pkConstantTable)
    {
        m_pkConstantTable->Release();
        m_pkConstantTable = NULL;
    }

    NiD3DVertexShader::DestroyRendererData();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00780F70 XB1.2.1 ? PC1.2 F0x0093BAE0 PC1.1 F0x0061B910 PC1.0 F0x00948F80 XB1.0 ?.
const char* NiD3DHLSLVertexShader::GetEntryPoint() const
{ return m_pcEntryPoint; }
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00780F80 XB1.2.1 0x825DCE08 PC1.2 0x008C2030 PC1.1 0x006E5DE0 PC1.0 0x006E5F40 XB1.0 ?.
void NiD3DHLSLVertexShader::SetEntryPoint(const char* pcEntryPoint)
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
// FUNCTION PC1.2.1 F0x00422DE0 XB1.2.1 ? PC1.2 F0x008B8BE0 PC1.1 F0x0041FB30 PC1.0 F0x0041FCA0 XB1.0 ?.
const char* NiD3DHLSLVertexShader::GetShaderTarget() const
{ return m_pcShaderTarget; }
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00780FE0 XB1.2.1 0x825DCEA0 PC1.2 0x008C2090 PC1.1 0x006E5E40 PC1.0 0x006E5FA0 XB1.0 ?.
void NiD3DHLSLVertexShader::SetShaderTarget(const char* pcShaderTarget)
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
// FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
void* NiD3DHLSLVertexShader::GetConstantTable() const
{ return m_pkConstantTable; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00781040 XB1.2.1 0x825DCF28 PC1.2 0x008C20F0 PC1.1 0x006E5EA0 PC1.0 0x006E6000 XB1.0 ?.
void NiD3DHLSLVertexShader::SetConstantTable(void* pkTable)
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
// FUNCTION PC1.2.1 0x00783770 XB1.2.1 0x825ED628 PC1.2 0x008C40F0 PC1.1 0x006E8510 PC1.0 0x006E8670 XB1.0 ?.
__declspec(nothrow) NiD3DHLSLVertexShader::~NiD3DHLSLVertexShader()
{
    NiFree(m_pcEntryPoint);
    NiFree(m_pcShaderTarget);

    if (m_pkConstantTable)
    {
        m_pkConstantTable->Release();
        m_pkConstantTable = NULL;
    }
}
