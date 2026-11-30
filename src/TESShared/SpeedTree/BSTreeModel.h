// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SpeedTree/BSTreeModel.h).
#ifndef GAMEBRYO_BSTREEMODEL_H
#define GAMEBRYO_BSTREEMODEL_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Types.h"

class BSTreeNode;
class CSpeedTreeRT;
class STLSPData;
class NiTriShape;
class NiTriShapeData;
class NiTriStripsData;
class NiRendererSpecificProperty;
class SpeedTreeBranchShaderProperty;
class SpeedTreeLeafShaderProperty;
class bhkRigidBody;
class TESObjectTREE;

class NiAlphaProperty;

// Runtime owner for the SpeedTree model and its generated Gamebryo resources.
// Type location src: OR PDB.
// CLASS BSTreeModel. Name src: EXE
class BSTreeModel : public NiRefObject
{
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00561030 XB1.2.1 0x822BA960 PC1.2 0x00560FC0 PC1.1 0x005549F0 PC1.0 0x00555020 XB1.0 ?.
    static NiAlphaProperty* CreateAlphaProperty();
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum BSTREEMODEL_TYPE
    {
        BTMT_NONE = 0,
        BTMT_ORIGINAL = 1,
        BTMT_INSTANCE = 2,
        BTMT_COUNT = 3,
    };
    // FUNCTION PC1.2.1 0x00560960 XB1.2.1 0x822B8570 PC1.2 0x005608F0 PC1.1 0x00554360 PC1.0 0x00554990 XB1.0 ?.
    BSTreeModel();
    // FUNCTION PC1.2.1 0x00563560 XB1.2.1 0x822B8708 PC1.2 0x005634F0 PC1.1 0x00556120 PC1.0 0x00556790 XB1.0 ?.
    virtual ~BSTreeModel();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00560220 XB1.2.1 0x822BA9C0 PC1.2 0x005601B0 PC1.1 0x00554A80 PC1.0 0x005550B0 XB1.0 ?.
    virtual void Update(BSTreeNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005610C0 XB1.2.1 0x822BAD50 PC1.2 0x00561050 PC1.1 0x00555CF0 PC1.0 0x00556330 XB1.0 ?.
    virtual BSTreeNode* CreateArt(float afScale);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00560AC0 XB1.2.1 0x822B8818 PC1.2 0x00560A50 PC1.1 0x005544A0 PC1.0 0x00554AD0 XB1.0 ?.
    virtual void ApplyBaseObject(TESObjectTREE* apTreeObj);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00561520 XB1.2.1 0x822B8CC8 PC1.2 0x005614B0 PC1.1 0x00554DD0 PC1.0 0x00555400 XB1.0 ?.
    virtual void ClearModel();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005636E0 XB1.2.1 0x822B8EB8 PC1.2 0x00563670 PC1.1 0x005571C0 PC1.0 0x00557830 XB1.0 ?.
    virtual void CreateGeometry(TESObjectTREE* apTreeObj);

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005616F0 XB1.2.1 0x822B90C8 PC1.2 0x00561680 PC1.1 0x00556290 PC1.0 0x00556900 XB1.0 ?.
    void CreateBranchGeometry();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005622B0 XB1.2.1 0x822B9CB0 PC1.2 0x00562240 PC1.1 0x00554F90 PC1.0 0x005555C0 XB1.0 ?.
    void CreateLeafGeometry(TESObjectTREE* apTree);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00562E20 XB1.2.1 0x822BA730 PC1.2 0x00562DB0 PC1.1 0x00555A50 PC1.0 0x00556080 XB1.0 ?.
    void CreateBillboardGeometry(TESObjectTREE* apTree);

public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00560600 XB1.2.1 0x822BB8F0 PC1.2 0x00560590 PC1.1 0x00554080 PC1.0 0x00554670 XB1.0 ?.
    bool InitFromBase(TESObjectTREE* apTreeObj, UInt32 aiSeed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005630A0 XB1.2.1 0x822BB2A0 PC1.2 0x00563030 PC1.1 0x00556D70 PC1.0 0x005573E0 XB1.0 ?.
    bool InitAsInstance(BSTreeModel* apInstanceFrom);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005601E0 XB1.2.1 0x8269A738 PC1.2 0x00560170 PC1.1 0x00554040 PC1.0 0x00554630 XB1.0 ?.
    unsigned short GetNumBranchLODLevels() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00560200 XB1.2.1 ? PC1.2 0x00560190 PC1.1 0x00554060 PC1.0 0x00554650 XB1.0 ?.
    unsigned short GetNumLeafLODLevels() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsInstance() const { return eType == BTMT_INSTANCE; }

protected:
    friend class BSTreeManager;
    friend class BSTreeNode;
    friend class TESBoundTreeObject;
    friend class TESObjectCELL;
    BSTREEMODEL_TYPE eType;                                         // 08. Name src: OR PDB
    CSpeedTreeRT* pSpeedTree;                                       // 0C. Name src: OR PDB
    NiPointer<BSTreeModel> spTreeParent;                            // 10. Name src: OR PDB
    NiPointer<NiTriStripsData>* pspBranchData;                      // 14. Name src: OR PDB
    NiPointer<NiTriShapeData>* pspLeafData;                         // 18. Name src: OR PDB
    NiPointer<NiTriShape> spBillboard;                              // 1C. Name src: OR PDB
    NiPointer<STLSPData> spLeafShaderData;                          // 20. Name src: OR PDB
    NiPointer<SpeedTreeBranchShaderProperty>* pspBranchShaderProperties; // 24. Name src: OR PDB
    NiPointer<SpeedTreeLeafShaderProperty>* pspLeafShaderProperties;     // 28. Name src: OR PDB
    NiPointer<NiRendererSpecificProperty>* pspBranchRendSpecProperties;  // 2C. Name src: OR PDB
    NiPointer<NiRendererSpecificProperty>* pspLeafRendSpecProperties;    // 30. Name src: OR PDB
    NiPointer<NiTexturingProperty> spBranchTextureProp;             // 34. Name src: OR PDB
    NiPointer<NiSourceTexture> spLeafFrondTexture;                  // 38. Name src: OR PDB
    NiPointer<NiTexturingProperty> spBillboardTextureProperty;      // 3C. Name src: OR PDB
    NiPointer<bhkRigidBody> spRigidBody;                            // 40. Name src: OR PDB
    float fCurveScalar;                                             // 44. Name src: OR PDB
    UInt32 iSeed;                                                   // 48. Name src: OR PDB
    bool bInitialized;                                              // 4C. Name src: OR PDB
    float fTrunkHeight;                                             // 50. Name src: OR PDB
    float fTrunkWidth;                                              // 54. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInitialized() { return eType ? true : false; }
};

#endif
