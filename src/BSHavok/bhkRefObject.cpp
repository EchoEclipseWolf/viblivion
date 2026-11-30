// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRefObject.cpp).
#include "BSHavok/bhkRefObject.h"
#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <stdio.h>

// FUNCTION PC1.2.1 0x0089D4F0 XB1.2.1 0x827AA6C8 PC1.2 0x006F5940 PC1.1 0x0072AB20 PC1.0 0x0072ADD0 XB1.0 ?.

// INIT PC1.2.1 0x00A12140 XB1.2.1 ? PC1.2 0x00A002C0 PC1.1 0x009DCE50 PC1.0 0x009CB800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7BA4 XB1.2.1 0x82AEC200 PC1.2 0x00B9C5A4 PC1.1 0x00B62A00 PC1.0 0x00B48D80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkRefObject, NiObject);

// FUNCTION PC1.2.1 0x0089D3D0 XB1.2.1 0x82798B10 PC1.2 0x006F5820 PC1.1 0x0072AA10 PC1.0 0x0072ACC0 XB1.0 ?.
bhkRefObject::bhkRefObject()
    : phkObject(0)
{
}

// FUNCTION PC1.2.1 0x0089D470 XB1.2.1 0x827AA648 PC1.2 0x006F58C0 PC1.1 0x0072AAB0 PC1.0 0x0072AD60 XB1.0 ?.
bhkRefObject::~bhkRefObject()
{
    if (phkObject)
        phkObject->removeReference();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089D510 XB1.2.1 0x827AA718 PC1.2 0x006F5960 PC1.1 0x0072AB40 PC1.0 0x0072ADF0 XB1.0 ?.
void bhkRefObject::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char pstr[32];
    sprintf(pstr, "0x%08X", phkObject);
    apStrings->Add(NiGetViewerString("hkObject", pstr));
    if (GethkObject())
        apStrings->Add(NiGetViewerString("hkRefcount", (int)phkObject->m_referenceCount));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D400 XB1.2.1 0x827AA560 PC1.2 0x006F5850 PC1.1 0x0072AA40 PC1.0 0x0072ACF0 XB1.0 ?.
void bhkRefObject::SethkObject(hkReferencedObject* aphkObject)
{
    if (phkObject != aphkObject)
    {
        Link(false);
        phkObject = aphkObject;
        Link(true);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D430 XB1.2.1 0x827AA5E0 PC1.2 0x006F5880 PC1.1 0x0072AA70 PC1.0 0x0072AD20 XB1.0 ?.
void bhkRefObject::Link(bool abAttach)
{
    if (phkObject)
    {
        if (abAttach)
            phkObject->addReference();
        else
            phkObject->removeReference();
    }
}
