// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSPSysArrayEmitter.cpp).
#include "BSShared/BSPSysArrayEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE310 XB1.2.1 0x825AA8C0 PC1.2 0x007B6FA0 PC1.1 0x0079FA00 PC1.0 0x0079FBD0 XB1.0 ?.
void BSPSysArrayEmitter::LoadBinary(NiStream& arStream)
{
    NiPSysVolumeEmitter::LoadBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0074D200 XB1.2.1 0x82647B08 PC1.2 F0x009126E0 PC1.1 0x00762340 PC1.0 F0x007621B0 XB1.0 ?.
void BSPSysArrayEmitter::LinkObject(NiStream& arStream)
{
    NiPSysVolumeEmitter::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0074CF40 XB1.2.1 0x82647B10 PC1.2 F0x00912080 PC1.1 0x00762350 PC1.0 0x00761E10 XB1.0 ?.
bool BSPSysArrayEmitter::RegisterStreamables(NiStream& arStream)
{
    return NiPSysVolumeEmitter::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE320 XB1.2.1 0x825AA8C8 PC1.2 0x007B6FB0 PC1.1 0x0079FA10 PC1.0 0x0079FBE0 XB1.0 ?.
void BSPSysArrayEmitter::SaveBinary(NiStream& arStream)
{
    NiPSysVolumeEmitter::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE330 XB1.2.1 0x825AA8D0 PC1.2 0x007B6FC0 PC1.1 0x0079FA20 PC1.0 0x0079FBF0 XB1.0 ?.
bool BSPSysArrayEmitter::IsEqual(NiObject* apObject)
{
    return NiPSysVolumeEmitter::IsEqual(apObject);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006FEB40 XB1.2.1 0x825AB200 PC1.2 0x007B78E0 PC1.1 0x007A00A0 PC1.0 0x007A0270 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FE9F0 XB1.2.1 0x825AAF08 PC1.2 0x007B7790 PC1.1 0x0079FFC0 PC1.0 0x007A0190 XB1.0 ?.
NiObject* BSPSysArrayEmitter::CreateObject()
{
    return new BSPSysArrayEmitter;
}

// FUNCTION PC1.2.1 0x006FE760 XB1.2.1 ? PC1.2 0x007B7500 PC1.1 0x0079FDD0 PC1.0 0x0079FFA0 XB1.0 ?.
BSPSysArrayEmitter::BSPSysArrayEmitter()
    : eType(PAT_NODES), aObjects(0, 1)
{
}

// Compiler-generated: no vtable store before the member and base dtors.
// FUNCTION PC1.2.1 0x006FE7E0 XB1.2.1 0x82642450 PC1.2 0x007B7580 PC1.1 0x007A00C0 PC1.0 0x007A0290 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FEEB0 XB1.2.1 0x825AB4E0 PC1.2 0x007B7C50 PC1.1 0x007A0440 PC1.0 0x007A0610 XB1.0 ?.
void BSPSysArrayEmitter::SetEmitterObj(NiAVObject* apEmitter)
{
    m_pkEmitterObj = apEmitter;
    SetupArray();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FEEC0 XB1.2.1 0x825AB4E8 PC1.2 0x007B7C60 PC1.1 0x007A0450 PC1.0 0x007A0620 XB1.0 ?.
void BSPSysArrayEmitter::PostLinkObject(NiStream& arStream)
{
    SetupArray();
    NiPSysVolumeEmitter::PostLinkObject(arStream);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FEE40 XB1.2.1 0x825AB440 PC1.2 0x007B7BE0 PC1.1 0x007A03E0 PC1.0 0x007A05B0 XB1.0 ?.
void BSPSysArrayEmitter::SetupArray()
{
    aObjects.RemoveAll();
    NiAVObject* pav = m_pkEmitterObj;
    if (pav)
    {
        NiNode* pnode = pav->IsNode();
        if (pnode)
        {
            pnode->Update(0.0f, true);
            unsigned int I = pnode->GetArrayCount();
            while (I)
            {
                --I;
                SetObjectPointers(pnode->GetAt(I));
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FEB00 XB1.2.1 0x825AB1B0 PC1.2 0x007B78A0 PC1.1 0x00701800 PC1.0 0x00701A60 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FED30 XB1.2.1 0x825AB300 PC1.2 0x007B7AD0 PC1.1 0x007A02F0 PC1.0 0x007A04C0 XB1.0 ?.
void BSPSysArrayEmitter::SetObjectPointers(NiAVObject* pObject)
{
    if (!pObject)
        return;
    NiNode* pnode = pObject->IsNode();
    if (pObject == m_pkEmitterObj)
        return;
    bool badd;
    switch (eType)
    {
    case PAT_VERTICES:
        badd = pObject->IsGeometry() != 0;
        break;
    case PAT_SPECIFICOBJS:
        badd = pObject->GetExtraData("PAP") != 0;
        break;
    default:
        badd = pnode != 0;
        break;
    }
    if (badd)
    {
        NiPointer<NiAVObject> object(pObject);
        aObjects.Add(object);
    }
    if (pnode)
    {
        unsigned int I = pnode->GetArrayCount();
        while (I)
        {
            --I;
            SetObjectPointers(pnode->GetAt(I));
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FEB60 XB1.2.1 0x825AB278 PC1.2 0x007B7900 PC1.1 0x007A0140 PC1.0 0x007A0310 XB1.0 ?.
void BSPSysArrayEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform& arEmitterToPSys, NiPoint3& arPosition, NiPoint3& arVelocity)
{
    GetAPoint(arPosition, arVelocity);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FEB80 XB1.2.1 0x825AB288 PC1.2 0x007B7920 PC1.1 0x007A0160 PC1.0 0x007A0330 XB1.0 ?.
NiObject* BSPSysArrayEmitter::CreateClone(NiCloningProcess& arCloneData)
{
    BSPSysArrayEmitter* pclone = new BSPSysArrayEmitter;
    CopyMembers(pclone, arCloneData);
    return pclone;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FE860 XB1.2.1 0x825AAD20 PC1.2 0x007B7600 PC1.1 0x0079FE40 PC1.0 0x007A0010 XB1.0 ?.
void BSPSysArrayEmitter::CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData)
{
    NiPSysVolumeEmitter::CopyMembers(apDest, arCloneData);
    unsigned int I = aObjects.m_usSize;
    if (I)
    {
        apDest->aObjects.SetSize(I);
        do
        {
            --I;
            apDest->aObjects.SetAt(I, this->aObjects.m_pBase[I]);
        } while (I);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE8B0 XB1.2.1 0x825AAD88 PC1.2 0x007B7650 PC1.1 0x0079FE90 PC1.0 0x007A0060 XB1.0 ?.
void BSPSysArrayEmitter::ProcessClone(NiCloningProcess& arCloneData)
{
    NiPSysVolumeEmitter::ProcessClone(arCloneData);
    NiObject* pdest;
    if (arCloneData.m_pkCloneMap->GetAt(this, pdest))
    {
        BSPSysArrayEmitter* pclone = (BSPSysArrayEmitter*)pdest;
        unsigned int I = pclone->aObjects.GetSize();
        unsigned int inumBones = 0;
        while (I)
        {
            --I;
            NiObject* pObjectClone;
            if (arCloneData.m_pkCloneMap->GetAt(pclone->aObjects.GetAt(I), pObjectClone))
            {
                ++inumBones;
                NiPointer<NiAVObject> tcmp = (NiAVObject*)pObjectClone;
                pclone->aObjects.SetAt(I, tcmp);
            }
            else
            {
                pclone->aObjects.RemoveAt(I);
            }
        }
        if (inumBones != pclone->aObjects.GetSize())
            pclone->aObjects.Compact();
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FEC00 XB1.2.1 0x825AAF88 PC1.2 0x007B79A0 PC1.1 0x007A01D0 PC1.0 0x007A03A0 XB1.0 ?.
void BSPSysArrayEmitter::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiPSysVolumeEmitter::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    PARTICLEARRAYTYPE eArrayType = eType;
    apStrings->Add(GetViewerString("ArrayType", eArrayType));
    UInt32 I = aObjects.GetSize();
    while (I)
    {
        NiAVObject* pobj = this->aObjects.GetAt(I - 1);
        --I;
        if (pobj)
            apStrings->Add(NiGetViewerString("E", pobj->GetName()));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FE340 XB1.2.1 0x825AA8D8 PC1.2 0x007B6FD0 PC1.1 0x0079FA30 PC1.0 0x0079FC00 XB1.0 ?.
char* BSPSysArrayEmitter::GetViewerString(const char* apPrefix, BSPSysArrayEmitter::PARTICLEARRAYTYPE aeType)
{
    char* pstring = (char*)operator new(strlen(apPrefix) + 16);
    switch (aeType)
    {
    case PAT_VERTICES:
        sprintf(pstring, "%s = AT_VERTICES", apPrefix);
        break;
    case PAT_SPECIFICOBJS:
        sprintf(pstring, "%s = AT_SPECIFICOBJS", apPrefix);
        break;
    case PAT_NODES:
        sprintf(pstring, "%s = AT_NODES", apPrefix);
        break;
    }
    return pstring;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FEA60 XB1.2.1 0x825AB110 PC1.2 0x007B7800 PC1.1 0x007A0020 PC1.0 0x007A01F0 XB1.0 ?.
void BSPSysArrayEmitter::GetAPoint(NiPoint3& arPos, NiPoint3& arVel)
{
    NiAVObject* pobj;
    unsigned int uitotal = aObjects.m_usSize;
    if (uitotal)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        unsigned int uiIndex = (unsigned int)((float)rand() * uitotal * (1.0f / 32767.0f));
#else
        float fRandom = (float)(rand() / 32767.0);
        unsigned int uiIndex = (unsigned int)(fRandom * uitotal);
#endif
        if (uiIndex == uitotal)
            --uiIndex;
        pobj = this->aObjects.m_pBase[uiIndex];
    }
    else
    {
        pobj = 0;
    }
    if (eType)
        GetPointFromObject(pobj, arPos, arVel);
    else
        GetPointFromGeometry(pobj, arPos, arVel);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE3C0 XB1.2.1 0x825AA990 PC1.2 0x007B7050 PC1.1 0x0079FAB0 PC1.0 0x0079FC80 XB1.0 ?.
void BSPSysArrayEmitter::GetPointFromObject(NiAVObject* pObject, NiPoint3& arPos, NiPoint3& arVel)
{
    if (pObject)
    {
        NiNode* pParent = pObject->GetParent();
        if (eType != BSPSysArrayEmitter::PAT_SPECIFICOBJS && pParent)
        {
            // A random point on the segment from the parent to the object.
            arPos = pObject->GetWorldTranslate() - pParent->GetWorldTranslate();
            arPos = pParent->GetWorldTranslate() + arPos * (rand() / 32767.0f);
            NiAVObject* pparent = (NiAVObject*)m_pkTarget;
            if (pparent)
            {
                float fscale = pparent->GetWorldScale();
                if (fscale != 1.0f && fscale != 0.0f)
                    arPos *= 1.0f / fscale;
            }
            return;
        }
        arPos = pObject->GetWorldTranslate();
        if (this->eType == BSPSysArrayEmitter::PAT_SPECIFICOBJS)
            arVel = pObject->GetWorldRotate() * arVel;
    }
    else
    {
        arPos = NiPoint3::ZERO;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FE5A0 XB1.2.1 0x825AAB48 PC1.2 0x007B7230 PC1.1 0x0079FC60 PC1.0 0x0079FE30 XB1.0 ?.
void BSPSysArrayEmitter::GetPointFromGeometry(NiAVObject* pObject, NiPoint3& arPos, NiPoint3& arVel)
{
    NiGeometry* pgeometry = pObject ? pObject->IsGeometry() : 0;
    if (pgeometry)
    {
        unsigned short uscount = pgeometry->GetActiveVertexCount();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        UInt32 uiIndex = (UInt32)((float)rand() * uscount * (1.0f / 32767.0f));
#else
        float fRandom = (float)((double)rand() / 32767.0);
        UInt32 uiIndex = (UInt32)(fRandom * uscount);
#endif
        if (uiIndex == uscount)
            --uiIndex;
        const NiPoint3* pVertices = pgeometry->GetVertices();
        arPos = pVertices[uiIndex];
        arPos *= pObject->GetWorldScale();
        if (pgeometry->GetNormals())
        {
            NiPoint3 norm = pgeometry->GetNormals()[uiIndex];
            norm = pObject->GetWorldRotate() * norm;
            float fLength = arVel.Length();
            arVel = norm * fLength;
        }
    }
    else
    {
        arPos = NiPoint3::ZERO;
    }
}

// INIT PC1.2.1 0x00A098C0 XB1.2.1 ? PC1.2 0x00A04290 PC1.1 0x009E4970 PC1.0 0x009D3340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F54C XB1.2.1 0x82A84084 PC1.2 0x00B9E7CC PC1.1 0x00B6582C PC1.0 0x00B4BBB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSPSysArrayEmitter, NiPSysVolumeEmitter);


// INIT PC1.2.1 0x00A098E0 XB1.2.1 ? PC1.2 0x00A042B0 PC1.1 0x009E4990 PC1.0 0x009D3360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F544 XB1.2.1 ? PC1.2 0x00B9E7C4 PC1.1 0x00B65824 PC1.0 0x00B4BBAC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(PArrayPoint, NiExtraData);

// Compiler-generated; emitted for the constructor and destructor unwind funclets.
// FUNCTION PC1.2.1 0x006FE590 XB1.2.1 ? PC1.2 0x007B7220 PC1.1 0x00721400 PC1.0 0x00761E60 XB1.0 ?.
