// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgram.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include <intrin.h>
#include <string.h>

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline void ReplaceOwnedString(
        char*& destination, const char* source)
    {
        if (destination == source)
            return;
        operator delete(destination);
        if (source && *source)
        {
            UInt32 size = static_cast<UInt32>(strlen(source)) + 1;
            char* copy = static_cast<char*>(operator new(size));
            NiStrcpy(copy, size, source);
            destination = copy;
        }
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline void ReplaceOwnedStringOrClear(
        char*& destination, const char* source)
    {
        if (destination == source)
            return;
        operator delete(destination);
        if (source && *source)
        {
            UInt32 size = static_cast<UInt32>(strlen(source)) + 1;
            char* copy = static_cast<char*>(operator new(size));
            NiStrcpy(copy, size, source);
            destination = copy;
        }
        else
            destination = 0;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline void SetOwnedString(char*& destination,
        const char* source)
    {
        if (!source || !strcmp(source, ""))
        {
            operator delete(destination);
            destination = 0;
            return;
        }
        UInt32 size = static_cast<UInt32>(strlen(source)) + 1;
        if (destination && strlen(destination) < size)
        {
            operator delete(destination);
            destination = 0;
        }
        if (!destination)
            destination = static_cast<char*>(operator new(size));
        NiStrcpy(destination, size, source);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782BF0 XB1.2.1 0x825EC6B0 PC1.2 0x008B4330 PC1.1 0x006E7C60 PC1.0 0x006E7DC0 XB1.0 ?.
__declspec(nothrow) void NiD3DShaderProgram::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
    {
        SetD3DDevice(m_pkD3DRenderer->GetD3DDevice());
        SetD3DRenderState(m_pkD3DRenderer->GetRenderState());
    }
    else
    {
        SetD3DRenderState(0);
        SetD3DDevice(0);
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782C60 XB1.2.1 0x825EC740 PC1.2 0x008B43A0 PC1.1 0x006E7CC0 PC1.0 0x006E7E20 XB1.0 ?.
NiD3DShaderProgram::NiD3DShaderProgram(NiD3DRenderer* pkRenderer) :
    m_pszName(0), 
    m_pszShaderProgramName(0), 
    m_uiCodeSize(0), 
    m_pvCode(0), 
    m_pkCreator(NULL),
    m_pkD3DDevice(0), 
    m_pkD3DRenderer(0), 
    m_pkD3DRenderState(0)
{
    SetD3DRenderer(pkRenderer);
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00782CB0 XB1.2.1 0x825EC7D8 PC1.2 0x008B43F0 PC1.1 0x006E7D10 PC1.0 0x006E7E70 XB1.0 ?.
__declspec(nothrow) NiD3DShaderProgram::~NiD3DShaderProgram()
{
    NiFree(m_pszName);
    NiFree(m_pszShaderProgramName);
    NiFree(m_pvCode);

    SetD3DRenderer(0);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
const char* NiD3DShaderProgram::GetName() const { return m_pszName; }

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00780BB0 XB1.2.1 0x825DC868 PC1.2 0x00810230 PC1.1 0x006E5A40 PC1.0 0x006E5BD0 XB1.0 ?.
void NiD3DShaderProgram::SetName(const char* pszName)
{
    if (pszName && strcmp(pszName, ""))
    {
        unsigned int uiNewLen = strlen(pszName) + 1;
        if (m_pszName)
        {
            if (strlen(m_pszName) < uiNewLen)
            {
                NiFree(m_pszName);
                m_pszName = 0;
            }
        }

        if (!m_pszName)
            m_pszName = NiAlloc(char, uiNewLen);
        
        assert(m_pszName);
        NiStrcpy(m_pszName, uiNewLen, pszName);
    }
    else
    {
        NiFree(m_pszName);
        m_pszName = 0;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
const char* NiD3DShaderProgram::GetShaderProgramName() const
{
    return m_pszShaderProgramName;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00780C60 XB1.2.1 0x825DC970 PC1.2 0x008102E0 PC1.1 0x006E5AF0 PC1.0 0x006E5C80 XB1.0 ?.
void NiD3DShaderProgram::SetShaderProgramName(const char* pszName)
{
    if (pszName && strcmp(pszName, ""))
    {
        unsigned int uiNewLen = strlen(pszName) + 1;
        if (m_pszShaderProgramName)
        {
            if (strlen(m_pszShaderProgramName) < uiNewLen)
            {
                NiFree(m_pszShaderProgramName);
                m_pszShaderProgramName = 0;
            }
        }

        if (!m_pszShaderProgramName)
            m_pszShaderProgramName = NiAlloc(char,uiNewLen);
        
        assert(m_pszShaderProgramName);
        NiStrcpy(m_pszShaderProgramName, uiNewLen, pszName);
    }
    else
    {
        // This is likely a very bad thing...
        NiFree(m_pszShaderProgramName);
        m_pszShaderProgramName = 0;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780D10 XB1.2.1 ? PC1.2 0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
UInt32 NiD3DShaderProgram::GetCodeSize() const { return m_uiCodeSize; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0095F870 XB1.2.1 ? PC1.2 F0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
void* NiD3DShaderProgram::GetCode() const { return m_pvCode; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780D20 XB1.2.1 ? PC1.2 0x008103A0 PC1.1 0x006E5BA0 PC1.0 0x006E5D30 XB1.0 ?.
void NiD3DShaderProgram::SetCode(UInt32 uiSize, void* pvCode)
{
    m_uiCodeSize = uiSize;
    m_pvCode = pvCode;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
NiD3DShaderProgramCreator* NiD3DShaderProgram::GetCreator() const
{
    return m_pkCreator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00629260 XB1.2.1 ? PC1.2 F0x004B20D0 PC1.1 F0x006E5BC0 PC1.0 F0x0061BB30 XB1.0 ?.
void NiD3DShaderProgram::SetCreator(NiD3DShaderProgramCreator* pkCreator)
{
    m_pkCreator = pkCreator;
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiD3DShaderProgram::SetVertexShaderConstant(NiD3DShaderConstantMapEntry*, const void*, UInt32)
{ return false; }
// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00415FF0 XB1.2.1 ? PC1.2 F0x00415FC0 PC1.1 F0x006E7C50 PC1.0 F0x006E7DB0 XB1.0 ?.
bool NiD3DShaderProgram::SetVertexShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*,
    UInt32, UInt32, UInt16*) { return false; }
// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiD3DShaderProgram::SetPixelShaderConstant(NiD3DShaderConstantMapEntry*, const void*, UInt32)
{ return false; }
// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00415FF0 XB1.2.1 ? PC1.2 F0x00415FC0 PC1.1 F0x006E7C50 PC1.0 F0x006E7DB0 XB1.0 ?.
bool NiD3DShaderProgram::SetPixelShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*,
    UInt32, UInt32, UInt16*) { return false; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780D60 XB1.2.1 ? PC1.2 0x008103E0 PC1.1 0x006E5BF0 PC1.0 0x006E5D70 XB1.0 ?.
NiD3DPixelShaderHandle NiD3DPixelShader::GetShaderHandle() const { return m_hShader; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780D70 XB1.2.1 ? PC1.2 0x008103F0 PC1.1 F0x006E5C00 PC1.0 F0x0061BB80 XB1.0 ?.
void NiD3DPixelShader::SetShaderHandle(NiD3DPixelShaderHandle hShader)
{
    m_hShader = hShader;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782DC0 XB1.2.1 0x825EC8D0 PC1.2 0x008B4500 PC1.1 0x006E7A00 PC1.0 0x006E7B60 XB1.0 ?.
void NiD3DPixelShader::DestroyRendererData()
{
    if (m_hShader)
        m_pkD3DRenderer->PurgePixelShader(this);
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782DD0 XB1.2.1 0x825EC8F0 PC1.2 0x008B4510 PC1.1 0x006E7A20 PC1.0 0x006E7B80 XB1.0 ?.
void NiD3DPixelShader::RecreateRendererData()
{
    NiD3DShaderProgramFactory::RecreatePixelShader(this);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782E40 XB1.2.1 0x825EC8F8 PC1.2 0x008B4520 PC1.1 0x006E7A90 PC1.0 0x006E7BF0 XB1.0 ?.
__declspec(nothrow) NiD3DPixelShader::~NiD3DPixelShader()
{
    NiD3DShaderProgramFactory::ReleasePixelShader(this);
    DestroyRendererData();
    m_hShader = 0;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780E50 XB1.2.1 0x825DCC08 PC1.2 0x00810450 PC1.1 0x0061B8C0 PC1.0 0x0061BB40 XB1.0 ?.
UInt32 NiD3DVertexShader::GetUsage() const { return m_uiUsage; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780DD0 XB1.2.1 ? PC1.2 0x00810460 PC1.1 0x006E5C60 PC1.0 0x006E5DD0 XB1.0 ?.
void NiD3DVertexShader::SetUsage(UInt32 uiUsage)
{
    m_uiUsage = uiUsage;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780DE0 XB1.2.1 0x827B93B0 PC1.2 0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
NiD3DVertexShaderHandle NiD3DVertexShader::GetShaderHandle() const { return m_hShader; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780DF0 XB1.2.1 0x825DCB98 PC1.2 0x006290B0 PC1.1 0x006E5C70 PC1.0 0x0061BBD0 XB1.0 ?.
void NiD3DVertexShader::SetShaderHandle(NiD3DVertexShaderHandle hShader)
{
    m_hShader = hShader;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x004EF1E0 XB1.2.1 ? PC1.2 F0x00643390 PC1.1 F0x00630A90 PC1.0 F0x00630CB0 XB1.0 ?.
NiD3DVertexDeclaration NiD3DVertexShader::GetVertexDeclaration() const
{ return m_hDecl; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780E00 XB1.2.1 ? PC1.2 0x00810470 PC1.1 0x006E5C80 PC1.0 0x006E5DE0 XB1.0 ?.
void NiD3DVertexShader::SetVertexDeclaration(NiD3DVertexDeclaration hDecl)
{
    m_hDecl = hDecl;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780E10 XB1.2.1 ? PC1.2 0x00810480 PC1.1 0x006E5C90 PC1.0 0x006E5DF0 XB1.0 ?.
bool NiD3DVertexShader::GetSoftwareVertexProcessing() const
{ return m_bSoftwareVP; }
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780E20 XB1.2.1 ? PC1.2 0x00810490 PC1.1 0x006E5CA0 PC1.0 0x006E5E00 XB1.0 ?.
void NiD3DVertexShader::SetSoftwareVertexProcessing(bool bSoftwareVP)
{
    m_bSoftwareVP = bSoftwareVP;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00783070 XB1.2.1 0x825ECC30 PC1.2 0x008B4750 PC1.1 0x006E7E20 PC1.0 0x006E7F80 XB1.0 ?.
void NiD3DVertexShader::DestroyRendererData()
{
    if (m_hShader)
        m_pkD3DRenderer->PurgeVertexShader(this);
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00783080 XB1.2.1 0x825ECC50 PC1.2 0x008B4760 PC1.1 0x006E7E40 PC1.0 0x006E7FA0 XB1.0 ?.
void NiD3DVertexShader::RecreateRendererData()
{
    NiD3DShaderProgramFactory::RecreateVertexShader(this);
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00783090 XB1.2.1 0x825ECC58 PC1.2 0x008B4770 PC1.1 0x006E7E50 PC1.0 0x006E7FB0 XB1.0 ?.
__declspec(nothrow) NiD3DVertexShader::~NiD3DVertexShader()
{
    NiD3DShaderProgramFactory::ReleaseVertexShader(this);
    DestroyRendererData();
}

// FUNCTION PC1.2.1 0x00782D10 XB1.2.1 0x825EC880 PC1.2 0x008B4450 PC1.1 0x006E7D70 PC1.0 0x006E7ED0 XB1.0 ?.
