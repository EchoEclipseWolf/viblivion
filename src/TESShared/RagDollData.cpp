// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/RagDollData.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/MobileObject.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RagDollData.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"

// FUNCTION PC1.2.1 0x00497210 XB1.2.1 ? PC1.2 0x004970D0 PC1.1 0x0048FA10 PC1.0 0x0048FD70 XB1.0 ?.
RagDollData::RagDollData()
{
    iBoneCount = 0;
    pBoneArray = 0;
}

// FUNCTION PC1.2.1 0x00497220 XB1.2.1 ? PC1.2 0x004970E0 PC1.1 0x0048FA20 PC1.0 0x0048FD80 XB1.0 ?.
RagDollData::~RagDollData()
{
    delete pBoneArray;
    iBoneCount = 0;
    this->pBoneArray = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00497240 XB1.2.1 ? PC1.2 0x00497100 PC1.1 0x0048FA40 PC1.0 0x0048FDA0 XB1.0 ?.
void RagDollData::Save()
{
    if (iBoneCount)
        TESForm::AddChunk(XRGD_ID, pBoneArray, this->iBoneCount * sizeof(RagDollBone));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497470 XB1.2.1 0x821C56A8 PC1.2 0x00497330 PC1.1 0x0048FBD0 PC1.0 0x0048FF30 XB1.0 ?.
bool RagDollData::Load(TESFile* apFile)
{
    bool result = false;
    if (apFile->GetTESChunk() == 'DGRX')
    {
        UInt32 isize = apFile->GetChunkSize();
        iBoneCount = isize / sizeof(RagDollBone);
        if (isize % this->iBoneCount == 0)
        {
            pBoneArray = new RagDollBone[iBoneCount];
            apFile->GetChunkData(this->pBoneArray, isize);
            result = true;
        }
        else
            iBoneCount = 0;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497370 XB1.2.1 ? PC1.2 0x00497230 PC1.1 0x0048FA60 PC1.0 0x0048FDC0 XB1.0 ?.
void RagDollData::Copy(RagDollData* apCopy)
{
    if (!apCopy)
        return;
    delete pBoneArray;
    iBoneCount = apCopy->iBoneCount;
    this->pBoneArray = new RagDollBone[this->iBoneCount];
    memcpy(pBoneArray, apCopy->pBoneArray, iBoneCount * sizeof(RagDollBone));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497270 XB1.2.1 ? PC1.2 0x00497130 PC1.1 0x0048FB00 PC1.0 0x0048FE60 XB1.0 ?.
bool RagDollData::Compare(RagDollData* apCompare)
{
    if (!apCompare)
        return true;
    if (iBoneCount != apCompare->iBoneCount)
        return true;
    if (this->iBoneCount && memcmp(pBoneArray, apCompare->pBoneArray, this->iBoneCount * sizeof(RagDollBone)))
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00497950 XB1.2.1 0x821C5858 PC1.2 0x00497810 PC1.1 0x00490140 PC1.0 0x004904A0 XB1.0 ?.
bool RagDollData::UpdateDataFromReference(TESObjectREFR* apRef)
{
    NiNode* pnode = 0;
    UInt32 ibone = 0;
    bool bsuccess = true;
    if (apRef && apRef->Get3D())
    {
        NiNode* pav = (NiNode*)apRef->Get3D();
        pnode = pav ? pav->IsNode() : 0;
        if (!iBoneCount)
            CreateRagDollBoneArray(apRef);
        if (iBoneCount)
            bsuccess = UpdateRagDollDataFromNode(pnode, ibone, false);
    }
    return ibone == this->iBoneCount && bsuccess;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkNiCollisionObject::SetReset(bool abReset)
{
    SetBit(abReset, RESET_POS);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00497830 XB1.2.1 ? PC1.2 0x004976F0 PC1.1 0x0048FFE0 PC1.0 0x00490340 XB1.0 ?.
bool RagDollData::UpdateReferenceFromData(TESObjectREFR* apRef)
{
    UInt32 ibone = 0;
    bool bsuccess = true;
    if (apRef && apRef->m_spData3D && iBoneCount)
    {
        NiNode* pnode = apRef->m_spData3D->IsNode();
        bsuccess = UpdateNodeFromRagDollData(pnode, ibone);
        if (!bsuccess)
            bhkWorld::SetMotion(pnode, (hkMotion::MotionType)true, true, false);
    }
    return ibone == this->iBoneCount && bsuccess;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00497500 XB1.2.1 0x821C5940 PC1.2 0x004973C0 PC1.1 0x0048FCC0 PC1.0 0x00490020 XB1.0 ?.
bool RagDollData::UpdateRagDollDataFromNode(NiNode* apNode, UInt32& aiBoneIndex, bool abInit)
{
    bool bsuccess = true;
    if (apNode && aiBoneIndex < iBoneCount && bsuccess)
    {
        bhkBlendCollisionObject* pcol = bhkBlendCollisionObject::GetbhkBlendCollisionObject(apNode);
        if (pcol)
        {
            if (abInit)
                pBoneArray[aiBoneIndex].iBoneID = (UInt8)(pcol->spWorldObject.m_pObject->GetCollisionFilter().iFilter >> 8) & 0x1F;
            else if (this->pBoneArray[aiBoneIndex].iBoneID != ((pcol->spWorldObject.m_pObject->GetCollisionFilter().iFilter >> 8) & 0x1F))
                return false;
            pBoneArray[aiBoneIndex].BonePos = apNode->GetTranslate();
            apNode->GetLocalTransform().m_Rotate.ToEulerAnglesXYZ(pBoneArray[aiBoneIndex].BoneRot.x, pBoneArray[aiBoneIndex].BoneRot.y, pBoneArray[aiBoneIndex].BoneRot.z);
            aiBoneIndex++;
        }
        UInt32 icount = apNode->GetArrayCount();
        for (UInt32 i = 0; i < icount; i++)
        {
            NiAVObject* pav = apNode->GetAt(i);
            if (pav)
            {
                NiNode* pnode = pav->IsNode();
                if (pnode && !UpdateRagDollDataFromNode(pnode, aiBoneIndex, abInit))
                    bsuccess = false;
            }
            if (aiBoneIndex >= this->iBoneCount)
                break;
        }
    }
    return bsuccess;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00497640 XB1.2.1 0x821C5B28 PC1.2 0x00497500 PC1.1 0x0048FE10 PC1.0 0x00490170 XB1.0 ?.
bool RagDollData::UpdateNodeFromRagDollData(NiNode* apNode, UInt32& aiBoneIndex)
{
    bool bretval = true;
    if (apNode && aiBoneIndex < iBoneCount)
    {
        bhkBlendCollisionObject* pcol = bhkBlendCollisionObject::GetbhkBlendCollisionObject(apNode);
        if (pcol)
        {
            bhkWorldObject* pObject = pcol->spWorldObject;
            hkWorldObject* pBody = pObject && pObject->phkObject ? static_cast<hkWorldObject*>(pObject->phkObject) : 0;
            hkCollidable* pCollidable = pBody ? bhkGetCollidable(pBody) : 0;
            UInt32 iboneID = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
            if (pBoneArray[aiBoneIndex].iBoneID != CFilter(iboneID).GetPart())
                return false;
            RagDollBone* pBone = &this->pBoneArray[aiBoneIndex];
            apNode->SetTranslate(pBone->BonePos);
            NiMatrix3 rot;
            rot.FromEulerAnglesXYZ(pBoneArray[aiBoneIndex].BoneRot.x, pBoneArray[aiBoneIndex].BoneRot.y,
                pBoneArray[aiBoneIndex].BoneRot.z);
            apNode->SetRotate(rot);
            pcol->SetReset(true);
            pcol->SetMotionType(hkMotion::MOTION_DYNAMIC, 0);
            aiBoneIndex++;
        }
        apNode->UpdateWorldData();
        UInt32 icount = apNode->GetArrayCount();
        for (UInt32 i = 0; i < icount; i++)
        {
            NiAVObject* pav = apNode->GetAt(i);
            if (pav)
            {
                NiNode* pnode = pav->IsNode();
                if (pnode && !UpdateNodeFromRagDollData(pnode, aiBoneIndex))
                    bretval = false;
            }
            if (aiBoneIndex >= this->iBoneCount)
                break;
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004977B0 XB1.2.1 0x821C5E10 PC1.2 0x00497670 PC1.1 0x0048FF70 PC1.0 0x004902D0 XB1.0 ?.
UInt8 RagDollData::CountRagDollBones(NiNode* apNode)
{
    UInt8 iretval = 0;
    if (apNode)
    {
        if (bhkBlendCollisionObject::GetbhkBlendCollisionObject(apNode))
            iretval = 1;
        UInt32 uiChildren = apNode->GetArrayCount();
        for (UInt32 i = 0; i < uiChildren; i++)
        {
            NiAVObject* pav = apNode->GetAt(i);
            if (pav)
            {
                NiNode* pnode = pav->IsNode();
                if (pnode)
                    iretval += CountRagDollBones(pnode);
            }
        }
    }
    return iretval;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004978A0 XB1.2.1 0x821C5D18 PC1.2 0x00497760 PC1.1 0x00490050 PC1.0 0x004903B0 XB1.0 ?.
void RagDollData::CreateRagDollBoneArray(TESObjectREFR* apRef)
{
    iBoneCount = 0;
    delete pBoneArray;
    if (apRef && apRef->Get3D())
    {
        NiNode* p3D = (NiNode*)apRef->Get3D();
        NiNode* pNode;
        if (p3D)
            pNode = p3D->IsNode();
        else
            pNode = 0;
        this->iBoneCount = CountRagDollBones(pNode);
        if (iBoneCount)
        {
            this->pBoneArray = new RagDollBone[iBoneCount];
            UInt32 ibone = 0;
            if (!UpdateRagDollDataFromNode(pNode, ibone, true))
                Warning("Failed to initialize RagDollData.");
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004973D0 XB1.2.1 ? PC1.2 0x00497290 PC1.1 0x0048FB40 PC1.0 0x0048FEA0 XB1.0 ?.
void RagDollData::LoadGame()
{
    pSaveLoadGame->LoadGameData(this, 1);
    pBoneArray = new RagDollBone[iBoneCount];
    pSaveLoadGame->LoadGameData(this->pBoneArray, this->iBoneCount * sizeof(RagDollBone));
}
