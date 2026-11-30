// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h).
#ifndef GAMEBRYO_NICOLLISIONDATA_H
#define GAMEBRYO_NICOLLISIONDATA_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

#define NiGetCollisionData(pkNode) ((NiCollisionData*)((pkNode)->GetCollisionObject()))

class NiBoundingVolume;
class NiCloningProcess;
class NiOBBRoot;

// Type location src: OR PDB.
// CLASS NiCollisionData. Name src: EXE
class NiCollisionData : public NiCollisionObject
{
public:
    // Type location src: OR PDB.
    enum PropagationMode
    {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER,
        PROPAGATIONMODE_POS
    };

    // Type location src: OR PDB.
    enum CollisionMode
    {
        USE_OBB,
        USE_TRI,
        USE_ABV,
        NOTEST,
        USE_NIBOUND,
        COLLISIONMODE_POS
    };

protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096D7F0 XB1.2.1 0x828999C8 PC1.2 0x006CEA90 PC1.1 0x006B43D0 PC1.0 0x006B4240 XB1.0 ?.
    __declspec(nothrow) NiCollisionData();
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiCollisionData(NiAVObject* pkSceneObject);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096DAE0 XB1.2.1 0x82899E30 PC1.2 0x006CED80 PC1.1 0x006B4690 PC1.0 0x006B4500 XB1.0 ?.
    static NiObject* CreateObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0096D7E0 XB1.2.1 0x828999B8 PC1.2 0x006CEA50 PC1.1 0x006B4390 PC1.0 0x006B4200 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096E470 XB1.2.1 0x8289AB88 PC1.2 0x006CF750 PC1.1 0x006B50E0 PC1.0 0x006B4F50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0096E1A0 XB1.2.1 0x8289A938 PC1.2 0x006CF480 PC1.1 0x006B4D50 PC1.0 0x006B4BC0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096E220 XB1.2.1 0x8289AA48 PC1.2 0x006CF500 PC1.1 0x006B4E30 PC1.0 0x006B4CA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096DB00 XB1.2.1 0x82899988 PC1.2 0x006CEDA0 PC1.1 0x006B46B0 PC1.0 0x006B4520 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0096E250 XB1.2.1 0x8289AAA0 PC1.2 0x006CF530 PC1.1 0x006B4E80 PC1.0 0x006B4CF0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiCollisionData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x0096DDA0 XB1.2.1 0x8289A1B8 PC1.2 0x006CF040 PC1.1 0x006B4950 PC1.0 0x006B47C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096E2C0 XB1.2.1 0x8289A670 PC1.2 0x006CF5A0 PC1.1 0x006B4F30 PC1.0 0x006B4DA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096E320 XB1.2.1 0x8289A6E8 PC1.2 0x006CF600 PC1.1 0x006B4F90 PC1.0 0x006B4E00 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* pkStrings);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096DB80 XB1.2.1 0x82899A90 PC1.2 0x006CEE20 PC1.1 0x006B46D0 PC1.0 0x006B4540 XB1.0 ?.
    virtual ~NiCollisionData() throw();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096DEC0 XB1.2.1 0x8289A330 PC1.2 0x006CF1A0 PC1.1 0x006B4A20 PC1.0 0x006B4890 XB1.0 ?.
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiNode -> NiAVObject).
    // FUNCTION PC1.2.1 0x0096DBF0 XB1.2.1 0x82899EF8 PC1.2 0x006CEE90 PC1.1 0x006B4760 PC1.0 0x006B45D0 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void RecreateWorldData();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096D8F0 XB1.2.1 0x82899C10 PC1.2 0x006CEB90 PC1.1 0x006B44B0 PC1.0 0x006B4320 XB1.0 ?.
    virtual void Initialize(void* pkData);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0096E0C0 XB1.2.1 0x8289A568 PC1.2 0x006CF3A0 PC1.1 0x006B4C30 PC1.0 0x006B4AA0 XB1.0 ?.
    virtual void Convert(UInt32 version, void* data = 0);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00563A00 XB1.2.1 ? PC1.2 F0x006CEA60 PC1.1 F0x006B43A0 PC1.0 F0x006B4210 XB1.0 ?.
    virtual NiPoint3 GetVelocity() { return NiPoint3::ZERO; }

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096D890 XB1.2.1 0x82899B48 PC1.2 0x006CEB30 PC1.1 0x006B4450 PC1.0 0x006B42C0 XB1.0 ?.
    void SetModelSpaceABV(NiBoundingVolume* pkABV);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095A2B0 XB1.2.1 ? PC1.2 0x006BB3C0 PC1.1 - PC1.0 - XB1.0 ?.
    void SetCollisionMode(CollisionMode eCollision);

protected:
    static bool ms_bComputeWorldVelocity;

public:
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0096DCD0 XB1.2.1 0x8289A070 PC1.2 0x006CEF70 PC1.1 0x006B4870 PC1.0 0x006B46E0 XB1.0 ?.
    void CreateWorldVertices();
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0096DD40 XB1.2.1 0x8289A130 PC1.2 0x006CEFE0 PC1.1 0x006B48F0 PC1.0 0x006B4760 XB1.0 ?.
    void UpdateWorldVertices();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DestroyWorldVertices();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetWorldTriangle(unsigned short usTriangle,
        NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateWorldNormals();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateWorldNormals();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DestroyWorldNormals();
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0096DEF0 XB1.2.1 0x8289A368 PC1.2 0x006CF1D0 PC1.1 0x006B4A60 PC1.0 0x006B48D0 XB1.0 ?.
    void CreateOBB(int iBinSize = 1);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096D870 XB1.2.1 ? PC1.2 0x006CEB10 PC1.1 - PC1.0 - XB1.0 ?.
    void DestroyOBB();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096E140 XB1.2.1 0x8289A890 PC1.2 0x006CF420 PC1.1 0x006B4CF0 PC1.0 0x006B4B60 XB1.0 ?.
    void CopyMembers(NiCollisionData* destination,
        NiCloningProcess& cloning);
    NiNode*
        // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0096DBD0 XB1.2.1 ? PC1.2 0x006CEE70 PC1.1 0x006B4730 PC1.0 0x006B45A0 XB1.0 ?.
        FindAncestorWithCollisionData(NiAVObject* pkObj);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0096DE20 XB1.2.1 0x8289A2B0 PC1.2 0x006CF0C0 PC1.1 - PC1.0 - XB1.0 ?.
    static void SetPrecacheAttributes(
        NiAVObject* pkObj, CollisionMode eMode);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0096DA10 XB1.2.1 0x82899D60 PC1.2 0x006CECB0 PC1.1 0x006B45D0 PC1.0 0x006B4440 XB1.0 ?.
    char* GetViewerString(
        const char* pcPrefix, PropagationMode eMode);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0096D930 XB1.2.1 0x82899C80 PC1.2 0x006CEBD0 PC1.1 0x006B44F0 PC1.0 0x006B4360 XB1.0 ?.
    char* GetViewerString(
        const char* pcPrefix, CollisionMode eMode);

    NiPoint3 m_kLocalVelocity;              // 0C. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kWorldVelocity;              // 18. Name src: Gamebryo 1.2.2.6
    PropagationMode m_ePropagationMode;     // 24. Name src: Gamebryo 1.2.2.6
    CollisionMode m_eCollisionMode;         // 28. Name src: Gamebryo 1.2.2.6
    NiBoundingVolume* m_pkModelABV;         // 2C. Name src: Gamebryo 1.2.2.6
    NiBoundingVolume* m_pkWorldABV;         // 30. Name src: Gamebryo 1.2.2.6
    NiOBBRoot* m_pkOBBRoot;                 // 34. Name src: Gamebryo 1.2.2.6
    NiCollisionGroup::Callback m_pfnCollideCallback; // 38. Name src: Gamebryo 1.2.2.6
    void* m_pvCollideCallbackData;          // 3C. Name src: Gamebryo 1.2.2.6
    NiPoint3* m_pkWorldVertex;              // 40. Name src: Gamebryo 1.2.2.6
    NiPoint3* m_pkWorldNormal;              // 44. Name src: Gamebryo 1.2.2.6
    bool m_bWorldVerticesNeedUpdate;        // 48. Name src: Gamebryo 1.2.2.6
    bool m_bWorldNormalsNeedUpdate;         // 49. Name src: Gamebryo 1.2.2.6
    UInt16 m_usNumVertices;                 // 4A. Name src: Gamebryo 1.2.2.6
    UInt16 m_usNumTriangles;                // 4C. Name src: Gamebryo 1.2.2.6
    bool m_bAuxCallbacks;                  // 4E. Name src: Gamebryo 1.2.2.6
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiCollisionGroup::Callback GetCollideCallback() { return m_pfnCollideCallback; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetCollideCallbackData() { return m_pvCollideCallbackData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetLocalVelocity() const { return m_kLocalVelocity; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldVelocity() const { return m_kWorldVelocity; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLocalVelocity(const NiPoint3& v) { m_kLocalVelocity = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPropagationMode(PropagationMode v) { m_ePropagationMode = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldVelocity(const NiPoint3& v) { m_kWorldVelocity = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoundingVolume* GetModelSpaceABV() const { return m_pkModelABV; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoundingVolume* GetWorldSpaceABV() const { return m_pkWorldABV; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PropagationMode GetPropagationMode() const { return m_ePropagationMode; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CollisionMode GetCollisionMode() const { return m_eCollisionMode; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3* GetWorldVertices() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetTriangleCount();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkVerticesAsChanged();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3* GetWorldNormals() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkNormalsAsChanged();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetEnableVelocity(bool bEnable);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetEnableVelocity();
    // Type location src: OR PDB.
    enum CollisionTest
        {
            // A change here will effect the GetCollisionTestType fn.
            OBB_OBB,
            OBB_TRI,
            OBB_ABV,
            OBB_NIBOUND,
            TRI_TRI,
            TRI_ABV,
            TRI_NIBOUND,
            ABV_ABV,
            ABV_NIBOUND,
            NIBOUND_NIBOUND,
            NOTEST_NOTEST
        };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEnableAuxCallbacks(bool bEnable);
    // Collision-group processing. Name src: Gamebryo 1.2.2.6.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindCollisionProcessing(NiCollisionGroup::Intersect& kIntr,
        PropagationMode ePropagationMode1, PropagationMode ePropagationMode2);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestCollisionProcessing(PropagationMode ePropagationMode1,
        PropagationMode ePropagationMode2);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData,
        NiAVObject* pThisObject, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pTestData,
        NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj,
        int iMaxDepth, int iTestMaxDepth, bool& bCollision);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CollisionTest GetCollisionTestType(NiAVObject* pkObj1, NiAVObject* pkObj2);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCollideCallbackData(void* pvCollideCallbackData);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEnableAuxCallbacks();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCollideCallback(NiCollisionGroup::Callback pfnCollideCallback);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3* NiCollisionData::GetWorldVertices() const
{
    return m_pkWorldVertex;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiCollisionData::GetTriangleCount()
{
    return m_usNumTriangles;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCollisionData::MarkVerticesAsChanged()
{
    m_bWorldVerticesNeedUpdate = true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3* NiCollisionData::GetWorldNormals() const
{
    return m_pkWorldNormal;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCollisionData::MarkNormalsAsChanged()
{
    m_bWorldNormalsNeedUpdate = true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCollisionData::SetEnableVelocity(bool bEnable)
{
    ms_bComputeWorldVelocity = bEnable;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiCollisionData::GetEnableVelocity()
{
    return ms_bComputeWorldVelocity;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCollisionData::SetEnableAuxCallbacks(bool bEnable)
{
    m_bAuxCallbacks = bEnable;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCollisionData::SetCollideCallbackData(void* 
    pvCollideCallbackData)
{
    m_pvCollideCallbackData = pvCollideCallbackData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiCollisionData::CollisionTest NiCollisionData::GetCollisionTestType(
    NiAVObject* pkObj1, NiAVObject* pkObj2) 
{
    // Look for collision data.
    NiCollisionData*pkCD1 = NiGetCollisionData(pkObj1);
    NiCollisionData*pkCD2 = NiGetCollisionData(pkObj2);

    // Now we assume that we have valid collision data.
    NiCollisionData::CollisionMode eCM1 = pkCD1->GetCollisionMode();
    NiCollisionData::CollisionMode eCM2 = pkCD2->GetCollisionMode();

    if (eCM1 == NOTEST || eCM2 == NOTEST)
        return NOTEST_NOTEST;

    // Use lowest for position 1 so that there are at most
    // [n + (n-1) + ... (n-n)] combinations.
    if (eCM2 < eCM1)
    {
        CollisionMode eTmp = eCM1;
        eCM1 = eCM2;
        eCM2 = eTmp;
    }

    // Hash a value
    unsigned int uiVal = eCM1 * COLLISIONMODE_POS + eCM2;

    NiCollisionData::CollisionTest eCollisionTest;

    switch(uiVal)
    {
        case 0:  eCollisionTest = OBB_OBB; break; // 0,0
        case 1:  eCollisionTest = OBB_TRI; break; // 0,1
        case 2:  eCollisionTest = OBB_ABV; break; // 0,2
        case 4:  eCollisionTest = OBB_NIBOUND; break; // 0,4

        case 6:  eCollisionTest = TRI_TRI; break; // 1,1
        case 7:  eCollisionTest = TRI_ABV; break; // 1,2
        case 9:  eCollisionTest = TRI_NIBOUND; break; // 1,4

        case 12: eCollisionTest = ABV_ABV; break; // 2,2
        case 14: eCollisionTest = ABV_NIBOUND; break; // 2,4

        case 24: eCollisionTest = NIBOUND_NIBOUND; break; // 4,4

        default: eCollisionTest = OBB_OBB; break;
    }

    return eCollisionTest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095A2B0 XB1.2.1 ? PC1.2 0x006BB3C0 PC1.1 - PC1.0 - XB1.0 ?.
inline void NiCollisionData::SetCollisionMode(CollisionMode eCollision)
{
    m_eCollisionMode = eCollision;
    SetPrecacheAttributes(m_pkSceneObject, m_eCollisionMode);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiCollisionData::GetEnableAuxCallbacks()
{
    return m_bAuxCallbacks;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCollisionData::SetCollideCallback(NiCollisionGroup::Callback 
    pfnCollideCallback)
{
    m_pfnCollideCallback = pfnCollideCallback;
}

class NiBinaryStream;
// Name src: inferred.
// FUNCTION PC1.2.1 0x0096DB20 XB1.2.1 ? PC1.2 0x006BEC50 PC1.1 - PC1.0 - XB1.0 ?.
void NiCollisionDataLoadEnumRaw(NiBinaryStream* stream, int* value);

#endif
