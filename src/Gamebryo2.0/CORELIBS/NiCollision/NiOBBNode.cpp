// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiOBBNode.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBLeaf.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBNode.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBRoot.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include <math.h>

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0097ABE0 XB1.2.1 0x828A5428 PC1.2 0x006DBF10 PC1.1 0x006C0010 PC1.0 0x006BFE90 XB1.0 ?.
NiOBBNode::NiOBBNode(NiOBBRoot* pRoot, unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize)
{
    // compute triangle areas and centroids
    float* pArea = new float[usTriangles];
    assert(pArea);
    NiPoint3* pCentroid = new NiPoint3[usTriangles];
    assert(pCentroid);
    unsigned short i, j;
    for (i = 0, j = 0; i < usTriangles; i++)
    {
        unsigned short i0 = pTriList[j++];
        unsigned short i1 = pTriList[j++];
        unsigned short i2 = pTriList[j++];
        NiPoint3 edge1 = pVertex[i1]-pVertex[i0];
        NiPoint3 edge2 = pVertex[i2]-pVertex[i0];
        NiPoint3 cross = edge1.Cross(edge2);
        pArea[i] = 0.5f*cross.Length();
        pCentroid[i] = (pVertex[i0]+pVertex[i1]+pVertex[i2])/3.0f;
    }
    
    // initialize binary-tree arrays for storing triangle indices
    int* pISplit = new int[usTriangles];
    assert(pISplit);
    for (int k = 0; k < usTriangles; k++)
    {
        pISplit[k] = k;
    }
    int* pOSplit = new int[usTriangles];
    assert(pOSplit);
    
    // create OBB tree(recursive)
    CreateRecursive(pRoot, pTriList, pVertex, pWVertex, pArea, pCentroid, 0, 
        usTriangles-1, pISplit, pOSplit, iBinSize);

    delete[] pOSplit;
    delete[] pISplit;
    delete[] pCentroid;
    delete[] pArea;

    m_uiChangeStamp = 0;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009794A0 XB1.2.1 0x828A3C38 PC1.2 0x006DA7D0 PC1.1 0x006BE8E0 PC1.0 0x006BE760 XB1.0 ?.
NiOBBNode::~NiOBBNode()
{
    if (m_pLeft)
    {
        assert(m_pRight);
        delete m_pLeft;
        delete m_pRight;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0097A9D0 XB1.2.1 0x828A5200 PC1.2 0x006DBD00 PC1.1 0x006BFE00 PC1.0 0x006BFC80 XB1.0 ?.
void NiOBBNode::CreateRecursive(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, float* pArea, NiPoint3* pCentroid, int i0, int i1, int* pISplit, int* pOSplit, int iBinSize)
{
    ComputeOBB(pRoot, pTriList, pVertex, pArea, pCentroid, i0, i1, pISplit);

    if (i1-i0 < iBinSize)
    {
        m_pLeft = NULL;
        m_pRight = NULL;
        return;
    }

    int j0, j1;
    DivideTriangles(pCentroid, i0, i1, pISplit, j0, j1, pOSplit);

    if (i0 < j0)
    {
        m_pLeft = new NiOBBNode;
        assert(m_pLeft);
        m_pLeft->CreateRecursive(pRoot, pTriList, pVertex, pWVertex, pArea, 
            pCentroid, i0, j0, pOSplit, pISplit, iBinSize);
    }
    else if (i0 == j0)
    {
        m_pLeft = new NiOBBLeaf(pRoot, pTriList, pVertex, pWVertex, 
            pOSplit[i0]);
        assert(m_pLeft);
    }
    else
    {
        // bad split of triangles, should not get here
        assert(i0 <= j0);
    }

    if (j1 < i1)
    {
        m_pRight = new NiOBBNode;
        assert(m_pRight);
        m_pRight->CreateRecursive(pRoot, pTriList, pVertex, pWVertex, pArea, 
            pCentroid, j1, i1, pOSplit, pISplit, iBinSize);
    }
    else if (j1 == i1)
    {
        m_pRight = new NiOBBLeaf(pRoot, pTriList, pVertex, pWVertex, 
            pOSplit[i1]);
        assert(m_pRight);
    }
    else
    {
        // bad split of triangles, should not get here
        assert(j1 <= i1);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00979EF0 XB1.2.1 0x828A47C8 PC1.2 0x006DB220 PC1.1 0x006BF350 PC1.0 0x006BF1D0 XB1.0 ?.
void NiOBBNode::ComputeOBB(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea, NiPoint3* pCentroid, int i0, int i1, int* pISplit)
{
    // access to box attributes
    NiPoint3& center = m_box.GetCenter();
    NiPoint3* basis = m_box.GetBasis();
    float* extent = m_box.GetExtent();

    // compute box basis
    NiMatrix3 C = ComputeCovarianceAndMean(pTriList, pVertex, pArea, 
        pCentroid, i0, i1, pISplit);
    float eigenvalue[3];
    C.EigenSolveSymmetric(eigenvalue, basis);

    // find the bounding box extents
    NiPoint3 lower(0.0f, 0.0f, 0.0f);
    NiPoint3 upper(0.0f, 0.0f, 0.0f);
    for (unsigned short i = i0; i <= i1; i++)
    {
        // get triangle
        int usTriangle = pISplit[i];
        int j = 3*usTriangle;
        const NiPoint3& p = pVertex[pTriList[j++]];
        const NiPoint3& q = pVertex[pTriList[j++]];
        const NiPoint3& r = pVertex[pTriList[j++]];

        // update bounding box extents
        NiPoint3 b;
        float x, y, z;
        
        b = p - center;
        x = basis[0]*b;
        y = basis[1]*b;
        z = basis[2]*b;
        if (x < lower.x) lower.x = x; else if (x > upper.x) upper.x = x;
        if (y < lower.y) lower.y = y; else if (y > upper.y) upper.y = y;
        if (z < lower.z) lower.z = z; else if (z > upper.z) upper.z = z;
        
        b = q - center;
        x = basis[0]*b;
        y = basis[1]*b;
        z = basis[2]*b;
        if (x < lower.x) lower.x = x; else if (x > upper.x) upper.x = x;
        if (y < lower.y) lower.y = y; else if (y > upper.y) upper.y = y;
        if (z < lower.z) lower.z = z; else if (z > upper.z) upper.z = z;
        
        b = r - center;
        x = basis[0]*b;
        y = basis[1]*b;
        z = basis[2]*b;
        if (x < lower.x) lower.x = x; else if (x > upper.x) upper.x = x;
        if (y < lower.y) lower.y = y; else if (y > upper.y) upper.y = y;
        if (z < lower.z) lower.z = z; else if (z > upper.z) upper.z = z;
    }

    NiPoint3 radius = 0.5f*(upper-lower);
    extent[0] = radius.x;
    extent[1] = radius.y;
    extent[2] = radius.z;
    
    NiPoint3 delta = 0.5f*(upper+lower);
    center += basis[0]*delta.x + basis[1]*delta.y + basis[2]*delta.z;

    // initialize world center and world basis
    NiTransform I;
    I.MakeIdentity();
    m_box.Transform(I);

    // need to have a pointer to velocity and delta time
    m_box.SetRoot(pRoot);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009794D0 XB1.2.1 0x828A3CB0 PC1.2 0x006DA800 PC1.1 0x006BE910 PC1.0 0x006BE790 XB1.0 ?.
NiMatrix3 NiOBBNode::ComputeCovarianceAndMean(const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea, NiPoint3* pCentroid, int i0, int i1, int* pISplit)
{
    // Center of triangles, area a^i, kPoint p^i, q^i, r^i =
    //     1/(3*Sum(a^i))Sum((p^i+q^i+r^i)*a^i)
    //
    // Covariance of triangles' element j with k =
    //     1/(24*Sum(a^i))*Sum(((p^i_j + q^i_j + r^i_j) *
    //    (p^i_k + q^i_k + r^i_k) + p^i_j * p^i_k + q^i_j * q^i_k +
    //     r^i_j * r^i_k) * a^i) - 1/2 * Center_j * Center_k

    NiPoint3 sum(0.0f, 0.0f, 0.0f);;
    float fTotArea = 0.0f;
    float pSumCofactors[6] = { 0.f, 0.f, 0.f, 0.f, 0.f, 0.f };

    for (unsigned short i = i0; i <= i1; i++)
    {
        // get triangle and its attributes
        int usTriangle = pISplit[i];
        int j = 3*usTriangle;
        const NiPoint3& p = pVertex[pTriList[j++]];
        const NiPoint3& q = pVertex[pTriList[j++]];
        const NiPoint3& r = pVertex[pTriList[j++]];
        const NiPoint3& avr = pCentroid[usTriangle];
        float area = pArea[usTriangle];

        // update covariance entries
        fTotArea += area;
        sum += area*avr;
        pSumCofactors[0] += area*(avr.x*avr.x+p.x*p.x+q.x*q.x+r.x*r.x);
        pSumCofactors[1] += area*(avr.x*avr.y+p.x*p.y+q.x*q.y+r.x*r.y);
        pSumCofactors[2] += area*(avr.x*avr.z+p.x*p.z+q.x*q.z+r.x*r.z);
        pSumCofactors[3] += area*(avr.y*avr.y+p.y*p.y+q.y*q.y+r.y*r.y);
        pSumCofactors[4] += area*(avr.y*avr.z+p.y*p.z+q.y*q.z+r.y*r.z);
        pSumCofactors[5] += area*(avr.z*avr.z+p.z*p.z+q.z*q.z+r.z*r.z);
    }

    float fInverseTotalArea = 1.0f/fTotArea;
    float fScale = 0.25f*fInverseTotalArea;

    NiPoint3& center = m_box.GetCenter();
    center = fInverseTotalArea*sum;

    NiMatrix3 C;
    C.SetEntry(0, 0, pSumCofactors[0]*fScale-center.x*center.x);
    C.SetEntry(0, 1, pSumCofactors[1]*fScale-center.x*center.y);
    C.SetEntry(0, 2, pSumCofactors[2]*fScale-center.x*center.z);
    C.SetEntry(1, 1, pSumCofactors[3]*fScale-center.y*center.y);
    C.SetEntry(1, 2, pSumCofactors[4]*fScale-center.y*center.z);
    C.SetEntry(2, 2, pSumCofactors[5]*fScale-center.z*center.z);
    C.SetEntry(1, 0, C.GetEntry(0, 1));
    C.SetEntry(2, 0, C.GetEntry(0, 2));
    C.SetEntry(2, 1, C.GetEntry(1, 2));

    return C;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009797B0 XB1.2.1 0x828A3F38 PC1.2 0x006DAAE0 PC1.1 0x006BEC70 PC1.0 0x006BEAF0 XB1.0 ?.
void NiOBBNode::DivideTriangles(NiPoint3* pCentroid, int i0, int i1, int* pISplit, int& j0, int& j1, int* pOSplit)
{
    int i;
    int usHalf = (i0+i1)/2;

    j0 = i0-1;
    j1 = i1+1;

    const NiPoint3& center = m_box.GetCenter();
    NiPoint3* basis = m_box.GetBasis();
    int iAxis;
    for (iAxis = 0; iAxis < 3 && (j0 < i0 || j1 > i1); iAxis++)
    {
        // try splitting along an axis
        j0 = i0-1;
        j1 = i1+1;

        for (i = i0; i <= i1; i++)
        {
            int k = pISplit[i];

            float d = basis[iAxis]*(pCentroid[k]-center);
            if (d > 0.0f)
            {
                pOSplit[++j0] = k;
            }
            else if (d < 0.0f)
            {
                pOSplit[--j1] = k;
            }
            else
            {
                // exactly on splitting plane, choose 50% one way, 
                // 50% other way
                if (i <= usHalf)
                {
                    pOSplit[++j0] = k;
                }
                else
                {
                    pOSplit[--j1] = k;
                }
            }
        }
    }

    if (iAxis == 3 && (j0 < i0 || j1 > i1))
    {
        // All 3 attempts to split along axes failed, so just split the
        // triangles manually.
        j0 = usHalf;
        j1 = usHalf+1;
        for (i = i0; i <= i1; i++)
        {
            pOSplit[i] = pISplit[i];
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0097A470 XB1.2.1 0x828A4BC8 PC1.2 0x006DB7A0 PC1.1 0x006BF8B0 PC1.0 0x006BF730 XB1.0 ?.
int NiOBBNode::CollisionCallback(NiCollisionGroup::Intersect& intr)
{
    int ret0 = NiCollisionGroup::CONTINUE_COLLISIONS;
    int ret1 = NiCollisionGroup::CONTINUE_COLLISIONS;

    if (intr.pkRoot0)
    {
        NiCollisionData* pkData = NiGetCollisionData(intr.pkRoot0);

        // If no collision data on the root, let's try the object itself.
        if (!pkData)
            pkData = NiGetCollisionData(intr.pkObj0);

        if (pkData)
        {
            NiCollisionGroup::Callback cb0 = pkData->GetCollideCallback();
            
            if (cb0)
            {
                ret0 = cb0(intr);
            }
        }
    }

    if (intr.pkRoot1)
    {
        NiCollisionData* pkData = NiGetCollisionData(intr.pkRoot1);

        // If no collision data on the root, let's try the object itself.
        if (!pkData)
            pkData = NiGetCollisionData(intr.pkObj1);

        if (pkData)
        {
            NiCollisionGroup::Callback cb1 = pkData->GetCollideCallback();

            if (cb1)
            {
                // Reorder roots and normals so that callback can assume that
                // the caller of the callback is pkRoot0.
                NiAVObject* pSaveRoot = intr.pkRoot0;
                intr.pkRoot0 = intr.pkRoot1;
                intr.pkRoot1 = pSaveRoot;
                NiPoint3 saveNormal = intr.kNormal0;
                intr.kNormal0 = intr.kNormal1;
                intr.kNormal1 = saveNormal;

                ret1 = cb1(intr);
            }
        }
    }

    if (ret0 == NiCollisionGroup::CONTINUE_COLLISIONS
        && ret1 == NiCollisionGroup::CONTINUE_COLLISIONS)
    {
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }
    else if (ret0 == NiCollisionGroup::BREAKOUT_COLLISIONS ||
        ret1 == NiCollisionGroup::BREAKOUT_COLLISIONS)
    {
        return NiCollisionGroup::BREAKOUT_COLLISIONS;
    }
    else
    {
        return NiCollisionGroup::TERMINATE_COLLISIONS;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0097A530 XB1.2.1 0x828A4CE0 PC1.2 0x006DB860 PC1.1 0x006BF990 PC1.0 0x006BF810 XB1.0 ?.
int NiOBBNode::BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision)
{
    NiCollisionGroup::Intersect intr;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;

    NiPoint3 velocity0 = m_box.GetRoot()->GetVelocity();
    NiPoint3 velocity1 = pTestNode->m_box.GetRoot()->GetVelocity();

    int iIntersects = 0;

    if (velocity0.x == NiPoint3::ZERO.x && velocity0.y == NiPoint3::ZERO.y &&
        velocity0.z == NiPoint3::ZERO.z && velocity1.x == NiPoint3::ZERO.x &&
        velocity1.y == NiPoint3::ZERO.y && velocity1.z == NiPoint3::ZERO.z)
    {
        // static collision
        const NiPoint3& center0 = m_box.GetWorldCenter();
        const NiPoint3& center1 = pTestNode->m_box.GetWorldCenter();
        iIntersects = 1;
        intr.fTime = 0.0f;
        NiPoint3 kSum(center0.x+center1.x, center0.y+center1.y, center0.z+center1.z);
        intr.kPoint = NiPoint3(0.5f*kSum.x, 0.5f*kSum.y, 0.5f*kSum.z);
        velocity0 = intr.kPoint - center0;
        velocity1 = intr.kPoint - center1;
    }
    else
    {
        // dynamic collision
        iIntersects = m_box.FindIntersection(pTestNode->m_box, intr.fTime,
            intr.kPoint);
    }

    if (iIntersects)
    {
        bCollision = true;
        m_box.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestNode->m_box.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    else
        return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00979B90 XB1.2.1 0x828A4378 PC1.2 0x006DAEC0 PC1.1 0x006BF000 PC1.0 0x006BEE80 XB1.0 ?.
bool NiOBBNode::TestCollision(NiOBBNode* pTestNode, NiAVObject* pkObj0, NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, UInt32 uiChangeStamp0, UInt32 uiChangeStamp1)
{
    // limited construction of OBBs means some OBBNodes may be childless
    if (!pTestNode)
    {
        return false;
    }

    if (uiChangeStamp0 != m_uiChangeStamp)
    {
        m_box.Transform(pkObj0->GetWorldTransform());
        m_uiChangeStamp = uiChangeStamp0;
    }

    if (uiChangeStamp1 != pTestNode->GetChangeStamp())
    {
        pTestNode->TransformBox(pkObj1->GetWorldTransform());
        pTestNode->SetChangeStamp(uiChangeStamp1);
    }

    if (!m_box.TestIntersection(pTestNode->m_box))
    {
        return false;
    }

    if (iMaxDepth == 0 || iTestMaxDepth == 0)
    {
        return true;
    }

    if (IsLeaf())
    {
        if (pTestNode->IsLeaf() || !pTestNode->HasChildren())
        {
            return true;
        }
        else
        {
            int iTMDm1 = iTestMaxDepth-1;
            return
                TestCollision(pTestNode->m_pLeft, pkObj0, pkObj1, iMaxDepth,
                iTMDm1, uiChangeStamp0, uiChangeStamp1) ||
                TestCollision(pTestNode->m_pRight, pkObj0, pkObj1, iMaxDepth,
                iTMDm1, uiChangeStamp0, uiChangeStamp1);
        }
    }

    if (pTestNode->IsLeaf())
    {
        if (m_pLeft && m_pRight)
        {
            int iMDm1 = iMaxDepth-1;
            return
                m_pLeft->TestCollision(pTestNode, pkObj0,pkObj1, iMDm1,
                iTestMaxDepth, uiChangeStamp0, uiChangeStamp1) ||
                m_pRight->TestCollision(pTestNode, pkObj0,pkObj1, iMDm1, 
                iTestMaxDepth, uiChangeStamp0, uiChangeStamp1);
        }
    }
    else
    {
        if (m_pLeft && m_pRight)
        {
            int iMDm1 = iMaxDepth-1;
            int iTMDm1 = iTestMaxDepth-1;
            return m_pLeft->TestCollision(pTestNode->m_pLeft, pkObj0, pkObj1,
                iMDm1, iTMDm1, uiChangeStamp0, uiChangeStamp1)  ||
                m_pLeft->TestCollision(pTestNode->m_pRight, pkObj0, pkObj1,
                iMDm1, iTMDm1, uiChangeStamp0, uiChangeStamp1) ||
                m_pRight->TestCollision(pTestNode->m_pLeft, pkObj0, pkObj1, 
                iMDm1, iTMDm1,uiChangeStamp0, uiChangeStamp1) ||
                m_pRight->TestCollision(pTestNode->m_pRight, pkObj0, pkObj1,
                iMDm1, iTMDm1, uiChangeStamp0, uiChangeStamp1);
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0097A6F0 XB1.2.1 0x828A4EA8 PC1.2 0x006DBA20 PC1.1 0x006BFB40 PC1.0 0x006BF9C0 XB1.0 ?.
int NiOBBNode::FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, UInt32 uiChangeStamp0, UInt32 uiChangeStamp1, bool& bCollision)
{
    // limited construction of OBBs means some OBBNodes may be childless
    if (!pTestNode)
    {
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    if (uiChangeStamp0 != m_uiChangeStamp)
    {
        m_box.Transform(pkObj0->GetWorldTransform());
        m_uiChangeStamp = uiChangeStamp0;
    }

    if (uiChangeStamp1 != pTestNode->GetChangeStamp())
    {
        pTestNode->TransformBox(pkObj1->GetWorldTransform());
        pTestNode->SetChangeStamp(uiChangeStamp1);
    }

    if (!m_box.TestIntersection(pTestNode->m_box))
    {
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    if (iMaxDepth == 0 || iTestMaxDepth == 0)
    {
        return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1,
            bCollision);
    }

    int ret;

    if (IsLeaf())
    {
        if (pTestNode->IsLeaf() || !pTestNode->HasChildren())
        {
            ret = BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0,
                pkObj1, bCollision);
            if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return ret;
            }
        }
        else
        {
            int iTMDm1 = iTestMaxDepth-1;
            ret = FindCollisions(pTestNode->m_pLeft, pkRoot0, pkRoot1,
                pkObj0, pkObj1, iMaxDepth, iTMDm1, uiChangeStamp0, 
                uiChangeStamp1, bCollision);

            if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return ret;
            }

            ret = FindCollisions(pTestNode->m_pRight, pkRoot0, pkRoot1, 
                pkObj0, pkObj1, iMaxDepth, iTMDm1, uiChangeStamp0,
                uiChangeStamp1, bCollision);
            if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
            {
                return ret;
            }
        }
    }
    else
    {
        if (pTestNode->IsLeaf())
        {
            if (m_pLeft && m_pRight)
            {
                int iMDm1 = iMaxDepth-1;
                ret = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, 
                    pkObj0, pkObj1, iMDm1, iTestMaxDepth, 
                    uiChangeStamp0, uiChangeStamp1, bCollision);
                if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
                {
                    return ret;
                }

                ret = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, 
                    pkObj0, pkObj1, iMDm1, iTestMaxDepth, uiChangeStamp0,
                    uiChangeStamp1, bCollision);
                if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
                {
                    return ret;
                }
            }
            else
            {
                return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, 
                    pkObj1, bCollision);
            }
        }
        else
        {
            // Descend all the way to leaf of collidee(first guy)
            // before starting down the collider(second guy).
            int iMDm1 = iMaxDepth-1;
            if (m_pLeft && m_pRight) 
            {
                ret = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, 
                    pkObj0, pkObj1, iMDm1, iTestMaxDepth, uiChangeStamp0, 
                    uiChangeStamp1, bCollision);
                if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
                {
                    return ret;
                }

                ret = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, 
                    pkObj0, pkObj1, iMDm1, iTestMaxDepth, uiChangeStamp0,
                    uiChangeStamp1, bCollision);
                if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
                {
                    return ret;
                }
            }
            else
            {
                return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0,
                    pkObj1, bCollision);
            }
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00979E40 XB1.2.1 0x828A46E8 PC1.2 0x006DB170 PC1.1 0x006BF2A0 PC1.0 0x006BF120 XB1.0 ?.
int NiOBBNode::FindIntersections(const NiPoint3& origin, const NiPoint3& dir, NiPick& pick, bool& bIntersects, NiAVObject* pObj, UInt32 uiChangeStamp)
{
    if (uiChangeStamp != m_uiChangeStamp)
    {
        m_box.Transform(pObj->GetWorldTransform());
        m_uiChangeStamp = uiChangeStamp;
    }

    if (!m_box.TestIntersection(origin, dir))
    {
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }

    int ret;

    if (m_pLeft)
    {
        ret = m_pLeft->FindIntersections(origin, dir, 
            pick, bIntersects, pObj, uiChangeStamp);
        if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return ret;
        }
    }
    if (m_pRight)
    {
        ret = m_pRight->FindIntersections(origin, dir, 
            pick, bIntersects, pObj, uiChangeStamp);
        if (ret >= NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            return ret;
        }
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
