// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESRoad.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <malloc.h>
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TES.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include <windows.h>
#include "TESShared/GlobalFunc.h"

// FUNCTION PC1.2.1 0x004E9F20 XB1.2.1 0x82229CD8 PC1.2 0x004E9E80 PC1.1 0x004DFD00 PC1.0 0x004DFF20 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E9050 XB1.2.1 0x82229D50 PC1.2 0x004E8FB0 PC1.1 0x004DEDB0 PC1.0 0x004DEFD0 XB1.0 ?.
void TESRoad::ClearData()
{
    ClearAllRoadPoints();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E8740 XB1.2.1 0x82229D58 PC1.2 0x004E85B0 PC1.1 0x004DE4E0 PC1.0 0x004DE700 XB1.0 ?.
TESForm* TESRoad::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    return dynamic_cast<TESRoad*>(TESForm::CreateDuplicateForm(false, apCopyMap));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E9A50 XB1.2.1 0x82229DB0 PC1.2 0x004E99B0 PC1.1 0x004DF7F0 PC1.0 0x004DFA10 XB1.0 ?.
void TESRoad::Copy(TESForm* apCopy)
{
    TESRoad* pcopyroad = dynamic_cast<TESRoad*>(apCopy);
    if (!pcopyroad)
        return;
    ClearAllRoadPoints();
    NiTPointerMap<unsigned int, BSSimpleList<TESConnectedPoint*>*>* map = &pcopyroad->PointMap;
    UInt32 key;
    BSSimpleList<TESConnectedPoint*>* plist;
    void* it = map->GetFirstPos();
    while (it)
    {
        plist = 0;
        map->GetNext(it, key, plist);
        for (BSSimpleList<TESConnectedPoint*>* pconlist = plist; pconlist; pconlist = pconlist->m_pkNext)
        {
            if (pconlist->IsEmpty())
                break;
            TESConnectedPoint* pcopypoint = pconlist->m_item;
            TESConnectedPoint* ppoint = new TESConnectedPoint;
            ppoint->SetCoord(pcopypoint->GetCoord());
            AddRoadPoint(ppoint);
        }
    }
    it = map->GetFirstPos();
    while (it)
    {
        plist = 0;
        map->GetNext(it, key, plist);
        for (; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            TESConnectedPoint* pcopypoint = plist->m_item;
            TESConnectedPoint* ppoint = GetRoadPointByCoord(pcopypoint->GetCoord());
            for (BSSimpleList<TESConnectedPoint*>* connection = pcopypoint->GetConnections(); connection; connection = connection->m_pkNext)
            {
                if (connection->IsEmpty())
                    break;
                TESConnectedPoint* other = GetRoadPointByCoord(connection->m_item->GetCoord());
                if (other)
                {
                    BSSimpleList<TESConnectedPoint*>* last = ppoint->GetConnections();
                    BSSimpleList<TESConnectedPoint*>** next = &last->m_pkNext;
                    if (*next)
                    {
                        do
                        {
                            last = *next;
                            next = &last->m_pkNext;
                        } while (*next);
                    }
                    if (last->m_item)
                        last->m_pkNext = new BSSimpleList<TESConnectedPoint*>(other);
                    else
                        last->m_item = other;
                }
            }
        }
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004E9CA0 XB1.2.1 0x8222A128 PC1.2 0x004E9C00 PC1.1 0x004DFA40 PC1.0 0x004DFC60 XB1.0 ?.
bool TESRoad::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != ROAD_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'PRGP':
            {
                UInt32 subSize = apFile->GetChunkSize();
                UInt32 inumpoints = subSize >> 4;
                PT_DATA* ppointdata = new PT_DATA[inumpoints];
                apFile->GetChunkData(ppointdata, inumpoints * sizeof(PT_DATA));
                TESConnectedPoint** ppointarray = new TESConnectedPoint*[inumpoints];
                UInt32 iconcount = 0;
                for (UInt32 i = 0; i < inumpoints; i++)
                {
                    TESConnectedPoint* ppoint = new TESConnectedPoint;
                    ppoint->SetCoord(ppointdata[i].PointCoord);
                    AddRoadPoint(ppoint);
                    ppointarray[i] = ppoint;
                    iconcount += ppointdata[i].iNumConnections;
                }
                if (iconcount && apFile->NextChunk() && apFile->GetTESChunk() == 'RRGP')
                {
                    NiPoint3* pcondata = new NiPoint3[iconcount];
                    apFile->GetChunkData(pcondata, iconcount * sizeof(NiPoint3));
                    UInt32 iindex = 0;
                    for (UInt32 i = 0; i < inumpoints; i++)
                    {
                        TESConnectedPoint* ppoint = ppointarray[i];
                        for (UInt32 j = 0; j < ppointdata[i].iNumConnections; j++)
                        {
                            TESConnectedPoint* pconpoint = GetRoadPointByCoord(pcondata[iindex]);
                            if (pconpoint)
                                ppoint->AddConnection(pconpoint);
                            iindex++;
                        }
                    }
                    delete[] pcondata;
                }
                delete[] ppointdata;
                delete[] ppointarray;
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E87C0 XB1.2.1 0x8222A500 PC1.2 0x004E8720 PC1.1 0x004DE740 PC1.0 0x004DE960 XB1.0 ?.
void TESRoad::Save()
{
    StartForm();
    if (iPointCount && !GetDelete())
    {
        PT_DATA* ppointdata = new PT_DATA[this->iPointCount];
        UInt32 pointCount = 0;
        UInt32 iconcount = 0;
        void* it = PointMap.GetFirstPos();
        while (it)
        {
            UInt32 key;
            BSSimpleList<TESConnectedPoint*>* plist = 0;
            PointMap.GetNext(it, key, plist);
            BSSimpleList<TESConnectedPoint*>* pconlist = plist;
            while (pconlist && !pconlist->IsEmpty())
            {
                TESConnectedPoint* ppoint = pconlist->m_item;
                UInt32 count = ppoint->GetConnections()->ItemsInList();
                const NiPoint3* pcondata = &ppoint->GetCoord();
                iconcount += count;
                ppointdata[pointCount].PointCoord = *pcondata;
                ppointdata[pointCount].iNumConnections = count;
                pointCount++;
                pconlist = pconlist->m_pkNext;
            }
        }
        AddChunk(PGRP_ID, ppointdata, this->iPointCount * sizeof(PT_DATA));
        delete[] ppointdata;
        NiPoint3* connectionData = new NiPoint3[iconcount];
        UInt32 iindex = 0;
        it = PointMap.GetFirstPos();
        while (it)
        {
            UInt32 key;
            BSSimpleList<TESConnectedPoint*>* pconlist = 0;
            PointMap.GetNext(it, key, pconlist);
            for (; pconlist; pconlist = pconlist->m_pkNext)
            {
                if (pconlist->IsEmpty())
                    break;
                for (BSSimpleList<TESConnectedPoint*>* connection = pconlist->m_item->GetConnections(); connection; connection = connection->m_pkNext)
                {
                    if (connection->IsEmpty())
                        break;
                    const NiPoint3* pcondata = &connection->m_item->GetCoord();
                    connectionData[iindex++] = *pcondata;
                }
            }
        }
        AddChunk(PGRC_ID, connectionData, iconcount * sizeof(NiPoint3));
        delete[] connectionData;
    }
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E8B30 XB1.2.1 0x8222AAA0 PC1.2 0x004E8A90 PC1.1 0x004DE640 PC1.0 0x004DE860 XB1.0 ?.
bool TESRoad::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        TESForm* pparentworld = pParentWorld;
        if (abAllowParentGroups)
            bretval = pparentworld->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
        if (!bretval && apGroupFORM->iFormID == 1 && pparentworld->FormIDMatchesWithoutIndex(apGroupFORM->flags))
            bretval = true;
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E8BA0 XB1.2.1 0x8222AB58 PC1.2 0x004E8B00 PC1.1 0x004DE6B0 PC1.0 0x004DE8D0 XB1.0 ?.
void TESRoad::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (apOutGroupFORM)
    {
        FORM* parentGroup = &apParentGroup->GroupData;
        apOutGroupFORM->form = 0;
        if (parentGroup && parentGroup->iFormID == 0
            && parentGroup->flags == formEnumString[WRLD_ID].iFormString)
        {
            apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
            apOutGroupFORM->iFormID = 1;
            apOutGroupFORM->flags = pParentWorld->GetFormID();
            apOutGroupFORM->length = 0;
            apOutGroupFORM->iVersionControl = 0;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E89F0 XB1.2.1 0x8222A888 PC1.2 0x004E8950 PC1.1 0x004DE510 PC1.0 0x004DE730 XB1.0 ?.
bool TESRoad::SavesBefore(TESForm* apForm)
{
    if (TESWorldSpace::IsFormTypeWorldChild(apForm->GetFormType()))
    {
        TESForm* world = 0;
        TESObjectCELL* pcell;
        switch (apForm->GetFormType())
        {
        case CELL_ID:
            pcell = dynamic_cast<TESObjectCELL*>(apForm);
            if (pcell)
                world = pcell->GetWorldSpace();
            break;
        case TLOD_ID:
            {
                TESTerrainLODQuadRoot* pLOD = dynamic_cast<TESTerrainLODQuadRoot*>(apForm);
                if (pLOD)
                {
                    TESForm* temp = (TESForm*)pLOD->GetWorldSpace();
                    world = temp;
                }
            }
            break;
        case ROAD_ID:
            {
                TESRoad* proad = dynamic_cast<TESRoad*>(apForm);
                if (proad)
                    world = proad->pParentWorld;
            }
            break;
        default:
            {
                TESChildCell* pcellchild = dynamic_cast<TESChildCell*>(apForm);
                if (pcellchild)
                {
                    pcell = pcellchild->GetSaveParentCell();
                    if (pcell)
                        world = pcell->GetWorldSpace();
                }
            }
            break;
        }
        TESForm* grid = pParentWorld;
        if (world == grid)
            return apForm->GetFormType() != TLOD_ID ? true : false;
        return grid->SavesBefore(world);
    }
    return pParentWorld->SavesBefore(apForm);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E8BF0 XB1.2.1 0x8222ABC0 PC1.2 0x004E8B50 PC1.1 0x004DE710 PC1.0 0x004DE930 XB1.0 ?.
void TESRoad::SetAltered(bool abAltered)
{
    if (abAltered)
    {
        if (GetWorldSpace())
            ((TESForm*)GetWorldSpace())->SetAltered(true);
    }
    TESForm::SetAltered(abAltered);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004E8AF0 XB1.2.1 0x8222AA48 PC1.2 0x004E8A50 PC1.1 0x004DE600 PC1.0 0x004DE820 XB1.0 ?.
bool TESRoad::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 4:
        case 5:
            bretval = true;
            break;
        default:
            return pParentWorld->SavesBefore(apGroupFORM);
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E8C20 XB1.2.1 0x8222ADB0 PC1.2 0x004E8B80 PC1.1 0x004DEA10 PC1.0 0x004DEC30 XB1.0 ?.
void TESRoad::ClearAllRoadPoints()
{
    UInt32 key;
    BSSimpleList<TESConnectedPoint*>* plist;
    void* it = PointMap.GetFirstPos();
    while (it)
    {
        plist = 0;
        PointMap.GetNext(it, key, plist);
        while (plist && !plist->IsEmpty())
        {
            delete plist->m_item;
            plist->RemoveHead();
        }
        if (plist)
            delete plist;
    }
    PointMap.RemoveAll();
    iPointCount = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E8DB0 XB1.2.1 ? PC1.2 0x004E8D10 PC1.1 0x004DEBB0 PC1.0 0x004DEDD0 XB1.0 ?.
TESConnectedPoint* TESRoad::FindClosestRoadPointInList(const NiPoint3& aCoord, BSSimpleList<TESConnectedPoint*>* apList, float& afOutDist)
{
    float fclosedist = FLT_MAX;
    TESConnectedPoint* pretpoint = 0;
    if (apList)
    {
        for (; apList; apList = apList->m_pkNext)
        {
            if (apList->IsEmpty())
                break;
            TESConnectedPoint* ppoint = apList->m_item;
            const NiPoint3* pCoord = &ppoint->GetCoord();
            float fDistance = (*pCoord - aCoord).Length();
            if (fDistance < fclosedist)
            {
                fclosedist = fDistance;
                pretpoint = ppoint;
            }
        }
    }
    afOutDist = fclosedist;
    return pretpoint;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E8E80 XB1.2.1 0x8222B7F8 PC1.2 0x004E8DE0 PC1.1 0x004DEC40 PC1.0 0x004DEE60 XB1.0 ?.
void TESRoad::ClearAStarData()
{
    UInt32 key;
    BSSimpleList<TESConnectedPoint*>* list;
    void* position = PointMap.GetFirstPos();
    while (position)
    {
        list = 0;
        PointMap.GetNext(position, key, list);
        while (list && !list->IsEmpty())
        {
            ((AStarNode*)list->m_item)->ClearAStarData();
            list = list->m_pkNext;
        }
    }
}

// FUNCTION PC1.2.1 0x004E99E0 XB1.2.1 ? PC1.2 0x004E9940 PC1.1 0x004DF790 PC1.0 0x004DF9B0 XB1.0 ?.
TESRoad::~TESRoad()
{
    ClearAllRoadPoints();
}

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x00452600 XB1.2.1 0x821F1920 PC1.2 0x004E9F20 PC1.1 0x0072F690 PC1.0 0x006E0FB0 XB1.0 ?.
template void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, BSSimpleList<TESConnectedPoint*>*>::GetNext(NiTMapIterator& pos, unsigned int& key, BSSimpleList<TESConnectedPoint*>*& val) const;

// Whether two points are within a distance on each axis.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E8D00 XB1.2.1 0x8222AF20 PC1.2 0x004E8C60 PC1.1 0x004DEB10 PC1.0 0x004DED30 XB1.0 ?.
TESConnectedPoint* TESRoad::GetRoadPointByCoord(const NiPoint3& aCoord)
{
    TESConnectedPoint* result = 0;
    BSSimpleList<TESConnectedPoint*>* found = GetCellPointList(FastFloatToInt(aCoord.x) >> 12, FastFloatToInt(aCoord.y) >> 12);
    for (BSSimpleList<TESConnectedPoint*>* plist = found; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        if (CloseEnough(&plist->GetItem()->GetCoord(), &aCoord, 2.0f))
        {
            result = plist->GetItem();
            break;
        }
    }
    return result;
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A9030 XB1.2.1 0x825E4648 PC1.2 0x004BC8B0 PC1.1 0x0072F660 PC1.0 0x0072F910 XB1.0 ?.
template NiTMapIterator NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, BSSimpleList<TESConnectedPoint*>*>::GetFirstPos() const;

// FUNCTION PC1.2.1 0x004E8FA0 XB1.2.1 0x82229C40 PC1.2 0x004E8F00 PC1.1 0x004DF6F0 PC1.0 0x004DF910 XB1.0 ?.
TESRoad::TESRoad()
{
    SetFormType(ROAD_ID);
    pParentWorld = 0;
    iPointCount = 0;
    TESForm::InitializeData();
}

// FUNCTION PC1.2.1 0x004E9FC0 XB1.2.1 ? PC1.2 0x004E9F90 PC1.1 0x004E0980 PC1.0 0x004E0BA0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,int,TESTerrainLODQuadRoot *>;

// FUNCTION PC1.2.1 0x004E9FE0 XB1.2.1 0x8222DED0 PC1.2 0x004E9FB0 PC1.1 0x004E0A10 PC1.0 0x004E0C30 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, int, TESTerrainLODQuadRoot * >;

// FUNCTION PC1.2.1 0x004E8790 XB1.2.1 0x8222B910 PC1.2 0x004E86F0 PC1.1 0x004DED70 PC1.0 0x004DEF90 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<TESConnectedPoint * > * >;

// FUNCTION PC1.2.1 0x004EA3C0 XB1.2.1 0x8222DF98 PC1.2 0x004EA390 PC1.1 0x004E09A0 PC1.0 0x004E0BC0 XB1.0 ?.
template <>
NiTPointerMap<int, TESTerrainLODQuadRoot * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004EA430 XB1.2.1 0x8222DF38 PC1.2 0x004EA400 PC1.1 0x004E1520 PC1.0 0x004E1750 XB1.0 ?.
template class NiTPointerMap<int, TESTerrainLODQuadRoot * >;

// FUNCTION PC1.2.1 0x004E8F10 XB1.2.1 ? PC1.2 0x004E8E70 PC1.1 0x004DED00 PC1.0 0x004DEF20 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, BSSimpleList<TESConnectedPoint * > * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004E8F80 XB1.2.1 0x8222B978 PC1.2 0x004E8EE0 PC1.1 0x004DF6D0 PC1.0 0x004DF8F0 XB1.0 ?.
template class NiTPointerMap<unsigned int, BSSimpleList<TESConnectedPoint * > * >;

// NiPoint3 with the three-component constructor NiPoint3.h lacks.
// Type location src: inferred.
// CLASS RoadPoint. Name src: inferred
struct RoadPoint : public NiPoint3
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RoadPoint(float afX, float afY, float afZ)
    {
        x = afX;
        y = afY;
        z = afZ;
    }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E94C0 XB1.2.1 0x8222B348 PC1.2 0x004E9420 PC1.1 0x004DF250 PC1.0 0x004DF470 XB1.0 ?.
bool TESRoad::BuildRoadPath(const NiPoint3& aStartCoord, const NiPoint3& aDestCoord, WaypointList* apOutList)
{
    bool bretval = false;
    if (apOutList)
    {
        SInt32 istartcellx = FastFloatToInt(aStartCoord.x) >> 12;
        SInt32 istartcelly = FastFloatToInt(aStartCoord.y) >> 12;
        SInt32 idestcellx = FastFloatToInt(aDestCoord.x) >> 12;
        SInt32 idestcelly = FastFloatToInt(aDestCoord.y) >> 12;
        TESObjectCELL* pstartcell = GetWorldSpace()->GetCellFromCellCoord(istartcellx, istartcelly);
        TESObjectCELL* pdestcell = GetWorldSpace()->GetCellFromCellCoord(idestcellx, idestcelly);
        if (!tes->IsCellLoaded(pstartcell, true) || !tes->IsCellLoaded(pdestcell, true))
        {
            TESConnectedPoint* pstartpoint = FindClosestRoadPoint(aStartCoord);
            TESConnectedPoint* pdestpoint = FindClosestRoadPoint(aDestCoord);
            if (pstartpoint && pdestpoint && pstartpoint != pdestpoint)
            {
                const NiPoint3* pCoord = &pstartpoint->GetCoord();
                float fstartdist = (aStartCoord - *pCoord).Length();
                pCoord = &pdestpoint->GetCoord();
                float fdestdist = (aDestCoord - *pCoord).Length();
                float fDirectDist = (aStartCoord - aDestCoord).Length();
                if (fstartdist < 1000.0f || fstartdist + fdestdist < fDirectDist)
                {
                    AStarGrid astargrid;
                    if (astargrid.BuildRoadPath(pstartpoint, pdestpoint, apOutList))
                    {
                        WaypointNode* pnode = (WaypointNode*)apOutList->GetFirstNode();
                        if (pnode)
                        {
                            WaypointNode* pnext = pnode->GetNext();
                            if (pnext)
                            {
                                float fstarttonext = (aStartCoord - pnode->GetCoord()).Length();
                                float fStepDist = (pnode->GetCoord() - pnext->GetCoord()).Length();
                                if (fstarttonext < fStepDist)
                                    apOutList->RemoveNode((WaypointNode*)apOutList->GetFirstNode());
                            }
                        }
                        bretval = true;
                    }
                    ClearAStarData();
                }
            }
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E97F0 XB1.2.1 0x8222B5F0 PC1.2 0x004E9750 PC1.1 0x004DF500 PC1.0 0x004DF720 XB1.0 ?.
bool TESRoad::InsertRoadPathInPathLowTargets(BSSimpleList<PathLowTarget*>* apList, PathLowTarget* apInsertAfter,
                                             const NiPoint3& aStartCoord, const NiPoint3& aDestCoord)
{
    bool bretval = false;
    if (apList && aStartCoord.x != FLT_MAX && aDestCoord.x != FLT_MAX)
    {
        WaypointList roadpoints;
        if (!BuildRoadPath(aStartCoord, aDestCoord, &roadpoints))
            roadpoints.ClearList();
        WaypointNode* pnode = (WaypointNode*)roadpoints.GetFirstNode();
        if (pnode)
        {
            if (apInsertAfter)
            {
                BSSimpleList<PathLowTarget*>* plist = apList;
                while (plist)
                {
                    if (plist->IsEmpty())
                        break;
                    if (plist->m_item == apInsertAfter)
                    {
                        apList = plist;
                        break;
                    }
                    plist = plist->m_pkNext;
                }
            }
            else
            {
                PathLowTarget* pFirst = new PathLowTarget;
                pFirst->SetTargetType(PATHLOWTARGET_COORD);
                pFirst->SetCoord(pnode->GetCoord());
                apList->AddHead(pFirst);
                pnode = pnode->GetNext();
            }
            if (apList)
            {
                BSSimpleList<PathLowTarget*>* pinsertlist = apList;
                apList = apList->GetNext();
                while (pnode)
                {
                    PathLowTarget* ptarg = new PathLowTarget;
                    ptarg->SetTargetType(PATHLOWTARGET_COORD);
                    ptarg->SetCoord(pnode->GetCoord());
                    BSSimpleList<PathLowTarget*>* pafterlist = new BSSimpleList<PathLowTarget*>;
                    if (ptarg)
                        pafterlist->SetItem(ptarg);
                    pafterlist->m_pkNext = apList;
                    pinsertlist->m_pkNext = pafterlist;
                    pnode = pnode->GetNext();
                    pinsertlist = pinsertlist->GetNext();
                }
                bretval = true;
            }
        }
    }
    return bretval;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8222AC30 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline BSSimpleList<TESConnectedPoint*>* TESRoad::GetCellPointList(SInt32 aiCellX, SInt32 aiCellY)
{
    UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    BSSimpleList<TESConnectedPoint*>* pList = 0;
    PointMap.GetAt(ikey, pList);
    return pList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E9150 XB1.2.1 0x8222B050 PC1.2 0x004E90B0 PC1.1 0x004DEEC0 PC1.0 0x004DF0E0 XB1.0 ?.
TESConnectedPoint* TESRoad::FindClosestRoadPoint(const NiPoint3& aCoord)
{
    TESConnectedPoint* ppoint = 0;
    float fclosedist = FLT_MAX;
    if (PointMap.GetCount())
    {
        bool bFirst = true;
        SInt32 icellsPerLoop = 0;
        SInt32 icurrentCellX = FastFloatToInt(aCoord.x) >> 12;
        SInt32 icurrentCellY = FastFloatToInt(aCoord.y) >> 12;
        float fdist = FLT_MAX;
        BSSimpleList<TESConnectedPoint*>* pList = GetCellPointList(icurrentCellX, icurrentCellY);
        TESConnectedPoint* pretpoint = this->FindClosestRoadPointInList(aCoord, pList, fdist);
        if (pretpoint && fdist < fclosedist)
        {
            ppoint = pretpoint;
            fclosedist = fdist;
        }
        while ((bFirst || !ppoint) && icellsPerLoop < 20)
        {
            icurrentCellX--;
            bFirst = false;
            icurrentCellY--;
            icellsPerLoop += 2;
            SInt32 i;
            for (i = 0; i < icellsPerLoop; i++, icurrentCellX++)
            {
                pList = GetCellPointList(icurrentCellX, icurrentCellY);
                pretpoint = this->FindClosestRoadPointInList(aCoord, pList, fdist);
                if (pretpoint && fdist < fclosedist)
                {
                    ppoint = pretpoint;
                    fclosedist = fdist;
                }
            }
            for (i = 0; i < icellsPerLoop; i++, icurrentCellY++)
            {
                pList = GetCellPointList(icurrentCellX, icurrentCellY);
                pretpoint = this->FindClosestRoadPointInList(aCoord, pList, fdist);
                if (pretpoint && fdist < fclosedist)
                {
                    ppoint = pretpoint;
                    fclosedist = fdist;
                }
            }
            for (i = 0; i < icellsPerLoop; i++, icurrentCellX--)
            {
                pList = GetCellPointList(icurrentCellX, icurrentCellY);
                pretpoint = this->FindClosestRoadPointInList(aCoord, pList, fdist);
                if (pretpoint && fdist < fclosedist)
                {
                    ppoint = pretpoint;
                    fclosedist = fdist;
                }
            }
            for (i = 0; i < icellsPerLoop; i++, icurrentCellY--)
            {
                pList = GetCellPointList(icurrentCellX, icurrentCellY);
                pretpoint = this->FindClosestRoadPointInList(aCoord, pList, fdist);
                if (pretpoint && fdist < fclosedist)
                {
                    ppoint = pretpoint;
                    fclosedist = fdist;
                }
            }
        }
    }
    return ppoint;
}

// FUNCTION PC1.2.1 0x004E8770 XB1.2.1 ? PC1.2 0x004E86D0 PC1.1 0x004DECE0 PC1.0 0x004DEF00 XB1.0 ?.


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004E9060 XB1.2.1 0x8222ACC8 PC1.2 0x004E8FC0 PC1.1 0x004DEDC0 PC1.0 0x004DEFE0 XB1.0 ?.
void TESRoad::AddRoadPoint(TESConnectedPoint* apPoint)
{
    if (!apPoint || GetRoadPointByCoord(apPoint->GetCoord()))
        return;
    SInt32 icellx = FastFloatToInt(apPoint->GetCoord().x) >> 12;
    SInt32 icelly = FastFloatToInt(apPoint->GetCoord().y) >> 12;
    BSSimpleList<TESConnectedPoint*>* plist;
    UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(icellx, icelly);
    plist = 0;
    PointMap.GetAt(ikey, plist);
    BSSimpleList<TESConnectedPoint*>* list = plist;
    if (!list)
    {
        list = new BSSimpleList<TESConnectedPoint*>;
        ikey = TESWorldSpace::GetKeyForCellCoord(icellx, icelly);
        PointMap.SetAt(ikey, list);
    }
    list->AddHead(apPoint);
    iPointCount++;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452570 XB1.2.1 0x8218BCB0 PC1.2 0x004E85E0 PC1.1 F0x00676DF0 PC1.0 F0x006E3B90 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::SetAt(
    const NiObject* key, UInt32 value)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<const NiObject*, unsigned int>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, value);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, value);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_kAllocator.m_uiCount;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004524C0 XB1.2.1 0x82235EB0 PC1.2 0x004EF2C0 PC1.1 0x0066C120 PC1.0 0x006E2F60 XB1.0 ?.
bool NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::RemoveAt(
    const NiObject* key)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<const NiObject*, unsigned int>* pkItem = m_ppkHashTable[uiIndex];
    if (!pkItem)
        return false;
    if (IsKeysEqual(key, pkItem->m_key))
    {
        m_ppkHashTable[uiIndex] = pkItem->m_pkNext;
        ClearValue(pkItem);
        DeleteItem(pkItem);
        --m_kAllocator.m_uiCount;
        return true;
    }
    NiTMapItem<const NiObject*, unsigned int>* pkPrev = pkItem;
    pkItem = pkItem->m_pkNext;
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            pkPrev->m_pkNext = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            --m_kAllocator.m_uiCount;
            return true;
        }
        pkPrev = pkItem;
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

