// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A480 XB1.2.1 ? PC1.2 0x00A064C0 PC1.1 0x009DF390 PC1.0 0x009CDD60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40124 XB1.2.1 ? PC1.2 0x00BA4F18 PC1.1 0x00B63B64 PC1.0 0x00B49EEC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRootRTTI(NiShader);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007385B0 XB1.2.1 0x82629558 PC1.2 0x009007E0 PC1.1 0x00772DD0 PC1.0 0x00773070 XB1.0 ?.
NiShader::NiShader() : m_pszName(0), m_uiImplementation(0) {}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738600 XB1.2.1 0x826295B8 PC1.2 0x00900830 PC1.1 0x00772E20 PC1.0 0x007730C0 XB1.0 ?.
NiShader::~NiShader()
{
    delete[] m_pszName;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00738630 XB1.2.1 0x82629628 PC1.2 0x00900860 PC1.1 0x00772E50 PC1.0 0x007730F0 XB1.0 ?.
void NiShader::SetName(const char* kName)
{
    delete [] m_pszName;
    m_pszName = 0;
    if (!kName || !strcmp(kName, ""))
        return;
    const size_t length = strlen(kName) + 1;
    m_pszName = new char[length];
    NiStrcpy(m_pszName, length, kName);
}

// FUNCTION PC1.2.1 0x007386A0 XB1.2.1 0x826296D8 PC1.2 0x009008E0 PC1.1 0x00772EB0 PC1.0 0x00773150 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
UInt32 NiShader::GetImplementation() const
{
    return m_uiImplementation;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006A2FC0 XB1.2.1 ? PC1.2 0x009008D0 PC1.1 F0x0068B350 PC1.0 F0x00668AE0 XB1.0 ?.
void NiShader::SetImplementation(UInt32 implementation)
{
    m_uiImplementation = implementation;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
const char* NiShader::GetName() const
{
    return m_pszName;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007386E0 XB1.2.1 0x82629768 PC1.2 0x00900920 PC1.1 0x00772ED0 PC1.0 0x00773170 XB1.0 ?.
void NiShader::LoadBinary(NiStream& kStream)
{
    kStream.LoadCString(m_pszName);
    NiStreamLoadBinary(kStream, m_uiImplementation);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738720 XB1.2.1 ? PC1.2 0x00900960 PC1.1 0x00772F10 PC1.0 0x007731B0 XB1.0 ?.
void NiShader::SaveBinary(NiStream& kStream)
{
    kStream.SaveCString(m_pszName);
    NiStreamSaveBinary(kStream, m_uiImplementation);
}
