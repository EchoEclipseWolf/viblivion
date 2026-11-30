// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.h).
#ifndef GAMEBRYO_NIRANGELODDATA_H
#define GAMEBRYO_NIRANGELODDATA_H

#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiRangeLODData. Name src: EXE
class NiRangeLODData : public NiLODData
{
public:
    // Type location src: inferred.
    // CLASS Range. Name src: Gamebryo 1.2.2.6
    class Range
    {
    public:
        float m_fNear;  // Name src: Gamebryo 1.2.2.6
        float m_fFar;  // Name src: Gamebryo 1.2.2.6
        float m_fWorldNear;  // Name src: Gamebryo 1.2.2.6
        float m_fWorldFar;  // Name src: Gamebryo 1.2.2.6
    };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007249A0 XB1.2.1 ? PC1.2 0x008F02F0 PC1.1 0x0070C540 PC1.0 0x0070C720 XB1.0 ?.
    NiRangeLODData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007249E0 XB1.2.1 0x82619768 PC1.2 0x008F0330 PC1.1 0x0070C580 PC1.0 0x0070C760 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x00724F40 XB1.2.1 0x826197E8 PC1.2 0x008F0890 PC1.1 0x0070CA90 PC1.0 0x0070CC70 XB1.0 ?.
    virtual ~NiRangeLODData();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725050 XB1.2.1 0x82619D98 PC1.2 0x008F09A0 PC1.1 0x0070CB70 PC1.0 0x0070CD50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725100 XB1.2.1 0x82619EC0 PC1.2 0x008F0A50 PC1.1 0x0070CC10 PC1.0 0x0070CDF0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007251C0 XB1.2.1 0x82619DE8 PC1.2 0x008F0B10 PC1.1 0x0070CCC0 PC1.0 0x0070CEA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724ED0 XB1.2.1 0x826196F8 PC1.2 0x008F0820 PC1.1 0x0070CA20 PC1.0 0x0070CC00 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00725270 XB1.2.1 0x82619FA0 PC1.2 0x008F0BC0 PC1.1 0x0070CD60 PC1.0 0x0070CF40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // NiLODData virtual overrides:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724B30 XB1.2.1 0x82619D00 PC1.2 0x008F0480 PC1.1 0x0070C6F0 PC1.0 0x0070C8D0 XB1.0 ?.
    virtual int GetLODLevel(const NiCamera* pkCamera, NiLODNode* pkLOD) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007249F0 XB1.2.1 0x82619850 PC1.2 0x008F0340 PC1.1 0x0070C5B0 PC1.0 0x0070C790 XB1.0 ?.
    virtual void UpdateWorldData(NiLODNode* pkLOD);
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00724F80 XB1.2.1 0x82619C68 PC1.2 0x008F08D0 PC1.1 0x0070CAB0 PC1.0 0x0070CC90 XB1.0 ?.
    virtual NiLODData* Duplicate();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724C00 XB1.2.1 0x82619A08 PC1.2 0x008F0550 PC1.1 0x0070C7C0 PC1.0 0x0070C9A0 XB1.0 ?.
    virtual int GetLODIndex(int iLODLevel) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint3& center) { m_kCenter = center; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const { return m_kCenter; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldCenter() const { return m_kWorldCenter; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumRanges() const { return m_uiNumRanges; }
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00724AB0 XB1.2.1 0x82619960 PC1.2 0x008F0400 PC1.1 0x0070C660 PC1.0 0x0070C840 XB1.0 ?.
    void SetNumRanges(UInt32 uiNumRanges);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetRange(UInt32 uiIndex, float& fNear, float& fFar) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRange(UInt32 index, float nearRange, float farRange)
    {
        if (index >= m_uiNumRanges)
            SetNumRanges(index + 1);
        m_pkRanges[index].m_fNear = nearRange;
        m_pkRanges[index].m_fFar = farRange;
    }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00724E30 XB1.2.1 ? PC1.2 0x008F0780 PC1.1 0x0070C990 PC1.0 0x0070CB70 XB1.0 ?.
    static NiObject* CreateObject();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00724DD0 XB1.2.1 0x82619B88 PC1.2 0x008F0720 PC1.1 0x0070C930 PC1.0 0x0070CB10 XB1.0 ?.
    void CopyMembers(NiRangeLODData* dest, NiCloningProcess& cloning);

    NiPoint3 m_kCenter;       // 08. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kWorldCenter;  // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumRanges;     // 20. Name src: Gamebryo 1.2.2.6
    Range* m_pkRanges;        // 24. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetRangeSqr(unsigned int uiIndex, float& fNearSqr, float& fFarSqr) 
            const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRangeLODData::GetRangeSqr(unsigned int uiIndex, 
    float& fNearSqr, float& fFarSqr) const
{ 
    assert(uiIndex < m_uiNumRanges); 

    fNearSqr = m_pkRanges[uiIndex].m_fWorldNear * 
        m_pkRanges[uiIndex].m_fWorldNear; 

    fFarSqr = m_pkRanges[uiIndex].m_fWorldFar * 
        m_pkRanges[uiIndex].m_fWorldFar;   
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRangeLODData::GetRange(UInt32 index, float& nearRange,
    float& farRange) const
{
    nearRange = m_pkRanges[index].m_fNear;
    farRange = m_pkRanges[index].m_fFar;
}

#endif
