// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// INIT PC1.2.1 0x00A07F20 XB1.2.1 ? PC1.2 0x00A149A0 PC1.1 0x009E3BA0 PC1.0 0x009D2570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E8B0 XB1.2.1 ? PC1.2 0x00BA9518 PC1.1 0x00B65420 PC1.0 0x00B4B7A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBoneLODController, NiTimeController);

// FUNCTION PC1.2.1 0x006E8C20 XB1.2.1 ? PC1.2 F0x00983AE0 PC1.1 F0x00788900 PC1.0 F0x00788B90 XB1.0 ?.
template NiTArray<NiTSet<NiBoneLODController::SkinInfo *> * >::~NiTArray();

// FUNCTION PC1.2.1 0x006E8C00 XB1.2.1 ? PC1.2 0x00983AE0 PC1.1 0x00788900 PC1.0 0x00788B90 XB1.0 ?.
template NiTArray<NiTSet<NiNode *> * >::~NiTArray();

// GLOBAL PC1.2.1 0x00B24DC4 XB1.2.1 ? PC1.2 0x00B30E78 PC1.1 0x00AE6B04 PC1.0 0x00AD14F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
SInt32 NiBoneLODController::ms_iGlobalLOD = -1;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E9F60 XB1.2.1 0x826929D0 PC1.2 0x00984DF0 PC1.1 0x00789D00 PC1.0 0x00789F80 XB1.0 ?.
void NiBoneLODController::CleanUp()
{
    unsigned int ui;

    for (ui = 0; ui < m_kBoneArray.GetSize(); ui++)
    {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.GetAt(ui);
        delete pkSet;
    }
    m_kBoneArray.RemoveAll();

    for (ui = 0; ui < m_kSkinArray.GetSize(); ui++)
    {
        NiTSet<SkinInfo*>* pkSet = m_kSkinArray.GetAt(ui);
        if (pkSet)
        {
            for (unsigned int uj = 0; uj < pkSet->GetSize(); uj++)
            {
                SkinInfo* pkInfo = pkSet->GetAt(uj);
                delete pkInfo;
            }
        }
        delete pkSet;
    }
    m_kSkinArray.RemoveAll();

    m_kSkinSet.RemoveAll();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8DD0 XB1.2.1 0x82691968 PC1.2 0x00983C60 PC1.1 0x00788A20 PC1.0 0x00788CA0 XB1.0 ?.
bool NiBoneLODController::SetBoneLOD(SInt32 iLOD)
{
    if (m_uiNumLODs > 0 && m_iLOD != iLOD &&
        (iLOD == -1 || (iLOD > -1 && (unsigned int) iLOD < m_uiNumLODs)))
    {
        // Set bone update flags and activate the appropriate skins.

        unsigned int ui, uj;

        // Set bone update flags.
        bool bUpdate = false;
        for (ui = 0; ui < m_kBoneArray.GetSize(); ui++)
        {
            NiTSet<NiNode*>* pkSet = m_kBoneArray.GetAt(ui);
            if (pkSet)
            {
                if ((int) ui == iLOD)
                {
                    bUpdate = true;
                }
                for (uj = 0; uj < pkSet->GetSize(); uj++)
                {
                    pkSet->GetAt(uj)->SetSelectiveUpdate(bUpdate);
                }
            }
        }

        // Disable all skins.
        for (ui = 0; ui < m_kSkinSet.GetSize(); ui++)
        {
            NiTriBasedGeom* pkSkinGeom = m_kSkinSet.GetAt(ui);
            pkSkinGeom->SetAppCulled(true);
            pkSkinGeom->SetSelectiveUpdate(false);
        }

        // Activate skins and set appropriate NiSkinInstance objects.
        if (iLOD != -1)
        {
            NiTSet<SkinInfo*>* pkSet = m_kSkinArray.GetAt(iLOD);
            if (pkSet)
            {
                for (ui = 0; ui < pkSet->GetSize(); ui++)
                {
                    NiTriBasedGeom* pkSkinGeom = pkSet->GetAt(ui)
                        ->m_pkSkinGeom;
                    pkSkinGeom->SetAppCulled(false);
                    pkSkinGeom->SetSelectiveUpdate(true);
                    pkSkinGeom->SetSkinInstance(pkSet->GetAt(ui)
                        ->m_spSkinInst);
                }
            }
        }
        
        m_iLOD = iLOD;
        return true;
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8F40 XB1.2.1 0x82691B10 PC1.2 0x00983DD0 PC1.1 0x00788BA0 PC1.0 0x00788E20 XB1.0 ?.
NiObject* NiBoneLODController::CreateClone(NiCloningProcess& kCloning)
{
    NiBoneLODController* pkCtlr = new NiBoneLODController;
    CopyMembers(pkCtlr, kCloning);
    return pkCtlr;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x0076F770 XB1.0 ?.
void NiBoneLODController::CopyMembers(NiBoneLODController* dest,
    NiCloningProcess& cloning)
{
    NiTimeController::CopyMembers(dest, cloning);
    dest->m_iLOD = m_iLOD;
    dest->m_uiNumLODs = m_uiNumLODs;
    
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (NiTriBasedGeom -> NiObject; +=0; -(NiObject*&); +(NiTriBasedGeom*)).
// FUNCTION PC1.2.1 0x006E9410 XB1.2.1 0x82691B70 PC1.2 0x009842A0 PC1.1 0x00789040 PC1.0 0x007892C0 XB1.0 ?.
void NiBoneLODController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    NiBoneLODController* pkDest;
    bool bSuccess = kCloning.m_pkCloneMap->GetAt(this, (NiObject*&) pkDest);
    assert(bSuccess);

    unsigned int ui;

    for (ui = 0; ui < m_kBoneArray.GetSize(); ui++)
    {
        NiTSet<NiNode*>* pkOldSet = m_kBoneArray.GetAt(ui);
        if (pkOldSet)
        {
            NiTSet<NiNode*>* pkNewSet = new NiTSet<NiNode*>;
            pkDest->m_kBoneArray.SetAtGrow(ui, pkNewSet);

            for (unsigned int uj = 0; uj < pkOldSet->GetSize(); uj++)
            {
                NiNode* pkOldBone = pkOldSet->GetAt(uj);

                NiNode* pkNewBone;
                bool bCloned = kCloning.m_pkCloneMap->GetAt(pkOldBone,
                    (NiObject*&) pkNewBone);

                if (bCloned)
                {
                    pkNewSet->Add(pkNewBone);
                }
                else
                {
                    pkNewSet->Add(pkOldBone);
                }
            }
        }
        else
        {
            pkDest->m_kBoneArray.SetAtGrow(ui, NULL);
        }
    }

    for (ui = 0; ui < m_kSkinArray.GetSize(); ui++)
    {
        NiTSet<SkinInfo*>* pkOldSet = m_kSkinArray.GetAt(ui);
        if (pkOldSet)
        {
            NiTSet<SkinInfo*>* pkNewSet = new NiTSet<SkinInfo*>;
            pkDest->m_kSkinArray.SetAtGrow(ui, pkNewSet);

            for (unsigned int uj = 0; uj < pkOldSet->GetSize(); uj++)
            {
                SkinInfo* pkOldInfo = pkOldSet->GetAt(uj);
                SkinInfo* pkNewInfo = new SkinInfo;
                pkNewSet->Add(pkNewInfo);

                NiObject* pkNewSkinGeom = 0;
                bool bCloned = kCloning.m_pkCloneMap->
                    GetAt(pkOldInfo->m_pkSkinGeom, pkNewSkinGeom);
                if (bCloned)
                {
                    pkNewInfo->m_pkSkinGeom = (NiTriBasedGeom*)pkNewSkinGeom;
                }
                else
                {
                    pkNewInfo->m_pkSkinGeom = pkOldInfo->m_pkSkinGeom;
                }

                pkNewInfo->m_spSkinInst =
                    (NiSkinInstance*) pkOldInfo->m_spSkinInst->CreateClone(
                        kCloning);
                pkOldInfo->m_spSkinInst->ProcessClone(kCloning);
            }
        }
        else
        {
            pkDest->m_kSkinArray.SetAtGrow(ui, NULL);
        }
    }

    for (ui = 0; ui < m_kSkinSet.GetSize(); ui++)
    {
        NiTriBasedGeom* pkOldSkinGeom = m_kSkinSet.GetAt(ui);

        NiTriBasedGeom* pkNewSkinGeom;
        bool bCloned = kCloning.m_pkCloneMap->GetAt(pkOldSkinGeom,
            (NiObject*&) pkNewSkinGeom);
        if (bCloned)
        {
            pkDest->m_kSkinSet.Add(pkNewSkinGeom);
        }
        else
        {
            pkDest->m_kSkinSet.Add(pkOldSkinGeom);
        }
    }

    int iLOD = pkDest->m_iLOD;
    pkDest->m_iLOD = -1;
    pkDest->SetBoneLOD(iLOD);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8FC0 XB1.2.1 0x826913F0 PC1.2 0x00983E50 PC1.1 0x00788C20 PC1.0 0x00788EA0 XB1.0 ?.
bool NiBoneLODController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
    {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kSkinArray.GetSize(); ui++)
    {
        NiTSet<SkinInfo*>* pkSet = m_kSkinArray.GetAt(ui);
        if (pkSet)
        {
            for (unsigned int uj = 0; uj < pkSet->GetSize(); uj++)
            {
                SkinInfo* pkInfo = pkSet->GetAt(uj);
                if (pkInfo->m_spSkinInst)
                {
                    pkInfo->m_spSkinInst->RegisterStreamables(kStream);
                }
            }
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E9940 XB1.2.1 0x826921A0 PC1.2 0x009847D0 PC1.1 0x00789670 PC1.0 0x007898F0 XB1.0 ?.
void NiBoneLODController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_iLOD);
    NiStreamSaveBinary(kStream, m_uiNumLODs);

    unsigned int ui;

    NiStreamSaveBinary(kStream, m_kBoneArray.GetSize());
    for (ui = 0; ui < m_kBoneArray.GetSize(); ui++)
    {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.GetAt(ui);
        if (pkSet)
        {
            NiStreamSaveBinary(kStream, pkSet->GetSize());
            for (unsigned int uj = 0; uj < pkSet->GetSize(); uj++)
            {
                NiNode* pkBone = pkSet->GetAt(uj);
                kStream.SaveLinkID(pkBone);
            }
        }
        else
        {
            NiStreamSaveBinary(kStream, 0);
        }
    }

    NiStreamSaveBinary(kStream, m_kSkinArray.GetSize());
    for (ui = 0; ui < m_kSkinArray.GetSize(); ui++)
    {
        NiTSet<SkinInfo*>* pkSet = m_kSkinArray.GetAt(ui);
        if (pkSet)
        {
            NiStreamSaveBinary(kStream, pkSet->GetSize());
            for (unsigned int uj = 0; uj < pkSet->GetSize(); uj++)
            {
                SkinInfo* pkInfo = pkSet->GetAt(uj);
                kStream.SaveLinkID(pkInfo->m_pkSkinGeom);
                kStream.SaveLinkID(pkInfo->m_spSkinInst);
            }
        }
        else
        {
            NiStreamSaveBinary(kStream, 0);
        }
    }

    NiStreamSaveBinary(kStream, m_kSkinSet.GetSize());
    for (ui = 0; ui < m_kSkinSet.GetSize(); ui++)
    {
        NiTriBasedGeom* pkGeom = m_kSkinSet.GetAt(ui);
        kStream.SaveLinkID(pkGeom);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E9BA0 XB1.2.1 0x82692488 PC1.2 0x00984A30 PC1.1 0x007898B0 PC1.0 0x00789B30 XB1.0 ?.
void NiBoneLODController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_iLOD);
    NiStreamLoadBinary(kStream, m_uiNumLODs);

    unsigned int ui;

    unsigned int uiBoneArraySize = 0;
    NiStreamLoadBinary(kStream, uiBoneArraySize);
    for (ui = 0; ui < uiBoneArraySize; ui++)
    {
        NiTSet<NiNode*>* pkSet = new NiTSet<NiNode*>;
        m_kBoneArray.SetAtGrow(ui, pkSet);

        unsigned int uiSetSize = 0;
        NiStreamLoadBinary(kStream, uiSetSize);
        for (unsigned int uj = 0; uj < uiSetSize; uj++)
        {
            pkSet->Add((NiNode*) this);
            kStream.ReadLinkID();   // pkBone
        }
    }

    unsigned int uiSkinArraySize = 0;
    NiStreamLoadBinary(kStream, uiSkinArraySize);
    for (ui = 0; ui < uiSkinArraySize; ui++)
    {
        NiTSet<SkinInfo*>* pkSet = new NiTSet<SkinInfo*>;
        m_kSkinArray.SetAtGrow(ui, pkSet);

        unsigned int uiSetSize = 0;
        NiStreamLoadBinary(kStream, uiSetSize);
        for (unsigned int uj = 0; uj < uiSetSize; uj++)
        {
            SkinInfo* pkInfo = new SkinInfo;
            pkSet->Add(pkInfo);

            kStream.ReadLinkID();   // pkInfo->m_pkSkinGeom
            kStream.ReadLinkID();   // pkInfo->m_spSkinInst
        }
    }

    unsigned int uiSkinSetSize = 0;
    NiStreamLoadBinary(kStream, uiSkinSetSize);
    for (ui = 0; ui < uiSkinSetSize; ui++)
    {
        m_kSkinSet.Add((NiTriBasedGeom*) this);
        kStream.ReadLinkID();   // pkGeom
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E90A0 XB1.2.1 0x826914B8 PC1.2 0x00983F30 PC1.1 0x00788CF0 PC1.0 0x00788F70 XB1.0 ?.
void NiBoneLODController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    unsigned int ui;

    for (ui = 0; ui < m_kBoneArray.GetSize(); ui++)
    {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.GetAt(ui);
        if (pkSet)
        {
            for (unsigned int uj = 0; uj < pkSet->GetSize(); uj++)
            {
                pkSet->ReplaceAt(uj,
                    (NiNode*) kStream.GetObjectFromLinkID());
            }
        }
    }

    for (ui = 0; ui < m_kSkinArray.GetSize(); ui++)
    {
        NiTSet<SkinInfo*>* pkSet = m_kSkinArray.GetAt(ui);
        if (pkSet)
        {
            for (unsigned int uj = 0; uj < pkSet->GetSize(); uj++)
            {
                SkinInfo* pkInfo = pkSet->GetAt(uj);
                pkInfo->m_pkSkinGeom =
                    (NiTriBasedGeom*) kStream.GetObjectFromLinkID();
                pkInfo->m_spSkinInst =
                    (NiSkinInstance*) kStream.GetObjectFromLinkID();
            }
        }
    }

    for (ui = 0; ui < m_kSkinSet.GetSize(); ui++)
    {
        m_kSkinSet.ReplaceAt(ui, (NiTriBasedGeom*)
            kStream.GetObjectFromLinkID());
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E91F0 XB1.2.1 0x82692120 PC1.2 0x00984080 PC1.1 0x00788E30 PC1.0 0x007890B0 XB1.0 ?.
void NiBoneLODController::PostLinkObject(NiStream& kStream)
{
    NiTimeController::PostLinkObject(kStream);

    int iLOD = m_iLOD;
    m_iLOD = -1;
    SetBoneLOD(iLOD);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E9220 XB1.2.1 0x82691628 PC1.2 0x009840B0 PC1.1 0x00788E60 PC1.0 0x007890E0 XB1.0 ?.
bool NiBoneLODController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
    {
        return false;
    }

    NiBoneLODController* pkCtlr = (NiBoneLODController*) pkObject;

    if (m_iLOD != pkCtlr->m_iLOD ||
        m_uiNumLODs != pkCtlr->m_uiNumLODs ||
        m_kBoneArray.GetSize() != pkCtlr->m_kBoneArray.GetSize() ||
        m_kSkinArray.GetSize() != pkCtlr->m_kSkinArray.GetSize() ||
        m_kSkinSet.GetSize() != pkCtlr->m_kSkinSet.GetSize())
    {
        return false;
    }

    unsigned int ui;

    for (ui = 0; ui < m_kBoneArray.GetSize(); ui++)
    {
        NiTSet<NiNode*>* pkSet0 = m_kBoneArray.GetAt(ui);
        NiTSet<NiNode*>* pkSet1 = pkCtlr->m_kBoneArray.GetAt(ui);

        if ((pkSet0 && !pkSet1) || (!pkSet0 && pkSet1))
        {
            return false;
        }

        if (pkSet0 && pkSet1)
        {
            if (pkSet0->GetSize() != pkSet1->GetSize())
            {
                return false;
            }

            for (unsigned int uj = 0; uj < pkSet0->GetSize(); uj++)
            {
                if (!pkSet0->GetAt(uj)->IsEqual(pkSet1->GetAt(uj)))
                {
                    return false;
                }
            }
        }
    }

    for (ui = 0; ui < m_kSkinArray.GetSize(); ui++)
    {
        NiTSet<SkinInfo*>* pkSet0 = m_kSkinArray.GetAt(ui);
        NiTSet<SkinInfo*>* pkSet1 = pkCtlr->m_kSkinArray.GetAt(ui);

        if ((pkSet0 && !pkSet1) || (!pkSet0 && pkSet1))
        {
            return false;
        }

        if (pkSet0 && pkSet1)
        {
            if (pkSet0->GetSize() != pkSet1->GetSize())
            {
                return false;
            }

            for (unsigned int uj = 0; uj < pkSet0->GetSize(); uj++)
            {
                SkinInfo* pkInfo0 = pkSet0->GetAt(uj);
                SkinInfo* pkInfo1 = pkSet1->GetAt(uj);
                if (!pkInfo0->m_pkSkinGeom->IsEqual(pkInfo1->m_pkSkinGeom) ||
                    !pkInfo0->m_spSkinInst->IsEqual(pkInfo1->m_spSkinInst))
                {
                    return false;
                }
            }
        }
    }

    for (ui = 0; ui < m_kSkinSet.GetSize(); ui++)
    {
        if (!m_kSkinSet.GetAt(ui)->IsEqual(pkCtlr->m_kSkinSet.GetAt(ui)))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EA090 XB1.2.1 0x826928E8 PC1.2 0x00984F20 PC1.1 0x00789DF0 PC1.0 0x0078A070 XB1.0 ?.
void NiBoneLODController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiBoneLODController::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_iLOD", m_iLOD));
    pkStrings->Add(NiGetViewerString("m_uiNumLODs", m_uiNumLODs));
}

// FUNCTION PC1.2.1 0x006EA1F0 XB1.2.1 0x82692C00 PC1.2 0x00985080 PC1.1 0x00789EC0 PC1.0 0x0078A140 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E9030 XB1.2.1 0x826920D8 PC1.2 0x00983EC0 PC1.1 0x00788C90 PC1.0 0x00788F10 XB1.0 ?.
NiObject* NiBoneLODController::CreateObject()
{
    return new NiBoneLODController;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E8CA0 XB1.2.1 ? PC1.2 F0x00983B30 PC1.1 F0x007B3D50 PC1.0 F0x006C43A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006E8CA0 XB1.2.1 0x825A9B60 PC1.2 0x00983B30 PC1.1 0x007B3D50 PC1.0 0x006C43A0 XB1.0 ?.
template <>
void NiTPrimitiveArray<unsigned int>::SetSize(unsigned int maxSize)
{
    if (maxSize == m_uiMaxSize)
        return;

    unsigned int* values;
    if (maxSize > 0)
    {
        values = new unsigned int[maxSize];
        for (unsigned int i = 0; i < m_uiSize; ++i)
            values[i] = m_pBase[i];
    }
    else
        values = 0;

    delete[] m_pBase;
    m_pBase = values;
    m_uiMaxSize = maxSize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E8C40 XB1.2.1 ? PC1.2 F0x00983B00 PC1.1 0x0076F460 PC1.0 0x0076F7E0 XB1.0 ?.
template class NiTArray<NiTSet<NiNode * > * >;

// FUNCTION PC1.2.1 0x006E8C70 XB1.2.1 ? PC1.2 0x00983B00 PC1.1 0x00788930 PC1.0 0x00788BB0 XB1.0 ?.
template class NiTArray<NiTSet<NiBoneLODController::SkinInfo *> *>;
