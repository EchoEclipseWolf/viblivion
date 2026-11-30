// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h).
#ifndef GAMEBRYO_NISCMEXTRADATA_H
#define GAMEBRYO_NISCMEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: FNV PDB.
// CLASS NiSCMExtraData. Name src: EXE
class NiSCMExtraData : public NiExtraData
{
public:
    // Type location src: Gamebryo 2.3.0.1.
    enum ShaderProgramType
        {
            VERTEX = 0x00000000,
            PIXEL = 0x00000001,
            NUM_TYPES
        };
    // Type location src: inferred.
    // CLASS SCMExtraDataEntry. Name src: OR PDB
    class SCMExtraDataEntry
    {
    public:
        UInt32 m_uiIndex;  // Name src: Gamebryo 1.2.2.6
        NiExtraData* m_pkExtraData;  // Name src: Gamebryo 1.2.2.6
    };

    // Args src: FNV PDB. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A22E0 XB1.2.1 0x82629D60 PC1.2 0x009006D0 PC1.1 0x00772F50 PC1.0 0x007731F0 XB1.0 ?.
    NiSCMExtraData(const char* kName, UInt32 uiNumVertexEntries, UInt32 uiNumPixelEntries);
    inline __declspec(nothrow) virtual ~NiSCMExtraData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A23A0 XB1.2.1 ? PC1.2 0x00900790 PC1.1 0x00773000 PC1.0 0x007732A0 XB1.0 ?.
    NiDeclareRTTI;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddEntry(UInt32 constantIndex, UInt32 pass, ShaderProgramType type,
        NiExtraData* extraData, bool global = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiExtraData* GetNextEntry(UInt32 constantIndex, UInt32 pass,
        ShaderProgramType type, bool global = false);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void AddEntry20(UInt32 constantIndex, UInt32 pass,
        ShaderProgramType type, NiExtraData* extraData, bool global)
    {
        m_apkEntries[type][m_auiCurrentEntry[type]].m_uiIndex =
            ((global ? 255u : pass) << ms_uiPassShift) | constantIndex;
        m_apkEntries[type][m_auiCurrentEntry[type]].m_pkExtraData = extraData;
        m_auiCurrentEntry[type]++;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <ShaderProgramType type>
    inline NiExtraData* GetNextEntry20(UInt32 constantIndex, UInt32 pass)
    {
        UInt32 cur = m_auiCurrentEntry[type];
        SCMExtraDataEntry* e = &m_apkEntries[type][cur];
        if (e->m_uiIndex != ((pass << ms_uiPassShift) | constantIndex))
            return 0;
        NiExtraData* extraData = e->m_pkExtraData;
        m_auiCurrentEntry[type] = cur + 1;
        return extraData;
    }
    // GLOBAL PC1.2.1 0x00AB2908 XB1.2.1 0x82048628 PC1.2 0x00A9C458 PC1.1 0x00A52C90 PC1.0 0x00A42150 XB1.0 ?. Name src: inferred
    static UInt32 ms_uiPassShift;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Reset();

protected:
    UInt32 m_auiNumEntries[2];       // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiCurrentEntry[2];     // 14. Name src: Gamebryo 1.2.2.6
    SCMExtraDataEntry* m_apkEntries[2];          // 1C. Name src: Gamebryo 1.2.2.6

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsStreamable() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsCloneable() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSCMExtraData::AddEntry(UInt32 constantIndex, UInt32 pass,
    ShaderProgramType type, NiExtraData* extraData, bool global)
{
    if (type > PIXEL || m_auiCurrentEntry[type] >= m_auiNumEntries[type])
        return;
    SCMExtraDataEntry& entry = m_apkEntries[type][m_auiCurrentEntry[type]++];
    entry.m_uiIndex = constantIndex | ((global ? 255u : pass) << 16);
    entry.m_pkExtraData = extraData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiExtraData* NiSCMExtraData::GetNextEntry(UInt32 constantIndex, UInt32 pass,
    ShaderProgramType type, bool global)
{
    if (type > PIXEL || m_auiCurrentEntry[type] >= m_auiNumEntries[type])
        return 0;
    SCMExtraDataEntry& entry = m_apkEntries[type][m_auiCurrentEntry[type]];
    const UInt32 index = constantIndex | ((global ? 255u : pass) << 16);
    if (entry.m_uiIndex != index) return 0;
    ++m_auiCurrentEntry[type];
    return entry.m_pkExtraData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSCMExtraData::Reset()
{
    m_auiCurrentEntry[VERTEX] = 0;
    m_auiCurrentEntry[PIXEL] = 0;
}

#endif
