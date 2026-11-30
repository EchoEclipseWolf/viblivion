// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09D10 XB1.2.1 ? PC1.2 0x00A05D20 PC1.1 0x009DBE80 PC1.0 0x009CA830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FB00 XB1.2.1 0x82A854B0 PC1.2 0x00BA4A00 PC1.1 0x00B621D4 PC1.0 0x00B48554 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiCollisionObject, NiObject);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711C50 XB1.2.1 0x82607E88 PC1.2 0x008DD2B0 PC1.1 0x0070CF10 PC1.0 0x0070D0F0 XB1.0 ?.
NiCollisionObject::NiCollisionObject()
{
    m_pkSceneObject = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711D90 XB1.2.1 0x826080E0 PC1.2 0x008DD3F0 PC1.1 0x0070D060 PC1.0 0x0070D230 XB1.0 ?.
NiCollisionObject::NiCollisionObject(NiAVObject* pkSceneObject)
{
    SetSceneGraphObject(pkSceneObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
NiAVObject* NiCollisionObject::GetSceneGraphObject() const
{
    return m_pkSceneObject;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711C80 XB1.2.1 0x82607ED0 PC1.2 0x008DD2E0 PC1.1 0x0070CF40 PC1.0 0x0070D120 XB1.0 ?.
NiCollisionObject::~NiCollisionObject()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711D60 XB1.2.1 0x826080B0 PC1.2 0x008DD3C0 PC1.1 0x0070D030 PC1.0 0x0070D200 XB1.0 ?.
void NiCollisionObject::SetSceneGraphObject(NiAVObject* pkSceneObject)
{
    m_pkSceneObject = pkSceneObject;

    if (m_pkSceneObject)
    {
        if (m_pkSceneObject->GetCollisionObject() != this)
            m_pkSceneObject->SetCollisionObject(this);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiCollisionObject::UpdateWorldData() {}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00711E00 XB1.2.1 0x82608150 PC1.2 0x008DD460 PC1.1 0x0070D0C0 PC1.0 0x0070D290 XB1.0 ?.
void NiCollisionObject::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiCollisionObject::ms_RTTI.GetName()));

    AddViewerStrings(pkStrings);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00711E60 XB1.2.1 0x826081C8 PC1.2 0x008DD4C0 PC1.1 0x0070D120 PC1.0 0x0070D2F0 XB1.0 ?.
void NiCollisionObject::AddViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiCollisionObject::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pkSceneObject", m_pkSceneObject));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00733850 XB1.2.1 ? PC1.2 F0x008FE110 PC1.1 0x0070CF50 PC1.0 F0x007B70B0 XB1.0 ?.
void NiCollisionObject::CopyMembers(NiCollisionObject* pDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pDest, kCloning);

    // m_pkScreneObject must be filled in...
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711C90 XB1.2.1 0x82607EE0 PC1.2 0x008DD2F0 PC1.1 0x0070CF60 PC1.0 0x0070D130 XB1.0 ?.
void NiCollisionObject::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkSceneObject
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711CB0 XB1.2.1 0x82607F18 PC1.2 0x008DD310 PC1.1 0x0070CF80 PC1.0 0x0070D150 XB1.0 ?.
void NiCollisionObject::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    m_pkSceneObject = (NiAVObject*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711CD0 XB1.2.1 0x82607F60 PC1.2 0x008DD330 PC1.1 0x0070CFA0 PC1.0 0x0070D170 XB1.0 ?.
bool NiCollisionObject::RegisterStreamables(NiStream& kStream)
{
    if ( !NiObject::RegisterStreamables(kStream) )
        return false;

    if ( m_pkSceneObject )
        m_pkSceneObject->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711D00 XB1.2.1 0x82607FD8 PC1.2 0x008DD360 PC1.1 0x0070CFD0 PC1.0 0x0070D1A0 XB1.0 ?.
void NiCollisionObject::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkSceneObject);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711D20 XB1.2.1 0x82608028 PC1.2 0x008DD380 PC1.1 0x0070CFF0 PC1.0 0x0070D1C0 XB1.0 ?.
bool NiCollisionObject::IsEqual(NiObject* pkObject)
{
    if ( !NiObject::IsEqual(pkObject) )
        return false;

    // Only require that both have a target or both do not.

    if (m_pkSceneObject && !pkObject)
        return false;

    if (!m_pkSceneObject && pkObject)
        return false;
       
    return true;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0070CF50 PC1.0 ? XB1.0 ?.
