// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBRoot.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <intrin.h>
#include <string.h>

// GLOBAL PC1.2.1 0x00BA9AC4 XB1.2.1 0x82AEDF6C PC1.2 0x00B3C280 PC1.1 0x00B00660 PC1.0 0x00AE69A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
bool NiCollisionData::ms_bComputeWorldVelocity = false;

void NiCollisionDataSaveEnumRaw(NiBinaryStream* stream, const int* value);

// Name src: inferred.
// FUNCTION PC1.2.1 0x0096DE60 XB1.2.1 ? PC1.2 0x006CF100 PC1.1 - PC1.0 - XB1.0 ?.
void NiCollisionDataLoadEnum(
    NiStream& stream, int* value)
{
    NiCollisionDataLoadEnumRaw(&stream.Istr(), value);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0096DE80 XB1.2.1 ? PC1.2 0x006CF140 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionDataSaveEnum(
    NiStream& stream, const int* value)
{
    NiCollisionDataSaveEnumRaw(&stream.Ostr(), value);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096D7F0 XB1.2.1 0x828999C8 PC1.2 0x006CEA90 PC1.1 0x006B43D0 PC1.0 0x006B4240 XB1.0 ?.
NiCollisionData::NiCollisionData() : NiCollisionObject(0)
{
    m_pkWorldVertex = 0;
    m_pkWorldNormal = 0;
    m_bWorldVerticesNeedUpdate = false;
    m_bWorldNormalsNeedUpdate = false;
    m_kLocalVelocity = NiPoint3::ZERO;
    m_kWorldVelocity = NiPoint3::ZERO;
    m_ePropagationMode = PROPAGATE_ALWAYS;
    m_eCollisionMode = NOTEST;
    m_pkModelABV = 0;
    m_pkWorldABV = 0;
    m_pkOBBRoot = 0;
    m_usNumTriangles = 0;
    m_pfnCollideCallback = 0;
    m_pvCollideCallbackData = 0;
    m_bAuxCallbacks = false;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiCollisionData::NiCollisionData(NiAVObject* object) : NiCollisionObject(object)
{
    m_pkWorldVertex = 0;
    m_pkWorldNormal = 0;
    m_bWorldVerticesNeedUpdate = false;
    m_bWorldNormalsNeedUpdate = false;
    m_kLocalVelocity = NiPoint3::ZERO;
    m_kWorldVelocity = NiPoint3::ZERO;
    m_ePropagationMode = PROPAGATE_ALWAYS;
    m_eCollisionMode = NOTEST;
    m_pkModelABV = 0;
    m_pkWorldABV = 0;
    m_pkOBBRoot = 0;
    m_usNumTriangles = 0;
    m_pfnCollideCallback = 0;
    m_pvCollideCallbackData = 0;
    m_bAuxCallbacks = false;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096DB80 XB1.2.1 0x82899A90 PC1.2 0x006CEE20 PC1.1 0x006B46D0 PC1.0 0x006B4540 XB1.0 ?.
NiCollisionData::~NiCollisionData() throw()
{
    delete[] m_pkWorldVertex;
    delete[] m_pkWorldNormal;
    delete m_pkModelABV;
    delete m_pkWorldABV;
    DestroyOBB();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096D870 XB1.2.1 ? PC1.2 0x006CEB10 PC1.1 - PC1.0 - XB1.0 ?.
void NiCollisionData::DestroyOBB()
{
    delete m_pkOBBRoot;
    m_pkOBBRoot = 0;
}

// INIT PC1.2.1 0x00A160B0 XB1.2.1 ? PC1.2 0x009FFFF0 PC1.1 0x009D93F0 PC1.0 0x009C7DA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA9AC8 XB1.2.1 0x82AEDF70 PC1.2 0x00B3C284 PC1.1 0x00B00664 PC1.0 0x00AE69AC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiCollisionData, NiCollisionObject);
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short* NiTriShape::GetTriList() const
{
    return static_cast<NiTriShapeData*>((NiGeometryData*)m_spModelData)->GetTriList();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096DEC0 XB1.2.1 0x8289A330 PC1.2 0x006CF1A0 PC1.1 0x006B4A20 PC1.0 0x006B4890 XB1.0 ?.
void NiCollisionData::SetSceneGraphObject(NiAVObject* pkSceneObject)
{
    NiCollisionObject::SetSceneGraphObject(pkSceneObject);
    SetPrecacheAttributes(m_pkSceneObject, m_eCollisionMode);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096DBD0 XB1.2.1 ? PC1.2 0x006CEE70 PC1.1 0x006B4730 PC1.0 0x006B45A0 XB1.0 ?.
NiNode* NiCollisionData::FindAncestorWithCollisionData(NiAVObject* pkObj)
{
    if (pkObj == NULL)
        return NULL; 

    NiNode* pkParent = pkObj->GetParent();

    if (pkParent == NULL)
        return NULL;

    NiCollisionData* pkData = NiGetCollisionData(pkParent);

    if (pkData)
        return pkParent;

        return FindAncestorWithCollisionData(pkParent);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096DE20 XB1.2.1 0x8289A2B0 PC1.2 0x006CF0C0 PC1.1 - PC1.0 - XB1.0 ?.
void NiCollisionData::SetPrecacheAttributes(NiAVObject* pkObj,
    CollisionMode eMode)
{
    if (pkObj && pkObj->IsGeometry())
    {
        NiGeometryData* pkGeomData = static_cast<NiGeometry*>(pkObj)->GetModelData();
        if (pkGeomData)
        {
            if (eMode == USE_OBB || eMode == USE_TRI)
                pkGeomData->AddKeepFlags(0x33);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0096D930 XB1.2.1 0x82899C80 PC1.2 0x006CEBD0 PC1.1 0x006B44F0 PC1.0 0x006B4360 XB1.0 ?.
char* NiCollisionData::GetViewerString(const char* pcPrefix,
    CollisionMode eMode)
{
    unsigned int uiLen = static_cast<unsigned int>(strlen(pcPrefix)) + 17;
    char* pString = new char[uiLen];
    switch (eMode)
    {
    case USE_OBB: NiSprintf(pString, uiLen, "%s = USE_OBB", pcPrefix); break;
    case USE_TRI: NiSprintf(pString, uiLen, "%s = USE_TRI", pcPrefix); break;
    case USE_ABV: NiSprintf(pString, uiLen, "%s = USE_ABV", pcPrefix); break;
    case NOTEST: NiSprintf(pString, uiLen, "%s = NOTEST", pcPrefix); break;
    case USE_NIBOUND:
        NiSprintf(pString, uiLen, "%s = USE_NIBOUND", pcPrefix); break;
    default: NiSprintf(pString, uiLen, "%s = UNKNOWN!!!", pcPrefix); break;
    }
    return pString;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0096DA10 XB1.2.1 0x82899D60 PC1.2 0x006CECB0 PC1.1 0x006B45D0 PC1.0 0x006B4440 XB1.0 ?.
char* NiCollisionData::GetViewerString(const char* pcPrefix,
    PropagationMode eMode)
{
    unsigned int uiLen = static_cast<unsigned int>(strlen(pcPrefix)) + 32;
    char* pString = new char[uiLen];
    switch (eMode)
    {
    case PROPAGATE_ON_SUCCESS:
        NiSprintf(pString, uiLen, "%s = PROPAGATE_ON_SUCCESS", pcPrefix); break;
    case PROPAGATE_ON_FAILURE:
        NiSprintf(pString, uiLen, "%s = PROPAGATE_ON_FAILURE", pcPrefix); break;
    case PROPAGATE_ALWAYS:
        NiSprintf(pString, uiLen, "%s = PROPAGATE_ALWAYS", pcPrefix); break;
    case PROPAGATE_NEVER:
        NiSprintf(pString, uiLen, "%s = PROPAGATE_NEVER", pcPrefix); break;
    default: NiSprintf(pString, uiLen, "%s = UNKNOWN!!!", pcPrefix); break;
    }
    return pString;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiNode -> NiAVObject).
// FUNCTION PC1.2.1 0x0096DBF0 XB1.2.1 0x82899EF8 PC1.2 0x006CEE90 PC1.1 0x006B4760 PC1.0 0x006B45D0 XB1.0 ?.
void NiCollisionData::UpdateWorldData()
{   
    if (m_pkModelABV)
    {
        m_pkWorldABV->UpdateWorldData(*m_pkModelABV, 
            m_pkSceneObject->GetWorldTransform());
    }

    if (ms_bComputeWorldVelocity)
    {
        NiAVObject* pkParent = m_pkSceneObject->GetParent();

        if (pkParent)
        {
            NiAVObject* pkAncestorWithCD
                = FindAncestorWithCollisionData(m_pkSceneObject);

            NiCollisionData* pkParentData = NULL;

            if (pkAncestorWithCD)
                pkParentData = NiGetCollisionData(pkAncestorWithCD);
          
            if (pkParentData)
            {
                m_kWorldVelocity = pkParent->GetWorldRotate() 
                    * m_kLocalVelocity + pkParentData->GetWorldVelocity();
            }
            else
            {
                m_kWorldVelocity = pkParent->GetWorldRotate() 
                    * m_kLocalVelocity;
            }
        }
        else
        {
            m_kWorldVelocity = m_kLocalVelocity;
        }
    }

    MarkVerticesAsChanged();
    MarkNormalsAsChanged();
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096DEF0 XB1.2.1 0x8289A368 PC1.2 0x006CF1D0 PC1.1 0x006B4A60 PC1.0 0x006B48D0 XB1.0 ?.
void NiCollisionData::CreateOBB(int iBinSize)
{
    if (NiTriShape::IsKindOf(&NiTriShape::ms_RTTI, m_pkSceneObject))
    {
        if (!m_pkOBBRoot)
        {
            if (m_pkWorldVertex == NULL)
            {
                CreateWorldVertices();
                UpdateWorldVertices();
            }

            NiTriShape* pkShape = (NiTriShape*)m_pkSceneObject;

            m_pkOBBRoot = new NiOBBRoot(pkShape->GetTriangleCount(),
                pkShape->GetTriList(), pkShape->GetVertices(), 
                m_pkWorldVertex, iBinSize);
            assert(m_pkOBBRoot);
        }
    }
    else if (NiTriStrips::IsKindOf(&NiTriStrips::ms_RTTI, m_pkSceneObject))
    {
        if (!m_pkOBBRoot)
        {
            if (m_pkWorldVertex == NULL)
            {
                CreateWorldVertices();
                UpdateWorldVertices();
            }

            NiTriStrips* pkStrips = (NiTriStrips*)m_pkSceneObject;

            // NiOBBRoot constructor requires a TriShape style connectivity 
            // list, so create a temporary one.

            unsigned int i, j;
            unsigned int uiUsedTriangles = 0;
			unsigned int uiTriangles = pkStrips->GetTriangleCount();

            unsigned short* pTriList = new unsigned short[3 * uiTriangles];
            assert(pTriList != NULL);

            for (i = j = 0; i < uiTriangles; i++)
            {
                pkStrips->GetTriangleIndices(i, 
                    pTriList[j], pTriList[j + 1], pTriList[j + 2]);

                if (pTriList[j] == pTriList[j + 1] ||
                    pTriList[j] == pTriList[j + 2] ||
                    pTriList[j + 1] == pTriList[j + 2])
                    continue;

                j += 3;
                uiUsedTriangles++;
            }

            m_pkOBBRoot = new NiOBBRoot(uiUsedTriangles, pTriList, 
                pkStrips->GetVertices(), m_pkWorldVertex, iBinSize);
            assert(m_pkOBBRoot);

            NiFree(pTriList);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096D890 XB1.2.1 0x82899B48 PC1.2 0x006CEB30 PC1.1 0x006B4450 PC1.0 0x006B42C0 XB1.0 ?.
void NiCollisionData::SetModelSpaceABV(NiBoundingVolume* pkBV)
{
    // Remove any existing model and world ABVs
    delete m_pkModelABV;
    delete m_pkWorldABV;

    // NiCollisionData takes ownership of the input bounding volume
    m_pkModelABV = pkBV;

    if (m_pkModelABV)  
    {
        // Create world bounding volume 
        m_pkWorldABV = m_pkModelABV->Create();

        // m_pkSceneObject may not exist while cloning, so check for it.
        if (m_pkSceneObject)
        {
            // Make it current, since collidees might not get updated again.
            m_pkWorldABV->UpdateWorldData(*m_pkModelABV, 
                m_pkSceneObject->GetWorldTransform());
        }
    }
    else
    {
        m_pkWorldABV = NULL;
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0096DCD0 XB1.2.1 0x8289A070 PC1.2 0x006CEF70 PC1.1 0x006B4870 PC1.0 0x006B46E0 XB1.0 ?.
void NiCollisionData::CreateWorldVertices()
{
    NiTriBasedGeom* pkGeom = m_pkSceneObject ? m_pkSceneObject->IsTriBasedGeom() : 0;
    if (!pkGeom)
        return;

    if (!m_pkWorldVertex && pkGeom->GetVertexCount())
    {
        m_usNumVertices = pkGeom->GetVertexCount();
        m_pkWorldVertex = new NiPoint3[m_usNumVertices];
        m_bWorldVerticesNeedUpdate = true;
        m_usNumTriangles = pkGeom->GetTriangleCount();
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0096DD40 XB1.2.1 0x8289A130 PC1.2 0x006CEFE0 PC1.1 0x006B48F0 PC1.0 0x006B4760 XB1.0 ?.
void NiCollisionData::UpdateWorldVertices()
{
    NiGeometry* pkGeom = (m_pkSceneObject ? m_pkSceneObject->IsGeometry() : 0);
    if (!pkGeom)
        return;

    if (m_pkWorldVertex && m_bWorldVerticesNeedUpdate)
    {
        NiProcessorSpecificCode::TransformPoints(
			pkGeom->GetActiveVertexCount(),
			(const float*)pkGeom->GetVertices(),
            (float*)m_pkWorldVertex, &(pkGeom->GetWorldTransform()));

        m_bWorldVerticesNeedUpdate = false;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096D8F0 XB1.2.1 0x82899C10 PC1.2 0x006CEB90 PC1.1 0x006B44B0 PC1.0 0x006B4320 XB1.0 ?.
void NiCollisionData::Initialize(void* pkData)
{
    // Initialize in context of NiCollisionData is used only to convert
    // older Nif files.

    // Data is interpreted as (this, propagatemode, bool, kstream).
    size_t* puiArray = (size_t*)pkData;
    SetSceneGraphObject((NiAVObject*)puiArray[0]);

    // The m_ePropagateMode member no longer exist as it's functionality has
    // been split into 2 separate members:
    //   PropagationMode m_ePropagationMode;
    //   CollisionMode m_eCollisionMode;
    // for clarity and robustness. 
    // Hence, we store the value of the obsolete m_ePropagateMode member into
    // the new m_ePropagationMode member.  However, this value will need to be
    // "converted" to make since with the new system.  This step is done in
    // the convert function.
    SetPropagationMode((PropagationMode)puiArray[1]); 

    unsigned int uiCreateABVFromStream = puiArray[2];

    if (uiCreateABVFromStream)
    {
        NiBoundingVolume* pkBV 
            = NiBoundingVolume::CreateFromStream(*(NiStream*)puiArray[3]);

        SetModelSpaceABV(pkBV);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiCollisionData::RecreateWorldData()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096E0C0 XB1.2.1 0x8289A568 PC1.2 0x006CF3A0 PC1.1 0x006B4C30 PC1.0 0x006B4AA0 XB1.0 ?.
void NiCollisionData::Convert(UInt32 uiVersion, void* pkData)
{
    if (uiVersion < NiStream::GetVersion(10, 0, 1, 6))
    {
        // Convert old collision data to new collision data.

        // Prior to 10.0.1.6, there existed a m_ePropagateMode member 
        // whose functionality is now found in two separate enumerations.
        // We read the old defunt m_ePropagateMode member into the new
        // m_ePropagateMode member.  Then we have to interpret its meaning.
        switch((unsigned int)GetPropagationMode())
        {
            case NiCollisionData::PROPAGATE_ON_SUCCESS: // NiCollisionData::NONE (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_NEVER);

                if (m_pkModelABV)
                    SetCollisionMode(NiCollisionData::USE_ABV);
                else 
                    SetCollisionMode(NiCollisionData::USE_OBB);
                break;
            case NiCollisionData::PROPAGATE_ON_FAILURE: // NiCollisionData::USE_TRIANGLES (prior to 10.0.1.6)
                
                SetPropagationMode(NiCollisionData::PROPAGATE_NEVER);
                
                break;
            case NiCollisionData::PROPAGATE_ALWAYS: // NiCollisionData::USE_OBBS (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_ON_SUCCESS);
                if (m_pkModelABV)
                    SetCollisionMode(NiCollisionData::USE_ABV);
                else
                    SetCollisionMode(NiCollisionData::USE_OBB);
                break;
            case NiCollisionData::PROPAGATE_NEVER: // NiCollisionData::CONTINUE (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_ALWAYS);
                if (m_pkModelABV)
                    SetCollisionMode(NiCollisionData::USE_ABV);
                else
                    SetCollisionMode(NiCollisionData::USE_OBB);
                break;
            case NiCollisionData::PROPAGATIONMODE_POS: // NiCollisionData::NO_TEST (prior to 10.0.1.6)
                SetPropagationMode(NiCollisionData::PROPAGATE_ALWAYS);
                break;
        }
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096E2C0 XB1.2.1 0x8289A670 PC1.2 0x006CF5A0 PC1.1 0x006B4F30 PC1.0 0x006B4DA0 XB1.0 ?.
void NiCollisionData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiCollisionObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiCollisionData::ms_RTTI.GetName()));

    AddViewerStrings(pkStrings);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0096E320 XB1.2.1 0x8289A6E8 PC1.2 0x006CF600 PC1.1 0x006B4F90 PC1.0 0x006B4E00 XB1.0 ?.
void NiCollisionData::AddViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiCollisionObject::AddViewerStrings(pkStrings);
    
    pkStrings->Add(NiGetViewerString(NiCollisionData::ms_RTTI.GetName()));
    
    // Propagate Mode
    pkStrings->Add(GetViewerString("m_ePropagationMode",
        GetPropagationMode()));
    pkStrings->Add(GetViewerString("m_eCollisionMode", GetCollisionMode()));

    if (m_pkModelABV)
        m_pkModelABV->AddViewerStrings("m_pkModelABV->Type", pkStrings);

    // Local and world velocity
    pkStrings->Add(m_kLocalVelocity.GetViewerString("m_kLocalVelocity"));
    pkStrings->Add(m_kWorldVelocity.GetViewerString("m_kWorldVelocity"));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096E470 XB1.2.1 0x8289AB88 PC1.2 0x006CF750 PC1.1 0x006B50E0 PC1.0 0x006B4F50 XB1.0 ?.
NiObject* NiCollisionData::CreateClone(NiCloningProcess& kCloning)
{
    NiCollisionData* pData = new NiCollisionData;
    assert( pData );
    CopyMembers(pData, kCloning);
    return pData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096E140 XB1.2.1 0x8289A890 PC1.2 0x006CF420 PC1.1 0x006B4CF0 PC1.0 0x006B4B60 XB1.0 ?.
void NiCollisionData::CopyMembers(NiCollisionData* pkDest, NiCloningProcess& kCloning)
{
    NiCollisionObject::CopyMembers(pkDest, kCloning);

    // m_pkScreneObject must be filled in by caller.

    pkDest->m_ePropagationMode = m_ePropagationMode;
    pkDest->m_eCollisionMode = m_eCollisionMode;

    if (m_pkModelABV)
        pkDest->SetModelSpaceABV(m_pkModelABV->Clone());

    if (m_pkOBBRoot)
    {
        if (pkDest->m_pkWorldVertex == NULL)
        {
            pkDest->CreateWorldVertices();
            pkDest->UpdateWorldVertices();
        }

        pkDest->CreateOBB();
    }

    // Adding to the NiCollisiongGroup, setting up the callbacks, data, 
    // etc, need to be done by the application, since cloning doesn't handle
	// it.
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0096E1A0 XB1.2.1 0x8289A938 PC1.2 0x006CF480 PC1.1 0x006B4D50 PC1.0 0x006B4BC0 XB1.0 ?.
void NiCollisionData::LoadBinary(NiStream& kStream)
{
    NiCollisionObject::LoadBinary(kStream);
    if (kStream.GetFileVersion() >= 0x0A000106)
    {
        NiCollisionDataLoadEnum(kStream,
            reinterpret_cast<int*>(&m_ePropagationMode));
        NiCollisionDataLoadEnum(kStream,
            reinterpret_cast<int*>(&m_eCollisionMode));
    }
    else
        NiCollisionDataLoadEnum(kStream,
            reinterpret_cast<int*>(&m_ePropagationMode));

    UInt8 bABV;
    NiStreamLoadBinary(kStream, bABV);
    if (bABV)
    {
        assert(m_pkModelABV == NULL);
        assert(m_pkWorldABV == NULL);

        m_pkModelABV = NiBoundingVolume::CreateFromStream(kStream);

        // World ABV data can not be updated until streaming is done.
        m_pkWorldABV = m_pkModelABV->Create();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096E220 XB1.2.1 0x8289AA48 PC1.2 0x006CF500 PC1.1 0x006B4E30 PC1.0 0x006B4CA0 XB1.0 ?.
void NiCollisionData::LinkObject(NiStream& kStream)
{
    NiCollisionObject::LinkObject(kStream);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 16))
        SetPrecacheAttributes(m_pkSceneObject, m_eCollisionMode);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096DB00 XB1.2.1 0x82899988 PC1.2 0x006CEDA0 PC1.1 0x006B46B0 PC1.0 0x006B4520 XB1.0 ?.
bool NiCollisionData::RegisterStreamables(NiStream& kStream)
{
    if (!NiCollisionObject::RegisterStreamables(kStream))
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096E250 XB1.2.1 0x8289AAA0 PC1.2 0x006CF530 PC1.1 0x006B4E80 PC1.0 0x006B4CF0 XB1.0 ?.
void NiCollisionData::SaveBinary(NiStream& kStream)
{
    NiCollisionObject::SaveBinary(kStream);
    NiCollisionDataSaveEnum(kStream,
        reinterpret_cast<const int*>(&m_ePropagationMode));
    NiCollisionDataSaveEnum(kStream,
        reinterpret_cast<const int*>(&m_eCollisionMode));
    if (m_pkModelABV)
    {
        UInt8 hasABV = 1;
        NiStreamSaveBinary(kStream, hasABV);
        m_pkModelABV->SaveBinary(kStream);
    }
    else
    {
        UInt8 hasABV = 0;
        NiStreamSaveBinary(kStream, hasABV);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiCollisionData::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0096DDA0 XB1.2.1 0x8289A1B8 PC1.2 0x006CF040 PC1.1 0x006B4950 PC1.0 0x006B47C0 XB1.0 ?.
bool NiCollisionData::IsEqual(NiObject* pkObject)
{
    if (!NiCollisionObject::IsEqual(pkObject))
         return false;

    if (NiCollisionData::IsKindOf(&NiCollisionData::ms_RTTI,pkObject) == false)
        return false;

    NiCollisionData* pkCD = (NiCollisionData*)pkObject;

    if (pkCD->GetCollisionMode() != GetCollisionMode())
        return false;

    if (pkCD->GetPropagationMode() != GetPropagationMode())
        return false;

    if (pkCD->GetModelSpaceABV() && GetModelSpaceABV())
    {
        // Both have same type of model ABVs.
        if (pkCD->GetModelSpaceABV()->Type() != GetModelSpaceABV()->Type())
            return false;
    }
    else
    {
        if (pkCD->GetModelSpaceABV() != GetModelSpaceABV())
            return false;
    }

    return true;
}

// FUNCTION PC1.2.1 0x0096DEA0 XB1.2.1 0x82899E78 PC1.2 0x006CF180 PC1.1 0x006B4A00 PC1.0 0x006B4870 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096DAE0 XB1.2.1 0x82899E30 PC1.2 0x006CED80 PC1.1 0x006B4690 PC1.0 0x006B4500 XB1.0 ?.
NiObject* NiCollisionData::CreateObject()
{
    return new NiCollisionData;
}

// Enum stream helpers of NiCollisionData; a separate file so the loaders keep their calls.

// Name src: inferred.
// FUNCTION PC1.2.1 0x0096DB20 XB1.2.1 ? PC1.2 0x006BEC50 PC1.1 - PC1.0 - XB1.0 ?.
void NiCollisionDataLoadEnumRaw(NiBinaryStream* stream, int* value)
{
    int iValue;
    NiBinaryStreamLoad(stream, &iValue, 1);
    *value = iValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0096DB50 XB1.2.1 ? PC1.2 0x006CEDC0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionDataSaveEnumRaw(NiBinaryStream* stream, const int* value)
{
    NiBinaryStreamSave(stream, value, 1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiCollisionData::TestOBBCollisions(float fDeltaTime,
	NiCollisionData* pkTestData, NiAVObject* pThisObj, NiAVObject* pOtherObj,
    int iMaxDepth, int iTestMaxDepth)
{
    m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    m_pkOBBRoot->SetVelocity(m_kWorldVelocity);
    m_pkOBBRoot->Transform(m_pkSceneObject->GetWorldTransform());

    pkTestData->m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    pkTestData->m_pkOBBRoot->SetVelocity(pkTestData->m_kWorldVelocity);
    pkTestData->m_pkOBBRoot->Transform(pOtherObj->GetWorldTransform());

    return m_pkOBBRoot->TestCollision(pkTestData->m_pkOBBRoot, pThisObj, 
        pOtherObj, iMaxDepth, iTestMaxDepth);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int NiCollisionData::FindOBBCollisions(float fDeltaTime,
	NiCollisionData* pkTestData, NiAVObject* pThisRoot,
	NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj,
	int iMaxDepth, int iTestMaxDepth, bool& bCollision)
{
    m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    m_pkOBBRoot->SetVelocity(m_kWorldVelocity);
    m_pkOBBRoot->Transform(m_pkSceneObject->GetWorldTransform());

    pkTestData->m_pkOBBRoot->SetDeltaTime(fDeltaTime);
    pkTestData->m_pkOBBRoot->SetVelocity(pkTestData->m_kWorldVelocity);
    pkTestData->m_pkOBBRoot->Transform(pOtherObj->GetWorldTransform());

    return m_pkOBBRoot->FindCollisions(pkTestData->m_pkOBBRoot, pThisRoot,
		pOtherRoot, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth,
		bCollision);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int NiCollisionData::TestCollisionProcessing(PropagationMode ePropagationMode1,
    PropagationMode ePropagationMode2)
{
    bool bExecCallback = true;

    if (m_bAuxCallbacks == false)
    {
        if ((ePropagationMode1 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode1 == PROPAGATE_ON_FAILURE) ||
            (ePropagationMode2 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode2 == PROPAGATE_ON_FAILURE))
             bExecCallback = false;
    }

    if (bExecCallback)
    {
        return NiCollisionGroup::TERMINATE_COLLISIONS;
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int NiCollisionData::FindCollisionProcessing(NiCollisionGroup::Intersect& kIntr,
    PropagationMode ePropagationMode1, PropagationMode ePropagationMode2)
{
    int iRet0 = NiCollisionGroup::CONTINUE_COLLISIONS;
    int iRet1 = NiCollisionGroup::CONTINUE_COLLISIONS;

    bool bExecCallback = true;

    if (m_bAuxCallbacks == false)
    {
        if ((ePropagationMode1 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode1 == PROPAGATE_ON_FAILURE) ||
            (ePropagationMode2 == PROPAGATE_ON_SUCCESS ||
             ePropagationMode2 == PROPAGATE_ON_FAILURE))
             bExecCallback = false;
    }

    if (bExecCallback && kIntr.pkObj0)
    {
        NiCollisionData* pkData = NiGetCollisionData(kIntr.pkObj0);

        if (pkData)
        {
            NiCollisionGroup::Callback pfnCB0 = pkData->GetCollideCallback();

            if (pfnCB0)
                iRet0 = pfnCB0(kIntr);
            else
            {
                // Fall back to root's callback.
                if (kIntr.pkRoot0)
                {
                    NiCollisionData* pkData = NiGetCollisionData(
                        kIntr.pkRoot0);

                    if (pkData)
                    {
                        NiCollisionGroup::Callback pfnCB0 =
                            pkData->GetCollideCallback();

                        if (pfnCB0)
                            iRet0 = pfnCB0(kIntr);
                    }
                }
            }
        }
    }
           
    // Swap so that 0 object is always the calling callback.
    NiCollisionGroup::Intersect kIntrTmp = kIntr;
    kIntr.appkTri1 = kIntrTmp.appkTri2;
    kIntr.appkTri2 = kIntrTmp.appkTri1;
    kIntr.kNormal0 = kIntrTmp.kNormal1;
    kIntr.kNormal1 = kIntrTmp.kNormal0;
    kIntr.pkObj0 = kIntrTmp.pkObj1;
    kIntr.pkObj1 = kIntrTmp.pkObj0;
    kIntr.pkRoot0 = kIntrTmp.pkRoot1;
    kIntr.pkRoot1 = kIntrTmp.pkRoot0;

    if (bExecCallback && kIntr.pkObj0)
    {
        NiCollisionData* pkData = NiGetCollisionData(kIntr.pkObj0);

        if (pkData)
        {
            // Swap so that 0 object is the calling callback.
            NiCollisionGroup::Callback pfnCb1 = pkData->GetCollideCallback();

            if (pfnCb1)
            {
                iRet1 = pfnCb1(kIntr);
            }
            else
            {
                // Fall back to root's call back
                if (kIntr.pkRoot0)
                {
                    NiCollisionData* pkData
						= NiGetCollisionData(kIntr.pkRoot0);

                    if (pkData)
                    {
                        NiCollisionGroup::Callback pfnCB0 
                            = pkData->GetCollideCallback();

                        if (pfnCB0)
                            iRet1 = pfnCB0(kIntr);
                    }
                }
            }
        }
    }
    // Return to original values.
    kIntr.appkTri1 = kIntrTmp.appkTri1;
    kIntr.appkTri2 = kIntrTmp.appkTri2;
    kIntr.kNormal0 = kIntrTmp.kNormal0;
    kIntr.kNormal1 = kIntrTmp.kNormal1;
    kIntr.pkObj0 = kIntrTmp.pkObj0;
    kIntr.pkObj1 = kIntrTmp.pkObj1;
    kIntr.pkRoot0 = kIntrTmp.pkRoot0;
    kIntr.pkRoot1 = kIntrTmp.pkRoot1;

    if (iRet0 == NiCollisionGroup::CONTINUE_COLLISIONS && 
        iRet1 == NiCollisionGroup::CONTINUE_COLLISIONS)
    {
        return NiCollisionGroup::CONTINUE_COLLISIONS;
    }
    else if (iRet0 == NiCollisionGroup::TERMINATE_COLLISIONS ||
        iRet1 == NiCollisionGroup::TERMINATE_COLLISIONS)
    {
        return NiCollisionGroup::TERMINATE_COLLISIONS;
    }
    else
    {
        return NiCollisionGroup::BREAKOUT_COLLISIONS;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionData::DestroyWorldVertices()
{
    delete[] m_pkWorldVertex;
    m_pkWorldVertex = 0;
    m_bWorldVerticesNeedUpdate = false;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionData::CreateWorldNormals()
{
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, m_pkSceneObject);
    if (!pkGeom)
        return;

    if (!m_pkWorldNormal && pkGeom->GetVertexCount() && pkGeom->GetNormals())
    {
        m_pkWorldNormal = new NiPoint3[pkGeom->GetVertexCount()];
        m_bWorldNormalsNeedUpdate = true;
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionData::UpdateWorldNormals()
{
    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, m_pkSceneObject);
    if (!pkGeom)
        return;

    if (m_pkWorldNormal && m_bWorldNormalsNeedUpdate)
    {
        NiProcessorSpecificCode::TransformVectors(
            pkGeom->GetActiveVertexCount(),
            (const float*)pkGeom->GetNormals(), (float*)m_pkWorldNormal,
            (NiMatrix3*)&(pkGeom->GetWorldRotate()));

        m_bWorldNormalsNeedUpdate = false;
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionData::DestroyWorldNormals()
{
    delete[] m_pkWorldNormal;
    m_pkWorldNormal = 0;
    m_bWorldNormalsNeedUpdate = false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiCollisionData::GetWorldTriangle( unsigned short usTriangle,
    NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2)
{
    NiTriBasedGeom* pkGeom = (NiTriBasedGeom*)m_pkSceneObject;
    assert(NiObject::IsKindOf(&NiTriBasedGeom::ms_RTTI, pkGeom));

    assert(usTriangle < pkGeom->GetTriangleCount());

    if (m_pkWorldVertex)
    {
        unsigned short i0, i1, i2;

        pkGeom->GetTriangleIndices(usTriangle, i0, i1, i2);

        if (i0 != i1 && i0 != i2 && i1 != i2)
        {
            pkP0 = &m_pkWorldVertex[i0];
            pkP1 = &m_pkWorldVertex[i1];
            pkP2 = &m_pkWorldVertex[i2];
            return true;
        }
    }

    pkP0 = 0;
    pkP1 = 0;
    pkP2 = 0;

    return false;
}
