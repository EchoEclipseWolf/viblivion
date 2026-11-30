// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiGeometry.cpp).
#include <assert.h>
#include "BSShader/TallGrassTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Types.h"

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 NiGeometryRightMultiply(const NiPoint3& point,
    const NiMatrix3& matrix)
{
    return matrix.Transpose() * point;
}

// INIT PC1.2.1 0x00A0A020 XB1.2.1 ? PC1.2 0x00A06030 PC1.1 0x009DD700 PC1.0 0x009CC0B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD5C XB1.2.1 0x82A85584 PC1.2 0x00BA4C5C PC1.1 0x00B63040 PC1.0 0x00B493C0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiGeometry, NiAVObject);

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007227A0 XB1.2.1 0x82617C58 PC1.2 0x008EE0C0 PC1.1 0x00741440 PC1.0 0x007415D0 XB1.0 ?.
void NiGeometry::OnVisible(NiCullingProcess& kCuller)
{
    kCuller.Append(*this);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722B30 XB1.2.1 0x82618658 PC1.2 0x008EE450 PC1.1 0x00741790 PC1.0 0x00741920 XB1.0 ?.
void NiGeometry::UpdatePropertiesDownward(NiPropertyState* pkParentState)
{
    m_spPropertyState = PushLocalProperties(pkParentState, true);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722C00 XB1.2.1 0x82617D58 PC1.2 0x008EE520 PC1.1 0x00741850 PC1.0 0x007419E0 XB1.0 ?.
void NiGeometry::UpdateEffectsDownward(NiDynamicEffectState* pkParentState)
{
    if (pkParentState)
    {
        m_spEffectState = pkParentState;
    }
    else
    {
        // DO NOT change the cached effect state - there is no point in
        // ever having this be NULL - all NULL's are the same as-is
        m_spEffectState = NULL;   
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722C60 XB1.2.1 0x82617D70 PC1.2 0x008EE580 PC1.1 0x007418D0 PC1.0 0x00741A60 XB1.0 ?.
void NiGeometry::ApplyTransform(const NiMatrix3& kMat, const NiPoint3& kTrn, bool bOnLeft)
{
    // The model data is transformed on the spot rather than hanging onto
    // kMat and kTrn and using them in the UpdateWorldData each click.

    unsigned short usVertices = m_spModelData->GetActiveVertexCount();
    NiPoint3* pkVertex = m_spModelData->GetVertices();
    NiPoint3* pkNormal = m_spModelData->GetNormals();
    unsigned short i;

    if (bOnLeft)
    {
        // We need to commute the matrices again as described in the NiNode
        // version of ApplyTransform.
        NiMatrix3 kM1 = m_kLocal.m_Rotate.TransposeTimes(kMat 
            * m_kLocal.m_Rotate);
        NiPoint3 kT1 = ((kMat * m_kLocal.m_Translate + kTrn 
            - m_kLocal.m_Translate) * m_kLocal.m_Rotate) / m_kLocal.m_fScale;

        if (pkVertex)
        {
            for (i = 0; i < usVertices; i++)
                pkVertex[i] = kT1 + kM1 * pkVertex[i];
        }
        if (pkNormal)
        {
            NiMatrix3 kInvM1;
            kM1.Inverse(kInvM1);
            for (i = 0; i < usVertices; i++)
                pkNormal[i] = pkNormal[i]*kInvM1;
        }
    }
    else
    {
        if (pkVertex)
        {
            for (i = 0; i < usVertices; i++)
                pkVertex[i] = kTrn + kMat * pkVertex[i];
        }
        if (pkNormal)
        {
            NiMatrix3 kInvMat;
            kMat.Inverse(kInvMat);
            for (i = 0; i < usVertices; i++)
                pkNormal[i] = pkNormal[i] * kInvMat;
        }
    }

    m_spModelData->GetBound().ComputeFromData(usVertices, pkVertex);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722FC0 XB1.2.1 0x82618828 PC1.2 0x008EE8E0 PC1.1 0x00741C20 PC1.0 0x00741DB0 XB1.0 ?.
void NiGeometry::PurgeRendererData(NiRenderer* pkRenderer)
{
    NiAVObject::PurgeRendererData(pkRenderer);

    pkRenderer->PurgeGeometryData(m_spModelData);

    if (m_spSkinInstance)
    {
        pkRenderer->PurgeSkinInstance(m_spSkinInstance);
        pkRenderer->PurgeSkinPartitionRendererData(
            m_spSkinInstance->GetSkinPartition());
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00723050 XB1.2.1 0x826188B8 PC1.2 0x008EE970 PC1.1 0x00741CA0 PC1.0 0x00741E30 XB1.0 ?.
void NiGeometry::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObject::ProcessClone(kCloning);
    NiObject* pkClone;
    kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiGeometry* clone = static_cast<NiGeometry*>(pkClone);

    if (m_spSkinInstance != NULL)
    {
        if (kCloning.m_pkCloneMap->GetAt(m_spSkinInstance, pkClone))
        {
            clone->m_spSkinInstance = static_cast<NiSkinInstance*>(pkClone);
        }
        else
        {
            clone->m_spSkinInstance = static_cast<NiSkinInstance*>(
                m_spSkinInstance->CreateClone(kCloning));
            m_spSkinInstance->ProcessClone(kCloning);
        }
    }

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiAVObject::PropertyStateCrit.Lock();  // 1.2 addition
#endif
    if (m_spShader)
    {
        bool isBaseShader = m_spShader->GetRTTI() == &NiShader::ms_RTTI;
        if (isBaseShader)
        {
            NiShader* shader = new NiShader;
            shader->SetName(m_spShader->GetName());
            shader->SetImplementation(m_spShader->GetImplementation());
            clone->m_spShader = shader;
        }
        else
        {
            clone->SetShader(m_spShader);
            m_spShader->SetupGeometry(clone);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            NiPointer<NiPropertyState> source = m_spPropertyState;
            clone->m_spPropertyState = clone->PushLocalProperties(
                new NiPropertyState(*source), false);
            source = 0;
#else
            // 1.0/1.1: the lock only covers the property-state copy.
            NiAVObject::PropertyStateCrit.Lock();
            NiPointer<NiPropertyState> source = m_spPropertyState;
            clone->m_spPropertyState = clone->PushLocalProperties(
                new NiPropertyState(*source), false);
            NiAVObject::PropertyStateCrit.Unlock();
#endif
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiAVObject::PropertyStateCrit.Unlock();
#endif
}


// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722F00 XB1.2.1 0x826186F8 PC1.2 0x008EE820 PC1.1 0x00741B60 PC1.0 0x00741CF0 XB1.0 ?.
void NiGeometry::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    // Sets the selective update flags the same as NiAVObject does,
    // except checks to see if geometry is skinned.  If it is, then
    // bSelectiveUpdateTransforms and bSelectiveUpdate are set to true,
    // and bRigid is returned as false.

    NiAVObject::SetSelectiveUpdateFlags(bSelectiveUpdate, 
        bSelectiveUpdateTransforms, bRigid);

    if (GetSkinInstance() != NULL)
    {
        SetSelectiveUpdateTransforms(true);
        bSelectiveUpdate = true;
        SetSelectiveUpdate(bSelectiveUpdate);
        bRigid = false;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007232B0 XB1.2.1 0x82618AD8 PC1.2 0x008EEBD0 PC1.1 0x00741EE0 PC1.0 0x00742070 XB1.0 ?.
void NiGeometry::PostLinkObject(NiStream& kStream)
{
    NiAVObject::PostLinkObject(kStream);
    if (!m_spShader)
        return;
    NiPointer<NiShader> shader = m_spShader;
    NiShaderFactory::AttachShaderByName(this, shader->GetName(),
        shader->GetImplementation());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007616D0 XB1.2.1 ? PC1.2 0x008FB380 PC1.1 0x00499B30 PC1.0 0x004CD130 XB1.0 ?.
NiGeometry* NiGeometry::IsGeometry()
{
    return this;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00723620 XB1.2.1 0x82618D48 PC1.2 0x008EEF60 PC1.1 0x00742250 PC1.0 0x007423E0 XB1.0 ?.
void NiGeometry::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);
    pkStrings->Add(
        NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("GeomData", GetModelData()));
    if (m_spShader != NULL)
        pkStrings->Add(NiGetViewerString("shader", m_spShader->GetRTTI()->GetName()));
    if (m_spSkinInstance && m_spSkinInstance->GetSkinPartition())
        pkStrings->Add(NiGetViewerString("skin partitions",
            m_spSkinInstance->GetSkinPartition()->GetPartitionCount()));
}

// Donor NiGeometry exposes a broad model-data/material API.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722A50 XB1.2.1 0x826185E0 PC1.2 0x008EE370 PC1.1 0x00741670 PC1.0 0x00741800 XB1.0 ?.
void NiGeometry::SetModelData(NiGeometryData* pkModelData)
{
    assert(pkModelData);
    if (!pkModelData)
        return;

    if (m_spCollisionObject)
    {
        m_spCollisionObject->RecreateWorldData();
        m_spCollisionObject->UpdateWorldData();
    }

    m_spModelData = pkModelData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722A90 XB1.2.1 0x82617C68 PC1.2 0x008EE3B0 PC1.1 0x007416E0 PC1.0 0x00741870 XB1.0 ?.
void NiGeometry::CalculateNormals()
{
    m_spModelData->CalculateNormals();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00722AA0 XB1.2.1 0x82617C80 PC1.2 0x008EE3C0 PC1.1 0x007416F0 PC1.0 0x00741880 XB1.0 ?.
void NiGeometry::UpdateWorldBound()
{
    const NiBound oldBound = m_kWorldBound;
    if (m_spSkinInstance != NULL)
    {
        // In the case of skinned characters, the model data's bound is not
        // accurate because the bones will modify it, so it should not get
        // read nor written.
        NiBound kBound;
        m_spSkinInstance->UpdateModelBound(kBound);
        m_kWorldBound.Update(kBound, m_kWorld);
    }
    else
    {
        NiBound& kBound = m_spModelData->GetBound();
        m_kWorldBound.Update(kBound, m_kWorld);
    }

    bool bTrackBound = (m_uFlags >> 7) & 1;
    if (bTrackBound)
    {
        if (m_kWorldBound == oldBound)
            m_uFlags |= 0x80;
        else
            m_uFlags &= ~0x80;
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00722810 XB1.2.1 0x82618348 PC1.2 0x008EE130 PC1.1 0x007414B0 PC1.0 0x00741640 XB1.0 ?.
NiGeometry::NiGeometry() : m_spModelData(0)
{
    /* */
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x007227B0 XB1.2.1 0x826182B0 PC1.2 0x008EE0D0 PC1.1 0x00741450 PC1.0 0x007415E0 XB1.0 ?.
NiGeometry::NiGeometry(NiGeometryData* pkModelData)
    : m_spModelData(pkModelData)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+pkRenderer&&; NiRenderer::CAPS_HARDWARESKINNING -> 2).
// FUNCTION PC1.2.1 0x00722F40 XB1.2.1 0x82618750 PC1.2 0x008EE860 PC1.1 0x00741BA0 PC1.0 0x00741D30 XB1.0 ?.
void NiGeometry::CalculateConsistency(bool bTool)
{
    NiGeometryData::Consistency eConsistency = NiGeometryData::STATIC;

    NiTimeController* pkController = GetControllers();
    while (pkController)
    {
        if (pkController->IsVertexController())
        {
            eConsistency = NiGeometryData::VOLATILE;
            break;
        }

        pkController = pkController->GetNext();
    }

    // Check for software skinning
    NiSkinInstance* pkSkin = GetSkinInstance();
    if (pkSkin)
    {
        if (bTool)
        {
            // If called from a tool, we only have whether or not the object
            // contains partitions to determine whether or not the object
            // will be skinned in hardware.
            if (!pkSkin->GetSkinPartition())
            {
                eConsistency = NiGeometryData::VOLATILE;
            }
        }
        else
        {
            // If called from the game itself, the hardware can also be 
            // queried to determine whether the object will be skinned
            // in hardware.
            if (pkSkin->GetSkinPartition())
            {
                NiRenderer* pkRenderer = NiRenderer::GetRenderer();
                if (pkRenderer && (pkRenderer->GetFlags() & 2) == 0)
                {
                    eConsistency = NiGeometryData::VOLATILE;
                }
            }
            else
            {
                eConsistency = NiGeometryData::VOLATILE;
            }
        }
    }

    m_spModelData->SetConsistency(eConsistency);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723020 XB1.2.1 0x826180C8 PC1.2 0x008EE940 PC1.1 0x00741C70 PC1.0 0x00741E00 XB1.0 ?.
void NiGeometry::CopyMembers(NiGeometry* pkDest, NiCloningProcess& kCloning)
{
    pkDest->SetModelData(m_spModelData);
    NiAVObject::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (pGeom -> pkGeom; pGeom -> pkGeom; pGeom -> pkGeom; pGeom -> pkGeom).
// FUNCTION PC1.2.1 0x00723440 XB1.2.1 0x826181A8 PC1.2 0x008EED60 PC1.1 0x00742070 PC1.0 0x00742200 XB1.0 ?.
bool NiGeometry::IsEqual(NiObject* pkObject)
{
    if (!NiAVObject::IsEqual(pkObject))
        return false;

    NiGeometry* pkGeom = (NiGeometry*) pkObject;

    if ((m_spSkinInstance == NULL) != (pkGeom->m_spSkinInstance == NULL))
        return false;

    if (m_spSkinInstance != NULL && 
        !m_spSkinInstance->IsEqual(pkGeom->m_spSkinInstance))
    {
        return false;
    }
    
    return m_spModelData->IsEqual(pkGeom->m_spModelData);
}

template <class T0, class T1> class NiTListBase;
// Name src: EXE.
// FUNCTION PC1.2.1 0x00740700 XB1.2.1 0x82628F80 PC1.2 0x008EEDD0 PC1.1 0x007A1F00 PC1.0 0x007A20B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007493B0 XB1.2.1 ? PC1.2 0x0090EA50 PC1.1 0x0072F700 PC1.0 0x0072F940 XB1.0 ?.

// FUNCTION PC1.2.1 0x00719AD0 XB1.2.1 ? PC1.2 0x00873B00 PC1.1 0x00769A00 PC1.0 0x00769CF0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00722850 XB1.2.1 0x826183A0 PC1.2 0x008EE170 PC1.1 0x007414F0 PC1.0 0x00741680 XB1.0 ?.
NiGeometry::~NiGeometry()
{
    NiShaderFactory::DetachShaderByGeometry(this);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiAVObject::PropertyStateCrit.Lock();
    m_spPropertyState = 0;
    NiAVObject::PropertyStateCrit.Unlock();
#endif
    m_spModelData = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007234B0 XB1.2.1 0x82618BE0 PC1.2 0x008EEDF0 PC1.1 0x007420F0 PC1.0 0x00742280 XB1.0 ?.
void NiGeometry::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spModelData
    kStream.ReadLinkID();   // m_spSkinInstance

    // NiShader support - version 5.0.0.20
    if (kStream.GetFileVersion() >= NiStream::GetVersion(5, 0, 0, 21))
    {
        NiBool bShader = false;

        NiStreamLoadBinary(kStream, bShader);
#if defined(WIN32) || defined(_XBOX)
        if (bShader)
        {
            // Just load the name and implementation here.
            // We will resolve it in the post-link to avoid
            // potential issues with file-caching.
            m_spShader = new NiShader();
            assert(m_spShader);

            m_spShader->LoadBinary(kStream);
        }
#else
		if (bShader)
		{
			kStream.LoadShaderToGarbageBin();
		}
#endif  //#if defined(WIN32) || defined(_XBOX)
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723350 XB1.2.1 0x82618B80 PC1.2 0x008EEC70 PC1.1 0x00741F80 PC1.0 0x00742110 XB1.0 ?.
void NiGeometry::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    // link the shared data
    m_spModelData = (NiGeometryData*) kStream.GetObjectFromLinkID();

    m_spSkinInstance = (NiSkinInstance*) 
        kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723400 XB1.2.1 0x82618110 PC1.2 0x008EED20 PC1.1 0x00742030 PC1.0 0x007421C0 XB1.0 ?.
bool NiGeometry::RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;

    m_spModelData->RegisterStreamables(kStream);

    if (m_spSkinInstance != NULL)
    {
        m_spSkinInstance->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723590 XB1.2.1 0x82618CB0 PC1.2 0x008EEED0 PC1.1 0x007421C0 PC1.0 0x00742350 XB1.0 ?.
void NiGeometry::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    kStream.SaveLinkID(m_spModelData);
    kStream.SaveLinkID(m_spSkinInstance);

    // NiShader support - version 5.0.0.21
    NiBool bShader = false;
#ifdef WIN32
    if (m_spShader && m_spShader->GetName())
        bShader = true;
#endif

    NiStreamSaveBinary(kStream, bShader);
#ifdef WIN32
    if (bShader)
        m_spShader->SaveBinary(kStream);
#endif
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00722A10 XB1.2.1 0x826185C8 PC1.2 0x008EE330 PC1.1 0x00741630 PC1.0 0x007417C0 XB1.0 ?.
void NiGeometry::RenderImmediate(NiRenderer* pkRenderer)
{
    pkRenderer->m_pkCurrProp = m_spPropertyState;
    pkRenderer->m_pkCurrEffects = m_spEffectState;
    for (NiTimeController* controller = m_spControllers; controller;
        controller = controller->GetNext())
        controller->OnPreDisplay();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00722A10 XB1.2.1 ? PC1.2 F0x008EE330 PC1.1 F0x00741630 PC1.0 F0x007417C0 XB1.0 ?.
void NiGeometry::OnlyRenderImmediate(NiRenderer* pkRenderer)
{
    pkRenderer->m_pkCurrProp = m_spPropertyState;
    pkRenderer->m_pkCurrEffects = m_spEffectState;
    for (NiTimeController* controller = m_spControllers; controller;
        controller = controller->GetNext())
        controller->OnPreDisplay();
}


// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetAdditionalGeometryData(
    NiAdditionalGeometryData* pkData)
{
    assert(m_spModelData);
    m_spModelData->SetAdditionalGeometryData(pkData);
}
