// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h).
#ifndef GAMEBRYO_NISKINDATA_H
#define GAMEBRYO_NISKINDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <stddef.h>

class NiSkinPartition;

class NiPoint3;

class NiStream;

// Type location src: OR PDB.
// CLASS NiSkinData. Name src: EXE
class NiSkinData : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072F210 XB1.2.1 0x82623258 PC1.2 0x008FAC50 PC1.1 0x0076AA80 PC1.0 0x0076AD80 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: FNV PDB.
    // CLASS BoneVertData. Name src: Gamebryo 1.2.2.6
    class BoneVertData
    {
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x0072EFA0 XB1.2.1 ? PC1.2 0x008FA9C0 PC1.1 0x0076A7B0 PC1.0 0x0076AAA0 XB1.0 ?.
        BoneVertData();
        UInt16 m_usVert;  // Name src: Gamebryo 1.2.2.6
        float m_fWeight;  // Name src: Gamebryo 1.2.2.6
    };

    // Type location src: OR PDB.
    // CLASS BoneData. Name src: Gamebryo 1.2.2.6
    class BoneData
    {
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x0072EF90 XB1.2.1 ? PC1.2 0x008FA9B0 PC1.1 0x0076A7A0 PC1.0 0x0076AA90 XB1.0 ?.
        BoneData();

        NiTransform m_kSkinToBone;       // 00. Name src: Gamebryo 1.2.2.6
        NiBound m_kBound;                // 34. Name src: Gamebryo 1.2.2.6
        BoneVertData* m_pkBoneVertData;  // 44. Name src: Gamebryo 1.2.2.6
        UInt16 m_usVerts;                // 48. Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072F170 XB1.2.1 0x82622F98 PC1.2 0x008FABB0 PC1.1 0x0076A9F0 PC1.0 0x0076ACF0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinData();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0072F8A0 XB1.2.1 0x82623978 PC1.2 0x008FB2E0 PC1.1 0x0076B080 PC1.0 0x0076B380 XB1.0 ?.
    NiSkinData(UInt32 uiBones, BoneData* pkBoneData,
        const NiTransform& kRootParentToSkin, const NiPoint3* pkVerts);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072F180 XB1.2.1 0x82622F00 PC1.2 0x008FABC0 PC1.1 0x0076AA00 PC1.0 0x0076AD00 XB1.0 ?.
    virtual ~NiSkinData();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072F420 XB1.2.1 0x82623428 PC1.2 0x008FAE60 PC1.1 0x0076AC80 PC1.0 0x0076AF80 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072F290 XB1.2.1 0x82622FA8 PC1.2 0x008FACD0 PC1.1 0x0076AB00 PC1.0 0x0076AE00 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072F750 XB1.2.1 0x826237E8 PC1.2 0x008FB190 PC1.1 0x0076AF30 PC1.0 0x0076B230 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072EFF0 XB1.2.1 0x82623018 PC1.2 0x008FAA30 PC1.1 0x0076A810 PC1.0 0x0076AB00 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetBoneCount() const { return m_uiBones; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BoneData* GetBoneData() const { return m_pkBoneData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiTransform& GetRootParentToSkin() const
    { return m_kRootParentToSkin; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinPartition* GetSkinPartition(bool bAssertOnDeprecated = true) const
    { return m_spSkinPartition; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSkinPartition(NiSkinPartition* partition, bool allow)
    {
        if (allow)
            m_spSkinPartition = partition;
    }

    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0072EFB0 XB1.2.1 0x82622E68 PC1.2 0x008FA9D0 PC1.1 0x0076A7C0 PC1.0 0x0076AAB0 XB1.0 ?.
    void FreeBoneVertData();
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072F2F0 XB1.2.1 0x826232E0 PC1.2 0x008FAD30 PC1.1 0x0076AB60 PC1.0 0x0076AE60 XB1.0 ?.
    void ComputeBoneBounds(const NiPoint3* pkVerts);

    NiPointer<NiSkinPartition> m_spSkinPartition; // 08. Name src: Gamebryo 1.2.2.6
    NiTransform m_kRootParentToSkin;              // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiBones;                             // 40. Name src: Gamebryo 1.2.2.6
    BoneData* m_pkBoneData;                       // 44. Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveUnusedVertices(const int* piOldToNew);
};

#endif
