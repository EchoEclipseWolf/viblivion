// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiUnionBV.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiUnionBV.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095F810 XB1.2.1 0x8288C628 PC1.2 0x006C0A10 PC1.1 - PC1.0 - XB1.0 ?.
NiUnionBV::NiUnionBV() throw() : m_kBoundingVolume(2, 1)
{
    m_uiWhichObjectIntersect = 0;
}

// Args src: FNV PDB. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0095F880 XB1.2.1 0x8288C6A8 PC1.2 0x006C0A70 PC1.1 0x006A7400 PC1.0 0x006A7270 XB1.0 ?.
inline NiUnionBV::NiUnionBV(const NiUnionBV& kABV)
{
    NiBoundingVolume* pkChildABV;

    m_kBoundingVolume.SetSize(kABV.m_kBoundingVolume.GetSize());

    // Oblivion bounds the loop by the destination array, not kABV.
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        pkChildABV = kABV.m_kBoundingVolume.GetAt(i);
        if (pkChildABV)
        {
            pkChildABV = pkChildABV->Clone();
            m_kBoundingVolume.SetAt(i, pkChildABV);
        }
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FEB0 XB1.2.1 ? PC1.2 0x006C1140 PC1.1 - PC1.0 - XB1.0 ?.
NiUnionBV::~NiUnionBV() throw()
{
    RemoveAllBoundingVolumes();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FEE0 XB1.2.1 ? PC1.2 0x006C1170 PC1.1 - PC1.0 - XB1.0 ?.
void NiUnionBV::AddBoundingVolume(NiBoundingVolume* pkABV)
{
    // bounding volume must exist
    if (!pkABV)
        return;

    // prevent adding the same bounding volume more than once Oblivion bounds the
    // loop by the destination array, not kABV.
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        if (pkABV == m_kBoundingVolume.GetAt(i))
            return;
    }

    // Avoid increase in array size of a lot of add/removes occur.  An
    // invariant is that the array remains compact.
    m_kBoundingVolume.AddFirstEmpty(pkABV);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095F900 XB1.2.1 0x8288C7C0 PC1.2 0x006C0AF0 PC1.1 0x006A74B0 PC1.0 0x006A7320 XB1.0 ?.
void NiUnionBV::RemoveAllBoundingVolumes()
{
    // Oblivion bounds the loop by the destination array, not kABV.
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
        delete m_kBoundingVolume.GetAt(i);

    m_kBoundingVolume.RemoveAll();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095F960 XB1.2.1 0x8288C868 PC1.2 0x006C0B50 PC1.1 0x006A7500 PC1.0 0x006A7370 XB1.0 ?.
NiBoundingVolume* NiUnionBV::Create() const
{ 
    NiUnionBV* pUnion = new NiUnionBV;
    pUnion->m_kBoundingVolume.SetSize(m_kBoundingVolume.GetSize());

    // Oblivion bounds the loop by the destination array, not kABV.
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pBvSrc = m_kBoundingVolume.GetAt(i);
        NiBoundingVolume* pBvDst = pBvSrc->Create();
        pUnion->m_kBoundingVolume.SetAt(i, pBvDst);
    }

    return pUnion; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FA10 XB1.2.1 0x8288C968 PC1.2 0x006C0C00 PC1.1 0x006A75D0 PC1.0 0x006A7440 XB1.0 ?.
void NiUnionBV::Copy(const NiBoundingVolume& kABV)
{
    if (kABV.Type() != UNION_BV)
    {
        // copy of non-union BV to union BV is not supported
        assert(false);
        return;
    }

    NiUnionBV& kUnionABV = (NiUnionBV&) kABV;

    RemoveAllBoundingVolumes();
    m_kBoundingVolume.SetSize(kUnionABV.m_kBoundingVolume.GetSize());

    for (unsigned int i = 0; i < kUnionABV.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pBvSrc = kUnionABV.m_kBoundingVolume.GetAt(i);
        NiBoundingVolume* pBvDst = pBvSrc->Create();
        pBvDst->Copy(*pBvSrc);
        m_kBoundingVolume.SetAt(i, pBvDst);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0095FA90 XB1.2.1 0x8288CA50 PC1.2 0x006C0C80 PC1.1 0x006A7660 PC1.0 0x006A74D0 XB1.0 ?.
bool NiUnionBV::operator==(const NiBoundingVolume& volume) const
{
    if (volume.Type() != UNION_BV)
        return false;
    const NiUnionBV& source = static_cast<const NiUnionBV&>(volume);
    if (m_kBoundingVolume.GetSize() != source.m_kBoundingVolume.GetSize())
        return false;
    for (UInt32 i = 0; i < m_kBoundingVolume.GetSize(); ++i)
        if (m_kBoundingVolume.GetAt(i)->operator!=(*source.m_kBoundingVolume.GetAt(i)))
            return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00961660 XB1.2.1 ? PC1.2 F0x006C09C0 PC1.1 F0x006B3180 PC1.0 F0x006A7C80 XB1.0 ?.
bool NiUnionBV::operator!=(const NiBoundingVolume& volume) const
{
    return !(*this == volume);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FB00 XB1.2.1 0x8288CAF8 PC1.2 0x006C0CF0 PC1.1 0x006A76C0 PC1.0 0x006A7530 XB1.0 ?.
void NiUnionBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld)
{
    // The only caller of NiUnionBV is the internal collision system.  These
    // conditions are satisfied in every place UpdateWorldData is called.
    assert(kModelABV.Type() == UNION_BV);
    NiUnionBV& kUnionABV = *(NiUnionBV*)(&kModelABV);
    assert(m_kBoundingVolume.GetSize() 
        == kUnionABV.m_kBoundingVolume.GetSize());

    // Oblivion bounds the loop by the destination array, not kABV.
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        m_kBoundingVolume.GetAt(i)->UpdateWorldData(
            *kUnionABV.m_kBoundingVolume.GetAt(i), kWorld);
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FB40 XB1.2.1 0x8288CB68 PC1.2 0x006C0D30 PC1.1 0x006A7700 PC1.0 0x006A7570 XB1.0 ?.
bool NiUnionBV::UnionOtherTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::TestIntersect(fTime, *pkABV, kV0, kABV1, kV1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i; 
            return true;
        }
    }

    return false;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FBA0 XB1.2.1 0x8288CC00 PC1.2 0x006C0D90 PC1.1 0x006A7760 PC1.0 0x006A75D0 XB1.0 ?.
bool NiUnionBV::UnionUnionTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1)
{
    assert(kABV0.Type() == UNION_BV && kABV1.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;
    NiUnionBV& kUnionABV1 = (NiUnionBV&) kABV1;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); 
        i++)
    {
        NiBoundingVolume* pkABV0 = kUnionABV0.m_kBoundingVolume.GetAt(i);
        for (unsigned int j = 0; j < kUnionABV1.m_kBoundingVolume.GetSize(); 
            j++)
        {
            NiBoundingVolume* pkABV1 = kUnionABV1.m_kBoundingVolume.GetAt(j);
            if (NiBoundingVolume::TestIntersect(fTime, *pkABV0, kV0, *pkABV1,
                kV1))
            {
                kUnionABV0.m_uiWhichObjectIntersect = i;
                kUnionABV1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }

    return false;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FC20 XB1.2.1 0x8288CCD0 PC1.2 0x006C0E10 PC1.1 0x006A77F0 PC1.0 0x006A7660 XB1.0 ?.
bool NiUnionBV::UnionTriTestIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiPoint3& kVert0, const NiPoint3& kVert1,  const NiPoint3& kVert2, 
    const NiPoint3& kV1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::TestTriIntersect(fTime, *pkABV, kV0, kVert0, 
            kVert1, kVert2, kV1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i;
            return true;
        }
    }

    return false;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FC90 XB1.2.1 0x8288CD78 PC1.2 0x006C0E80 PC1.1 0x006A7860 PC1.0 0x006A76D0 XB1.0 ?.
bool NiUnionBV::UnionOtherFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, 
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, 
    NiPoint3& kNormal1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::FindIntersect(fTime, *pkABV, kV0, kABV1, kV1, 
            fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i;
            return true;
        }
    }

    return false;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FD10 XB1.2.1 0x8288CE38 PC1.2 0x006C0F00 PC1.1 0x006A78E0 PC1.0 0x006A7750 XB1.0 ?.
bool NiUnionBV::UnionUnionFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, 
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, 
    NiPoint3& kNormal1)
{
    assert(kABV0.Type() == UNION_BV && kABV1.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;
    NiUnionBV& kUnionABV1 = (NiUnionBV&) kABV1;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV0 = kUnionABV0.m_kBoundingVolume.GetAt(i);
        for (unsigned int j = 0; j < kUnionABV1.m_kBoundingVolume.GetSize(); 
            j++)
        {
            NiBoundingVolume* pkABV1 = kUnionABV1.m_kBoundingVolume.GetAt(j);
            if (NiBoundingVolume::FindIntersect(fTime, *pkABV0, kV0, *pkABV1,
                kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1))
            {
                kUnionABV0.m_uiWhichObjectIntersect = i;
                kUnionABV1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }

    return false;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FDC0 XB1.2.1 0x8288CF30 PC1.2 0x006C0FB0 PC1.1 0x006A7990 PC1.0 0x006A7800 XB1.0 ?.
bool NiUnionBV::UnionTriFindIntersect(float fTime, 
    const NiBoundingVolume& kABV0, const NiPoint3& kV0, 
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, 
    const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt, 
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    assert(kABV0.Type() == UNION_BV);
    NiUnionBV& kUnionABV0 = (NiUnionBV&) kABV0;

    // returns on first found intersection
    for (unsigned int i = 0; i < kUnionABV0.m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = kUnionABV0.m_kBoundingVolume.GetAt(i);
        if (NiBoundingVolume::FindTriIntersect(fTime, *pkABV, kV0, kVert0, 
            kVert1, kVert2, kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, 
            kNormal1))
        {
            kUnionABV0.m_uiWhichObjectIntersect = i; 
            return true;
        }
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FE70 XB1.2.1 0x8288D058 PC1.2 0x006C1060 PC1.1 0x006A7A30 PC1.0 0x006A78A0 XB1.0 ?.
NiBoundingVolume* NiUnionBV::CreateFromStream(NiStream& stream)
{
    NiUnionBV* pkABV = new NiUnionBV;
    pkABV->LoadBinary(stream);
    return pkABV;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0095FF20 XB1.2.1 0x8288D1E8 PC1.2 0x006C11B0 PC1.1 0x006A7AD0 PC1.0 0x006A7940 XB1.0 ?.
void NiUnionBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    UInt32 uiSize;
    NiStreamLoadBinary(stream, uiSize);
    for (UInt32 i = 0; i < uiSize; ++i)
        AddBoundingVolume(NiBoundingVolume::CreateFromStream(stream));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0095FF70 XB1.2.1 0x8288D0C8 PC1.2 0x006C1200 PC1.1 0x006A7B60 PC1.0 0x006A79D0 XB1.0 ?.
void NiUnionBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    UInt32 size = m_kBoundingVolume.GetSize();
    NiStreamSaveBinary(stream, size);
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        NiBoundingVolume* pkABV = m_kBoundingVolume.GetAt(i);
        if (pkABV)
            pkABV->SaveBinary(stream);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0095FFF0 XB1.2.1 0x8288D2A0 PC1.2 0x006C1280 PC1.1 0x006A7C10 PC1.0 0x006A7A80 XB1.0 ?.
void NiUnionBV::AddViewerStrings(const char* pcPrefix, NiViewerStringsArray* pkStrings) const
{
    unsigned int uiLen = strlen(pcPrefix) + 12;
    char* pString = NiAlloc(char, uiLen);

    NiSprintf(pString, uiLen, "%s = UNION_BV", pcPrefix);
    pkStrings->Add(pString);

    for (unsigned int i = 0; i < GetSize(); i++)
    {
        char* pChildPrefix = NiAlloc(char, 13);
        NiSprintf(pChildPrefix, 13, "   child %i", i);
        const NiBoundingVolume* pkABV = GetBoundingVolume(i);
        pkABV->AddViewerStrings(pChildPrefix, pkStrings);
    }

    return;
}


// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095FE50 XB1.2.1 0x8288D000 PC1.2 0x006C1040 PC1.1 0x006A7A10 PC1.0 0x006A7880 XB1.0 ?.
NiBoundingVolume* NiUnionBV::Clone() const
{
    NiUnionBV* pClone = new NiUnionBV(*this);
    assert(pClone);
    return (NiBoundingVolume*) pClone;
}

// FUNCTION PC1.2.1 0x0095FFD0 XB1.2.1 0x8288D168 PC1.2 0x006C1260 PC1.1 0x006A7BD0 PC1.0 0x006A7A40 XB1.0 ?.
