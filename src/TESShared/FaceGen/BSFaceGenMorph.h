// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenMorph.h).
#ifndef GAMEBRYO_BSFACEGENMORPH_H
#define GAMEBRYO_BSFACEGENMORPH_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

class BSFaceGenBaseMorphExtraData;

// Type location src: OR PDB.
// CLASS BSFaceGenMorph. Name src: EXE
class BSFaceGenMorph
{
public:
    // FUNCTION PC1.2.1 0x0055A000 XB1.2.1 ? PC1.2 0x0055A530 PC1.1 0x0054EA60 PC1.0 0x0054F020 XB1.0 ?.
    virtual ~BSFaceGenMorph();
    virtual void ApplyMorph(NiPoint3* destination, UInt32 count,
        BSFaceGenBaseMorphExtraData* apBaseMorph, float weight) const = 0;
    virtual void ApplyMorph(NiGeometryDataIteratorNiPoint3& destination, UInt32 count,
        BSFaceGenBaseMorphExtraData* apBaseMorph, float weight) const = 0;
};

// Type location src: OR PDB.
// CLASS BSFaceGenMorphDifferential. Name src: EXE
class BSFaceGenMorphDifferential : public BSFaceGenMorph
{
friend class BSFaceGenMorphDataHead;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A0C0 XB1.2.1 0x822B20A8 PC1.2 0x0055A5F0 PC1.1 0x0054EA70 PC1.0 0x0054F030 XB1.0 ?.
    BSFaceGenMorphDifferential(UInt32 aiVertsCount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822B2190 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~BSFaceGenMorphDifferential();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A3B0 XB1.2.1 0x822B2468 PC1.2 0x0055A8E0 PC1.1 0x0054EF50 PC1.0 0x0054F510 XB1.0 ?.
    virtual void ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount,
        BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A190 XB1.2.1 0x822B21E8 PC1.2 0x0055A6C0 PC1.1 0x0054EB60 PC1.0 0x0054F120 XB1.0 ?.
    virtual void ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount,
        BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const;

protected:
    NiPoint3* pVerts; // 04. Name src: OR PDB
    UInt32 iVertsCount;     // 08. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetVertices() { return pVerts; }
};

// Type location src: OR PDB.
// CLASS BSFaceGenMorphStatistical. Name src: EXE
class BSFaceGenMorphStatistical : public BSFaceGenMorph
{
friend class BSFaceGenMorphDataHead;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A010 XB1.2.1 ? PC1.2 0x0055A540 PC1.1 0x0054ED60 PC1.0 0x0054F320 XB1.0 ?.
    BSFaceGenMorphStatistical(UInt32 aiVertsCount, UInt32 aiFirstIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822B2630 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~BSFaceGenMorphStatistical();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A800 XB1.2.1 0x822B2808 PC1.2 0x0055AD30 PC1.1 0x0054F270 PC1.0 0x0054F830 XB1.0 ?.
    virtual void ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount,
        BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A6F0 XB1.2.1 0x822B2688 PC1.2 0x0055AC20 PC1.1 0x0054EE10 PC1.0 0x0054F3D0 XB1.0 ?.
    virtual void ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount,
        BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const;

protected:
    UInt32* pWhichMeshVerts; // 04. Name src: OR PDB
    UInt32 iVertsCount;           // 08. Name src: OR PDB
    UInt32 iFirstIndex;      // 0C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32* GetWhichMeshVerts() { return pWhichMeshVerts; }
};

#endif
