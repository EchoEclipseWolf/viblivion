// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenModel.h).
#ifndef GAMEBRYO_BSFACEGENMODEL_H
#define GAMEBRYO_BSFACEGENMODEL_H

#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <string.h>
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "Types.h"

template <class T> class FR2MatrixVTC;
typedef FR2MatrixVTC<float> FaceGenData[2][2];
class NiGeometry;
class NiSkinInstance;
class BSFaceGenMorphData;

// FaceGen model cache lock, recursive ownership recorded by thread and count.
// Lock object; constructed and destroyed with the module.

// Type location src: OR PDB.
// CLASS BSFaceGenModel. Name src: EXE
class BSFaceGenModel : public NiRefObject
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum BSFGM_SYMM_TYPE
    {
        BST_SYMMETRIC = 0,
        BST_ASYMMETRIC = 1,
        BST_COUNT = 2,
    };
    struct EGMData;
    struct EGTData;
    struct BSFaceGenModelMeshData;
    struct BSFaceGenModelTextureData;
    class Protector;

    // FUNCTION PC1.2.1 0x005564A0 XB1.2.1 ? PC1.2 0x00556960 PC1.1 0x0054B0C0 PC1.0 0x0054B6D0 XB1.0 ?.
    BSFaceGenModel();
    // Morphs the geometry of a face part to face data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00558840 XB1.2.1 0x822AC9C8 PC1.2 0x00558D70 PC1.1 0x0054CB70 PC1.0 0x0054D130 XB1.0 ?.
    bool ApplyCoordinateToExistingMesh(const FaceGenData* apCoord, NiTriBasedGeom* apMesh, float afMult, NiPoint3* apBaseVerts);
    // Clones the mesh of the model.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00556A70 XB1.2.1 0x822ADC80 PC1.2 0x00556F00 PC1.1 0x0054B270 PC1.0 0x0054B840 XB1.0 ?.
    bool CreateNewMesh(NiPointer<NiTriBasedGeom>& aspReturnMesh);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00559870 XB1.2.1 0x822AC938 PC1.2 0x00559DA0 PC1.1 0x0054DDF0 PC1.0 0x0054E3B0 XB1.0 ?.
    bool ApplyCoordinateToNewMesh(const FaceGenData* apCoord, NiPointer<NiTriBasedGeom>& aspReturnMesh);
    // Loads the mesh and the morph data of the model. Names unknown.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00559330 XB1.2.1 0x822AC190 PC1.2 0x00559860 PC1.1 0x0054E4C0 PC1.0 0x0054EA80 XB1.0 ?.
    bool LoadModelMesh(const char* apEGMFilename, const char* apNIFFilename, const char* apTRIFilename, bool abIsHair);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00556A00 XB1.2.1 ? PC1.2 0x00556E90 PC1.1 0x0054B740 PC1.0 0x0054BD10 XB1.0 ?.
    bool LoadModelTexture(const char* apEGT);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00559B50 XB1.2.1 0x822AC0E0 PC1.2 0x0055A080 PC1.1 0x0054EA10 PC1.0 0x0054EFD0 XB1.0 ?.
    bool LoadModel(const char* apEGMFilename, const char* apNIFFilename, const char* apTRIFilename, const char* apEGTFilename, bool abIsHair);
    // FUNCTION PC1.2.1 0x00559F50 XB1.2.1 0x822ABF68 PC1.2 0x0055A480 PC1.1 0x0054E440 PC1.0 0x0054EA00 XB1.0 ?.
    virtual ~BSFaceGenModel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00559190 XB1.2.1 0x822ADE28 PC1.2 0x005596C0 PC1.1 0x0054D9C0 PC1.0 0x0054DF80 XB1.0 ?.
    bool LoadEGMData();
    // The morph data object of the model.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00550480 XB1.2.1 ? PC1.2 0x00550710 PC1.1 0x00542E70 PC1.0 0x005434F0 XB1.0 ?.
    BSFaceGenMorphData* GetMorph() const;
    // Applies the EGT texture morphs to face coordinates.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00557E60 XB1.2.1 0x822AD3D0 PC1.2 0x00558390 PC1.1 0x0054DE60 PC1.0 0x0054E420 XB1.0 ?.
    bool ApplyCoordinateTexturingToMesh(const FaceGenData* apCoord, NiPointer<class NiTexture>& aspReturnBaseMod, UInt32 aiForceBasisSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00558520 XB1.2.1 0x822AE0F8 PC1.2 0x00558A50 PC1.1 0x0054E3F0 PC1.0 0x0054E9B0 XB1.0 ?.
    bool LoadEGTData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00559BA0 XB1.2.1 0x822ADF00 PC1.2 0x0055A0D0 PC1.1 0x0054DA60 PC1.0 0x0054E020 XB1.0 ?.
    void UnloadEGMData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00559C40 XB1.2.1 0x822AE1A0 PC1.2 0x0055A170 PC1.1 0x0054DA90 PC1.0 0x0054E050 XB1.0 ?.
    void UnloadEGTData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005564E0 XB1.2.1 0x822ADFD0 PC1.2 0x005569A0 PC1.1 0x0054B7B0 PC1.0 0x0054BD80 XB1.0 ?.
    UInt32 GetEGMDataSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00556650 XB1.2.1 ? PC1.2 0x00556B10 PC1.1 0x0054B8A0 PC1.0 0x0054BE70 XB1.0 ?.
    UInt32 GetEGTDataSize();
    // Skin instance of the model geometry, or null.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00523D60 XB1.2.1 ? PC1.2 0x00523D40 PC1.1 0x005175B0 PC1.0 0x00517B60 XB1.0 ?.
    NiSkinInstance* GetSkinInstance() const;
    // Path of the model mesh, or an empty string.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00551250 XB1.2.1 ? PC1.2 0x005515D0 PC1.1 0x00544C90 PC1.0 0x005452B0 XB1.0 ?.
    const char* GetEGMFilename();
    // Path of the EGT data, or an empty string.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005512A0 XB1.2.1 0x822ABB10 PC1.2 0x00551620 PC1.1 0x00544CE0 PC1.0 0x00545300 XB1.0 ?.
    const char* GetEGTFilename();
    // Size of the EGM file on disk. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005565F0 XB1.2.1 ? PC1.2 0x00556AB0 PC1.1 0x0054B470 PC1.0 0x0054BA40 XB1.0 ?.
    UInt32 GetEstimatedEGMDataSize();
    // Size of the EGT file on disk. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00556720 XB1.2.1 ? PC1.2 0x00556BE0 PC1.1 0x0054B4D0 PC1.0 0x0054BAA0 XB1.0 ?.
    UInt32 GetEstimatedEGTDataSize();
    // Frees the mesh data if nothing else holds it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00559F10 XB1.2.1 ? PC1.2 0x0055A440 PC1.1 - PC1.0 - XB1.0 ?.
    void UnloadMeshData();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool MeshDataExists();

protected:
    BSFaceGenModelMeshData* pMeshData; // 08, owned. Name src: OR PDB
    BSFaceGenModelTextureData* pTextureData;     // 0C, owned. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    SInt32 iRaceID;      // 10. Name src: OR PDB
    UInt32 uiMeshProtect;      // 14. Name src: OR PDB
    UInt32 uiTextureProtect;      // 18. Name src: OR PDB
#endif
};

// Extra data linking a scene object to its face-generation model.
// Type location src: OR PDB.
// CLASS BSFaceGenModelExtraData. Name src: EXE
class BSFaceGenModelExtraData : public NiExtraData
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFaceGenModelExtraData(BSFaceGenModel* apModel) { pModel = apModel; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x005563D0 XB1.2.1 0x822B2040 PC1.2 0x00556870 PC1.1 0x0054B0B0 PC1.0 0x0054B6C0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual BSFaceGenModel* GetModel() { return this->pModel; }

protected:
    BSFaceGenModel* pModel;           // 0C. Name src: OR PDB
};

#endif
