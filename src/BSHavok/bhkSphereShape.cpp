// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSphereShape.cpp).
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSTestObjects.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>

// INIT PC1.2.1 0x00A124C0 XB1.2.1 ? PC1.2 0x00A00640 PC1.1 0x009DDB80 PC1.0 0x009CC530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F84 XB1.2.1 0x82AEC40C PC1.2 0x00B9C984 PC1.1 0x00B63474 PC1.0 0x00B497F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkSphereShape, bhkConvexShape);

// FUNCTION PC1.2.1 0x008AF2C0 XB1.2.1 0x827B76F8 PC1.2 0x007076E0 PC1.1 0x00756B90 PC1.0 0x00756BB0 XB1.0 ?.
bhkSphereShape::bhkSphereShape()
{
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008AF380 XB1.2.1 0x827B7760 PC1.2 0x007077A0 PC1.1 0x00756C40 PC1.0 0x00756C60 XB1.0 ?.
NiObject* bhkSphereShape::CreateObject()
{
    return new bhkSphereShape;
}

// FUNCTION PC1.2.1 0x00532160 XB1.2.1 0x82285FE0 PC1.2 0x00531DB0 PC1.1 0x00526A00 PC1.0 0x00526F70 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA7F80 XB1.2.1 ? PC1.2 0x00B9C980 PC1.1 0x00B63470 PC1.0 0x00B497F0 XB1.0 ?. Name src: OR PDB
UInt32 bhkSphereShape::iCount;

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00532090 XB1.2.1 0x82285F38 PC1.2 0x00531CE0 PC1.1 0x00526940 PC1.0 0x00526EB0 XB1.0 ?.
bhkSphereShape::bhkSphereShape(float afRadius, bool abBS)
{
    ++iCount;
    float fRadius;
    if (abBS)
        fRadius = afRadius * 0.1428767293691635f;
    else
        fRadius = afRadius;
    hkSphereShapeCinfo kInfo;
    kInfo.m_radius = fRadius;
    bhkSerializable* pThis = this;
    pThis->Init((hkSerializableCinfo*)&kInfo);
}

// FUNCTION PC1.2.1 0x008AF310 XB1.2.1 0x827B7648 PC1.2 0x00707730 PC1.1 0x00756BE0 PC1.0 0x00756C00 XB1.0 ?.
bhkSphereShape::~bhkSphereShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AF3F0 XB1.2.1 0x827B77A8 PC1.2 0x00707810 PC1.1 0x00756CA0 PC1.0 0x00756CC0 XB1.0 ?.
NiObject* bhkSphereShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkSphereShape* pobj = new bhkSphereShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AF4B0 XB1.2.1 0x827B7698 PC1.2 0x007078D0 PC1.1 0x00756D50 PC1.0 0x00756D70 XB1.0 ?.
void bhkSphereShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkSphereShapeCinfo* pi = (hkSphereShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
        pi->m_radius *= static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AF4F0 XB1.2.1 0x827B7848 PC1.2 0x00707910 PC1.1 0x00756D90 PC1.0 0x00756DB0 XB1.0 ?.
hkSerializableCinfo* bhkSphereShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkSphereShapeCinfo* pkInfo = new hkSphereShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            bhkConvexShape::GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkSphereShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AF550 XB1.2.1 0x827B78E8 PC1.2 0x007079A0 PC1.1 0x00756DF0 PC1.0 0x00756E10 XB1.0 ?.
void bhkSphereShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkSphereShape* po = new hkSphereShape(((hkSphereShapeCinfo*)apInfo)->m_radius);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AF680 XB1.2.1 0x827B7A60 PC1.2 0x00707AD0 PC1.1 0x00756F00 PC1.0 0x00756F20 XB1.0 ?.
void bhkSphereShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AF600 XB1.2.1 0x827B79B0 PC1.2 0x00707A50 PC1.1 0x00756E90 PC1.0 0x00756EB0 XB1.0 ?.
void bhkSphereShape::BuildDisplayGeometry(NiNode* apNode)
{
    float fradius = GetRadius();

    NiAVObject* pav = BSTestObjects::CreateSphere((float)(fradius * 6.999040126800537f), 10, 10, 0);
    if (pav)
    {
        SetupColor(pav);
        pav->SetName("bhkSphereShape");
        apNode->AttachChild(pav, false);
    }
}
