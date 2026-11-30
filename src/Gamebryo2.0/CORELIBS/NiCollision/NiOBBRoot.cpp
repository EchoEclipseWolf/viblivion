// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiOBBRoot.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBLeaf.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBNode.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBRoot.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009768B0 XB1.2.1 0x828A1780 PC1.2 0x006D7BF0 PC1.1 0x006BC400 PC1.0 0x006BC280 XB1.0 ?.
NiOBBRoot::NiOBBRoot(UInt16 usTriangles, const UInt16* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize)
{
    assert( iBinSize >= 1 );

    if ( usTriangles > 1 )
    {
        m_pTree = new NiOBBNode(this,usTriangles,pTriList,pVertex,pWVertex,
            iBinSize);
    }
    else
    {
        m_pTree = new NiOBBLeaf(this,pTriList,pVertex,pWVertex,0);
    }
    assert( m_pTree );

    m_fDeltaTime = 0.0f;
    m_velocity = NiPoint3::ZERO;
    m_xform.MakeIdentity();
    m_bTransformChanged = false;
    m_uiChangeStamp = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00976960 XB1.2.1 ? PC1.2 0x006D7CA0 PC1.1 - PC1.0 - XB1.0 ?.
NiOBBRoot::~NiOBBRoot()
{
    delete m_pTree;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiOBBRoot::Transform(const NiTransform& transform)
{
    if (m_xform != transform)
    {
        m_xform = transform;
        m_bTransformChanged = true;
        ++m_uiChangeStamp;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00976980 XB1.2.1 ? PC1.2 0x006D7CC0 PC1.1 0x006BC4C0 PC1.0 0x006BC340 XB1.0 ?.
bool NiOBBRoot::TestCollision(NiOBBRoot* pTestRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth)
{
    if ( this == pTestRoot )
        return false;

    return m_pTree->TestCollision(pTestRoot->m_pTree, pThisObj, pOtherObj,
        iMaxDepth, iTestMaxDepth, m_uiChangeStamp,
        pTestRoot->GetChangeStamp());
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009769C0 XB1.2.1 0x828A1938 PC1.2 0x006D7D00 PC1.1 0x006BC500 PC1.0 0x006BC380 XB1.0 ?.
int NiOBBRoot::FindCollisions(NiOBBRoot* pTestRoot, NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, bool& bCollision)
{
    if ( this == pTestRoot )
        return NiCollisionGroup::CONTINUE_COLLISIONS;

    return m_pTree->FindCollisions(pTestRoot->m_pTree, pThisRoot, pOtherRoot,
        pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth, m_uiChangeStamp,
        pTestRoot->GetChangeStamp(), bCollision);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00976A20 XB1.2.1 ? PC1.2 0x006D7D60 PC1.1 0x007FF7A0 PC1.0 0x007FF630 XB1.0 ?.
int NiOBBRoot::FindIntersections(const NiPoint3& origin, const NiPoint3& dir, NiPick& pick, bool& bIntersects, NiAVObject* pObj, UInt32 uiChangeStamp)
{
    return m_pTree->FindIntersections(origin, dir, pick, bIntersects, pObj,
        uiChangeStamp);
}

// FUNCTION PC1.2.1 0x00976A30 XB1.2.1 ? PC1.2 0x006D7D70 PC1.1 0x006BC550 PC1.0 0x006BC3D0 XB1.0 ?.
