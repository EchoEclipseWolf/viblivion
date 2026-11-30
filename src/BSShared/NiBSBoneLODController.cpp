// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/NiBSBoneLODController.cpp).
#include "BSShared/NiBSBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09860 XB1.2.1 ? PC1.2 0x00A04230 PC1.1 0x009DF0C0 PC1.0 0x009CDA90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F52C XB1.2.1 0x82A8407C PC1.2 0x00B9E7AC PC1.1 0x00B63A68 PC1.0 0x00B49DF0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSBoneLODController, NiTimeController);

// FUNCTION PC1.2.1 0x006FD530 XB1.2.1 0x825A9F50 PC1.2 0x007B6200 PC1.1 0x0076F490 PC1.0 0x0076F810 XB1.0 ?.
NiBSBoneLODController::NiBSBoneLODController()
    : m_iLOD(-1), m_uiNumLODs(0), m_kBoneArray()
{
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FD8B0 XB1.2.1 0x825AA020 PC1.2 0x007B6580 PC1.1 0x0076F810 PC1.0 0x0076FB80 XB1.0 ?.
void NiBSBoneLODController::CleanUp()
{
    for (UInt32 ui = 0; ui < m_kBoneArray.m_usSize; ++ui)
    {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.m_pBase[ui];
        if (pkSet) delete pkSet;
    }
    for (UInt16 ui = 0; ui < m_kBoneArray.m_usSize; ++ui) m_kBoneArray.m_pBase[ui] = 0;
    m_kBoneArray.m_usESize = m_kBoneArray.m_usSize = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0076FE70 PC1.0 0x00770130 XB1.0 ?.
NiBSBoneLODController::~NiBSBoneLODController() { CleanUp(); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FD5D0 XB1.2.1 0x825A9C60 PC1.2 0x007B62A0 PC1.1 0x0076F520 PC1.0 0x0076F8A0 XB1.0 ?.
bool NiBSBoneLODController::SetBoneLOD(SInt32 iLOD)
{
    if (m_uiNumLODs <= 0 || m_iLOD == iLOD || (iLOD != -1 && (iLOD <= -1 || static_cast<UInt32>(iLOD) >= m_uiNumLODs))) return false;
    UInt8 active = 0;
    for (UInt32 ui = 0; ui < m_kBoneArray.m_usSize; ++ui) {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.m_pBase[ui];
        if (!pkSet) continue;
        if (static_cast<SInt32>(ui) == iLOD) active = 1;
        for (UInt32 uj = 0; uj < pkSet->m_uiUsed; ++uj) {
            if (!pkSet->m_pBase[uj]) continue;
            pkSet->m_pBase[uj]->SetSelectiveUpdate(active);
        }
    }
    m_iLOD = iLOD; return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FD660 XB1.2.1 0x825AA0C8 PC1.2 0x007B6330 PC1.1 0x0076F5C0 PC1.0 0x0076F940 XB1.0 ?.
NiObject* NiBSBoneLODController::CreateClone(NiCloningProcess& arCloneData)
{
    NiBSBoneLODController* pkCtlr = new NiBSBoneLODController;
    CopyMembers(pkCtlr, arCloneData);
    return pkCtlr;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x0076F770 XB1.0 ?.
void NiBSBoneLODController::CopyMembers(NiBSBoneLODController* pkDest, NiCloningProcess& arCloneData)
{
    NiTimeController::CopyMembers(pkDest, arCloneData);
    pkDest->m_iLOD = m_iLOD;
    pkDest->m_uiNumLODs = m_uiNumLODs;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FD910 XB1.2.1 0x825AA128 PC1.2 0x007B65E0 PC1.1 0x0076F870 PC1.0 0x0076FBE0 XB1.0 ?.
void NiBSBoneLODController::ProcessClone(NiCloningProcess& arCloneData)
{
    NiTimeController::ProcessClone(arCloneData);

    NiObject* pkDest = 0;
    arCloneData.m_pkCloneMap->GetAt(this, pkDest);

    for (UInt32 ui = 0; ui < m_kBoneArray.GetSize(); ++ui)
    {
        NiTSet<NiNode*>* pkOldSet = m_kBoneArray.GetAt(ui);
        if (pkOldSet)
        {
            NiTSet<NiNode*>* pkNewSet =
                new NiTSet<NiNode*>;
            static_cast<NiBSBoneLODController*>(pkDest)->m_kBoneArray.SetAtGrow(ui, pkNewSet);
            for (UInt32 uj = 0; uj < pkOldSet->m_uiUsed; ++uj)
            {
                NiNode* pkOldBone = pkOldSet->m_pBase[uj];
                if (pkOldBone)
                {
                    NiObject* pkNewBone = 0;
                    if (arCloneData.m_pkCloneMap->GetAt(pkOldBone, pkNewBone))
                        pkNewSet->Add(static_cast<NiNode*>(pkNewBone));
                    else
                        pkNewSet->Add(0);
                }
                else
                {
                    pkNewSet->Add(0);
                }
            }
        }
        else
            static_cast<NiBSBoneLODController*>(pkDest)->m_kBoneArray.SetAtGrow(ui, 0);
    }

    SInt32 iLOD = static_cast<NiBSBoneLODController*>(pkDest)->m_iLOD;
    static_cast<NiBSBoneLODController*>(pkDest)->m_iLOD = -1;
    static_cast<NiBSBoneLODController*>(pkDest)->SetBoneLOD(iLOD);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FD510 XB1.2.1 0x825A9B30 PC1.2 0x007B6190 PC1.1 0x0076F420 PC1.0 0x0076F7A0 XB1.0 ?.
bool NiBSBoneLODController::RegisterStreamables(NiStream& kStream)
{ if (NiTimeController::RegisterStreamables(kStream)) return true; return false; }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FDB00 XB1.2.1 0x825AA3E8 PC1.2 0x007B67D0 PC1.1 0x0076FAA0 PC1.0 0x0076FE10 XB1.0 ?.
void NiBSBoneLODController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_iLOD);
    NiStreamSaveBinary(kStream, m_uiNumLODs);
    NiStreamSaveBinary(kStream, static_cast<UInt32>(m_kBoneArray.m_usSize));
    for (UInt32 ui = 0; ui < m_kBoneArray.m_usSize; ++ui)
    {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.m_pBase[ui];
        if (pkSet)
        {
            UInt32 nodeCount = pkSet->m_uiUsed;
            NiStreamSaveBinary(kStream, nodeCount);
            for (UInt32 uj = 0; uj < pkSet->m_uiUsed; ++uj)
                kStream.SaveLinkID(pkSet->m_pBase[uj]);
        }
        else
        {
            NiStreamSaveBinary(kStream, 0);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FDC30 XB1.2.1 0x825AA550 PC1.2 0x007B6900 PC1.1 0x0076FBC0 PC1.0 0x0076FED0 XB1.0 ?.
void NiBSBoneLODController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_iLOD);
    NiStreamLoadBinary(kStream, m_uiNumLODs);

    UInt32 uiBoneArraySize = 0;
    NiStreamLoadBinary(kStream, uiBoneArraySize);
    for (UInt32 ui = 0; ui < uiBoneArraySize; ++ui)
    {
        NiTSet<NiNode*>* pkSet = new NiTSet<NiNode*>;
        m_kBoneArray.SetAtGrow(ui, pkSet);
        UInt32 uiSetSize = 0;
        NiStreamLoadBinary(kStream, uiSetSize);
        for (UInt32 uj = 0; uj < uiSetSize; ++uj)
        {
            // LinkObject overwrites it.
            pkSet->Add((NiNode*)this);
            kStream.ReadLinkID();
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FD750 XB1.2.1 0x825A9D58 PC1.2 0x007B6420 PC1.1 0x0076F6A0 PC1.0 0x0076FA10 XB1.0 ?.
void NiBSBoneLODController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);
    for (UInt32 ui = 0; ui < m_kBoneArray.m_usSize; ++ui) {
        NiTSet<NiNode*>* pkSet = m_kBoneArray.m_pBase[ui];
        if (pkSet) for (UInt32 uj = 0; uj < pkSet->m_uiUsed; ++uj) {
            NiNode* node = static_cast<NiNode*>(kStream.GetObjectFromLinkID());
            if (uj < pkSet->m_uiUsed) pkSet->m_pBase[uj] = node;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FD7B0 XB1.2.1 0x825A9DF8 PC1.2 0x007B6480 PC1.1 0x0076F710 PC1.0 0x0076FA80 XB1.0 ?.
void NiBSBoneLODController::PostLinkObject(NiStream& kStream)
{ NiTimeController::PostLinkObject(kStream); SInt32 iLOD = m_iLOD; m_iLOD = -1; SetBoneLOD(iLOD); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FD7E0 XB1.2.1 0x825A9E38 PC1.2 0x007B64B0 PC1.1 0x0076F740 PC1.0 0x0076FAB0 XB1.0 ?.
bool NiBSBoneLODController::IsEqual(NiObject* pkObject)
{
    if (!NiTimeController::IsEqual(pkObject))
        return false;
    NiBSBoneLODController* pkCtlr = static_cast<NiBSBoneLODController*>(pkObject);
    if (m_iLOD != pkCtlr->m_iLOD)
        return false;
    if (m_uiNumLODs != pkCtlr->m_uiNumLODs)
        return false;
    if (m_kBoneArray.m_usSize == pkCtlr->m_kBoneArray.m_usSize)
    {
        for (UInt32 ui = 0; ui < m_kBoneArray.m_usSize; ++ui)
        {
            NiTSet<NiNode*>* pkSet0 = m_kBoneArray.m_pBase[ui];
            NiTSet<NiNode*>* pkSet1 = pkCtlr->m_kBoneArray.m_pBase[ui];
            if (pkSet0)
            {
                if (!pkSet1)
                    return false;
                if (pkSet0->m_uiUsed != pkSet1->m_uiUsed)
                    return false;
                for (UInt32 uj = 0; uj < pkSet0->m_uiUsed; ++uj)
                    if (!pkSet0->GetAt(uj)->IsEqual(pkSet1->GetAt(uj)))
                        return false;
            }
            else if (pkSet1)
                return false;
        }
        return true;
    }
    return false;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FDE00 XB1.2.1 0x825AA760 PC1.2 0x007B6AD0 PC1.1 0x0076FD80 PC1.0 0x00770040 XB1.0 ?.
void NiBSBoneLODController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_iLOD", m_iLOD));
    pkStrings->Add(NiGetViewerString("m_uiNumLODs", m_uiNumLODs));
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006FDED0 XB1.2.1 0x825AA848 PC1.2 0x007B6BA0 PC1.1 0x0070E0D0 PC1.0 0x0070E2B0 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0076F440 PC1.0 0x0076F7C0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FD6E0 XB1.2.1 0x825AA3A0 PC1.2 0x007B63B0 PC1.1 0x0076F640 PC1.0 0x0076F9B0 XB1.0 ?.
NiObject* NiBSBoneLODController::CreateObject()
{
    return new NiBSBoneLODController;
}
