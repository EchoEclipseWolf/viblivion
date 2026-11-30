// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenMorphData.h).

#ifndef GAMEBRYO_BSFACEGENMORPHDATA_H
#define GAMEBRYO_BSFACEGENMORPHDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/FaceGen/matrixVT.hpp"
#include "SDK/FaceGen/TriFileIO.hpp"
#include "SDK/FaceGen/vect2.hpp"
#include "SDK/FaceGen/vect3.hpp"
#include "SDK/FaceGen/vect4.hpp"
#include <string>
#include "TESShared/FaceGen/BSFaceGenMorph.h"
#include <vector>

// Type location src: FNV PDB.
// CLASS BSFaceGenMorphData. Name src: OR PDB
class BSFaceGenMorphData : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFaceGenMorphData() {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~BSFaceGenMorphData() {}
    NiDeclareRootRTTI(BSFaceGenMorphData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual class NiNode* IsNode() { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual class NiGeometry* IsGeometry() { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual class NiTriBasedGeom* IsTriBasedGeom() { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual class NiParticles* IsParticlesGeom() { return 0; }
};

// Type location src: OR PDB.
// CLASS BSFaceGenMorphDataHair. Name src: EXE
class BSFaceGenMorphDataHair : public BSFaceGenMorphData
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AF60 XB1.2.1 0x822B4BF8 PC1.2 0x0055B480 PC1.1 0x0054F880 PC1.0 0x0054FE60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AC90 XB1.2.1 0x822B48C8 PC1.2 0x0055B1C0 PC1.1 0x0054F890 PC1.0 0x0054FE70 XB1.0 ?.
    virtual void ApplyMorph(NiPoint3* apMeshVerts, UInt32 aiMeshVertsCount, float afModifierValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AF70 XB1.2.1 0x822B4910 PC1.2 0x0055B490 PC1.1 0x0054F990 PC1.0 0x0054FF70 XB1.0 ?.
    virtual void ApplyMorph(NiGeometryDataIteratorNiPoint3& arIterator, UInt32 aiMeshVertsCount,
        float afModifierValue);
    // Takes the "HairMorph" differential morph of a TRI mesh.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055C3F0 XB1.2.1 0x822B44F8 PC1.2 0x0055C910 PC1.1 0x00550C00 PC1.0 0x005511E0 XB1.0 ?.
    BSFaceGenMorphDataHair(FffTriFileDataS* apFaceGenTri);
    // FUNCTION PC1.2.1 0x0055AEF0 XB1.2.1 0x822B4840 PC1.2 0x0055B410 PC1.1 0x0054F820 PC1.0 0x0054FE00 XB1.0 ?.
    virtual ~BSFaceGenMorphDataHair();

protected:
    BSFaceGenMorphDifferential* pHairMorph; // 08, owned. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS BSFaceGenMorphDataHead. Name src: EXE
class BSFaceGenMorphDataHead : public BSFaceGenMorphData
{
public:
    enum { SET0_COUNT = 13, SET1_COUNT = 17, SET2_COUNT = 16, SET3_COUNT = 1 };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AE60 XB1.2.1 0x824DAF70 PC1.2 0x0055B380 PC1.1 0x0054F4B0 PC1.0 0x0054FA90 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AE70 XB1.2.1 0x822B4C80 PC1.2 0x0055B390 PC1.1 0x0054F4C0 PC1.0 0x0054FAA0 XB1.0 ?.
    virtual BSFaceGenMorph* GetExpressionMorph(BS_FACEGEN_EXPRESSION aeIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AE90 XB1.2.1 0x822B4C58 PC1.2 0x0055B3B0 PC1.1 0x0054F4E0 PC1.0 0x0054FAC0 XB1.0 ?.
    virtual BSFaceGenMorph* GetModifierMorph(BS_FACEGEN_MODIFIER aeIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AEB0 XB1.2.1 0x822B4C30 PC1.2 0x0055B3D0 PC1.1 0x0054F500 PC1.0 0x0054FAE0 XB1.0 ?.
    virtual BSFaceGenMorph* GetPhonemeMorph(BS_FACEGEN_PHONEME aeIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AED0 XB1.2.1 0x822B4C08 PC1.2 0x0055B3F0 PC1.1 0x0054F520 PC1.0 0x0054FB00 XB1.0 ?.
    virtual BSFaceGenMorph* GetCustomMorph(BS_FACEGEN_CUSTOM_MORPH aeIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A950 XB1.2.1 0x822B40B8 PC1.2 0x0055AE80 PC1.1 0x0054F540 PC1.0 0x0054FB20 XB1.0 ?.
    virtual void ApplyMorph(NiPoint3*, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_MORPH_TYPE, SInt32);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AAF0 XB1.2.1 0x822B42D8 PC1.2 0x0055B020 PC1.1 0x0054F6B0 PC1.0 0x0054FC90 XB1.0 ?.
    virtual void ApplyMorph(NiGeometryDataIteratorNiPoint3&, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_MORPH_TYPE, SInt32);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055A9F0 XB1.2.1 0x822B4138 PC1.2 0x0055AF20 PC1.1 0x0054F5F0 PC1.0 0x0054FBD0 XB1.0 ?.
    virtual void ApplyExpressionMorph(NiPoint3*, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_EXPRESSION);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AB90 XB1.2.1 0x822B4358 PC1.2 0x0055B0C0 PC1.1 0x0054F760 PC1.0 0x0054FD40 XB1.0 ?.
    virtual void ApplyExpressionMorph(NiGeometryDataIteratorNiPoint3&, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_EXPRESSION);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AA30 XB1.2.1 0x822B41A0 PC1.2 0x0055AF60 PC1.1 0x0054F620 PC1.0 0x0054FC00 XB1.0 ?.
    virtual void ApplyModifierMorph(NiPoint3*, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_MODIFIER);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055ABD0 XB1.2.1 0x822B43C0 PC1.2 0x0055B100 PC1.1 0x0054F790 PC1.0 0x0054FD70 XB1.0 ?.
    virtual void ApplyModifierMorph(NiGeometryDataIteratorNiPoint3&, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_MODIFIER);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AA70 XB1.2.1 0x822B4208 PC1.2 0x0055AFA0 PC1.1 0x0054F650 PC1.0 0x0054FC30 XB1.0 ?.
    virtual void ApplyPhonemeMorph(NiPoint3*, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_PHONEME);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AC10 XB1.2.1 0x822B4428 PC1.2 0x0055B140 PC1.1 0x0054F7C0 PC1.0 0x0054FDA0 XB1.0 ?.
    virtual void ApplyPhonemeMorph(NiGeometryDataIteratorNiPoint3&, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_PHONEME);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AAB0 XB1.2.1 0x822B4270 PC1.2 0x0055AFE0 PC1.1 0x0054F680 PC1.0 0x0054FC60 XB1.0 ?.
    virtual void ApplyCustomMorph(NiPoint3*, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_CUSTOM_MORPH);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AC50 XB1.2.1 0x822B4490 PC1.2 0x0055B180 PC1.1 0x0054F7F0 PC1.0 0x0054FDD0 XB1.0 ?.
    virtual void ApplyCustomMorph(NiGeometryDataIteratorNiPoint3&, UInt32, BSFaceGenBaseMorphExtraData*, float, BS_FACEGEN_CUSTOM_MORPH);
    // Sorts the differential and statistical morphs of a TRI mesh into the expression, modifier, phoneme
    // and custom sets by name.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055B000 XB1.2.1 0x822B29D8 PC1.2 0x0055B520 PC1.1 0x0054FB80 PC1.0 0x00550160 XB1.0 ?.
    BSFaceGenMorphDataHead(FffTriFileDataS* apFaceGenTri);
    // FUNCTION PC1.2.1 0x0055AD30 XB1.2.1 0x822B3EF0 PC1.2 0x0055B250 PC1.1 0x0054F3B0 PC1.0 0x0054F990 XB1.0 ?.
    virtual ~BSFaceGenMorphDataHead();

protected:
    BSFaceGenMorph** ppExpressionMorphs; // 08. Name src: OR PDB
    BSFaceGenMorph** ppModifierMorphs; // 0C. Name src: OR PDB
    BSFaceGenMorph** ppPhonemeMorphs; // 10. Name src: OR PDB
    BSFaceGenMorph** ppCustomMorphs; // 14. Name src: OR PDB
};

#endif

#ifndef GAMEBRYO_BSFACEGENBASEMORPHEXTRADATA_H
#define GAMEBRYO_BSFACEGENBASEMORPHEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class BSFaceGenBaseMorphExtraData;

// Type location src: OR PDB.
// CLASS BSFaceGenBaseMorphExtraData. Name src: EXE
class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0055AD00 XB1.2.1 0x822B4CD8 PC1.2 0x0055B210 PC1.1 0x0054F900 PC1.0 0x0054FEE0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055C6E0 XB1.2.1 0x822B4960 PC1.2 0x0055CC00 PC1.1 0x0054F9E0 PC1.0 0x0054FFC0 XB1.0 ?.
    BSFaceGenBaseMorphExtraData(class NiGeometry* apMesh, NiPoint3* apAdditionalVertices, UInt32 aiAdditionalVerticesCount);
    virtual ~BSFaceGenBaseMorphExtraData();
    // Returns pVerts. Shares its code with other trivial getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual NiPoint3* GetVertices() { return pVerts; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0055AD10 XB1.2.1 0x822B4CB8 PC1.2 0x0055B230 PC1.1 0x0054F910 PC1.0 0x0054FEF0 XB1.0 ?.
    virtual UInt32 GetVertexCount(bool abMeshOnly);

protected:
    NiPoint3* pVerts;            // 0C. Name src: OR PDB
    UInt32 iVertsCount;         // 10. Name src: OR PDB
    UInt32 iVertsModelCount;              // 14. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AE70 XB1.2.1 0x822B4C80 PC1.2 0x0055B390 PC1.1 0x0054F4C0 PC1.0 0x0054FAA0 XB1.0 ?.
inline BSFaceGenMorph* BSFaceGenMorphDataHead::GetExpressionMorph(BS_FACEGEN_EXPRESSION aeIndex) { return ppExpressionMorphs && aeIndex > -1 && aeIndex < BS_FG_EXPRESSION_COUNT ? ppExpressionMorphs[aeIndex] : 0; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AE90 XB1.2.1 0x822B4C58 PC1.2 0x0055B3B0 PC1.1 0x0054F4E0 PC1.0 0x0054FAC0 XB1.0 ?.
inline BSFaceGenMorph* BSFaceGenMorphDataHead::GetModifierMorph(BS_FACEGEN_MODIFIER aeIndex) { return ppModifierMorphs && aeIndex > -1 && aeIndex < BS_FG_MODIFIER_COUNT ? ppModifierMorphs[aeIndex] : 0; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AEB0 XB1.2.1 0x822B4C30 PC1.2 0x0055B3D0 PC1.1 0x0054F500 PC1.0 0x0054FAE0 XB1.0 ?.
inline BSFaceGenMorph* BSFaceGenMorphDataHead::GetPhonemeMorph(BS_FACEGEN_PHONEME aeIndex) { return ppPhonemeMorphs && aeIndex > -1 && aeIndex < BS_FG_PHONEME_COUNT ? ppPhonemeMorphs[aeIndex] : 0; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AED0 XB1.2.1 0x822B4C08 PC1.2 0x0055B3F0 PC1.1 0x0054F520 PC1.0 0x0054FB00 XB1.0 ?.
inline BSFaceGenMorph* BSFaceGenMorphDataHead::GetCustomMorph(BS_FACEGEN_CUSTOM_MORPH aeIndex) { return ppCustomMorphs && aeIndex > -1 && aeIndex < BS_FG_CUSTOM_MORPH_COUNT ? ppCustomMorphs[aeIndex] : 0; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055AD10 XB1.2.1 0x822B4CB8 PC1.2 0x0055B230 PC1.1 0x0054F910 PC1.0 0x0054FEF0 XB1.0 ?.
inline UInt32 BSFaceGenBaseMorphExtraData::GetVertexCount(bool abMeshOnly)
{
    return abMeshOnly ? iVertsModelCount : iVertsCount;
}

#endif
