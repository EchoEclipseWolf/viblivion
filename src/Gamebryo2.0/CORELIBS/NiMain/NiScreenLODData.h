// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenLODData.h).
#ifndef GAMEBRYO_NISCREENLODDATA_H
#define GAMEBRYO_NISCREENLODDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"

// Type location src: OR PDB.
// CLASS NiScreenLODData. Name src: EXE
class NiScreenLODData : public NiLODData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E880 XB1.2.1 0x8263A620 PC1.2 0x0090BE20 PC1.1 0x007E5310 PC1.0 0x007E5170 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073E690 XB1.2.1 0x8263A308 PC1.2 0x0090BC30 PC1.1 0x007E5140 PC1.0 0x007E4FA0 XB1.0 ?.
    NiDeclareRTTI;

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E630 XB1.2.1 0x8263A318 PC1.2 0x0090BBD0 PC1.1 0x007E50E0 PC1.0 0x007E4F40 XB1.0 ?.
    NiScreenLODData();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007E5150 PC1.0 0x007E4FB0 XB1.0 ?.
    virtual ~NiScreenLODData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EAC0 XB1.2.1 0x8263A880 PC1.2 0x0090C060 PC1.1 0x007E5520 PC1.0 0x007E5390 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8263A5A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiScreenLODData* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EB90 XB1.2.1 0x8263A9B0 PC1.2 0x0090C130 PC1.1 0x007E5600 PC1.0 0x007E5470 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EC30 XB1.2.1 0x8263A8D0 PC1.2 0x0090C1D0 PC1.1 0x007E56A0 PC1.0 0x007E5510 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E8F0 XB1.2.1 0x8263A668 PC1.2 0x0090BE90 PC1.1 0x007E5370 PC1.0 0x007E51E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073ECC0 XB1.2.1 0x8263AA70 PC1.2 0x0090C260 PC1.1 0x007E5730 PC1.0 0x007E55A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E720 XB1.2.1 0x8263A4C0 PC1.2 0x0090BCC0 PC1.1 0x007E5200 PC1.0 0x007E5060 XB1.0 ?.
    virtual int GetLODLevel(const NiCamera* pkCamera, NiLODNode* pkLOD) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EB60 XB1.2.1 0x8263A988 PC1.2 0x0090C100 PC1.1 0x007E55C0 PC1.0 0x007E5430 XB1.0 ?.
    virtual void UpdateWorldData(NiLODNode* pkLOD);
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0073E9A0 XB1.2.1 0x8263A730 PC1.2 0x0090BF40 PC1.1 0x007E5400 PC1.0 0x007E5270 XB1.0 ?.
    virtual NiLODData* Duplicate();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E860 XB1.2.1 ? PC1.2 0x0090BE00 PC1.1 0x007E52F0 PC1.0 0x007E5150 XB1.0 ?.
    virtual int GetLODIndex(int iLODLevel) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBound& GetBound() const { return m_kBound; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBound(const NiBound& bound) { m_kBound = bound; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumProportions() const { return m_uiNumProportions; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetProportion(UInt32 index) const { return m_pfProportions[index]; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetProportion(UInt32 uiIndex, float fProportion);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0073E6A0 XB1.2.1 0x8263A418 PC1.2 0x0090BC40 PC1.1 0x007E5170 PC1.0 0x007E4FD0 XB1.0 ?.
    void SetNumProportions(UInt32 uiNumProportions);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EA40 XB1.2.1 0x8263A7D0 PC1.2 0x0090BFE0 PC1.1 0x007E54A0 PC1.0 0x007E5310 XB1.0 ?.
    void AutoSetBound(NiLODNode* pkLOD);

protected:
    NiBound m_kBound;             // 08. Name src: Gamebryo 1.2.2.6
    NiBound m_kWorldBound;        // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumProportions;    // 28. Name src: Gamebryo 1.2.2.6
    float* m_pfProportions;       // 2C. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenLODData::SetProportion(UInt32 index, float proportion)
{
    if (index >= m_uiNumProportions)
        SetNumProportions(index + 1);
    m_pfProportions[index] = proportion;
}

#endif
