// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenMorph.cpp).
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/FaceGen/BSFaceGenMorph.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"


// FUNCTION PC1.2.1 0x0055A000 XB1.2.1 ? PC1.2 0x0055A530 PC1.1 0x0054EA60 PC1.0 0x0054F020 XB1.0 ?.
BSFaceGenMorph::~BSFaceGenMorph()
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A0C0 XB1.2.1 0x822B20A8 PC1.2 0x0055A5F0 PC1.1 0x0054EA70 PC1.0 0x0054F030 XB1.0 ?.
BSFaceGenMorphDifferential::BSFaceGenMorphDifferential(UInt32 aiVertsCount)
{
    iVertsCount = aiVertsCount;
    if (aiVertsCount)
        pVerts = new NiPoint3[aiVertsCount];
    else
        this->pVerts = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x822B2190 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
BSFaceGenMorphDifferential::~BSFaceGenMorphDifferential()
{
    if (pVerts)
        delete this->pVerts;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A3B0 XB1.2.1 0x822B2468 PC1.2 0x0055A8E0 PC1.1 0x0054EF50 PC1.0 0x0054F510 XB1.0 ?.
void BSFaceGenMorphDifferential::ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator,
    UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const
{
    if (!arIterator.m_pvCurrentPosition)
        return;
    if (!aiMeshVertsCount)
        return;
    if (afModifierValue <= 0.0f || afModifierValue > 1.0f)
        return;
    if (!pVerts)
        return;
    UInt32 iverts = aiMeshVertsCount < iVertsCount ? aiMeshVertsCount : iVertsCount;
    NiGeometryDataIteratorNiPoint3 iter = arIterator;
    UInt8* pOutput = reinterpret_cast<UInt8*>(iter.m_pvCurrentPosition);
    for (UInt32 i = 0; i < iverts; ++i)
    {
        NiPoint3 val = *reinterpret_cast<NiPoint3*>(pOutput);
        val += this->pVerts[i] * afModifierValue;
        *reinterpret_cast<NiPoint3*>(pOutput) = val;
        pOutput += iter.m_iStride;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A190 XB1.2.1 0x822B21E8 PC1.2 0x0055A6C0 PC1.1 0x0054EB60 PC1.0 0x0054F120 XB1.0 ?.
void BSFaceGenMorphDifferential::ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount,
    BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const
{
    if (!apMeshVerts)
        return;
    if (!aiMeshVertsCount)
        return;
    if (afModifierValue <= 0.0f || afModifierValue > 1.0f)
        return;
    if (!pVerts)
        return;
    UInt32 iverts = aiMeshVertsCount < iVertsCount ? aiMeshVertsCount : iVertsCount;
    for (UInt32 i = 0; i < iverts; ++i)
    {
        apMeshVerts[i] += this->pVerts[i] * afModifierValue;
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A010 XB1.2.1 ? PC1.2 0x0055A540 PC1.1 0x0054ED60 PC1.0 0x0054F320 XB1.0 ?.
BSFaceGenMorphStatistical::BSFaceGenMorphStatistical(UInt32 aiVertsCount,
    UInt32 aiFirstIndex)
{
    iVertsCount = aiVertsCount;
    iFirstIndex = aiFirstIndex;
    if (aiVertsCount)
        pWhichMeshVerts = new UInt32[aiVertsCount];
    else
        this->pWhichMeshVerts = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x822B2630 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
BSFaceGenMorphStatistical::~BSFaceGenMorphStatistical()
{
    if (pWhichMeshVerts)
        delete this->pWhichMeshVerts;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A800 XB1.2.1 0x822B2808 PC1.2 0x0055AD30 PC1.1 0x0054F270 PC1.0 0x0054F830 XB1.0 ?.
void BSFaceGenMorphStatistical::ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator,
    UInt32 aiMeshVertsCount, BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const
{
    BSFaceGenBaseMorphExtraData* source = apBaseMorph;
    if (!arIterator.m_pvCurrentPosition || !aiMeshVertsCount || !source)
        return;
    if (afModifierValue <= 0.0f || afModifierValue > 1.0f)
        return;
    if (!pWhichMeshVerts)
        return;
    NiPoint3* pverts = source->GetVertices();
    if (!pverts) return;
    for (UInt32 i = 0; i < iVertsCount; ++i)
    {
        UInt32 ivert = this->pWhichMeshVerts[i];
        NiPoint3 val;
        arIterator.Get(ivert, val);
        val += (pverts[iFirstIndex + i] - pverts[ivert]) * afModifierValue;
        arIterator.Set(ivert, val);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055A6F0 XB1.2.1 0x822B2688 PC1.2 0x0055AC20 PC1.1 0x0054EE10 PC1.0 0x0054F3D0 XB1.0 ?.
void BSFaceGenMorphStatistical::ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount,
    BSFaceGenBaseMorphExtraData* apBaseMorph, float afModifierValue) const
{
    BSFaceGenBaseMorphExtraData* source = apBaseMorph;
    if (!apMeshVerts || !aiMeshVertsCount)
        return;
    if (!source)
        return;
    if (!source->GetVertices())
        return;
    if (afModifierValue <= 0.0f || afModifierValue > 1.0f)
        return;
    if (!pWhichMeshVerts)
        return;
    NiPoint3* pverts = source->GetVertices();
    for (UInt32 ivert = 0; ivert < iVertsCount; ++ivert)
    {
        apMeshVerts[pWhichMeshVerts[ivert]] +=
            (pverts[iFirstIndex + ivert] - pverts[pWhichMeshVerts[ivert]]) * afModifierValue;
    }
}

// FUNCTION PC1.2.1 0x0055A0A0 XB1.2.1 0x822B2050 PC1.2 0x0055A5D0 PC1.1 0x0054EF10 PC1.0 0x0054F4D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0055A150 XB1.2.1 0x822B2130 PC1.2 0x0055A680 PC1.1 0x0054EF30 PC1.0 0x0054F4F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0055A6B0 XB1.2.1 0x822B25D0 PC1.2 0x0055ABE0 PC1.1 0x0054F250 PC1.0 0x0054F810 XB1.0 ?.
