// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SpeedTree/BSTreeModel.cpp).
#include "BSShared/BSAssert.h"
#include "OblivionVersion.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SpeedTreeBranchShaderProperty.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#include "BSShader/SpeedTreeShaderProperty.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSStream.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRendererSpecificProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/SpeedTreeRT.h"
#include "SpeedTree/WindEngine.h"
#include <string.h>
#include "TESShared/Settings/Setting.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TES.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESTexture.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ThreadSafeStructures.h"

// Whether leaves are drawn this frame.
bool AreLeavesShown();

// FUNCTION PC1.2.1 0x00560960 XB1.2.1 0x822B8570 PC1.2 0x005608F0 PC1.1 0x00554360 PC1.0 0x00554990 XB1.0 ?.
BSTreeModel::BSTreeModel()
{
    pSpeedTree = 0;
    eType = BTMT_NONE;
    pspBranchData = 0;
    pspLeafData = 0;
    spBillboard = 0;
    spLeafShaderData = 0;
    pspBranchShaderProperties = 0;
    pspLeafShaderProperties = 0;
    pspBranchRendSpecProperties = 0;
    pspLeafRendSpecProperties = 0;
    spBranchTextureProp = 0;
    spLeafFrondTexture = 0;
    spBillboardTextureProperty = 0;
    iSeed = 1;
    fCurveScalar = 0.0f;
    bInitialized = false;
    fTrunkHeight = 0.0f;
    fTrunkWidth = 0.0f;
}

// FUNCTION PC1.2.1 0x00563560 XB1.2.1 0x822B8708 PC1.2 0x005634F0 PC1.1 0x00556120 PC1.0 0x00556790 XB1.0 ?.
BSTreeModel::~BSTreeModel()
{
    ClearModel();
    CSpeedTreeRT* runtime = reinterpret_cast<CSpeedTreeRT*>(pSpeedTree);
    if (runtime)
    {
        runtime->~CSpeedTreeRT();
        operator delete(runtime);
        pSpeedTree = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00561520 XB1.2.1 0x822B8CC8 PC1.2 0x005614B0 PC1.1 0x00554DD0 PC1.0 0x00555400 XB1.0 ?.
void BSTreeModel::ClearModel()
{
    if (pspBranchData)
    {
        delete[] pspBranchData;
        pspBranchData = 0;
    }
    if (pspLeafData)
    {
        delete[] pspLeafData;
        pspLeafData = 0;
    }
    spBillboard = 0;
    spLeafShaderData = 0;
    if (pspBranchShaderProperties)
    {
        delete[] pspBranchShaderProperties;
        pspBranchShaderProperties = 0;
    }
    if (pspLeafShaderProperties)
    {
        delete[] pspLeafShaderProperties;
        pspLeafShaderProperties = 0;
    }
    if (pspBranchRendSpecProperties)
    {
        delete[] pspBranchRendSpecProperties;
        pspBranchRendSpecProperties = 0;
    }
    if (pspLeafRendSpecProperties)
    {
        delete[] pspLeafRendSpecProperties;
        pspLeafRendSpecProperties = 0;
    }
    spBranchTextureProp = 0;
    spLeafFrondTexture = 0;
    spBillboardTextureProperty = 0;
    spRigidBody = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00561030 XB1.2.1 0x822BA960 PC1.2 0x00560FC0 PC1.1 0x005549F0 PC1.0 0x00555020 XB1.0 ?.
NiAlphaProperty* BSTreeModel::CreateAlphaProperty()
{
    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetAlphaBlending(false);
    pkAlpha->SetAlphaTesting(true);
    pkAlpha->SetTestMode(NiAlphaProperty::TEST_GREATER);
    pkAlpha->SetTestRef(0x54);
    return pkAlpha;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005601E0 XB1.2.1 0x8269A738 PC1.2 0x00560170 PC1.1 0x00554040 PC1.0 0x00554630 XB1.0 ?.
unsigned short BSTreeModel::GetNumBranchLODLevels() const
{
    return pSpeedTree ? pSpeedTree->GetNumBranchLodLevels() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00560200 XB1.2.1 ? PC1.2 0x00560190 PC1.1 0x00554060 PC1.0 0x00554650 XB1.0 ?.
unsigned short BSTreeModel::GetNumLeafLODLevels() const
{
    return pSpeedTree ? pSpeedTree->GetNumLeafLodLevels() : 0;
}

// FUNCTION PC1.2.1 0x00563960 XB1.2.1 0x822B86A8 PC1.2 0x005638F0 PC1.1 0x005571A0 PC1.0 0x00557810 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005636E0 XB1.2.1 0x822B8EB8 PC1.2 0x00563670 PC1.1 0x005571C0 PC1.0 0x00557830 XB1.0 ?.
void BSTreeModel::CreateGeometry(TESObjectTREE* apTreeObj)
{
    if (!pSpeedTree || IsInstance())
        return;
    CreateBranchGeometry();
    CreateLeafGeometry(apTreeObj);
    CreateBillboardGeometry(apTreeObj);
    spRigidBody = 0;

    char snifName[0x104];
    strcpy(snifName, apTreeObj->GetModel());
    int ilen = strlen(snifName);
    if (ilen > 4)
        snifName[ilen - 4] = 0;

    BSStream stream;
    char strTemp[0x104];
    strcpy(strTemp, XENON_DATA_ROOT "Data\\Meshes\\Trees");
    strcat(strTemp, snifName);
    strcat(strTemp, ".NIF");
    if (stream.Load(strTemp, 0) && stream.GetObjectCount() == 1)
    {
        NiCollisionObject* pcol = bhkNiCollisionObject::GetbhkNiCollisionObject(
            (NiAVObject*)NiObject::DynamicCast(&NiAVObject::ms_RTTI, stream.GetObjectAt(0)));
        if (pcol)
        {
            bhkWorldObject* pworldObj = ((bhkNiCollisionObject*)pcol)->GetWorldObject();
            if (pworldObj)
                spRigidBody = (bhkRigidBody*)pworldObj;
        }
    }
    if (!spRigidBody && fTrunkHeight > 64.0f)
        spRigidBody = bhkUtilFunctions::CreateTree(fTrunkHeight, (float)(fTrunkWidth * 0.5f));
}

// Debug overrides of the tree form's SpeedTree settings; out-of-range values
// select the form's own value. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00560AC0 XB1.2.1 0x822B8818 PC1.2 0x00560A50 PC1.1 0x005544A0 PC1.0 0x00554AD0 XB1.0 ?.
void BSTreeModel::ApplyBaseObject(TESObjectTREE* apTreeObj)
{
    NiPointer<NiSourceTexture> sptex;
    if (!apTreeObj || !pSpeedTree || IsInstance())
        return;

    float fBranchDimming = BSTreeManager::GetForceBranchDimming();
    if (fBranchDimming < 0.0f || fBranchDimming > 1.0f)
        fBranchDimming = apTreeObj->GetBranchDimming();
    if (fBranchDimming >= 0.0f && fBranchDimming <= 1.0f)
        pSpeedTree->SetBranchDimmingScalar(fBranchDimming);

    float fLeafDimming = BSTreeManager::GetForceLeafDimming();
    if (fLeafDimming < 0.0f || fLeafDimming > 1.0f)
        fLeafDimming = apTreeObj->GetLeafDimming();
    if (fLeafDimming >= 0.0f && fLeafDimming <= 1.0f)
        pSpeedTree->SetLeafDimmingScalar(fLeafDimming);

    float fCurveScalar = BSTreeManager::GetForceCurveScalar();
    if (fCurveScalar < 0.0f)
        fCurveScalar = apTreeObj->GetCurveScalar();
    if (fCurveScalar >= 0.0f)
        this->fCurveScalar = fCurveScalar;

    float fmin = BSTreeManager::GetForceMinimumBudAngle();
    float fmax = BSTreeManager::GetForceMaximumBudAngle();
    if (fmin < 0.0f || fmin > 90.0f || fmax < 0.0f
        || fmax > 90.0f || fmin > fmax)
    {
        fmin = apTreeObj->GetMinimumLeafAngle();
        fmax = apTreeObj->GetMaximumLeafAngle();
    }
    if (fmin >= 0.0f && fmin <= 90.0f && fmax >= 0.0f
        && fmax <= 90.0f && fmin <= fmax)
    {
        pSpeedTree->SetMinimumBudAngle(fmin);
        pSpeedTree->SetMaximumBudAngle(fmax);
    }

    char texfile[0x104];
    if (!spBranchTextureProp)
    {
        CSpeedTreeRT::STextures stex;
        reinterpret_cast<CSpeedTreeRT*>(pSpeedTree)->GetTextures(stex);
        strcpy(texfile, "Textures\\Trees\\Branches\\");
        strcat(texfile, stex.m_pBranchTextureFilename);
        int iLength = strlen(texfile);
        texfile[iLength - 3] = 'd';
        texfile[iLength - 2] = 'd';
        texfile[iLength - 1] = 's';
        sptex = tes->CreateTextureImage(texfile, 1, 0);
        if (sptex)
        {
            spBranchTextureProp = new NiTexturingProperty;
            spBranchTextureProp->SetBaseTexture((NiSourceTexture*)sptex);
        }
    }

    if (!spLeafFrondTexture)
    {
        TESTexture* pkLeafTexture = apTreeObj;
        if (pkLeafTexture->GetPathLength())
        {
            strcpy(texfile, "Textures\\Trees\\Leaves\\");
            strcat(texfile, pkLeafTexture->GetTextureName());
            spLeafFrondTexture = tes->CreateTextureImage(texfile, 1, 0);
        }
    }

    if (!spBillboardTextureProperty)
    {
        CSpeedTreeRT::STextures stex;
        apTreeObj->GetBillboardTextureFilename(texfile);
        sptex = tes->CreateTextureImage(texfile, 1, 0);
        if (sptex)
        {
            spBillboardTextureProperty = new NiTexturingProperty;
            spBillboardTextureProperty->SetBaseTexture((NiSourceTexture*)sptex);
            spBillboardTextureProperty->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float BSTreeManager::GetNearDistance()
{
    const float& fMult = NiBSLODNode::fLODMultTrees.uValue.f;
    return fMult * GetNearDistanceBase();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float BSTreeManager::GetFarDistance()
{
    const float& fMult = NiBSLODNode::fLODMultTrees.uValue.f;
    return fMult * GetFarDistanceBase();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00560220 XB1.2.1 0x822BA9C0 PC1.2 0x005601B0 PC1.1 0x00554A80 PC1.0 0x005550B0 XB1.0 ?.
void BSTreeModel::Update(BSTreeNode* apNode)
{
    CSpeedTreeRT::SGeometry geom;
    unsigned int ientries = 0;
    if (!apNode || !apNode->GetModel() || !pSpeedTree || !BSTreeManager::AreTreesVisible())
        return;

    NiPoint3 loc = apNode->GetWorldTransform().m_Translate;
    pSpeedTree->SetTreePosition(loc.x, loc.y, loc.z);
    float flod;
    if (BSTreeManager::GetForceFullLOD())
    {
        pSpeedTree->SetLodLevel(1.0f);
        flod = 1.0f;
    }
    else
    {
        pSpeedTree->ComputeLodLevel();
        flod = pSpeedTree->GetLodLevel();
    }
    pSpeedTree->GetBSGeometryLODData(geom, flod);

    bool bdrawnode = false;
    if (geom.m_sBillboard0.m_bIsActive)
    {
        bdrawnode = true;
        apNode->SetVisibilityOnBillboard((UInt8)(int)geom.m_sBillboard0.m_fAlphaTestValue);
    }
    apNode->SetVisibilityForBillboards(bdrawnode);

    if (flod <= 0.0f)
    {
        apNode->SetVisibilityForBranches(false);
        apNode->SetVisibilityForLeaves(false);
        return;
    }

    bdrawnode = false;
    short slevels = GetNumBranchLODLevels();
    if (slevels > 0)
    {
        short slevelVisible = pSpeedTree->GetDiscreteBranchLodLevel(pSpeedTree->GetLodLevel());
        for (short slevel = 0; slevel < slevels; slevel++)
        {
            if (slevelVisible == slevel)
            {
                bdrawnode = true;
                apNode->SetVisibilityOnBranch(slevel, (UInt8)(int)geom.m_fBranchAlphaTestValue);
            }
            else
            {
                apNode->SetVisibilityOnBranch(slevel, 0xFF);
            }
        }
    }
    apNode->SetVisibilityForBranches(bdrawnode);

    if (!AreLeavesShown())
    {
        apNode->SetVisibilityForLeaves(false);
        return;
    }

    bdrawnode = false;
    if (pSpeedTree)
    {
        slevels = pSpeedTree->GetNumLeafLodLevels();
        if (slevels > 0)
        {
            if (geom.m_sLeaves0.m_bIsActive || geom.m_sLeaves1.m_bIsActive)
            {
                for (short slevel = 0; slevel < slevels; slevel++)
                {
                    if (geom.m_sLeaves0.m_bIsActive && geom.m_sLeaves0.m_nDiscreteLodLevel == slevel)
                    {
                        bdrawnode = true;
                        apNode->SetVisibilityOnLeaf(slevel, (UInt8)(int)geom.m_sLeaves0.m_fAlphaTestValue);
                    }
                    else if (geom.m_sLeaves1.m_bIsActive && geom.m_sLeaves1.m_nDiscreteLodLevel == slevel)
                    {
                        bdrawnode = true;
                        apNode->SetVisibilityOnLeaf(slevel, (UInt8)(int)geom.m_sLeaves1.m_fAlphaTestValue);
                    }
                    else
                    {
                        apNode->SetVisibilityOnLeaf(slevel, 0xFF);
                    }
                }
            }
            if (spLeafShaderData)
            {
                const float* pfTable;
                if (pSpeedTree->InstanceOf())
                    pfTable = pSpeedTree->InstanceOf()->GetLeafBillboardTable(ientries);
                else
                    pfTable = pSpeedTree->GetLeafBillboardTable(ientries);
                spLeafShaderData->SetLeafMaps(pfTable, ientries);
            }
        }
    }
    apNode->SetVisibilityForLeaves(bdrawnode);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00560600 XB1.2.1 0x822BB8F0 PC1.2 0x00560590 PC1.1 0x00554080 PC1.0 0x00554670 XB1.0 ?.
bool BSTreeModel::InitFromBase(TESObjectTREE* apTreeObj, UInt32 aiSeed)
{
    if (!apTreeObj)
        return true;
    const char* pModel = apTreeObj->GetModel();
    if (!pModel || !*apTreeObj->GetModel() || eType)
        return true;

    char strtemp[0x104];
    strcpy(strtemp, "Trees");
    strcat(strtemp, apTreeObj->GetModel());
    CSpeedTreeRT* pspeedtree = ::new CSpeedTreeRT;
    if (pspeedtree->LoadTree(strtemp))
    {
        {
            CSpeedTreeRT::STextures textures;
            pspeedtree->GetTextures(textures);
            if (textures.m_uiLeafTextureCount <= 3)
            {
                pspeedtree->SetNumLeafRockingGroups(2);
            }
            else
            {
                pspeedtree->SetNumLeafRockingGroups(1);
                if (textures.m_uiLeafTextureCount > 6)
                    Warning("Tree %s has too many leaf maps (greater than six).  Leaves may not display properly.",
                        apTreeObj->GetModel());
            }
            pspeedtree->SetLeafRockingState(true);
            float fsize;
            float fsizeVar;
            pspeedtree->GetTreeSize(fsize, fsizeVar);
            pspeedtree->SetTreeSize(fsize * BSTreeManager::GetSizeConversion(), fsizeVar * BSTreeManager::GetSizeConversion());
            pspeedtree->SetWindStrength(0.0f);
            pspeedtree->SetLocalMatrices(0, 4);
            pspeedtree->m_eLeafLodMethod = CSpeedTreeRT::LOD_SMOOTH;
            pspeedtree->SetBranchWindMethod(CSpeedTreeRT::WIND_GPU);
            pspeedtree->SetFrondWindMethod(CSpeedTreeRT::WIND_GPU);
            pspeedtree->SetLeafWindMethod(CSpeedTreeRT::WIND_GPU);
            pspeedtree->SetBranchLightingMethod(CSpeedTreeRT::LIGHT_DYNAMIC);
            pspeedtree->SetFrondLightingMethod(CSpeedTreeRT::LIGHT_DYNAMIC);
            pspeedtree->SetLeafLightingMethod(CSpeedTreeRT::LIGHT_DYNAMIC);
            pspeedtree->SetLodLimits(BSTreeManager::GetNearDistance(), BSTreeManager::GetFarDistance());
        }

        eType = BTMT_ORIGINAL;
        pSpeedTree = pspeedtree;
        ApplyBaseObject(apTreeObj);
        if (!pspeedtree->Compute(0, aiSeed, true))
            return false;
        pspeedtree->FreeProjectedShadowData();
        iSeed = pspeedtree->GetSeed();
        fTrunkHeight = pspeedtree->GetTrunkLength();
        fTrunkWidth = pspeedtree->GetTrunkWidth();
        CreateGeometry(apTreeObj);
        pspeedtree->DeleteTransientData();
        pspeedtree->DeleteBranchGeometry();
        pspeedtree->DeleteFrondGeometry();
        return true;
    }
    if (pspeedtree)
    {
        pspeedtree->~CSpeedTreeRT();
        ::operator delete(pspeedtree);
    }
    return false;
}

// FUNCTION PC1.2.1 0x0050EBD0 XB1.2.1 ? PC1.2 0x0050ED20 PC1.1 0x00505150 PC1.0 0x00503730 XB1.0 ?.

// FUNCTION PC1.2.1 0x00506ED0 XB1.2.1 ? PC1.2 0x00507020 PC1.1 0x00503230 PC1.0 0x00503720 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,NiPointer<NiSourceTexture> >;

// FUNCTION PC1.2.1 0x00506EE0 XB1.2.1 0x82263C18 PC1.2 0x00507030 PC1.1 0x00503240 PC1.0 0x00503780 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiPointer<NiSourceTexture > >;

// FUNCTION PC1.2.1 0x005117E0 XB1.2.1 0x82254E80 PC1.2 0x00511930 PC1.1 0x005051A0 PC1.0 0x005055C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x005117D0 XB1.2.1 ? PC1.2 0x00511920 PC1.1 ? PC1.0 ? XB1.0 ?.

// FUNCTION PC1.2.1 0x0055EF10 XB1.2.1 0x822B7F58 PC1.2 0x0055F340 PC1.1 0x005538C0 PC1.0 0x00553EB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0055E660 XB1.2.1 ? PC1.2 0x0055EAD0 PC1.1 0x00553870 PC1.0 0x00553E60 XB1.0 ?.
template class NiTPointerMap<TESObjectTREE *, NiPointer<BSTreeModel > * >;


// Creates the billboard texture property of trees.
// Sets up the shader properties of a geometry.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00562E20 XB1.2.1 0x822BA730 PC1.2 0x00562DB0 PC1.1 0x00555A50 PC1.0 0x00556080 XB1.0 ?.
void BSTreeModel::CreateBillboardGeometry(TESObjectTREE* apTreeObj)
{
    CSpeedTreeRT::SGeometry geom;
    float afPosition[3] = { 0.0f, 0.0f, 0.0f };
    float afDirection[3] = { 0.0f, -1.0f, 0.0f };
    if (!pSpeedTree || IsInstance() || !apTreeObj)
        return;
    float afOldPosition[3];
    float afOldDirection[3];
    CSpeedTreeRT::GetCamera(afOldPosition, afOldDirection);
    CSpeedTreeRT::SetCamera(afPosition, afDirection);
    reinterpret_cast<CSpeedTreeRT*>(pSpeedTree)->SetLodLevel(0.0f);
    NiPointer<NiTriShapeData> spBillboardData = apTreeObj->CreateBillboardGeomData(false);
    spBillboardData->SetConsistency(NiGeometryData::STATIC);
    spBillboardData->SetKeepFlags(0x11);
    spBillboardData->SetCompressFlags(0x1F);
    spBillboard = new NiTriShape(spBillboardData);
    spBillboard->SetName("STBB");
    NiPointer<NiAlphaProperty> ppropAlpha = BSTreeModel::CreateAlphaProperty();
    if (ppropAlpha)
        spBillboard->AttachProperty(ppropAlpha);
    if (spBillboardTextureProperty)
        spBillboard->AttachProperty(spBillboardTextureProperty);
    BSShaderManager::PrepareObject(spBillboard, true, true, true);
    NiProperty* pAlpha = spBillboard->GetProperty(NiProperty::SHADE);
    if (pAlpha)
    {
        static_cast<BSShaderProperty*>(pAlpha)->ulFlags |= BSShaderPPLightingProperty::PPLSP_FLAG_BILLBOARDTREE | BSShaderPPLightingProperty::PPLSP_FLAG_NOPROJSHADOW;
        static_cast<BSShaderProperty*>(pAlpha)->iLastRenderPassState = 0;
    }
    ShadowLightShader* pslshader = (ShadowLightShader*)NiObject::DynamicCast(&ShadowLightShader::ms_RTTI, (NiObject*)(NiShader*)spBillboard->GetShader());
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (!pslshader)
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\SpeedTree\\BSTreeModel.cpp", 709);
    else
#else
    if (pslshader)
#endif
    {
        NiRenderer::GetRenderer()->PrecacheGeometry(spBillboard, 0, 0, pslshader->m_spDecl7C);
        ((NiDX9Renderer*)NiRenderer::GetRenderer())->PerformPrecache();
    }
    CSpeedTreeRT::SetCamera(afOldPosition, afOldDirection);
}

// Builds one leaf card shape per leaf LOD level: four vertices per leaf at the cluster center with the leaf's
// normal and texcoords (flipped when the leaf textures differ), corner/wind/size data for the leaf shader, and a
// SpeedTreeLeafShaderProperty sharing the tree's leaf lighting data.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005622B0 XB1.2.1 0x822B9CB0 PC1.2 0x00562240 PC1.1 0x00554F90 PC1.0 0x005555C0 XB1.0 ?.
void BSTreeModel::CreateLeafGeometry(TESObjectTREE* apTreeObj)
{
    CSpeedTreeRT::SGeometry geom;
    CSpeedTreeRT::STextures textures;
    NiPointer<STSPData> spshaderData;
    bool bflip = false;
    if (!pSpeedTree || !pSpeedTree->GetLeafLodSizeAdjustments() || IsInstance())
        return;
    if (pspLeafData)
    {
        delete[] pspLeafData;
        pspLeafData = 0;
    }
    if (pspLeafShaderProperties)
    {
        delete[] pspLeafShaderProperties;
        pspLeafShaderProperties = 0;
    }
    UInt16 slevel = pSpeedTree ? pSpeedTree->GetNumLeafLodLevels() : 0;
    if (slevel <= 0)
        return;
    pSpeedTree->GetTextures(textures);
    if ((UInt16)textures.m_uiLeafTextureCount <= 0)
        return;
    for (UInt16 i = 0; i < (UInt16)textures.m_uiLeafTextureCount; i++)
    {
        for (UInt16 j = i + 1; j < (UInt16)textures.m_uiLeafTextureCount; j++)
        {
            if (strcmp(textures.m_pLeafTextureFilenames[i], textures.m_pLeafTextureFilenames[j]))
                bflip = true;
        }
    }
    pspLeafData = new NiPointer<NiTriShapeData>[slevel];
    pspLeafShaderProperties = new NiPointer<SpeedTreeLeafShaderProperty>[slevel];
    pspLeafRendSpecProperties = new NiPointer<NiRendererSpecificProperty>[slevel];
    for (UInt16 i = 0; i < slevel; i++)
    {
        pspLeafData[i] = 0;
        pspLeafShaderProperties[i] = 0;
        pspLeafRendSpecProperties[i] = 0;
    }
    spLeafShaderData = new STLSPData();
    spLeafShaderData->SetCurveScalar(fCurveScalar);
    if (pSpeedTree && pSpeedTree->m_pWindEngine)
    {
        spLeafShaderData->SetRock(pSpeedTree->m_pWindEngine->GetSpeedWindRockScalar());
        spLeafShaderData->SetRustle(pSpeedTree->m_pWindEngine->GetSpeedWindRustleScalar());
        if (apTreeObj)
        {
            spLeafShaderData->SetRockSpeed(apTreeObj->GetRockSpeed());
            spLeafShaderData->SetRustleSpeed(apTreeObj->GetRustleSpeed());
        }
    }
    for (UInt16 usLevel = 0; usLevel < slevel; usLevel++)
    {
        pSpeedTree->GetGeometry(geom, 4, -1, -1, usLevel);
        CSpeedTreeRT::SGeometry::SLeaf& kLeaves = geom.m_sLeaves0;
        UInt16 usLeaves = kLeaves.m_usLeafCount;
        UInt16 usVerts = (UInt16)(usLeaves * 4);
        if (usLeaves <= 0)
            continue;
        const NiPoint3* pCenters = (const NiPoint3*)kLeaves.m_pCenterCoords;
        const NiPoint3* pNorms = (const NiPoint3*)kLeaves.m_pNormals;
        NiPoint3* pVerts = new NiPoint3[usVerts];
        NiPoint3* pNormals = new NiPoint3[usVerts];
        NiPoint2* pTex = new NiPoint2[usVerts];
        D3DXVECTOR4* pwindinfo = new D3DXVECTOR4[usVerts];
        UInt16* pIndices = new UInt16[usLeaves * 6];
        for (UInt16 i = 0; i < usLeaves; i++)
        {
            UInt16 usVert = i * 4;
            UInt16 usIndex = i * 6;
            pVerts[usVert + 3] = pCenters[i];
            pVerts[usVert + 2] = pCenters[i];
            pVerts[usVert + 1] = pCenters[i];
            pVerts[usVert] = pCenters[i];
            pNormals[usVert + 3] = pNorms[i];
            pNormals[usVert + 2] = pNorms[i];
            pNormals[usVert + 1] = pNorms[i];
            pNormals[usVert] = pNorms[i];
            float fAlpha = ((const UInt8*)&kLeaves.m_pColors[i])[1] / 255.0f;
            if (fAlpha >= 1.0f)
                fAlpha = 0.99f;
            const float* pTexCoords = kLeaves.m_pLeafMapTexCoords[i];
            for (UInt16 k = 0; k < 4; k++)
            {
                if (bflip)
                    pTex[usVert + k] = NiPoint2(pTexCoords[k * 2], pTexCoords[(3 - k) * 2 + 1]);
                else
                    pTex[usVert + k] = NiPoint2(pTexCoords[k * 2], pTexCoords[k * 2 + 1]);
                float fCorner = (float)(SInt32)(kLeaves.m_pLeafClusterIndices[i] * 4 + (k + 2) % 4) + fAlpha;
                pwindinfo[usVert + k] = D3DXVECTOR4(kLeaves.m_pWindWeights[i], (float)(SInt32)(kLeaves.m_pWindMatrixIndices[i] * 4),
                    fCorner, pSpeedTree->GetLeafLodSizeAdjustments()[usLevel]);
            }
            pIndices[usIndex] = usVert + 3;
            pIndices[usIndex + 1] = usVert + 1;
            pIndices[usIndex + 2] = usVert + 2;
            pIndices[usIndex + 3] = usVert;
            pIndices[usIndex + 4] = usVert + 1;
            pIndices[usIndex + 5] = usVert + 3;
        }
        pspLeafData[usLevel] = new NiTriShapeData(usVerts, pVerts, pNormals, 0, pTex, 1, NiGeometryData::NBT_METHOD_NONE,
            (UInt16)(usLeaves * 2), pIndices);
        spshaderData = new STSPData();
        spshaderData->pWindInfo = pwindinfo;
        spshaderData->sVertexCount = usVerts;
        pspLeafShaderProperties[usLevel] = new SpeedTreeLeafShaderProperty(usLevel, spshaderData, spLeafShaderData);
        SpeedTreeLeafShaderProperty* pProperty = pspLeafShaderProperties[usLevel];
        pProperty->SetBaseTexture(spLeafFrondTexture);
        pProperty->SetupGeometry(0);
        pspLeafData[usLevel]->SetAdditionalGeometryData(
            (NiAdditionalGeometryData*)pspLeafShaderProperties[usLevel]->CreateRendererSpecificProperty(0));
        NiTriShapeData* pShapeData = pspLeafData[usLevel];
        pShapeData->SetConsistency(NiGeometryData::STATIC);
        pShapeData->SetKeepFlags(0x11);
        pShapeData->SetCompressFlags(0x1F);
    }
    pSpeedTree->FreeLeafLODDataArrays();
}

// Builds one branch strip shape per branch LOD level from the first strip of the level: the vertices the strip
// uses are compacted (NaN normals replaced by +Z), wind/dimming data goes to the branch shader, and tangent space
// streams are kept when the tree has them. Arguments none.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005616F0 XB1.2.1 0x822B90C8 PC1.2 0x00561680 PC1.1 0x00556290 PC1.0 0x00556900 XB1.0 ?.
void BSTreeModel::CreateBranchGeometry()
{
    CSpeedTreeRT::SGeometry geom;
    if (!pSpeedTree || IsInstance())
        return;
    if (pspBranchData)
    {
        delete[] pspBranchData;
        pspBranchData = 0;
    }
    if (pspBranchShaderProperties)
    {
        delete[] pspBranchShaderProperties;
        pspBranchShaderProperties = 0;
    }
    if (!pSpeedTree)
        return;
    UInt16 slevels = GetNumBranchLODLevels();
    if (slevels <= 0)
        return;
    pSpeedTree->GetGeometry(geom, 1, -1, -1, -1);
    CSpeedTreeRT::SGeometry::SIndexed& kBranches = geom.m_sBranches;
    if (!kBranches.m_pCoords || !kBranches.m_pNormals || !kBranches.m_pTexCoords0 || !kBranches.m_pColors
        || !kBranches.m_pWindWeights || !kBranches.m_pWindMatrixIndices)
        return;
    UInt32 uiVertexCount = kBranches.m_usVertexCount;
    if (kBranches.m_usVertexCount <= 0)
        return;
    pspBranchData = new NiPointer<NiTriStripsData>[slevels];
    pspBranchShaderProperties = new NiPointer<SpeedTreeBranchShaderProperty>[slevels];
    pspBranchRendSpecProperties = new NiPointer<NiRendererSpecificProperty>[slevels];
    for (UInt16 i = 0; i < slevels; i++)
    {
        pspBranchData[i] = 0;
        pspBranchShaderProperties[i] = 0;
        pspBranchRendSpecProperties[i] = 0;
    }
    if (kBranches.m_pTangents && kBranches.m_pBinormals)
    {
        NiPoint3* pNormal = (NiPoint3*)kBranches.m_pNormals;
        for (SInt32 i = 0; i < (UInt16)uiVertexCount; i++, pNormal++)
        {
            NiPoint3 pnormal = *pNormal;
            if (_isnan(pnormal.x) || _isnan(pnormal.y) || _isnan(pnormal.z))
                *pNormal = NiPoint3::UNIT_Z;
        }
    }
    for (UInt16 slevel = 0; slevel < slevels; slevel++)
    {
        pSpeedTree->GetGeometry(geom, 1, slevel, -1, -1);
        if (kBranches.m_usVertexCount <= 0 || !kBranches.m_pStripLengths || !kBranches.m_pStrips)
            continue;
        UInt16* pLength = new UInt16;
        *pLength = kBranches.m_pStripLengths[0];
        UInt16* pStrip = new UInt16[*pLength];
        memcpy(pStrip, kBranches.m_pStrips[0], *pLength * sizeof(UInt16));
        UInt8* pUsed = new UInt8[kBranches.m_usVertexCount];
        memset(pUsed, 0, kBranches.m_usVertexCount);
        for (UInt32 i = 0; i < *pLength; i++)
            pUsed[pStrip[i]] = 1;
        NiTArray<unsigned int> kRemap(0, 1);
        for (UInt16 i = 0; i < kBranches.m_usVertexCount; i++)
        {
            if (pUsed[i])
            {
                unsigned int uiIndex = i;
                kRemap.Add(uiIndex);
            }
        }
        operator delete(pUsed);
        UInt16 sverts = (UInt16)kRemap.GetSize();
        for (UInt16 i = 0; i < sverts; i++)
        {
            unsigned int uiIndex = kRemap.GetAt(i);
            for (UInt32 j = 0; j < *pLength; j++)
            {
                if (kBranches.m_pStrips[0][j] == uiIndex)
                    pStrip[j] = i;
            }
        }
        NiPoint3* pVerts = new NiPoint3[sverts];
        NiPoint3* pNormals = new NiPoint3[sverts];
        NiPoint2* pTex = new NiPoint2[sverts];
        NiPoint3* pTangents = 0;
        NiPoint3* pBinormals = 0;
        BSShaderPPLightingProperty::TangentSpaceData* pTangentSpace = 0;
        if (kBranches.m_pTangents && kBranches.m_pBinormals)
        {
            pTangents = new NiPoint3[sverts];
            pBinormals = new NiPoint3[sverts];
            pTangentSpace = new BSShaderPPLightingProperty::TangentSpaceData(true);
            pTangentSpace->pTangentExtraData = pTangents;
            pTangentSpace->pBinormalExtraData = pBinormals;
        }
        for (UInt16 i = 0; i < sverts; i++)
        {
            UInt32 uiVert = kRemap.GetAt(i);
            UInt32 uiX = uiVert * 3;
            UInt32 uiY = uiVert * 3 + 1;
            UInt32 uiZ = uiVert * 3 + 2;
            pVerts[i] = NiPoint3(kBranches.m_pCoords[uiX], kBranches.m_pCoords[uiY], kBranches.m_pCoords[uiZ]);
            pNormals[i] = NiPoint3(kBranches.m_pNormals[uiX], kBranches.m_pNormals[uiY], kBranches.m_pNormals[uiZ]);
            UInt32 uiU = uiVert * 2;
            pTex[i] = NiPoint2(kBranches.m_pTexCoords0[uiU], kBranches.m_pTexCoords0[uiU + 1]);
            if (pTangents && pBinormals)
            {
                pTangents[i] = NiPoint3(kBranches.m_pTangents[uiX], kBranches.m_pTangents[uiY], kBranches.m_pTangents[uiZ]);
                pBinormals[i] = NiPoint3(kBranches.m_pBinormals[uiX], kBranches.m_pBinormals[uiY], kBranches.m_pBinormals[uiZ]);
            }
        }
        D3DXVECTOR4* pWind = new D3DXVECTOR4[sverts];
        for (UInt16 i = 0; i < sverts; i++)
        {
            UInt32 uiVert = kRemap.GetAt(i);
            pWind[i] = D3DXVECTOR4(kBranches.m_pWindWeights[uiVert], (float)(kBranches.m_pWindMatrixIndices[uiVert] * 4), ((const UInt8*)&kBranches.m_pColors[uiVert])[1] / 255.0f, 0.0f);
        }
        NiPointer<STSPData> spData = new STSPData();
        spData->pWindInfo = pWind;
        spData->sVertexCount = sverts;
        pspBranchData[slevel] = new NiTriStripsData(sverts, pVerts, pNormals, 0, pTex, 1,
            NiGeometryData::NBT_METHOD_NONE, (UInt16)(kBranches.m_pStripLengths[0] - 2), 1, pLength, pStrip);
        pspBranchData[slevel]->SetConsistency(NiGeometryData::STATIC);
        pspBranchData[slevel]->SetKeepFlags(0x11);
        pspBranchData[slevel]->SetCompressFlags(0x1F);
        pspBranchShaderProperties[slevel] = new SpeedTreeBranchShaderProperty(spData);
        if (pTangentSpace)
            ((BSShaderPPLightingProperty*)pspBranchShaderProperties[slevel])->spTangentSpaceData = pTangentSpace;
    }
    pSpeedTree->FreeBranchColors();
    pSpeedTree->FreeBranchWindData();
    kBranches.m_pColors = 0;
    kBranches.m_pWindWeights = 0;
    kBranches.m_pWindMatrixIndices = 0;
}

// Shared alpha property of the tree geometry.
// Scaled LOD billboard of the tree.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005610C0 XB1.2.1 0x822BAD50 PC1.2 0x00561050 PC1.1 0x00555CF0 PC1.0 0x00556330 XB1.0 ?.
BSTreeNode* BSTreeModel::CreateArt(float afScale)
{
    NiPointer<NiRefObject> sprigid;
    UInt16 slevels;
    BSShaderManager::SDInfo* pShaderEntry;
    if (!pSpeedTree)
        return 0;
    if (fTrunkHeight > 64.0f)
    {
        if (afScale == 1.0f)
            sprigid = spRigidBody;
        else
        {
            BS_ASSERT_LINE(afScale != 0.0f, "C:\\Projects\\tes4\\TES Shared\\SpeedTree\\BSTreeModel.cpp", 907);
            sprigid = bhkUtilFunctions::CreateTree(fTrunkHeight * afScale, (float)(fTrunkWidth * afScale * 0.5f));
        }
    }
    BSTreeNode* pretval = new BSTreeNode(this, (bhkRigidBody*)(NiRefObject*)sprigid);
    if (pspBranchData && pspBranchShaderProperties && pspBranchRendSpecProperties)
    {
        slevels = GetNumBranchLODLevels();
        pShaderEntry = BSShaderManager::GetSDInfo(4);
        NiNode* pnode = pretval->GetBranchNode();
        if (pnode && spBranchTextureProp)
            pnode->AttachProperty(spBranchTextureProp);
        for (UInt16 slevel = 0; slevel < slevels; ++slevel)
        {
            if (!pspBranchData[slevel])
                continue;
            NiTriStrips* pStrips = new NiTriStrips(pspBranchData[slevel]);
            NiProperty* ppropAlpha = BSTreeModel::CreateAlphaProperty();
            if (ppropAlpha)
            {
                static_cast<NiAlphaProperty*>(ppropAlpha)->SetAlphaTesting(false);
                pStrips->AttachProperty(ppropAlpha);
            }
            if (pspBranchShaderProperties[slevel])
            {
                ((BSShaderProperty*)pspBranchShaderProperties[slevel])->ClearRenderPasses();
                pStrips->AttachProperty((NiProperty*)pspBranchShaderProperties[slevel]);
            }
            if (IsInstance())
            {
                if (pspBranchRendSpecProperties[slevel])
                    pStrips->AttachProperty((NiProperty*)pspBranchRendSpecProperties[slevel]);
                pStrips->SetShader((NiShader*)(NiD3DShader*)pShaderEntry->spShader);
            }
            pretval->AddBranchLevel(slevel, pStrips);
        }
        if (!IsInstance())
        {
            BSShaderManager::PrepareObject(pretval->GetBranchNode(), 4, 1, 1);
            for (UInt16 slevel = 0; slevel < slevels; ++slevel)
            {
                NiTriBasedGeom* pgeom = pretval->GetBranchLevel(slevel);
                if (!pgeom)
                    continue;
                pspBranchRendSpecProperties[slevel] = (NiRendererSpecificProperty*)pgeom->GetProperty(NiProperty::REND_SPEC);
                NiRenderer::GetRenderer()->PrecacheGeometry(pgeom, 0, 0, 0);
            }
        }
    }
    if (pspLeafData && pspLeafShaderProperties && pspLeafRendSpecProperties)
    {
        slevels = GetNumLeafLODLevels();
        pShaderEntry = BSShaderManager::GetSDInfo(6);
        for (UInt16 slevel = 0; slevel < slevels; ++slevel)
        {
            if (!pspLeafData[slevel])
                continue;
            NiTriShape* pShape = new NiTriShape(pspLeafData[slevel]);
            NiProperty* ppropAlpha = BSTreeModel::CreateAlphaProperty();
            if (ppropAlpha)
                pShape->AttachProperty(ppropAlpha);
            if (pspLeafShaderProperties[slevel])
            {
                ((BSShaderProperty*)pspLeafShaderProperties[slevel])->ClearRenderPasses();
                pShape->AttachProperty((NiProperty*)pspLeafShaderProperties[slevel]);
            }
            if (pspLeafRendSpecProperties[slevel])
                pShape->AttachProperty((NiProperty*)pspLeafRendSpecProperties[slevel]);
            pretval->AddLeafLevel(slevel, pShape);
            pShape->SetShader((NiShader*)(NiD3DShader*)pShaderEntry->spShader);
            ((NiShader*)(NiD3DShader*)pShaderEntry->spShader)->SetupGeometry(pShape);
            NiRenderer::GetRenderer()->PrecacheGeometry(pShape, 0, 0, 0);
        }
    }
    pretval->GetBillboardNode();
    if (spBillboard)
        pretval->SetBillboard(spBillboard);
    pretval->UpdateProperties();
    pretval->UpdateEffects();
    pretval->UpdateSelected(0.0f);
    pretval->MakeHavokLeaves(pSpeedTree, afScale);
    return pretval;
}

// Lock of the tree model copy in BSTreeModel::InitAsInstance.
// INIT PC1.2.1 0x009F9510 XB1.2.1 0x82A04C30 PC1.2 0x009F9230 PC1.1 0x009C5960 PC1.0 0x009B7050 XB1.0 ?.
// DEST PC1.2.1 0x00A23810 XB1.2.1 0x82A20140 PC1.2 0x00A23530 PC1.1 0x009F8B40 PC1.0 0x009E74C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B39F80 XB1.2.1 0x82AF2E00 PC1.2 0x00B39F80 PC1.1 0x00AF9B00 PC1.0 0x00AE0A00 XB1.0 ?. Name src: inferred
BSCriticalSection g_kTreeModelLock;


// Makes this model an instance of a base model: an instance of its SpeedTree runtime, its textures shared and
// its branch and leaf geometry per LOD level cloned. Fails when the base has no runtime, is an instance
// itself, or this model is already set up.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005630A0 XB1.2.1 0x822BB2A0 PC1.2 0x00563030 PC1.1 0x00556D70 PC1.0 0x005573E0 XB1.0 ?.
bool BSTreeModel::InitAsInstance(BSTreeModel* apInstanceFrom)
{
    g_kTreeModelLock.Enter("na");
    if (apInstanceFrom && apInstanceFrom->pSpeedTree && !apInstanceFrom->IsInstance() && !eType)
    {
        pSpeedTree = apInstanceFrom->pSpeedTree->MakeInstance();
        if (pSpeedTree)
        {
            spTreeParent = apInstanceFrom;
            eType = BTMT_INSTANCE;
            spBranchTextureProp = apInstanceFrom->spBranchTextureProp;
            spLeafFrondTexture = apInstanceFrom->spLeafFrondTexture;
            spBillboardTextureProperty = apInstanceFrom->spBillboardTextureProperty;
            spLeafShaderData = apInstanceFrom->spLeafShaderData;
            fCurveScalar = apInstanceFrom->fCurveScalar;
            iSeed = apInstanceFrom->iSeed;
            fTrunkHeight = apInstanceFrom->fTrunkHeight;
            fTrunkWidth = apInstanceFrom->fTrunkWidth;
            if (apInstanceFrom->spRigidBody)
            {
                BSCloningProcess cloneData(1.0f);
                spRigidBody = (bhkRigidBody*)apInstanceFrom->spRigidBody->Clone(cloneData);
            }
            else
                spRigidBody = 0;
            unsigned short usLevels = GetNumBranchLODLevels();
            if (usLevels > 0 && apInstanceFrom->pspBranchData && apInstanceFrom->pspBranchShaderProperties && apInstanceFrom->pspBranchRendSpecProperties)
            {
                pspBranchData = new NiPointer<NiTriStripsData>[usLevels];
                pspBranchShaderProperties = new NiPointer<SpeedTreeBranchShaderProperty>[usLevels];
                pspBranchRendSpecProperties = new NiPointer<NiRendererSpecificProperty>[usLevels];
                for (unsigned short i = 0; i < usLevels; i++)
                {
                    pspBranchData[i] = apInstanceFrom->pspBranchData[i];
                    if (apInstanceFrom->pspBranchShaderProperties[i])
                        pspBranchShaderProperties[i] = (SpeedTreeBranchShaderProperty*)apInstanceFrom->pspBranchShaderProperties[i]->Clone();
                    else
                        pspBranchShaderProperties[i] = 0;
                    pspBranchRendSpecProperties[i] = apInstanceFrom->pspBranchRendSpecProperties[i];
                }
            }
            if (pSpeedTree)
            {
                unsigned short usLeaves = pSpeedTree->GetNumLeafLodLevels();
                if (usLeaves > 0 && apInstanceFrom->pspLeafData && apInstanceFrom->pspLeafShaderProperties && apInstanceFrom->pspLeafRendSpecProperties)
                {
                    pspLeafData = new NiPointer<NiTriShapeData>[usLeaves];
                    pspLeafShaderProperties = new NiPointer<SpeedTreeLeafShaderProperty>[usLeaves];
                    pspLeafRendSpecProperties = new NiPointer<NiRendererSpecificProperty>[usLeaves];
                    for (unsigned short i = 0; i < usLeaves; i++)
                    {
                        pspLeafData[i] = apInstanceFrom->pspLeafData[i];
                        if (apInstanceFrom->pspLeafShaderProperties[i])
                            pspLeafShaderProperties[i] = (SpeedTreeLeafShaderProperty*)apInstanceFrom->pspLeafShaderProperties[i]->Clone();
                        else
                            pspLeafShaderProperties[i] = 0;
                        pspLeafRendSpecProperties[i] = apInstanceFrom->pspLeafRendSpecProperties[i];
                    }
                }
            }
            if (apInstanceFrom->spBillboard)
                spBillboard = (NiTriShape*)apInstanceFrom->spBillboard->Clone();
            g_kTreeModelLock.Leave();
            return true;
        }
    }
    g_kTreeModelLock.Leave();
    return false;
}

typedef LockFreeMap<char const *, Model * > ModelMap;

// Pointer without the deletion mark.
// Like Find, but matches the node holding the value.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0055EF30 XB1.2.1 0x82156E88 PC1.2 0x0055F360 PC1.1 - PC1.0 - XB1.0 ?.
bool ModelMap::LockFreeMapInterface::FindValue(UInt32 aiBucket, Model* const& arData)
{
    MarkedPointer<HashListNode> UnmarkedCurrent;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode>* pBucket = &pOwner->pBuckets[aiBucket];
    for (;;)
    {
        pPrev = pBucket;
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        MarkedPointer<HashListNode> UnmarkedCurrentTemp;
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        bool bRestart = false;
        for (;;)
        {
            if (!Current.GetPointer())
                return false;
            Next = Current.GetPointer()->pNext;
            *pReferencedNodes[0] = Next.GetPointer();
            if (Next != Current.GetPointer()->pNext)
                {
                    bRestart = true;
                    break;
                }
            Model* pValue = Current.GetPointer()->Data;
            UnmarkedCurrent.pPointer = Current.GetPointer();
            UnmarkedCurrent.SetMark(false);
            if (*pPrev != UnmarkedCurrent)
                {
                    bRestart = true;
                    break;
                }
            if (!Next.GetMark())
            {
                if (pValue == arData)
                    return true;
                pPrev = &Current.GetPointer()->pNext;
                *pReferencedNodes[2] = Current.GetPointer();
            }
            else
            {
                UnmarkedNext.pPointer = Next.GetPointer();
                UnmarkedNext.SetMark(false);
                if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(uintptr_t)(int)UnmarkedNext, (void*)(uintptr_t)(int)UnmarkedCurrent))
                    DeleteNode(Current.GetPointer());
                else
                    {
                    bRestart = true;
                    break;
                }
            }
            Current = Next;
            *pReferencedNodes[1] = Next.GetPointer();
        }
        if (bRestart)
            continue;
    }
}
