// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nimain/niscmextradata.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h"

// INIT PC1.2.1 0x00A16360 XB1.2.1 ? PC1.2 0x00A064A0 PC1.1 0x009DF3B0 PC1.0 0x009CDD80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BAA890 XB1.2.1 ? PC1.2 0x00BA4F10 PC1.1 0x00B63B6C PC1.0 0x00B49EF4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSCMExtraData, NiExtraData);

// Args src: FNV PDB. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A22E0 XB1.2.1 0x82629D60 PC1.2 0x009006D0 PC1.1 0x00772F50 PC1.0 0x007731F0 XB1.0 ?.
NiSCMExtraData::NiSCMExtraData(const char* kName, UInt32 uiNumVertexEntries,
    UInt32 uiNumPixelEntries)
{
    SetName(kName);
    m_auiNumEntries[VERTEX] = uiNumVertexEntries;
    m_auiCurrentEntry[VERTEX] = 0;
    if (uiNumVertexEntries)
        m_apkEntries[VERTEX] = new SCMExtraDataEntry[uiNumVertexEntries];
    else
        m_apkEntries[VERTEX] = 0;
    m_auiNumEntries[PIXEL] = uiNumPixelEntries;
    m_auiCurrentEntry[PIXEL] = 0;
    if (uiNumPixelEntries)
        m_apkEntries[PIXEL] = new SCMExtraDataEntry[uiNumPixelEntries];
    else
        m_apkEntries[PIXEL] = 0;
    
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00773010 PC1.0 0x007732B0 XB1.0 ?.
inline __declspec(nothrow) NiSCMExtraData::~NiSCMExtraData()
{
    operator delete(m_apkEntries[VERTEX]);
    operator delete(m_apkEntries[PIXEL]);
}

UInt32 NiSCMExtraData::ms_uiPassShift = 16;

// Name src: EXE.
// FUNCTION PC1.2.1 0x009A23B0 XB1.2.1 0x82629E30 PC1.2 0x009007A0 PC1.1 0x00773040 PC1.0 0x007732E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiSCMExtraData::IsStreamable() const
{
    return false;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiSCMExtraData::IsCloneable() const
{
    return false;
}
