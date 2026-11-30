// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A09AB0 XB1.2.1 ? PC1.2 0x00A05AC0 PC1.1 0x009DB8E0 PC1.0 0x009CA290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F964 XB1.2.1 0x82A8521C PC1.2 0x00BA4864 PC1.1 0x00B61F10 PC1.0 0x00B4828C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenElementsData, NiTriShapeData);

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 AtLeastOne(int value) { return static_cast<UInt16>(value > 0 ? value : 1); }
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00703230 XB1.2.1 0x825F99C0 PC1.2 0x008CE8D0 PC1.1 0x006F8DF0 PC1.0 0x006F8FB0 XB1.0 ?.
NiScreenElementsData::NiScreenElementsData(bool bWantNormals, bool bWantColors, UInt16 usNumTextureSets, int iMaxPQuantity, int iPGrowBy, int iMaxVQuantity, int iVGrowBy, int iMaxTQuantity, int iTGrowBy)
{
    assert(iMaxPQuantity > 0 && iPGrowBy > 0);
    assert(iMaxVQuantity > 0 && iVGrowBy > 0);
    assert(iMaxTQuantity > 0 && iTGrowBy > 0);

    // polygons
    m_usMaxPQuantity =
        (unsigned short)(iMaxPQuantity > 0 ? iMaxPQuantity : 1);
    SetPGrowBy(iPGrowBy);
    m_usPQuantity = 0;
    m_akPolygon = new Polygon[m_usMaxPQuantity];
    m_ausPIndexer = new UInt16[m_usMaxPQuantity];
    memset(m_ausPIndexer, 0xFF, m_usMaxPQuantity * sizeof(unsigned short));

    m_usMaxVQuantity = AtLeastOne(iMaxVQuantity);
    m_usVGrowBy = AtLeastOne(iVGrowBy);
    m_usVertices = 0;
    m_pkVertex = new NiPoint3[m_usMaxVQuantity];

    // normals
    if (bWantNormals)
    {
        m_pkNormal = new NiPoint3[m_usMaxVQuantity];
        for (unsigned short i = 0; i < m_usMaxVQuantity; i++)
            m_pkNormal[i] = -NiPoint3::UNIT_Z;
    }
    else
        m_pkNormal = 0;

    // colors (initial maximum storage assumes all rectangles)
    m_pkColor = (bWantColors ? new NiColorA[m_usMaxVQuantity] : 0);

    if (usNumTextureSets > 0)
    {
        int iQuantity = (int)usNumTextureSets * (int)m_usMaxVQuantity;
        m_pkTexture = new NiPoint2[iQuantity];
        SetNumTextureSets(usNumTextureSets);
    }
    else
        m_pkTexture = 0;

    // triangles (initial maximum storage assumes all rectangles)
    m_usMaxIQuantity =
        (unsigned short)(iMaxTQuantity > 0 ? 3 * iMaxTQuantity : 3);
    SetTGrowBy(iTGrowBy);
    SetTriangleCount(0);
    m_uiTriListLength = 0;
    m_pusTriList = new UInt16[m_usMaxIQuantity];
    m_bBoundNeedsUpdate = false;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F85F0 PC1.0 0x006F87B0 XB1.0 ?.
NiScreenElementsData::~NiScreenElementsData()
{
    delete[] m_akPolygon;
    delete[] m_ausPIndexer;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00703500 XB1.2.1 0x825F9CA8 PC1.2 0x008CEBA0 PC1.1 0x006F9060 PC1.0 0x006F9250 XB1.0 ?.
void NiScreenElementsData::LoadBinary(NiStream& kStream)
{
    NiTriShapeData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usMaxPQuantity);
    m_akPolygon = new Polygon[m_usMaxPQuantity];
    m_ausPIndexer = new UInt16[m_usMaxPQuantity];
    UInt32 uiMaxPQuantity = m_usMaxPQuantity;
    NiStreamLoadBinary(kStream, m_akPolygon, uiMaxPQuantity);
    NiStreamLoadBinary(kStream, m_ausPIndexer, uiMaxPQuantity);
    NiStreamLoadBinary(kStream, m_usPGrowBy);
    NiStreamLoadBinary(kStream, m_usPQuantity);
    NiStreamLoadBinary(kStream, m_usMaxVQuantity);
    NiStreamLoadBinary(kStream, m_usVGrowBy);
    NiStreamLoadBinary(kStream, m_usMaxIQuantity);
    NiStreamLoadBinary(kStream, m_usIGrowBy);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00703670 XB1.2.1 0x825F9E40 PC1.2 0x008CED10 PC1.1 0x006F91A0 PC1.0 0x006F9390 XB1.0 ?.
void NiScreenElementsData::SaveBinary(NiStream& kStream)
{
    NiTriShapeData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usMaxPQuantity);

    unsigned int uiMaxPQuantity = (unsigned int)m_usMaxPQuantity;
    NiStreamSaveBinary(kStream, m_akPolygon, uiMaxPQuantity);
    NiStreamSaveBinary(kStream, m_ausPIndexer, uiMaxPQuantity);
    NiStreamSaveBinary(kStream, m_usPGrowBy);
    NiStreamSaveBinary(kStream, m_usPQuantity);
    NiStreamSaveBinary(kStream, m_usMaxVQuantity);
    NiStreamSaveBinary(kStream, m_usVGrowBy);
    NiStreamSaveBinary(kStream, m_usMaxIQuantity);
    NiStreamSaveBinary(kStream, m_usIGrowBy);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00703080 XB1.2.1 0x825F9000 PC1.2 0x008CE720 PC1.1 0x006F8D50 PC1.0 0x006F8F10 XB1.0 ?.
bool NiScreenElementsData::IsEqual(NiObject* pkObject)
{
    if (!NiTriShapeData::IsEqual(pkObject))
        return false;

    NiScreenElementsData* pkSED = (NiScreenElementsData*)pkObject;

    // compare array and growth sizes
    if (m_usMaxPQuantity != pkSED->m_usMaxPQuantity ||
        m_usPGrowBy != pkSED->m_usPGrowBy ||
        m_usPQuantity != pkSED->m_usPQuantity ||
        m_usMaxVQuantity != pkSED->m_usMaxVQuantity ||
        m_usVGrowBy != pkSED->m_usVGrowBy ||
        m_usMaxIQuantity != pkSED->m_usMaxIQuantity ||
        m_usIGrowBy != pkSED->m_usIGrowBy)
    {
        return false;
    }

    // compare polygons
    int iBytes = m_usMaxPQuantity * sizeof(Polygon);
    if (memcmp(m_akPolygon, pkSED->m_akPolygon, iBytes) != 0)
        return false;

    // compare polygon indexing
    iBytes = m_usMaxPQuantity * sizeof(unsigned short);
    if (memcmp(m_ausPIndexer, pkSED->m_ausPIndexer, iBytes) != 0)
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007037B0 XB1.2.1 0x825F9FB8 PC1.2 0x008CEE50 PC1.1 0x006F92D0 PC1.0 0x006F94C0 XB1.0 ?.
void NiScreenElementsData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriShapeData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenElementsData::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_akPolygon", m_akPolygon));
    pkStrings->Add(NiGetViewerString("m_ausPIndexer", m_ausPIndexer));
    pkStrings->Add(NiGetViewerString("m_usMaxPQuantity", m_usMaxPQuantity));
    pkStrings->Add(NiGetViewerString("m_usPGrowBy", m_usPGrowBy));
    pkStrings->Add(NiGetViewerString("m_usPQuantity", m_usPQuantity));
    pkStrings->Add(NiGetViewerString("m_usMaxVQuantity", m_usMaxVQuantity));
    pkStrings->Add(NiGetViewerString("m_usVGrowBy", m_usVGrowBy));
    pkStrings->Add(NiGetViewerString("m_usMaxIQuantity", m_usMaxIQuantity));
    pkStrings->Add(NiGetViewerString("m_usIGrowBy", m_usIGrowBy));
}

// GameBryo's screen-element data participates in the ordinary triangle-shape
// streaming contract. Oblivion keeps that inheritance contract intact: the
// target overrides only the link and registration forwarding points below,
// while the base class owns the actual geometry stream.

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00702970 XB1.2.1 0x825F91C8 PC1.2 0x008CE020 PC1.1 0x006F8620 PC1.0 0x006F87E0 XB1.0 ?.
int NiScreenElementsData::Insert(UInt16 usNumVertices, UInt16 usNumTriangles, const UInt16* ausTriList)
{
    assert(usNumVertices >= 3);
    if (usNumVertices < 3)
        return -1;

    assert(usNumTriangles == 0 || ausTriList);
    if (usNumTriangles > 0 && !ausTriList)
        return -1;

    // If the input number of triangles is zero, the polygon is assumed to be
    // convex.  A triangle fan is used to represent it.
    if (usNumTriangles == 0)
        usNumTriangles = usNumVertices - 2;

    UInt16 usPolygon = m_usPQuantity++;
    UInt16 newMax;
    int numBytes;
    if (m_usPQuantity > m_usMaxPQuantity)
    {
        newMax = m_usMaxPQuantity + m_usPGrowBy;
        Polygon* akNewPolygon = new Polygon[newMax];
        numBytes = m_usMaxPQuantity * sizeof(Polygon);
        NiMemcpy(akNewPolygon, m_akPolygon, numBytes);
        delete[] m_akPolygon;
        m_akPolygon = akNewPolygon;

        UInt16* ausNewPIndexer = new UInt16[newMax];
        numBytes = m_usMaxPQuantity * sizeof(UInt16);
        NiMemcpy(ausNewPIndexer, m_ausPIndexer, numBytes);
        numBytes = (newMax - m_usMaxPQuantity) * sizeof(UInt16);
        memset(&ausNewPIndexer[m_usMaxPQuantity], 0xFF, numBytes);
        delete[] m_ausPIndexer;
        m_ausPIndexer = ausNewPIndexer;
        m_usMaxPQuantity = newMax;
    }

    Polygon& kPoly = m_akPolygon[usPolygon];
    kPoly.m_usNumVertices = usNumVertices;
    kPoly.m_usVOffset = m_usVertices;
    kPoly.m_usNumTriangles = usNumTriangles;
    kPoly.m_usIOffset = 3 * m_usTriangles;

    // Find the first available polygon handle for the new index.
    unsigned short i;
    for (i = 0; i < m_usPQuantity; i++)
    {
        if (m_ausPIndexer[i] == 0xFFFF)
        {
            m_ausPIndexer[i] = usPolygon;
            usPolygon = i;
            break;
        }
    }
    assert(i <= m_usMaxPQuantity);

    m_usVertices = m_usVertices + kPoly.m_usNumVertices;
    int iDelta = (int)m_usVertices - (int)m_usMaxVQuantity;
    UInt16 chunks;
    float fRatio;
    if (iDelta > 0)
    {
        fRatio = (float)iDelta / (float)m_usVGrowBy;
        chunks = 1 + (UInt16)(fRatio + 0.5f);
        newMax = m_usMaxVQuantity + chunks * m_usVGrowBy;

        NiPoint3* akNewVertex = new NiPoint3[newMax];
        numBytes = m_usMaxVQuantity * sizeof(NiPoint3);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiMemcpy(akNewVertex, newMax * sizeof(NiPoint3), m_pkVertex, numBytes);
#else
        // 1.2 change: the copy no longer passes the destination size (1.0/1.1 skip the copy when it is too small).
        NiMemcpy(akNewVertex, m_pkVertex, numBytes);
#endif
        delete[] m_pkVertex;
        m_pkVertex = akNewVertex;

        if (m_pkNormal)
        {
            NiPoint3* akNewNormal = new NiPoint3[newMax];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            NiMemcpy(akNewNormal, newMax * sizeof(NiPoint3), m_pkNormal, numBytes);
#else
            NiMemcpy(akNewNormal, m_pkNormal, numBytes);
#endif
            delete[] m_pkNormal;
            m_pkNormal = akNewNormal;
            unsigned short i = m_usMaxVQuantity;
            while (i < newMax)
            {
                m_pkNormal[i] = -NiPoint3::UNIT_Z;
                i++;
            }
        }

        if (m_pkColor)
        {
            NiColorA* akNewColor = new NiColorA[newMax];
            numBytes = m_usMaxVQuantity * sizeof(NiColorA);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            NiMemcpy(akNewColor, newMax * sizeof(NiColorA), m_pkColor, numBytes);
#else
            NiMemcpy(akNewColor, m_pkColor, numBytes);
#endif
            delete[] m_pkColor;
            m_pkColor = akNewColor;
        }

        UInt16 usNumSets = GetTextureSets();
        if (usNumSets > 0)
        {
            int iNewMaxQuantity = (int)usNumSets * (int)newMax;
            NiPoint2* akNewTexture = new NiPoint2[iNewMaxQuantity];
            numBytes = m_usMaxVQuantity * sizeof(NiPoint2);
            for (UInt16 usSet = 0; usSet < usNumSets; usSet++)
            {
                int iOffset = (int)m_usVertices * (int)usSet;
                NiPoint2* akDstTexture = &akNewTexture[iOffset];
                NiPoint2* akSrcTexture = &m_pkTexture[iOffset];
                NiMemcpy(akDstTexture, akSrcTexture, numBytes);
            }
            delete[] m_pkTexture;
            m_pkTexture = akNewTexture;
        }
        m_usMaxVQuantity = newMax;
    }

    // resize index array (if necessary)
    SetTriangleCount(m_usTriangles + usNumTriangles);
    m_uiTriListLength += 3 * usNumTriangles;
    iDelta = 3 * (int)m_usTriangles - (int)m_usMaxIQuantity;
    if (iDelta > 0)
    {
        fRatio = (float)iDelta / (float)m_usIGrowBy;
        chunks = 1 + (UInt16)(fRatio + 0.5f);
        newMax = m_usMaxIQuantity + chunks * m_usIGrowBy;
        UInt16* ausNewTriList = new UInt16[newMax];
        numBytes = m_usMaxIQuantity * sizeof(UInt16);
        NiMemcpy(ausNewTriList, m_pusTriList, numBytes);
        delete[] m_pusTriList;
        m_pusTriList = ausNewTriList;
        m_usMaxIQuantity = newMax;
    }

    // Insert the polygon index array.  It is important to use the values
    // kPoly.m_usVOffset and kPoly.m_usIOffset here instead of m_usVertices
    // and m_usTriangles, since the latter quantities were incremented when
    // resizing the vertex and index arrays.
    unsigned short* pusTriList = &m_pusTriList[kPoly.m_usIOffset];
    if (ausTriList)
    {
        numBytes = usNumTriangles * 3 * sizeof(UInt16);
        NiMemcpy(pusTriList, ausTriList, numBytes);
    }
    else
    {
        // convex polygon, use a triangle fan
        for (i = 0; i < usNumTriangles; i++)
        {
            *pusTriList++ = kPoly.m_usVOffset;
            *pusTriList++ = kPoly.m_usVOffset + i + 1;
            *pusTriList++ = kPoly.m_usVOffset + i + 2;
        }
    }

    return (int)usPolygon;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00702EC0 XB1.2.1 0x825F9758 PC1.2 0x008CE570 PC1.1 0x006F8BB0 PC1.0 0x006F8D70 XB1.0 ?.
bool NiScreenElementsData::SetRectangle(int iPolygon, float fLeft, float fTop, float fWidth, float fHeight)
{
    if (IsValid(iPolygon))
    {
        Polygon& kPoly = GetPolygon(iPolygon);
        if (kPoly.m_usNumVertices == 4)
        {
            float fRight = (fLeft + fWidth);
            float fBottom = (fTop + fHeight);

            int i = (int)kPoly.m_usVOffset;
            m_pkVertex[i].x = fLeft;
            m_pkVertex[i].y = fTop;
            m_pkVertex[i].z = 0.0f;
            i++;

            m_pkVertex[i].x = fLeft;
            m_pkVertex[i].y = fBottom;
            m_pkVertex[i].z = 0.0f;
            i++;

            m_pkVertex[i].x = fRight;
            m_pkVertex[i].y = fBottom;
            m_pkVertex[i].z = 0.0f;
            i++;

            m_pkVertex[i].x = fRight;
            m_pkVertex[i].y = fTop;
            m_pkVertex[i].z = 0.0f;
            i++;

            MarkAsChanged(VERTEX_MASK);
            m_bBoundNeedsUpdate = true;
            return true;
        }
    }
    return false;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-MarkAsChanged(TEXTURE_MASK);).
// FUNCTION PC1.2.1 0x00702FC0 XB1.2.1 0x825F98B0 PC1.2 0x008CE670 PC1.1 0x006F8CA0 PC1.0 0x006F8E60 XB1.0 ?.
bool NiScreenElementsData::SetTextures(int iPolygon, UInt16 usSet, float fLeft, float fTop, float fRight, float fBottom)
{
    if (m_pkTexture && IsValid(iPolygon))
    {
        const Polygon& kPoly = GetPolygon(iPolygon);
        if (kPoly.m_usNumVertices == 4)
        {
            if (usSet < GetTextureSets())
            {
                NiPoint2* akTSet = GetTextureSet(usSet);
                NiPoint2* akTexture = &akTSet[kPoly.m_usVOffset];
                akTexture[0].x = fLeft;
                akTexture[0].y = fTop;
                akTexture[1].x = fLeft;
                akTexture[1].y = fBottom;
                akTexture[2].x = fRight;
                akTexture[2].y = fBottom;
                akTexture[3].x = fRight;
                akTexture[3].y = fTop;
                return true;
            }
        }
    }
    return false;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00703050 XB1.2.1 0x825F8FD8 PC1.2 0x008CE700 PC1.1 0x006F8D30 PC1.0 0x006F8EF0 XB1.0 ?.
void NiScreenElementsData::UpdateBound()
{
    m_bBoundNeedsUpdate = false;
    if (m_usVertices > 0)
        m_kBound.ComputeFromData(m_usVertices, m_pkVertex);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00703070 XB1.2.1 0x82636F38 PC1.2 0x008F6640 PC1.1 0x007E23C0 PC1.0 0x007628E0 XB1.0 ?.
void NiScreenElementsData::LinkObject(NiStream& kStream)
{
    NiTriShapeData::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0072AC70 XB1.2.1 0x826213A8 PC1.2 0x008F6650 PC1.1 0x007E23D0 PC1.0 0x007628F0 XB1.0 ?.
bool NiScreenElementsData::RegisterStreamables(NiStream& kStream)
{
    return NiTriShapeData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x007034C0 XB1.2.1 0x825F9158 PC1.2 0x008CEB60 PC1.1 0x006F9040 PC1.0 0x006F9200 XB1.0 ?.
