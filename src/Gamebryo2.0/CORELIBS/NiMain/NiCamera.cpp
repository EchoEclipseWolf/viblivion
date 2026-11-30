// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCamera.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include <string.h>

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070C170 XB1.2.1 0x825FEED0 PC1.2 0x008D7880 PC1.1 0x00706920 PC1.0 0x00706B10 XB1.0 ?.
NiCamera::~NiCamera()
{
}

// INIT PC1.2.1 0x00A09CD0 XB1.2.1 ? PC1.2 0x00A05CE0 PC1.1 0x009DBE20 PC1.0 0x009CA7D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FACC XB1.2.1 ? PC1.2 0x00BA49CC PC1.1 0x00B621B8 PC1.0 0x00B48538 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiCamera, NiAVObject);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708B50 XB1.2.1 ? PC1.2 0x008D41F0 PC1.1 0x006FE660 PC1.0 0x006FE860 XB1.0 ?.
template <>
inline NiTListBase<NiTPointerAllocator<unsigned int >, NiNode * >::~NiTListBase()
{
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070D590 XB1.2.1 0x82600878 PC1.2 0x008D8CA0 PC1.1 0x00707D00 PC1.0 0x00707EE0 XB1.0 ?.
NiCamera::NiCamera()
{
    // view frustum
    m_kViewFrustum.m_fNear = 1.0f;
    m_kViewFrustum.m_fFar = 2.0f;
    m_kViewFrustum.m_fTop = 0.5f;
    m_kViewFrustum.m_fBottom = -0.5f;
    m_kViewFrustum.m_fLeft = -0.5f;
    m_kViewFrustum.m_fRight = 0.5f;
    m_kViewFrustum.m_bOrtho = false;
    m_fMinNearPlaneDist = 0.1f;
    m_fMaxFarNearRatio = 1e4f;

    // view port:  assert(bottom < top && left < right)
    m_kPort.m_top = 1.0f;
    m_kPort.m_bottom = 0.0f;
    m_kPort.m_left = 0.0f;
    m_kPort.m_right = 1.0f;

    m_fLODAdjust = 1.0f;

    UpdateWorldData();   
    UpdateWorldBound();  
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070D430 XB1.2.1 0x82600098 PC1.2 0x008D8B40 PC1.1 0x00707BB0 PC1.0 0x00707D90 XB1.0 ?.
void NiCamera::UpdateWorldData()
{
    NiAVObject::UpdateWorldData();
    WorldToCameraMatrix();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070CC70 XB1.2.1 ? PC1.2 0x008D8380 PC1.1 0x00707420 PC1.0 0x00707610 XB1.0 ?.
void NiCamera::UpdateWorldBound()
{
    m_kWorldBound.SetCenter(m_kWorld.m_Translate);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070D6B0 XB1.2.1 0x82600980 PC1.2 0x008D8DC0 PC1.1 0x00707E10 PC1.0 0x00707FF0 XB1.0 ?.
NiObject* NiCamera::CreateClone(NiCloningProcess& kCloning)
{
    NiCamera* pkCamera = new NiCamera;
    assert(pkCamera);
    CopyMembers(pkCamera, kCloning);
    return pkCamera;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070D050 XB1.2.1 0x825FF2D8 PC1.2 0x008D8760 PC1.1 0x00707800 PC1.0 0x007079F0 XB1.0 ?.
void NiCamera::CopyMembers(NiCamera* pkDest, NiCloningProcess& kCloning)
{
    NiAVObject::CopyMembers(pkDest, kCloning);

    unsigned int uiDestSize = 16 * sizeof(float); // Dimensions 4 * 4
    NiMemcpy(pkDest->m_aafWorldToCam, m_aafWorldToCam, uiDestSize);
    pkDest->m_kWorld.m_Translate = m_kWorld.m_Translate;
    pkDest->m_kViewFrustum = m_kViewFrustum;
    pkDest->m_kPort = m_kPort;
    pkDest->m_fLODAdjust = m_fLODAdjust;
    pkDest->m_fMinNearPlaneDist = m_fMinNearPlaneDist;
    pkDest->m_fMaxFarNearRatio = m_fMaxFarNearRatio;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0070D7A0 XB1.2.1 0x826000D0 PC1.2 0x008D8EB0 PC1.1 0x00707EE0 PC1.0 0x007080C0 XB1.0 ?.
void NiCamera::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

    UInt16 usObsolete;
    if (kStream.GetFileVersion() < 0x0A000102)
        usObsolete = kStream.GetLastNiAVObjectFlags();
    else
        NiStreamLoadBinary(kStream, usObsolete);

    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fLeft);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fRight);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fTop);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fBottom);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fNear);
    NiStreamLoadBinary(kStream, m_kViewFrustum.m_fFar);
    if (kStream.GetFileVersion() < 0x0A000105)
        m_kViewFrustum.m_bOrtho = false;
    else
    {
        UInt8 kValue;
        NiStreamLoadBinary(kStream, kValue);
    m_kViewFrustum.m_bOrtho = (kValue != 0);
    }

    NiStreamLoadBinary(kStream, m_kPort.m_left);
    NiStreamLoadBinary(kStream, m_kPort.m_right);
    NiStreamLoadBinary(kStream, m_kPort.m_top);
    NiStreamLoadBinary(kStream, m_kPort.m_bottom);

    // LOD adjustment for NiLODNode
    NiStreamLoadBinary(kStream, m_fLODAdjust);

    kStream.ReadLinkID();

    // screen-space polygons
    kStream.ReadMultipleLinkIDs();
    if (kStream.GetFileVersion() < 0x04010004)
        return;
    kStream.ReadMultipleLinkIDs();
    if (kStream.GetFileVersion() >= 0x0A000107 &&
        kStream.GetFileVersion() < 0x0A00010F)
    {
        kStream.ReadMultipleLinkIDs();
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070D440 XB1.2.1 0x825FFDA0 PC1.2 0x008D8B50 PC1.1 0x00707BC0 PC1.0 0x00707DA0 XB1.0 ?.
void NiCamera::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    // Oblivion no longer stores the legacy scene and screen-object arrays in
    // NiCamera, but it must still resolve the links to preserve stream order
    // and reference-count semantics.
    NiPointer<NiNode> spScene = static_cast<NiNode*>(
        kStream.GetObjectFromLinkID());

    UInt32 uiSize = kStream.GetNumberOfLinkIDs();
    for (UInt32 i = 0; i < uiSize; ++i)
    {
        // An old NIF returns an NiScreenPolygon.
        NiPointer<NiObject> spScreenPolygon = kStream.GetObjectFromLinkID();
    }

    if (kStream.GetFileVersion() >= 0x04010004)
    {
        uiSize = kStream.GetNumberOfLinkIDs();
        for (UInt32 i = 0; i < uiSize; ++i)
        {
            NiPointer<NiScreenTexture> texture =
                static_cast<NiScreenTexture*>(kStream.GetObjectFromLinkID());
        }

        if (kStream.GetFileVersion() >= 0x0A000107 &&
            kStream.GetFileVersion() < 0x0A00010F)
        {
            uiSize = kStream.GetNumberOfLinkIDs();
            for (UInt32 i = 0; i < uiSize; ++i)
                kStream.GetObjectFromLinkID();
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070D9F0 XB1.2.1 0x82600378 PC1.2 0x008D9100 PC1.1 0x00708110 PC1.0 0x007082F0 XB1.0 ?.
void NiCamera::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    // Write out a dummy flag to preserve the NIF format.  
    unsigned short usObsolete = 0;
    NiStreamSaveBinary(kStream, usObsolete);

    // view frustum
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fLeft);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fRight);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fTop);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fBottom);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fNear);
    NiStreamSaveBinary(kStream, m_kViewFrustum.m_fFar);
    NiBool bOrtho = m_kViewFrustum.m_bOrtho;
    NiStreamSaveBinary(kStream, bOrtho);

    // view port
    NiStreamSaveBinary(kStream, m_kPort.m_left);
    NiStreamSaveBinary(kStream, m_kPort.m_right);
    NiStreamSaveBinary(kStream, m_kPort.m_top);
    NiStreamSaveBinary(kStream, m_kPort.m_bottom);

    // LOD adjustment for NiLODNode
    NiStreamSaveBinary(kStream, m_fLODAdjust);

    // The camera used to have an NiPointer<NiNode> m_spScene.  For now, just
    // write out NULL.  
    kStream.SaveLinkID(0);

    // Write to disk that there are zero screen polygons and zero
    // screen textures.  
    unsigned int uiSize = 0;
    NiStreamSaveBinary(kStream, uiSize);  // number of screen polygons
    NiStreamSaveBinary(kStream, uiSize);  // number of screen textures
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070D110 XB1.2.1 0x825FEF48 PC1.2 0x008D8820 PC1.1 0x007078C0 PC1.0 0x00707AA0 XB1.0 ?.
bool NiCamera::IsEqual(NiObject* pkObject)
{
    if (!NiAVObject::IsEqual(pkObject))
        return false;

    NiCamera* camera = static_cast<NiCamera*>(pkObject);
    if (m_kViewFrustum.m_fLeft != camera->m_kViewFrustum.m_fLeft ||
        m_kViewFrustum.m_fRight != camera->m_kViewFrustum.m_fRight ||
        m_kViewFrustum.m_fTop != camera->m_kViewFrustum.m_fTop ||
        m_kViewFrustum.m_fBottom != camera->m_kViewFrustum.m_fBottom ||
        m_kViewFrustum.m_fNear != camera->m_kViewFrustum.m_fNear ||
        m_kViewFrustum.m_fFar != camera->m_kViewFrustum.m_fFar ||
        m_kPort.m_left != camera->m_kPort.m_left ||
        m_kPort.m_right != camera->m_kPort.m_right ||
        m_kPort.m_top != camera->m_kPort.m_top ||
        m_kPort.m_bottom != camera->m_kPort.m_bottom ||
        m_fMinNearPlaneDist != camera->m_fMinNearPlaneDist ||
        m_fMaxFarNearRatio != camera->m_fMaxFarNearRatio ||
        m_fLODAdjust != camera->m_fLODAdjust)
    {
        return false;
    }
    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070DC20 XB1.2.1 0x826005F0 PC1.2 0x008D9330 PC1.1 0x00708320 PC1.0 0x00708500 XB1.0 ?.
void NiCamera::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiCamera::ms_RTTI.GetName()));
    pkStrings->Add(m_kViewFrustum.GetViewerString("m_kViewFrustum"));
    pkStrings->Add(m_kPort.GetViewerString("m_kPort"));
    pkStrings->Add(GetWorldDirection().GetViewerString("m_kWorldDir"));
    pkStrings->Add(GetWorldUpVector().GetViewerString("m_kWorldUp"));
    pkStrings->Add(GetWorldRightVector().GetViewerString("m_kWorldRight"));
    pkStrings->Add(NiGetViewerString("m_fMinNearPlaneDist",
        m_fMinNearPlaneDist));
    pkStrings->Add(NiGetViewerString("m_fMaxFarNearRatio",
        m_fMaxFarNearRatio));
}

// FUNCTION PC1.2.1 0x0070D2D0 XB1.2.1 0x825FF078 PC1.2 0x008D89E0 PC1.1 0x00707A80 PC1.0 0x00707C60 XB1.0 ?.

// FUNCTION PC1.2.1 0x00814320 XB1.2.1 0x8272F0B0 PC1.2 0x00823750 PC1.1 0x008BE710 PC1.0 0x008BE4F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0073A960 XB1.2.1 0x82636790 PC1.2 0x008FD980 PC1.1 0x007E17A0 PC1.0 0x007E16D0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070C190 XB1.2.1 0x825FEEE0 PC1.2 0x008D78A0 PC1.1 0x00706940 PC1.0 0x00706B30 XB1.0 ?.
void NiCamera::SetViewFrustum(const NiFrustum& kFrustum)
{
    m_kViewFrustum.m_fNear = kFrustum.m_fNear;

    float fMinNear = kFrustum.m_fFar / m_fMaxFarNearRatio;
    if (m_kViewFrustum.m_fNear < fMinNear)
        m_kViewFrustum.m_fNear = fMinNear;

    if (m_kViewFrustum.m_fNear < m_fMinNearPlaneDist)
        m_kViewFrustum.m_fNear = m_fMinNearPlaneDist;

    m_kViewFrustum.m_fLeft   = kFrustum.m_fLeft;
    m_kViewFrustum.m_fRight  = kFrustum.m_fRight;
    m_kViewFrustum.m_fTop    = kFrustum.m_fTop;
    m_kViewFrustum.m_fBottom = kFrustum.m_fBottom;
    m_kViewFrustum.m_fFar    = kFrustum.m_fFar;
    m_kViewFrustum.m_bOrtho  = kFrustum.m_bOrtho;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070C720 XB1.2.1 0x825FF758 PC1.2 0x008D7E30 PC1.1 0x00706ED0 PC1.0 0x007070C0 XB1.0 ?.
void NiCamera::ScreenSpaceBoundBound(const NiBound& kSBound, NiPoint3& kMinBound, NiPoint3& kMaxBound, float fZeroTolerance) const
{
    NiPoint3 kCenter = kSBound.GetCenter();
    float fRadius = kSBound.GetRadius();
    NiPoint3 kCSmLoc = kCenter - m_kWorld.m_Translate;
    
    // Z bounds
    float fInvFmN = 1.0f / (m_kViewFrustum.m_fFar - m_kViewFrustum.m_fNear);
    float fMinZ = kCSmLoc.Dot(GetWorldDirection()) - m_kViewFrustum.m_fNear;
    float fMaxZ = fMinZ + fRadius;
    fMinZ -= fRadius;
    
    if (m_kViewFrustum.m_bOrtho)
    {
        kMinBound.z = 0.0f;
        kMaxBound.z = 0.0f;
    }
    else
    {
        kMinBound.z = fMinZ * fInvFmN;
        kMaxBound.z = fMaxZ * fInvFmN;
    }

    // min X kBound
    NiPoint3 kSphereRight = fRadius*kCSmLoc.UnitCross(GetWorldUpVector());
    NiPoint3 kTmp = kCenter - kSphereRight;
    float fW = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] + kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (fW > fZeroTolerance)
    {
        kMinBound.x = (kTmp.x * m_aafWorldToCam[0][0] +
            kTmp.y * m_aafWorldToCam[0][1] + kTmp.z * m_aafWorldToCam[0][2] +
            m_aafWorldToCam[0][3]) / fW;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    // max X kBound
    kTmp = kCenter + kSphereRight;
    fW = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] + kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (fW > fZeroTolerance)
    {
        kMaxBound.x = (kTmp.x * m_aafWorldToCam[0][0] +
            kTmp.y * m_aafWorldToCam[0][1] + kTmp.z * m_aafWorldToCam[0][2] +
            m_aafWorldToCam[0][3]) / fW;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    // min Y kBound
    NiPoint3 sphereUp = fRadius * GetWorldRightVector().UnitCross(kCSmLoc);
    kTmp = kCenter - sphereUp;
    fW = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] + kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (fW > fZeroTolerance)
    {
        kMinBound.y = (kTmp.x * m_aafWorldToCam[1][0] +
            kTmp.y * m_aafWorldToCam[1][1] + kTmp.z * m_aafWorldToCam[1][2] +
            m_aafWorldToCam[1][3]) / fW;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    // max Y kBound
    kTmp = kCenter + sphereUp;
    fW = kTmp.x * m_aafWorldToCam[3][0] +
        kTmp.y * m_aafWorldToCam[3][1] + kTmp.z * m_aafWorldToCam[3][2] +
        m_aafWorldToCam[3][3];
    if (fW > fZeroTolerance)
    {
        kMaxBound.y = (kTmp.x * m_aafWorldToCam[1][0] +
            kTmp.y * m_aafWorldToCam[1][1] + kTmp.z * m_aafWorldToCam[1][2] +
            m_aafWorldToCam[1][3] ) / fW;
    }
    else
    {
        kMinBound.x = kMinBound.y = -1.0f; 
        kMaxBound.x = kMaxBound.y = 1.0f; 
        
        if (kMinBound.z < 0.0f)
        {
            kMinBound.z = 0.0f;
            if (kMaxBound.z < 0.0f)
                kMaxBound.z = 0.0f;
            else if (kMaxBound.z > 1.0f)
                kMaxBound.z = 1.0f;
        }
        else if (kMaxBound.z > 1.0f)
        {
            kMaxBound.z = 1.0f;
            if (kMinBound.z > 1.0f)
                kMinBound.z = 1.0f;
        }
        return;
    }
    
    if (kMinBound.x < -1.0f)
    {
        kMinBound.x = -1.0f;
        if (kMaxBound.x < -1.0f)
            kMaxBound.x = -1.0f;
        else if (kMaxBound.x > 1.0f)
            kMaxBound.x = 1.0f;
    }
    else if (kMaxBound.x > 1.0f)
    {
        kMaxBound.x = 1.0f;
        if (kMinBound.x > 1.0f)
            kMinBound.x = 1.0f;
    }
    
    if (kMinBound.y < -1.0f)
    {
        kMinBound.y = -1.0f;
        if (kMaxBound.y < -1.0f)
            kMaxBound.y = -1.0f;
        else if (kMaxBound.y > 1.0f)
            kMaxBound.y = 1.0f;
    }
    else if (kMaxBound.y > 1.0f)
    {
        kMaxBound.y = 1.0f;
        if (kMinBound.y > 1.0f)
            kMinBound.y = 1.0f;
    }
    
    if (kMinBound.z < 0.0f)
    {
        kMinBound.z = 0.0f;
        if (kMaxBound.z < 0.0f)
            kMaxBound.z = 0.0f;
        else if (kMaxBound.z > 1.0f)
            kMaxBound.z = 1.0f;
    }
    else if (kMaxBound.z > 1.0f)
    {
        kMaxBound.z = 1.0f;
        if (kMinBound.z > 1.0f)
            kMinBound.z = 1.0f;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070C230 XB1.2.1 0x825FF440 PC1.2 0x008D7940 PC1.1 0x007069D0 PC1.0 0x00706BC0 XB1.0 ?.
bool NiCamera::FitNearAndFarToBound(const NiBound& kBound)
{
    const NiPoint3& kCenter = kBound.GetCenter();
    
    // these are signed distances
    float fDistToCenter = (kCenter - m_kWorld.m_Translate) *
        GetWorldDirection();

    float fMinDist = fDistToCenter - kBound.GetRadius();
    float fMaxDist = fDistToCenter + kBound.GetRadius();

    if (fMaxDist <= 0.0f)
        return false;

    float fMinMinDist = fMaxDist / m_fMaxFarNearRatio;
    if (fMinDist < fMinMinDist)
        fMinDist = fMinMinDist;

    if (fMinDist < m_fMinNearPlaneDist)
        fMinDist = m_fMinNearPlaneDist;

    m_kViewFrustum.m_fNear = fMinDist;
    m_kViewFrustum.m_fFar = fMaxDist;

    UpdateWorldData();
    UpdateWorldBound();

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-=NiMatrix3).
// FUNCTION PC1.2.1 0x0070C340 XB1.2.1 0x825FF0D8 PC1.2 0x008D7A50 PC1.1 0x00706AD0 PC1.0 0x00706CC0 XB1.0 ?.
bool NiCamera::LookAtWorldPoint(const NiPoint3& kWorldPt, const NiPoint3& kWorldUp)
{
    NiPoint3 kDir = GetWorldLocation() - kWorldPt;
    if (kDir.SqrLength() < 1e-10f)
        return false;

    kDir.Unitize();

    NiPoint3 kRight = kWorldUp.UnitCross(kDir);

    // will either be unit length or zero
    if (kRight.SqrLength() < 0.5f)
        return false;

    NiPoint3 kUp = kDir.UnitCross(kRight);

    // will either be unit length or zero
    if (kUp.SqrLength() < 0.5f)
        return false;

    // Directly create the rotation matrix using column vectors
    NiMatrix3 kRot(-kDir, kUp, kRight);
    NiNode* pkParent = GetParent();
    if (pkParent)
        kRot = pkParent->GetWorldRotate().TransposeTimes(kRot);

    SetRotate(kRot);
    UpdateWorldData();
    UpdateWorldBound();

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0070D300 XB1.2.1 ? PC1.2 0x008D8A10 PC1.1 0x00707AA0 PC1.0 0x00707C80 XB1.0 ?.
bool NiCamera::WindowPointToRay(long lWx, long lWy, NiPoint3& kOrigin, NiPoint3& kDir) const
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!pkRenderer)
        return false;
    float fBx;
    float fBy;
    bool bConverted = pkRenderer->MapWindowPointToBufferPoint(lWx, lWy, fBx, fBy);
    if (!bConverted)
        return false;
    if (!(fBx > m_kPort.m_right) && !(fBx < m_kPort.m_left) &&
        !(fBy > m_kPort.m_top) && !(fBy < m_kPort.m_bottom))
    {
        float fPy = (fBy - m_kPort.m_bottom) / (m_kPort.m_top - m_kPort.m_bottom);
        float fPx = (fBx - m_kPort.m_left) / (m_kPort.m_right - m_kPort.m_left);
        float fVy = fPy * (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom) + m_kViewFrustum.m_fBottom;
        float fVx = fPx * (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft) + m_kViewFrustum.m_fLeft;
        BuildRay(fVx, fVy, kOrigin, kDir);
        return true;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00708B40 XB1.2.1 0x825F3408 PC1.2 0x008D41E0 PC1.1 0x007078B0 PC1.0 0x006FE850 XB1.0 ?.
bool BSCubeMapCamera::RegisterStreamables(NiStream& stream)
{
    return NiAVObject::RegisterStreamables(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070CC90 XB1.2.1 0x825FFB68 PC1.2 0x008D83A0 PC1.1 0x00707440 PC1.0 0x00707630 XB1.0 ?.
void NiCamera::WorldToCameraMatrix()
{
    NiPoint3 kLoc = GetWorldLocation();
    NiPoint3 worldDir = GetWorldDirection();
    NiPoint3 worldUp = GetWorldUpVector();
    NiPoint3 kRVector = GetWorldRightVector();
    float v03 = -kRVector.Dot(kLoc);
    float v13 = -worldUp.Dot(kLoc);
    float v23 = -worldDir.Dot(kLoc);
    float fRpL = m_kViewFrustum.m_fRight + m_kViewFrustum.m_fLeft;
    float fTpB = m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom;
    float fRmL = 1.0f / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    float fTmB = 1.0f / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
    float fFmN = 1.0f / (m_kViewFrustum.m_fFar - m_kViewFrustum.m_fNear);
    if (m_kViewFrustum.m_bOrtho)
    {
        float p00 = 2.0f * fRmL;
        float p03 = fRpL / fRmL;
        float p11 = 2.0f * fTmB;
        float p13 = fTpB / fTmB;
        float p22 = 1.0f / fFmN;
        float p23 = -m_kViewFrustum.m_fNear * p22;
        m_aafWorldToCam[0][0] = p00 * kRVector.x;
        m_aafWorldToCam[0][1] = p00 * kRVector.y;
        m_aafWorldToCam[0][2] = p00 * kRVector.z;
        m_aafWorldToCam[0][3] = p00 * v03 + p03;
        m_aafWorldToCam[1][0] = p11 * worldUp.x;
        m_aafWorldToCam[1][1] = p11 * worldUp.y;
        m_aafWorldToCam[1][2] = p11 * worldUp.z;
        m_aafWorldToCam[1][3] = p11 * v13 + p13;
        m_aafWorldToCam[2][0] = p22 * worldDir.x;
        m_aafWorldToCam[2][1] = p22 * worldDir.y;
        m_aafWorldToCam[2][2] = p22 * worldDir.z;
        m_aafWorldToCam[2][3] = p22 * v23 + p23;
        m_aafWorldToCam[3][0] = 0;
        m_aafWorldToCam[3][1] = 0;
        m_aafWorldToCam[3][2] = 0;
        m_aafWorldToCam[3][3] = 1;
    }
    else
    {
        float p00 = 2.0f * fRmL;
        float p02 = -fRpL * fRmL;
        float p11 = 2.0f * fTmB;
        float p12 = -fTpB * fTmB;
        float p22 = m_kViewFrustum.m_fFar * fFmN;
        float p23 = -m_kViewFrustum.m_fNear * p22;
        m_aafWorldToCam[0][0] = p00 * kRVector.x + p02 * worldDir.x;
        m_aafWorldToCam[0][1] = p00 * kRVector.y + p02 * worldDir.y;
        m_aafWorldToCam[0][2] = p00 * kRVector.z + p02 * worldDir.z;
        m_aafWorldToCam[0][3] = p00 * v03 + p02 * v23;
        m_aafWorldToCam[1][0] = p11 * worldUp.x + p12 * worldDir.x;
        m_aafWorldToCam[1][1] = p11 * worldUp.y + p12 * worldDir.y;
        m_aafWorldToCam[1][2] = p11 * worldUp.z + p12 * worldDir.z;
        m_aafWorldToCam[1][3] = p11 * v13 + p12 * v23;
        m_aafWorldToCam[2][0] = p22 * worldDir.x;
        m_aafWorldToCam[2][1] = p22 * worldDir.y;
        m_aafWorldToCam[2][2] = p22 * worldDir.z;
        m_aafWorldToCam[2][3] = p22 * v23 + p23;
        m_aafWorldToCam[3][0] = worldDir.x;
        m_aafWorldToCam[3][1] = worldDir.y;
        m_aafWorldToCam[3][2] = worldDir.z;
        m_aafWorldToCam[3][3] = v23;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070C4D0 XB1.2.1 ? PC1.2 0x008D7BE0 PC1.1 0x00706C50 PC1.0 0x00706E40 XB1.0 ?.
void NiCamera::BuildRay(float x, float y, NiPoint3& origin, NiPoint3& direction) const
{
    if (m_kViewFrustum.m_bOrtho)
    {
        direction = GetWorldDirection();
        direction.Unitize();
        NiPoint3 up = GetWorldUpVector();
        NiPoint3 upScaled = y * up;
        NiPoint3 right = GetWorldRightVector();
        NiPoint3 rightScaled = x * right;
        NiPoint3 sum = m_kWorld.m_Translate + rightScaled;
        origin = sum + upScaled;
    }
    else
    {
        NiPoint3 up = GetWorldUpVector();
        NiPoint3 upScaled = y * up;
        NiPoint3 right = GetWorldRightVector();
        NiPoint3 rightScaled = right * x;
        NiPoint3 forward = GetWorldDirection();
        NiPoint3 sum = forward + rightScaled;
        direction = sum + upScaled;
        direction.Unitize();
        origin = m_kWorld.m_Translate;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070D730 XB1.2.1 0x826009D0 PC1.2 0x008D8E40 PC1.1 0x00707E80 PC1.0 0x00708060 XB1.0 ?.
NiObject* NiCamera::CreateObject()
{
    return new NiCamera;
}

// FUNCTION PC1.2.1 0x00708B60 XB1.2.1 ? PC1.2 0x008D4200 PC1.1 0x006FE670 PC1.0 0x006FE870 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiNode * >;
// FUNCTION PC1.2.1 0x00709F20 XB1.2.1 ? PC1.2 0x008D5670 PC1.1 0x007004E0 PC1.0 0x00700740 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiDynamicEffect * >;

// Name src: Gamebryo 2.0. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00708B40 XB1.2.1 ? PC1.2 F0x008D41E0 PC1.1 F0x007078B0 PC1.0 F0x006FE850 XB1.0 ?.
bool NiCamera::RegisterStreamables(NiStream& kStream)
{
    return NiAVObject::RegisterStreamables(kStream);
}
