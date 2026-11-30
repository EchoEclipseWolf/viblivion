// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiOBBRoot.h).
#ifndef GAMEBRYO_NIOBBROOT_H
#define GAMEBRYO_NIOBBROOT_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Types.h"

class NiAVObject;
class NiPick;
class NiOBBNode;

// Type location src: OR PDB.
// CLASS NiOBBRoot. Name src: EXE
class NiOBBRoot
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDeltaTime() const { return m_fDeltaTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetVelocity() const { return m_velocity; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetChangeStamp(UInt32 v) { m_uiChangeStamp = v; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiOBBRoot() : m_fDeltaTime(0.0f), m_pTree(0),
        m_bTransformChanged(false), m_uiChangeStamp(0) {}
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009768B0 XB1.2.1 0x828A1780 PC1.2 0x006D7BF0 PC1.1 0x006BC400 PC1.0 0x006BC280 XB1.0 ?.
    __declspec(nothrow) NiOBBRoot(UInt16 triangles, const UInt16* triangleList,
        const NiPoint3* vertices, const NiPoint3* worldVertices, int binSize);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00976960 XB1.2.1 ? PC1.2 0x006D7CA0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~NiOBBRoot();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00976980 XB1.2.1 ? PC1.2 0x006D7CC0 PC1.1 0x006BC4C0 PC1.0 0x006BC340 XB1.0 ?.
    virtual bool TestCollision(NiOBBRoot* pTestRoot, NiAVObject* pThisObj,
        NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009769C0 XB1.2.1 0x828A1938 PC1.2 0x006D7D00 PC1.1 0x006BC500 PC1.0 0x006BC380 XB1.0 ?.
    virtual int FindCollisions(NiOBBRoot* pTestRoot, NiAVObject* pThisRoot,
        NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj,
        int iMaxDepth, int iTestMaxDepth, bool& bCollision);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00976A20 XB1.2.1 ? PC1.2 0x006D7D60 PC1.1 0x007FF7A0 PC1.0 0x007FF630 XB1.0 ?.
    virtual int FindIntersections(const NiPoint3& origin, const NiPoint3& dir,
        NiPick& pick, bool& bIntersects, NiAVObject* pObj, UInt32 uiChangeStamp);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Transform(const NiTransform& xform);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDeltaTime(float time) { m_fDeltaTime = time; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVelocity(const NiPoint3& velocity) { m_velocity = velocity; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetChangeStamp() const { return m_uiChangeStamp; }

protected:
    float m_fDeltaTime;                  // 04. Name src: Gamebryo 1.2.2.6
    NiOBBNode* m_pTree;                 // 08. Name src: Gamebryo 1.2.2.6
    bool m_bTransformChanged;           // 0C. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_velocity;                // 10. Name src: Gamebryo 1.2.2.6
    NiTransform m_xform;            // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiChangeStamp;              // 50. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiOBBNode* GetOBBTree ();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiOBBNode* NiOBBRoot::GetOBBTree ()
{
    return m_pTree;
}

#endif
