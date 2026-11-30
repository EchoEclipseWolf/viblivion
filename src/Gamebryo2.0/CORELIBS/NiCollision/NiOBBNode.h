// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiOBBNode.h).
#ifndef GAMEBRYO_NIOBBNODE_H
#define GAMEBRYO_NIOBBNODE_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionGroup.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBox.h"

class NiAVObject;
class NiOBBRoot;
class NiPick;

// Type location src: OR PDB.
// CLASS NiOBBNode. Name src: EXE
class NiOBBNode
{
public:
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiOBBNode() : m_box(0), m_pLeft(0), m_pRight(0), m_uiChangeStamp(0) {}
public:
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097ABE0 XB1.2.1 0x828A5428 PC1.2 0x006DBF10 PC1.1 0x006C0010 PC1.0 0x006BFE90 XB1.0 ?.
    NiOBBNode(class NiOBBRoot* pRoot, unsigned short usTriangles,
        const unsigned short* pTriList, const NiPoint3* pVertex,
        const NiPoint3* pWVertex, int iBinSize);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009794A0 XB1.2.1 0x828A3C38 PC1.2 0x006DA7D0 PC1.1 0x006BE8E0 PC1.0 0x006BE760 XB1.0 ?.
    virtual ~NiOBBNode();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsLeaf() { return false; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00979B90 XB1.2.1 0x828A4378 PC1.2 0x006DAEC0 PC1.1 0x006BF000 PC1.0 0x006BEE80 XB1.0 ?.
    virtual bool TestCollision(NiOBBNode* pTestNode, NiAVObject* pkObj0,
        NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth,
        unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097A6F0 XB1.2.1 0x828A4EA8 PC1.2 0x006DBA20 PC1.1 0x006BFB40 PC1.0 0x006BF9C0 XB1.0 ?.
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pRoot0,
        NiAVObject* pRoot1, NiAVObject* pObj0, NiAVObject* pObj1,
        int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0,
        unsigned int uiChangeStamp1, bool& bCollision);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00979E40 XB1.2.1 0x828A46E8 PC1.2 0x006DB170 PC1.1 0x006BF2A0 PC1.0 0x006BF120 XB1.0 ?.
    virtual int FindIntersections(const NiPoint3& origin,
        const NiPoint3& dir, NiPick& pick, bool& bIntersects,
        NiAVObject* pObj, unsigned int uiChangeStamp);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00977510 XB1.2.1 ? PC1.2 0x006D8870 PC1.1 0x006BCC00 PC1.0 0x006BCA80 XB1.0 ?.
    bool HasChildren() { return m_pLeft || m_pRight; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiOBBox& GetBox() const { return m_box; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiOBBNode* GetLeft() { return m_pLeft; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiOBBNode* GetRight() { return m_pRight; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void TransformBox(const NiTransform& transform) { m_box.Transform(transform); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetChangeStamp(UInt32 stamp) { m_uiChangeStamp = stamp; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetChangeStamp() const { return m_uiChangeStamp; }

protected:
    NiOBBox m_box;                     // 04. Name src: Gamebryo 1.2.2.6
    NiOBBNode* m_pLeft;                // 80. Name src: Gamebryo 1.2.2.6
    NiOBBNode* m_pRight;               // 84. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiChangeStamp;       // 88. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097A470 XB1.2.1 0x828A4BC8 PC1.2 0x006DB7A0 PC1.1 0x006BF8B0 PC1.0 0x006BF730 XB1.0 ?.
    int CollisionCallback(NiCollisionGroup::Intersect& intr);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0097A530 XB1.2.1 0x828A4CE0 PC1.2 0x006DB860 PC1.1 0x006BF990 PC1.0 0x006BF810 XB1.0 ?.
    int BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pRoot0,
        NiAVObject* pRoot1, NiAVObject* pObj0, NiAVObject* pObj1,
        bool& bCollision);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097A9D0 XB1.2.1 0x828A5200 PC1.2 0x006DBD00 PC1.1 0x006BFE00 PC1.0 0x006BFC80 XB1.0 ?.
    void CreateRecursive(NiOBBRoot* pRoot, const unsigned short* pTriList,
        const NiPoint3* pVertex, const NiPoint3* pWVertex, float* pArea,
        NiPoint3* pCentroid, int i0, int i1, int* pISplit,
        int* pOSplit, int iBinSize);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00979EF0 XB1.2.1 0x828A47C8 PC1.2 0x006DB220 PC1.1 0x006BF350 PC1.0 0x006BF1D0 XB1.0 ?.
    void ComputeOBB(NiOBBRoot* pRoot, const unsigned short* pTriList,
        const NiPoint3* pVertex, float* pArea, NiPoint3* pCentroid,
        int i0, int i1, int* pISplit);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009794D0 XB1.2.1 0x828A3CB0 PC1.2 0x006DA800 PC1.1 0x006BE910 PC1.0 0x006BE790 XB1.0 ?.
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short* pTriList,
        const NiPoint3* pVertex, float* pArea, NiPoint3* pCentroid,
        int i0, int i1, int* pISplit);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009797B0 XB1.2.1 0x828A3F38 PC1.2 0x006DAAE0 PC1.1 0x006BEC70 PC1.0 0x006BEAF0 XB1.0 ?.
    void DivideTriangles(NiPoint3* pCentroid, int i0, int i1,
        int* pISplit, int& j0, int& j1, int* pOSplit);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Transform(const NiTransform& xform);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiOBBNode::Transform(const NiTransform& xform)
{
    m_box.Transform(xform);
}

#endif
