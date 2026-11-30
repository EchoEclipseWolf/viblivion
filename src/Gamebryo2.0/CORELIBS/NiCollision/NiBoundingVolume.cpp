// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.cpp).
#include <assert.h>
#include <fstream>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <locale>
#include <new>
#include <stdexcept>
#include <streambuf>
#include <string>

// GLOBAL PC1.2.1 0x00BA9A88 XB1.2.1 0x82AEDF24 PC1.2 0x00B3C244 PC1.1 0x00B00624 PC1.0 0x00AE696C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiBoundingVolume::CreateFunction
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::MAXTYPE_BV];

// GLOBAL PC1.2.1 0x00BA9AA0 XB1.2.1 0x82AEDF3C PC1.2 0x00B3C25C PC1.1 0x00B0063C PC1.0 0x00AE6984 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVTestIntersectFunction* NiBoundingVolume::ms_pfnTestFuncTable = 0;
// GLOBAL PC1.2.1 0x00BA9AA4 XB1.2.1 0x82AEDF40 PC1.2 0x00B3C260 PC1.1 0x00B00640 PC1.0 0x00AE6988 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVFindIntersectFunction* NiBoundingVolume::ms_pfnFindFuncTable = 0;
// GLOBAL PC1.2.1 0x00BA9AA8 XB1.2.1 0x82AEDF44 PC1.2 0x00B3C264 PC1.1 0x00B00644 PC1.0 0x00AE698C XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVTriTestIntersectFunction* NiBoundingVolume::ms_pfnTriTestFuncTable = 0;
// GLOBAL PC1.2.1 0x00BA9AAC XB1.2.1 0x82AEDF48 PC1.2 0x00B3C268 PC1.1 0x00B00648 PC1.0 0x00AE6990 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVTriFindIntersectFunction* NiBoundingVolume::ms_pfnTriFindFuncTable = 0;
// GLOBAL PC1.2.1 0x00BA9AB0 XB1.2.1 ? PC1.2 0x00B3C26C PC1.1 0x00B0064C PC1.0 0x00AE6994 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVConvertToSphereFunction NiBoundingVolume::ms_pfnConvertToSphereBV_Fast = 0;
// GLOBAL PC1.2.1 0x00BA9AB4 XB1.2.1 ? PC1.2 0x00B3C270 PC1.1 0x00B00650 PC1.0 0x00AE6998 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVConvertToSphereFunction NiBoundingVolume::ms_pfnConvertToSphereBV_Safe = 0;
// GLOBAL PC1.2.1 0x00BA9AB8 XB1.2.1 ? PC1.2 0x00B3C274 PC1.1 0x00B00654 PC1.0 0x00AE699C XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiBVConvertToBoxFunction NiBoundingVolume::ms_pfnConvertToBoxBV = 0;

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095D920 XB1.2.1 0x8288C038 PC1.2 0x006BEA60 PC1.1 0x006A5760 PC1.0 0x006A55D0 XB1.0 ?.
bool NiBoundingVolume::TestIntersect(float fTime, 
    const NiBoundingVolume& kBV0, const NiPoint3& kVel0, 
    const NiBoundingVolume& kBV1, const NiPoint3& kVel1)
{
    NiBVTestIntersectFunction pFunc; 

    pFunc = ms_pfnTestFuncTable[kBV0.Type() * MAXTYPE_BV + kBV1.Type()];
    if (pFunc)
        return pFunc(fTime, kBV0, kVel0, kBV1, kVel1);
    
    // Only the top "half" of the function table will have non-zero entries.
    // If pFunc is not found in the first search, then its recipricol better 
    // be valid, so use that entry.
    
    pFunc = ms_pfnTestFuncTable[kBV1.Type() * MAXTYPE_BV + kBV0.Type()];
    assert(pFunc);
    return pFunc(fTime, kBV1, kVel1, kBV0, kVel0);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095D9B0 XB1.2.1 0x8288C138 PC1.2 0x006BEAF0 PC1.1 0x006A57E0 PC1.0 0x006A5650 XB1.0 ?.
bool NiBoundingVolume::FindIntersect(float fTime, 
    const NiBoundingVolume& kBV0, const NiPoint3& kVel0, 
    const NiBoundingVolume& kBV1, const NiPoint3& kVel1, float& fIntrTime, 
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, 
    NiPoint3& kNormal1)
{
    NiBVFindIntersectFunction pFunc;
    pFunc = ms_pfnFindFuncTable[kBV0.Type() * MAXTYPE_BV + kBV1.Type()];
    if (pFunc)
    {
        return pFunc(fTime, kBV0, kVel0, kBV1, kVel1, fIntrTime, kIntrPt, 
             bCalcNormals, kNormal0, kNormal1);
    }

    // Only the top "half" of the function table will have non-zero entries.
    // If pFunc is not found in the first search, then its recipricol better 
    // be valid, so use that entry.

    pFunc = ms_pfnFindFuncTable[kBV1.Type() * MAXTYPE_BV + kBV0.Type()];
    assert(pFunc);
    return pFunc(fTime, kBV1, kVel1, kBV0, kVel0, fIntrTime, kIntrPt, 
         bCalcNormals, kNormal1, kNormal0);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095DA70 XB1.2.1 0x8288C290 PC1.2 0x006BEBB0 PC1.1 0x006A5890 PC1.0 0x006A5700 XB1.0 ?.
bool NiBoundingVolume::TestTriIntersect(float fTime, 
    const NiBoundingVolume& kBV0, const NiPoint3& kVel0, 
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, 
    const NiPoint3& kVel1)
{
    NiBVTriTestIntersectFunction pFunc = ms_pfnTriTestFuncTable[kBV0.Type()];
    assert(pFunc);
    return pFunc(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1);
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095DAB0 XB1.2.1 0x8288C310 PC1.2 0x006BEBF0 PC1.1 0x006A58D0 PC1.0 0x006A5740 XB1.0 ?.
bool NiBoundingVolume::FindTriIntersect(float fTime, 
    const NiBoundingVolume& kBV0, const NiPoint3& kVel0, 
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, 
    const NiPoint3& kVel1, float& fIntrTime, NiPoint3& kIntrPt, 
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiBVTriFindIntersectFunction pFunc = ms_pfnTriFindFuncTable[kBV0.Type()];
    assert(pFunc);
    return pFunc(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1, 
         fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
}
//---------------------------------------------------------------------------
// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0095DB10 XB1.2.1 0x8288C3B8 PC1.2 0x006BECA0 PC1.1 0x006A5930 PC1.0 0x006A57A0 XB1.0 ?.
NiBoundingVolume* NiBoundingVolume::CreateFromStream(NiStream& kStream)
{
    int iType;
    NiStreamLoadEnum(kStream, iType);
    if (iType >= 0 && iType < MAXTYPE_BV)
    {
        CreateFunction fnCF = ms_apfnLoaders[iType];
        return fnCF(kStream);
    }
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0068F970 XB1.2.1 ? PC1.2 0x0060CEB0 PC1.1 0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiBoundingVolume::LoadBinary(NiStream& kStream)
{
    // 'type' is loaded by CreateFromStream
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0095DB50 XB1.2.1 0x8288C450 PC1.2 0x006BECE0 PC1.1 0x006A5980 PC1.0 0x006A57F0 XB1.0 ?.
void NiBoundingVolume::SaveBinary(NiStream& kStream)
{
    // save run-time type information
    int iType = Type();
    NiStreamSaveBinary(kStream, iType);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006F7030 XB1.2.1 ? PC1.2 0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
int NiBoundingVolume::Type() const
{
    return BASE_BV;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006F7070 XB1.2.1 ? PC1.2 0x009567E0 PC1.1 0x008868F0 PC1.0 0x00818730 XB1.0 ?.
UInt32 NiBoundingVolume::WhichObjectIntersect() const
{
    return 0;
}

// FUNCTION PC1.2.1 0x0096CD80 XB1.2.1 0x828996D0 PC1.2 0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 0x006A7FA0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7060 XB1.2.1 ? PC1.2 0x00954890 PC1.1 0x0095E340 PC1.0 0x0095E1A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7040 XB1.2.1 0x825A1210 PC1.2 0x00954870 PC1.1 0x0095E380 PC1.0 0x0095E1E0 XB1.0 ?.
