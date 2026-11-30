// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBSPNode.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiBSPNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// GLOBAL PC1.2.1 0x00B4020C XB1.2.1 0x82A85AA0 PC1.2 0x00BA5134 PC1.1 0x00B671E4 PC1.0 0x00B4D55C XB1.0 ? NiBSPNode::ms_RTTI. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSPNode, NiNode);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741630 XB1.2.1 0x8263CEA8 PC1.2 0x0090DA80 PC1.1 0x007E6DE0 PC1.0 0x007E6C40 XB1.0 ?.
void NiBSPNode::UpdateWorldPlane()
{
    // The model plane has normal N0, constant C0 and is given by
    // Dot(N0,X) = C0.  If Y = s*R*X+T where s is world scale, R is world
    // rotation, and T is world translation for current node, then
    // X = (1/s)*R^t*(Y-T) and
    //     C0 = Dot(N0,X) = Dot(N0,(1/s)*R^t*(Y-T)) = (1/s)*Dot(R*N0,Y-T)
    // so
    //     Dot(R*N0,Y) = s*c0+Dot(R*N0,T)
    // The world plane has
    //     normal N1 = R*N0
    //     constant C1 = s*C0+Dot(R*N0,T) = s*C0+Dot(N1,T)

    NiPoint3 normal = m_kWorld.m_Rotate*m_kModelPlane.GetNormal();
    float fConstant = m_kWorld.m_fScale*m_kModelPlane.GetConstant() +
        normal*m_kWorld.m_Translate;
    m_kWorldPlane.SetNormal(normal);
    m_kWorldPlane.SetConstant(fConstant);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007416C0 XB1.2.1 0x8263CF30 PC1.2 0x0090DB10 PC1.1 0x007E6E60 PC1.0 0x007E6CC0 XB1.0 ?.
void NiBSPNode::UpdateWorldData()
{
    NiNode::UpdateWorldData();
    UpdateWorldPlane();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741760 XB1.2.1 0x8263CF68 PC1.2 0x0090DBA0 PC1.1 0x007E6F00 PC1.0 0x007E6D70 XB1.0 ?.
void NiBSPNode::ApplyTransform(const NiMatrix3& mat, const NiPoint3& trn, bool bOnLeft)
{
    unsigned int i;
    NiAVObject* pChild;

    if ( bOnLeft )
    {
        // We need to commute the matrices again as described in the NiNode
        // version of ApplyTransform.
        NiMatrix3 M1 = m_kLocal.m_Rotate.TransposeTimes(mat*m_kLocal.m_Rotate);
        NiPoint3 T1 = ((mat*m_kLocal.m_Translate+trn-m_kLocal.m_Translate) *
            m_kLocal.m_Rotate)/m_kLocal.m_fScale;

        NiMatrix3 invM1;
        M1.Inverse(invM1);
        m_kModelPlane.SetNormal(m_kModelPlane.GetNormal()*invM1);
        m_kModelPlane.SetConstant(m_kModelPlane.GetConstant() 
            + m_kModelPlane.GetNormal()*T1);

        for (i = 0; i < m_kChildren.GetSize(); i++)
        {
            pChild = m_kChildren.GetAt(i);
            if ( pChild )
                pChild->ApplyTransform(M1,T1,true);
        }
    }
    else
    {
        NiMatrix3 invMat;
        mat.Inverse(invMat);
        m_kModelPlane.SetNormal(m_kModelPlane.GetNormal()*invMat);
        m_kModelPlane.SetConstant(m_kModelPlane.GetConstant() 
            + m_kModelPlane.GetNormal()*trn);

        for (i = 0; i < m_kChildren.GetSize(); i++)
        {
            pChild = m_kChildren.GetAt(i);
            if ( pChild )
                pChild->ApplyTransform(mat,trn,true);
        }
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007419B0 XB1.2.1 0x8263D278 PC1.2 0x0090DDF0 PC1.1 0x007E7110 PC1.0 0x007E6F80 XB1.0 ?.
void NiBSPNode::OnVisible(NiCullingProcess& kCuller)
{
    const NiCamera* pkCamera = kCuller.GetCamera();
    int iSide = m_kWorldPlane.WhichSide(pkCamera->GetWorldLocation());
    if (iSide == NiPlane::NO_SIDE)
        iSide = m_kWorldPlane.WhichSide(pkCamera->GetWorldDirection());

    // draw children in correct order
    NiAVObject* pkLeft = m_kChildren.GetAt(0);
    NiAVObject* pkRight = m_kChildren.GetAt(1);
    
    if (iSide == NiPlane::NEGATIVE_SIDE)
    {
        if (pkRight)
            pkRight->Cull(kCuller);
        if (pkLeft)
            pkLeft->Cull(kCuller);
    }
    else
    {
        if (pkLeft)
            pkLeft->Cull(kCuller);
        if (pkRight)
            pkRight->Cull(kCuller);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741B00 XB1.2.1 0x8263D550 PC1.2 0x0090DF20 PC1.1 0x007E72A0 PC1.0 0x007E7130 XB1.0 ?.
NiObject* NiBSPNode::CreateClone(NiCloningProcess& kCloning)
{
    NiBSPNode* pNode = new NiBSPNode;
    assert( pNode );
    CopyMembers(pNode, kCloning);
    return pNode;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBSPNode::CopyMembers(NiBSPNode* dest,
    NiCloningProcess& cloning)
{
    NiNode::CopyMembers(dest, cloning);
    dest->m_kModelPlane = m_kModelPlane;
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741BB0 XB1.2.1 0x8263D5C8 PC1.2 0x0090DFD0 PC1.1 0x007E7330 PC1.0 0x007E71C0 XB1.0 ?.
NiObject* NiBSPNode::CreateObject()
{
    return new NiBSPNode;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007416D0 XB1.2.1 0x8263CE10 PC1.2 0x0090DB20 PC1.1 0x007E6E70 PC1.0 0x007E6CD0 XB1.0 ?.
void NiBSPNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    m_kModelPlane.LoadBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741700 XB1.2.1 0x8263CE60 PC1.2 0x0090DB40 PC1.1 0x007E6EA0 PC1.0 0x007E6D10 XB1.0 ?.
void NiBSPNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    m_kModelPlane.SaveBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741720 XB1.2.1 0x8263D210 PC1.2 0x0090DB60 PC1.1 0x007E6EC0 PC1.0 0x007E6D30 XB1.0 ?.
bool NiBSPNode::IsEqual(NiObject* pObject)
{
    if ( !NiNode::IsEqual(pObject) )
        return false;

    NiBSPNode* pNode = (NiBSPNode*) pObject;

    if ( m_kModelPlane != pNode->m_kModelPlane )
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00741C20 XB1.2.1 0x8263D3A0 PC1.2 0x0090E040 PC1.1 0x007E7390 PC1.0 0x007E7220 XB1.0 ?.
void NiBSPNode::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiNode::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBSPNode::ms_RTTI.GetName()));

    pStrings->Add(m_kModelPlane.GetViewerString("m_kModelPlane"));
    pStrings->Add(m_kWorldPlane.GetViewerString("m_kWorldPlane"));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007416F0 XB1.2.1 0x826164B0 PC1.2 F0x008EF870 PC1.1 0x007E6E90 PC1.0 0x007E6CF0 XB1.0 ?.
void NiBSPNode::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00721A50 XB1.2.1 0x8263CE58 PC1.2 F0x0090B120 PC1.1 F0x007E46A0 PC1.0 0x007E6D00 XB1.0 ?.
bool NiBSPNode::RegisterStreamables(NiStream& stream)
{
    return NiNode::RegisterStreamables(stream);
}
