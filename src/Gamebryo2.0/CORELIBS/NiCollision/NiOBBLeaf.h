// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiOBBLeaf.h).
#ifndef GAMEBRYO_NIOBBLEAF_H
#define GAMEBRYO_NIOBBLEAF_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBNode.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBox.h"

// Type location src: OR PDB.
// CLASS NiOBBLeaf. Name src: EXE
class NiOBBLeaf : public NiOBBNode
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiOBBLeaf();
    // Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00977530 XB1.2.1 0x828A1F90 PC1.2 0x006D8890 PC1.1 0x006BCC20 PC1.0 0x006BCAA0 XB1.0 ?.
    NiOBBLeaf(class NiOBBRoot* pRoot,
        const unsigned short* pTriList, const NiPoint3* pVertex,
        const NiPoint3* pWVertex, unsigned short usTriangle);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00977C50 XB1.2.1 ? PC1.2 0x004B20C0 PC1.1 0x004A0610 PC1.0 0x00775F20 XB1.0 ?.
    virtual bool IsLeaf();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00979030 XB1.2.1 0x828A3710 PC1.2 0x006DA380 PC1.1 0x006BE4C0 PC1.0 0x006BE340 XB1.0 ?.
    virtual bool TestCollision(NiOBBNode* pTestNode, NiAVObject* pkObj0,
        NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth,
        unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00979140 XB1.2.1 0x828A3880 PC1.2 0x006DA490 PC1.1 0x006BE5C0 PC1.0 0x006BE440 XB1.0 ?.
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pRoot0,
        NiAVObject* pRoot1, NiAVObject* pObj0, NiAVObject* pObj1,
        int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0,
        unsigned int uiChangeStamp1, bool& bCollision);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (, -> ;float; , -> ;float).
    // FUNCTION PC1.2.1 0x00979300 XB1.2.1 0x828A3A50 PC1.2 0x006DA630 PC1.1 0x006BE760 PC1.0 0x006BE5E0 XB1.0 ?.
    virtual int FindIntersections(const NiPoint3& origin,
        const NiPoint3& dir, NiPick& pick, bool& bIntersects,
        NiAVObject* pObj, unsigned int uiChangeStamp);

protected:
    const NiPoint3* m_pWorldVertex[3]; // 8C. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00977C60 XB1.2.1 ? PC1.2 0x006D8FB0 PC1.1 0x006BD2E0 PC1.0 0x006BD160 XB1.0 ?.
    static void ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1,
        const NiPoint3& v2, const NiPoint3& p, float pCenter[3]);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00977DF0 XB1.2.1 ? PC1.2 0x006D9140 PC1.1 0x006BD420 PC1.0 0x006BD2A0 XB1.0 ?.
    static int TentativeCollision(float fDT, const NiPoint3& N, float fC,
        const NiPoint3& V, const NiPoint3& q0, const NiPoint3& q1,
        float& fT0, NiPoint3& p0, float& fT1, NiPoint3& p1);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00978770 XB1.2.1 0x828A2F38 PC1.2 0x006D9AC0 PC1.1 0x006BDC30 PC1.0 0x006BDAB0 XB1.0 ?.
    static int TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1,
        const NiPoint3** pVer, const NiPoint3& N, float fC,
        const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00978C00 XB1.2.1 0x828A3288 PC1.2 0x006D9F50 PC1.1 0x006BE070 PC1.0 0x006BDEF0 XB1.0 ?.
    static int FindIntersection(const NiPoint3** pVer0,
        const NiPoint3** pVer1, const NiPoint3& V, float fDT, float& fTMin,
        NiPoint3& pmin);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00978D60 XB1.2.1 0x828A33D8 PC1.2 0x006DA0B0 PC1.1 0x006BE1A0 PC1.0 0x006BE020 XB1.0 ?.
    static int FindIntersection(NiOBBLeaf* pLeaf0, NiOBBLeaf* pLeaf1,
        float& fT, NiPoint3& p);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00978F80 XB1.2.1 0x828A3668 PC1.2 0x006DA2D0 PC1.1 0x006BE410 PC1.0 0x006BE290 XB1.0 ?.
    int FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pRoot0,
        NiAVObject* pRoot1, NiAVObject* pObj0, NiAVObject* pObj1,
        bool& bCollision);
};

#endif
