// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A09EF0 XB1.2.1 ? PC1.2 0x00A05F00 PC1.1 0x009DD320 PC1.0 0x009CBCD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD0C XB1.2.1 0x82A85520 PC1.2 0x00BA4C0C PC1.1 0x00B62B50 PC1.0 0x00B48ED0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriStripsData, NiTriBasedGeomData);

// FUNCTION PC1.2.1 0x00719F80 XB1.2.1 0x8260D660 PC1.2 0x008E5970 PC1.1 0x007318A0 PC1.0 0x00731A90 XB1.0 ?.
NiTriStripsData::~NiTriStripsData()
{
    if (GetGroup())
    {
        GetGroup()->DecRefCount();
        GetGroup()->DecRefCount();
    }
    else
    {
        NiFree(m_pusStripLengths);
        delete[] m_pusStripLists;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00719D40 XB1.2.1 0x8260D350 PC1.2 0x008E5730 PC1.1 0x00731650 PC1.0 0x00731860 XB1.0 ?.
void NiTriStripsData::GetTriangleIndices(UInt16 i, UInt16& i0, UInt16& i1, UInt16& i2) const
{
    unsigned short usTriangles;
    unsigned short usStrip = 0;

    // const function so we need a local copy.
    unsigned short* pusStripLists = m_pusStripLists;

    while (i >= (usTriangles = m_pusStripLengths[usStrip] - 2))
    {
        i -= usTriangles;
        pusStripLists += m_pusStripLengths[usStrip++];
    }

    if (i & 1)
    {
        i0 = pusStripLists[i + 1];
        i1 = pusStripLists[i];
    }
    else
    {
        i0 = pusStripLists[i];
        i1 = pusStripLists[i + 1];
    }

    i2 = pusStripLists[i + 2];
}

// Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00719CB0 XB1.2.1 0x8260D2A0 PC1.2 0x008E56A0 PC1.1 0x007315C0 PC1.0 0x007317D0 XB1.0 ?.
NiTriStripsData::NiTriStripsData(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets, DataFlags eNBTMethod, UInt16 usTriangles, UInt16 usStrips, UInt16* pusStripLengths, UInt16* pusStripLists) :
    NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, 
        usNumTextureSets, eNBTMethod, usTriangles)
{
#ifdef _DEBUG
    unsigned short usTriangleCount = 0;
    unsigned int i;

    for (i = 0; i < usStrips; i++)
    {
        usTriangleCount += pusStripLengths[i] - 2;
    }
    assert(usTriangleCount == usTriangles);
#endif

    ((void)0);
    ((void)0);

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719D20 XB1.2.1 0x8260D300 PC1.2 0x008E5710 PC1.1 0x00731630 PC1.0 0x00731840 XB1.0 ?.
NiTriStripsData::NiTriStripsData()
{
    m_usStrips = 0;
    m_pusStripLengths = NULL;
    m_pusStripLists = NULL;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00719F40 XB1.2.1 0x8260D490 PC1.2 0x008E5930 PC1.1 0x00731870 PC1.0 0x00731A60 XB1.0 ?.
void NiTriStripsData::SetStripArrays(UInt16 strips, UInt16* stripLengths, UInt16* stripLists)
{
    if (GetGroup())
        SetGroup(0);
    m_usStrips = strips;
    m_pusStripLengths = stripLengths;
    m_pusStripLists = stripLists;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071A040 XB1.2.1 0x8260D718 PC1.2 0x008E5A30 PC1.1 0x00731950 PC1.0 0x00731B40 XB1.0 ?.
void NiTriStripsData::Replace(UInt16 usStrips, UInt16* pusStripLengths, UInt16* pusStripLists)
{
    if (GetGroup())
    {
        if (pusStripLengths != m_pusStripLengths)
            GetGroup()->DecRefCount();
        if (pusStripLists != m_pusStripLists)
            GetGroup()->DecRefCount();
    }
    else
    {
        if (pusStripLengths != m_pusStripLengths)
            delete[] m_pusStripLengths;
        if (pusStripLists != m_pusStripLists)
            delete[] m_pusStripLists;
    }

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
    // Bethesda/2.0 delta: recompute m_usTriangles from the new lengths.
    m_usTriangles = 0;
    for (UInt16 i = 0; i < usStrips; i++)
        m_usTriangles += pusStripLengths[i] - 2;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719DC0 XB1.2.1 0x8260D500 PC1.2 0x008E57B0 PC1.1 0x007316D0 PC1.0 0x007318E0 XB1.0 ?.
void NiTriStripsData::GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths, const UInt16*& pusTriList, UInt32& uiStripLengthSum) const
{
    usStrips = m_usStrips;
    pusStripLengths = m_pusStripLengths;
    pusTriList = m_pusStripLists;
    uiStripLengthSum = GetStripLengthSum();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0071A130 XB1.2.1 0x8260D850 PC1.2 0x008E5B00 PC1.1 0x00731A30 PC1.0 0x00731C20 XB1.0 ?.
void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_usStrips);
    if (m_usStrips > 0)
    {
        if (GetGroup())
            m_pusStripLengths = static_cast<UInt16*>(
                GetGroup()->Allocate(
                    m_usStrips * sizeof(UInt16)));
        else
            m_pusStripLengths = new UInt16[m_usStrips];
        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);

        UInt8 bHasList;
        if (kStream.GetFileVersion() >= 0x0A000111)
            NiStreamLoadBinary(kStream, bHasList);
        else
            bHasList = 1;
        if (bHasList)
        {
            unsigned int uiStripLengthSum = GetStripLengthSum();
            if (GetGroup())
                m_pusStripLists = static_cast<UInt16*>(
                    GetGroup()->Allocate(
                        uiStripLengthSum * sizeof(UInt16)));
            else
                m_pusStripLists = new UInt16[uiStripLengthSum];
            NiStreamLoadBinary(kStream, m_pusStripLists, uiStripLengthSum);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071A2A0 XB1.2.1 0x8260DA38 PC1.2 0x008E5C70 PC1.1 0x00731B80 PC1.0 0x00731D70 XB1.0 ?.
void NiTriStripsData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usStrips);
    if (m_usStrips > 0)
    {
        NiStreamSaveBinary(kStream, m_pusStripLengths, m_usStrips);

        NiBool bHasList = (m_pusStripLists != NULL);
        NiStreamSaveBinary(kStream, bHasList);

        if (bHasList)
        {
            NiStreamSaveBinary(kStream, m_pusStripLists, GetStripLengthSum());
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719E80 XB1.2.1 0x8260D538 PC1.2 0x008E5870 PC1.1 0x007317A0 PC1.0 0x00731990 XB1.0 ?.
bool NiTriStripsData::IsEqual(NiObject* pkObject)
{
    if (!NiTriBasedGeomData::IsEqual(pkObject))
        return false;

    NiTriStripsData* pkData = (NiTriStripsData*)pkObject;

    if (m_usStrips != pkData->m_usStrips)
    {
        return false;
    }

    unsigned int i, uiStripLengthSum;

    for (i = 0; i < m_usStrips; i++)
    {
        if (m_pusStripLengths[i] != pkData->m_pusStripLengths[i])
        {
            return false;
        }
    }

    uiStripLengthSum = GetStripLengthSum();

    for (i = 0; i < uiStripLengthSum; i++)
    {
        if (m_pusStripLists[i] != pkData->m_pusStripLists[i])
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071A380 XB1.2.1 0x8260DB30 PC1.2 0x008E5D50 PC1.1 0x00731C50 PC1.0 0x00731E40 XB1.0 ?.
void NiTriStripsData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriBasedGeomData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriStripsData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usStrips",m_usStrips));
    pkStrings->Add(NiGetViewerString("m_pusStripLengths",m_pusStripLengths));
    pkStrings->Add(NiGetViewerString("m_pusStripLists",m_pusStripLists));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719F20 XB1.2.1 0x8260D618 PC1.2 0x008E5910 PC1.1 0x00731840 PC1.0 0x00731A30 XB1.0 ?.
UInt32 NiTriStripsData::GetBlockAllocationSize() const
{
    unsigned int uiSize = (m_usStrips + GetStripLengthSum()) * 
        sizeof(unsigned short);

    return NiTriBasedGeomData::GetBlockAllocationSize() + uiSize;
}

// FUNCTION PC1.2.1 0x0071A110 XB1.2.1 0x82636FE8 PC1.2 0x008FEB50 PC1.1 0x00731A10 PC1.0 0x00731C00 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719E00 XB1.2.1 0x8260D410 PC1.2 0x008E57F0 PC1.1 0x00731710 PC1.0 0x00731920 XB1.0 ?.
NiObject* NiTriStripsData::CreateObject()
{
    return new NiTriStripsData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0071FDC0 XB1.2.1 ? PC1.2 F0x008EB740 PC1.1 F0x00731780 PC1.0 F0x007AD480 XB1.0 ?.
void NiTriStripsData::LinkObject(NiStream& kStream)
{
    NiTriBasedGeomData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0071FDD0 XB1.2.1 ? PC1.2 F0x008EB750 PC1.1 F0x00731790 PC1.0 F0x007AD490 XB1.0 ?.
bool NiTriStripsData::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}
