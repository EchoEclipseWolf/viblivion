// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// INIT PC1.2.1 0x00A0A120 XB1.2.1 ? PC1.2 0x00A06130 PC1.1 0x009DD980 PC1.0 0x009CC330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FE04 XB1.2.1 0x82A85604 PC1.2 0x00BA4D04 PC1.1 0x00B63184 PC1.0 0x00B49504 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiGeometryData, NiObject);

// INIT PC1.2.1 0x00A0A140 XB1.2.1 ? PC1.2 0x00A06150 PC1.1 0x009DD9A0 PC1.0 0x009CC350 XB1.0 ?.
// DEST PC1.2.1 0x00A26B40 XB1.2.1 ? PC1.2 0x00A273C0 PC1.1 0x009FA8E0 PC1.0 0x009E9270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FE80 XB1.2.1 ? PC1.2 0x00BA4D80 PC1.1 0x00B63200 PC1.0 0x00B49580 XB1.0 ?. Name src: inferred
NiCriticalSection g_kGeometryDataCriticalSection;

// GLOBAL PC1.2.1 0x00B3FE00 XB1.2.1 0x82A85600 PC1.2 0x00BA4D00 PC1.1 0x00B63180 PC1.0 0x00B49500 XB1.0 ?. Name src: OR PDB
NiObjectGroup* NiGeometryData::m_pkGroup;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728280 XB1.2.1 0x8261B868 PC1.2 0x008F3BB0 PC1.1 0x007476D0 PC1.0 0x007477C0 XB1.0 ?.
void NiGeometryData::CreateNormals(bool bInitialize)
{
    unsigned int uiFactor = 1;
    if (GetNormalBinormalTangentMethod() != NBT_METHOD_NONE)
        uiFactor = 3;

    if (!m_pkNormal)
        m_pkNormal = new NiPoint3[m_usVertices * uiFactor];

    if (bInitialize)
    {
        memset(m_pkNormal, 0, 
            sizeof(m_pkNormal[0]) * m_usVertices * uiFactor);
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007287C0 XB1.2.1 0x8261BEE0 PC1.2 0x008F40F0 PC1.1 0x00747C10 PC1.0 0x00747D00 XB1.0 ?.
void NiGeometryData::CreateColors(bool bInitialize)
{
    if (!m_pkColor)
        m_pkColor = new NiColorA[m_usVertices];

    if (bInitialize)
    {
        for (unsigned short usIndex = 0; usIndex < m_usVertices; usIndex++)
            m_pkColor[usIndex] = NiColorA::BLACK;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-&; [ -> +; -]).
// FUNCTION PC1.2.1 0x007282F0 XB1.2.1 0x8261B908 PC1.2 0x008F3C20 PC1.1 0x00747780 PC1.0 0x00747870 XB1.0 ?.
NiPoint2* NiGeometryData::GetTextureSet(UInt16 usSet)
{
    if (!m_pkTexture || usSet >= GetTextureSets()) return 0;
    return m_pkTexture + m_usVertices * usSet;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00728890 XB1.2.1 0x8261BFE0 PC1.2 0x008F41C0 PC1.1 0x00747CD0 PC1.0 0x00747DC0 XB1.0 ?.
void NiGeometryData::Replace(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod)
{
    if (GetGroup())
    {
        assert(pkVertex == 0 && pkNormal == 0 && pkColor == 0 && 
            pkTexture == 0);

        if (pkVertex != m_pkVertex)
            GetGroup()->DecRefCount();
        if (pkNormal != m_pkNormal)
            GetGroup()->DecRefCount();
        if (pkColor != m_pkColor)
            GetGroup()->DecRefCount();
        if (pkTexture != m_pkTexture)
            GetGroup()->DecRefCount();
    }
    else
    {
        
        ((void)0);
        ((void)0);
        ((void)0);
        ((void)0);

        if (pkVertex != m_pkVertex)
            delete [] m_pkVertex;
        if (pkNormal != m_pkNormal)
            delete [] m_pkNormal;
        if (pkColor != m_pkColor)
            delete [] m_pkColor;
        if (pkTexture != m_pkTexture)
            delete [] m_pkTexture;
    }

    m_usVertices = usVertices;
    m_pkVertex = pkVertex;
    m_pkNormal = pkNormal;
    unsigned short usActiveVertices = GetActiveVertexCount();
    if (usActiveVertices && m_pkVertex != 0)
        m_kBound.ComputeFromData(usActiveVertices, m_pkVertex);
    m_pkColor = pkColor;
    m_pkTexture = pkTexture;
    SetNumTextureSets(usNumTextureSets);
    SetNormalBinormalTangentMethod(eNBTMethod);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007283F0 XB1.2.1 ? PC1.2 0x008F3D20 PC1.1 - PC1.0 - XB1.0 ?.
static int FloatCompare(const float* pf0, const float* pf1, unsigned int uiNum)
{
    for (unsigned int i = 0; i < uiNum; i++)
    {
        if (pf0[i] < pf1[i])
            return -1;
        if (pf0[i] > pf1[i])
            return 1;
    }
    return 0;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00728320 XB1.2.1 0x8261B948 PC1.2 0x008F3C50 PC1.1 0x007477C0 PC1.0 0x007478B0 XB1.0 ?.
void NiGeometryData::SetData(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod)
{
    m_usVertices = usVertices;
    m_pkVertex = pkVertex;
    m_pkNormal = pkNormal;
    unsigned short usActiveVertices = GetActiveVertexCount();
    if (usActiveVertices && m_pkVertex != 0)
        m_kBound.ComputeFromData(usActiveVertices, m_pkVertex);
    m_pkColor = pkColor;
    m_pkTexture = pkTexture;
    SetNumTextureSets(usNumTextureSets);
    SetNormalBinormalTangentMethod(eNBTMethod);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00728390 XB1.2.1 0x8261B9C8 PC1.2 0x008F3CC0 PC1.1 0x00747830 PC1.0 0x00747920 XB1.0 ?.
void NiGeometryData::ReplaceData(unsigned short usVertices, NiPoint3* pkVertex,
    NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture,
    unsigned short usNumTextureSets, DataFlags eNBTMethod)
{
    m_usVertices = usVertices;
    m_pkVertex = pkVertex;
    m_pkNormal = pkNormal;
    GetActiveVertexCount();
    m_pkColor = pkColor;
    m_pkTexture = pkTexture;
    m_usDataFlags = (m_usDataFlags & 0x0FC0) | (usNumTextureSets & 0x3F) | eNBTMethod;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00729370 XB1.2.1 0x8261CDF0 PC1.2 0x008F4CF0 PC1.1 0x00748830 PC1.0 0x007488D0 XB1.0 ?.
void NiGeometryData::IndexQSort(unsigned short* pusIndex, VertexMask mask, int l, int r) const
{
    if (r > l)
    {
        int i, j;

        i = l - 1;
        j = r + 1;
        int iPivot = ChoosePivot(pusIndex, mask, l, r);

        for (;;)
        {
            do
            {
                j--;
            } while (VertexCompare(iPivot, pusIndex[j], mask) < 0);

            do
            {
                i++;
            } while (VertexCompare(pusIndex[i], iPivot, mask) < 0);

            if (i < j)
            {
                unsigned short usTmp;
                usTmp = pusIndex[i];
                pusIndex[i] = pusIndex[j];
                pusIndex[j] = usTmp;
            }
            else
            {
                break;
            }
        }

        if (j == r)
        {
            IndexQSort(pusIndex, mask, l, j - 1);
        }
        else
        {
            IndexQSort(pusIndex, mask, l, j);
            IndexQSort(pusIndex, mask, j + 1, r);
        }
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728440 XB1.2.1 0x8261BA28 PC1.2 0x008F3D70 PC1.1 0x00747890 PC1.0 0x00747980 XB1.0 ?.
int NiGeometryData::VertexCompare(unsigned short v0, unsigned short v1, VertexMask mask) const
{
    // This compare function is similar to the one used by the c library
    // functions qsort and bsearch.  It also relies on the fact that
    // NiPoint3 and NiColorA members are stored as consecutive floats.

    int iCmp;

    const NiPoint3* pkVertex = GetVertices();
    if (mask & VERTEX_MASK)
    {
        iCmp = FloatCompare(&pkVertex[v0].x, &pkVertex[v1].x, 3);
        if (iCmp != 0)
            return iCmp;
    }

    const NiPoint3* pkNormal = GetNormals();
    if (pkNormal != NULL && (mask & NORMAL_MASK))
    {
        iCmp = FloatCompare(&pkNormal[v0].x, &pkNormal[v1].x, 3);
        if (iCmp != 0)
            return iCmp;
    }

    const NiColorA* pkColor = GetColors();
    if (pkColor != NULL && (mask & COLOR_MASK))
    {
        iCmp = FloatCompare(&pkColor[v0].r, &pkColor[v1].r, 4);
        if (iCmp != 0)
            return iCmp;
    }

    const NiPoint2* pkTexture = GetTextures();
    if (pkTexture != NULL && (mask & TEXTURE_MASK))
    {
        unsigned short usOffset = 0;
        unsigned short usVertices = GetVertexCount();
        unsigned short usTextureSets = GetTextureSets();
        for (unsigned short usSet = 0; usSet < usTextureSets; usSet++)
        {
            iCmp = FloatCompare(&pkTexture[v0 + usOffset].x,
                &pkTexture[v1 + usOffset].x, 2);
            if (iCmp != 0)
                return iCmp;

            usOffset += usVertices;
        }
    }

    return 0;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728A00 XB1.2.1 0x8261C1D8 PC1.2 0x008F4380 PC1.1 0x00747E80 PC1.0 0x00747F20 XB1.0 ?.
int NiGeometryData::ChoosePivot(unsigned short* pusIndex, VertexMask mask, int l, int r) const
{
    int m = (l + r) >> 1;

    if (VertexCompare(pusIndex[l], pusIndex[m], mask) < 0)
    {
        if (VertexCompare(pusIndex[m], pusIndex[r], mask) < 0)
        {
            return pusIndex[m];
        }
        else
        {
            if (VertexCompare(pusIndex[l], pusIndex[r], mask) < 0)
                return pusIndex[r];
            else
                return pusIndex[l];
        }
    }
    else
    {
        if (VertexCompare(pusIndex[l], pusIndex[r], mask) < 0)
        {
            return pusIndex[l];
        }
        else
        {
            if (VertexCompare(pusIndex[m], pusIndex[r], mask) < 0)
                return pusIndex[r];
            else
                return pusIndex[m];
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00728AB0 XB1.2.1 0x8261C2B8 PC1.2 0x008F4430 PC1.1 0x00747F40 PC1.0 0x00747FE0 XB1.0 ?.
bool NiGeometryData::LockPackedVertexData(bool bWriteAccess)
{
    if (m_bVBLocked)
        return false;

    NiAdditionalGeometryData* pkAGD = m_spAdditionalGeomData;
    if (pkAGD && pkAGD->GetVBReady())
    {
        if (bWriteAccess)
        {
            pkAGD->UnlockDataBlock(0);
        }
        else
        {
            UInt32 uiBlockSize = 0;
            pkAGD->LockDataBlock(0, uiBlockSize);
        }
    }
    m_bVBLockWrite = bWriteAccess;
    m_bVBLocked = true;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00728B20 XB1.2.1 0x8261C358 PC1.2 0x008F44A0 PC1.1 0x00747FB0 PC1.0 0x00748050 XB1.0 ?.
void NiGeometryData::UnlockPackedVertexData()
{
    if (m_bVBLocked)
    {
        NiAdditionalGeometryData* pkAGD = m_spAdditionalGeomData;
        if (pkAGD && pkAGD->GetVBReady() && !m_bVBLockWrite)
            pkAGD->UnlockDataBlock(0);
        m_bVBLocked = false;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00728B60 XB1.2.1 0x8261C3E0 PC1.2 0x008F44E0 PC1.1 0x00747FF0 PC1.0 0x00748090 XB1.0 ?.
void NiGeometryData::GetVerticesIterator(NiGeometryDataIteratorNiPoint3& arIterator)
{
    if (m_bVBLocked)
    {
        NiAdditionalGeometryData* pkAGD = m_spAdditionalGeomData;
        UInt32 uiStride = 0;
        UInt32 uiUnitSize;
        UInt16 usCount = 0;
        UInt8* pucData = 0;
        UInt32 uiTotalSize;
        UInt32 uiType;
        if (pkAGD && pkAGD->GetVBReady())
        {
            uiUnitSize = 0;
            pkAGD->GetDataStream(0, pucData, uiType, usCount, uiTotalSize, uiUnitSize, uiStride);
        }
        if (pucData == 0)
        {
            pucData = (UInt8*)m_pkVertex;
            uiStride = 0xC;
        }
        arIterator.m_pvCurrentPosition = pucData;
        arIterator.m_iStride = uiStride;
        arIterator.m_bCompressed = false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00728C00 XB1.2.1 0x8261C4B8 PC1.2 0x008F4580 PC1.1 0x00748090 PC1.0 0x00748130 XB1.0 ?.
void NiGeometryData::GetBlendWeightsIterator(NiGeometryDataIteratorNiBlendWeights& arIterator)
{
    if (m_bVBLocked)
    {
        BSPackedAdditionalGeometryData* pkAGD = static_cast<BSPackedAdditionalGeometryData*>(
            static_cast<NiAdditionalGeometryData*>(m_spAdditionalGeomData));
        UInt32 uiStride = 0;
        UInt32 uiUnitSize;
        UInt16 usCount = 0;
        UInt8* pucData = 0;
        UInt32 uiTotalSize;
        UInt32 uiType;
        bool bCompressed = false;
        if (pkAGD && pkAGD->GetVBReady())
        {
            UInt32 uiDecl = pkAGD->GetShaderDeclarationIndex();
            if (uiDecl & 1)
            {
                uiUnitSize = 0;
                pkAGD->GetDataStream(1, pucData, uiType, usCount, uiTotalSize, uiUnitSize, uiStride);
#ifdef XENON
                if (uiDecl & 0x80)
                    bCompressed = true;
#endif
            }
        }
        {
            arIterator.m_pvCurrentPosition = pucData;
            arIterator.m_iStride = uiStride;
            arIterator.m_bCompressed = bCompressed;
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00728C80 XB1.2.1 0x8261C578 PC1.2 0x008F4600 PC1.1 0x00748110 PC1.0 0x007481B0 XB1.0 ?.
void NiGeometryData::GetBlendIndicesIterator(NiGeometryDataIteratorNiBlendIndices& arIterator)
{
    if (m_bVBLocked)
    {
        BSPackedAdditionalGeometryData* pkAGD = static_cast<BSPackedAdditionalGeometryData*>(
            static_cast<NiAdditionalGeometryData*>(m_spAdditionalGeomData));
        UInt32 uiStride = 0;
        UInt32 uiUnitSize;
        UInt16 usCount = 0;
        UInt8* pucData = 0;
        UInt32 uiTotalSize;
        UInt32 uiType;
        if (pkAGD && pkAGD->GetVBReady() && (pkAGD->GetShaderDeclarationIndex() & 1))
        {
            uiUnitSize = 0;
            pkAGD->GetDataStream(2, pucData, uiType, usCount, uiTotalSize, uiUnitSize, uiStride);
        }
        {
            arIterator.m_pvCurrentPosition = pucData;
            arIterator.m_iStride = uiStride;
            arIterator.m_bCompressed = false;
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00728D00 XB1.2.1 0x8261C628 PC1.2 0x008F4680 PC1.1 0x00748190 PC1.0 0x00748230 XB1.0 ?.
void NiGeometryData::GetNormalsIterator(NiGeometryDataIteratorNiPoint3& arIterator)
{
    if (m_bVBLocked)
    {
        BSPackedAdditionalGeometryData* pkAGD = static_cast<BSPackedAdditionalGeometryData*>(
            static_cast<NiAdditionalGeometryData*>(m_spAdditionalGeomData));
        UInt32 uiStride = 0;
        UInt16 usCount = 0;
        UInt8* pucData = 0;
        UInt32 uiTotalSize;
        UInt32 uiType;
        if (pkAGD && pkAGD->GetVBReady())
        {
            UInt32 uiUnitSize = 0;
            pkAGD->GetDataStream((pkAGD->GetShaderDeclarationIndex() & 1) * 2 | 1,
                pucData, uiType, usCount, uiTotalSize, uiUnitSize, uiStride);
        }
        else
        {
            pucData = (UInt8*)m_pkNormal;
            uiStride = 0xC;
        }
        arIterator.m_pvCurrentPosition = pucData;
        arIterator.m_iStride = uiStride;
        arIterator.m_bCompressed = false;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00728DB0 XB1.2.1 0x8261C6F8 PC1.2 0x008F4730 PC1.1 0x00748240 PC1.0 0x007482E0 XB1.0 ?.
void NiGeometryData::GetColorsIterator(NiGeometryDataIteratorNiColorA& arIterator)
{
    if (m_bVBLocked)
    {
        BSPackedAdditionalGeometryData* pkAGD = static_cast<BSPackedAdditionalGeometryData*>(
            static_cast<NiAdditionalGeometryData*>(m_spAdditionalGeomData));
        bool bcompressed = false;
        UInt32 uiStride = 0;
        UInt32 uiUnitSize;
        UInt16 usCount = 0;
        UInt8* pucData = 0;
        UInt32 uiTotalSize;
        UInt32 uiType;
        if (pkAGD && pkAGD->GetVBReady())
        {
            UInt32 uiIndex = pkAGD->GetShaderDeclarationIndex();
            if (!(uiIndex & 2))
                return;
            uiUnitSize = 0;
            UInt32 uiStream = (uiIndex & 1) ? 4 : 2;
            pkAGD->GetDataStream(uiStream, pucData, uiType, usCount, uiTotalSize,
                uiUnitSize, uiStride);
            if (uiIndex & 0x20)
                bcompressed = true;
        }
        else
        {
            pucData = reinterpret_cast<UInt8*>(m_pkColor);
            uiStride = 0x10;
        }
        arIterator.m_pvCurrentPosition = pucData;
        arIterator.m_iStride = uiStride;
        arIterator.m_bCompressed = bcompressed;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00728E70 XB1.2.1 0x8261C7E0 PC1.2 0x008F47F0 PC1.1 0x00748300 PC1.0 0x007483A0 XB1.0 ?.
void NiGeometryData::GetTextureSetIterator(unsigned short usSet, NiGeometryDataIteratorNiPoint2& arIterator)
{
    if (m_bVBLocked)
    {
        BSPackedAdditionalGeometryData* pkAGD = static_cast<BSPackedAdditionalGeometryData*>(
            static_cast<NiAdditionalGeometryData*>(m_spAdditionalGeomData));
        UInt32 uiStride = 0;
        UInt16 usCount = 0;
        UInt8* pucData = 0;
        UInt32 uiTotalSize;
        UInt32 uiType;
        if (pkAGD && pkAGD->GetVBReady())
        {
            UInt32 flags = pkAGD->GetShaderDeclarationIndex();
            UInt32 uiUnitSize = 0;
            pkAGD->GetDataStream(((flags & 1) ? 4 : 2) + ((flags >> 1) & 1),
                pucData, uiType, usCount, uiTotalSize, uiUnitSize, uiStride);
        }
        else
        {
            pucData = (UInt8*)m_pkTexture;
            uiStride = 8;
        }
        arIterator.m_pvCurrentPosition = pucData;
        arIterator.m_iStride = uiStride;
        arIterator.m_bCompressed = false;
    }
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00729D00 XB1.2.1 0x8261D8B0 PC1.2 0x008F5680 PC1.1 0x007491A0 PC1.0 0x00749240 XB1.0 ?.
void NiGeometryData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiGeometryData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usVertices", m_usVertices));
    pkStrings->Add(NiGetViewerString("m_pkVertex", m_pkVertex));
    pkStrings->Add(NiGetViewerString("m_pkNormal", m_pkNormal));
    pkStrings->Add(NiGetViewerString("NormalBinormalTangent",
        GetNormalBinormalTangentMethod()));
    pkStrings->Add(m_kBound.GetViewerString("m_kBound"));
    pkStrings->Add(NiGetViewerString("m_pkColor", m_pkColor));
    pkStrings->Add(NiGetViewerString("Num Texture Sets", GetTextureSets()));
    pkStrings->Add(NiGetViewerString("m_pkTexture", m_pkTexture));
    
    pkStrings->Add(NiGetViewerString("m_usDirtyFlags", m_usDirtyFlags));
    pkStrings->Add(NiGetViewerString("m_ucKeepFlags", m_ucKeepFlags));
    pkStrings->Add(NiGetViewerString("m_ucCompressFlags", m_ucCompressFlags));

    if (m_spAdditionalGeomData)
        m_spAdditionalGeomData->GetViewerStrings(pkStrings);
    else
        pkStrings->Add(NiGetViewerString("m_spAdditionalGeomData", NULL));
}

UInt16 NiGeometryData::ms_usNextID = 1;

// FUNCTION PC1.2.1 0x007291E0 XB1.2.1 0x8261CC50 PC1.2 0x008F4B60 PC1.1 0x007486A0 PC1.0 0x00748740 XB1.0 ?.
NiGeometryData::~NiGeometryData()
{
    NiRenderer::RemoveGeometryData(this);
    SetAdditionalGeometryData(NULL);

    if (GetGroup())
    {
        if (m_pkVertex)
            GetGroup()->DecRefCount();
        if (m_pkNormal)
            GetGroup()->DecRefCount();
        if (m_pkColor)
            GetGroup()->DecRefCount();
        if (m_pkTexture)
            GetGroup()->DecRefCount();
    }
    else
    {
        delete[] m_pkVertex;
        delete[] m_pkNormal;
        delete[] m_pkColor;
        delete[] m_pkTexture;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00729450 XB1.2.1 0x8261CEF8 PC1.2 0x008F4DD0 PC1.1 0x00748900 PC1.0 0x007489A0 XB1.0 ?.
void NiGeometryData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 114))
    {
        unsigned int uiID;
        NiStreamLoadBinary(kStream, uiID);
        m_pkGroup = kStream.GetGroupFromID(uiID);
    }

    NiStreamLoadBinary(kStream, m_usVertices);
    if (kStream.GetFileVersion() >= 0x0A000110)
    {
        NiStreamLoadBinary(kStream, m_ucKeepFlags);
        NiStreamLoadBinary(kStream, m_ucCompressFlags);
    }

    UInt8 bHasVertex;
    if (kStream.GetFileVersion() < 0x04010000)
    {
        NiStreamLoadBinary(kStream, m_pkVertex);
        bHasVertex = m_pkVertex != 0;
    }
    else
        NiStreamLoadBinary(kStream, bHasVertex);

    if (bHasVertex)
    {
        if (GetGroup())
            m_pkVertex = static_cast<NiPoint3*>(
                GetGroup()->Allocate(
                    m_usVertices * sizeof(NiPoint3)));
        else
            m_pkVertex = new NiPoint3[m_usVertices];
        NiPoint3::LoadBinary(kStream, m_pkVertex, m_usVertices);
    }

    UInt32 uiNumberOfNormals = m_usVertices;
    if (kStream.GetFileVersion() >= 0x0A000002)
    {
        NiStreamLoadBinary(kStream, m_usDataFlags);
        if ((m_usDataFlags & NBT_METHOD_MASK) != NBT_METHOD_NONE)
            uiNumberOfNormals *= 3;
    }

    UInt8 bHasNormal;
    if (kStream.GetFileVersion() < 0x04010000)
    {
        NiStreamLoadBinary(kStream, m_pkNormal);
        bHasNormal = m_pkNormal != 0;
    }
    else
        NiStreamLoadBinary(kStream, bHasNormal);

    if (bHasNormal)
    {
        if (GetGroup())
            m_pkNormal = static_cast<NiPoint3*>(
                GetGroup()->Allocate(
                    uiNumberOfNormals * sizeof(NiPoint3)));
        else
            m_pkNormal = new NiPoint3[uiNumberOfNormals];
        NiPoint3::LoadBinary(kStream, m_pkNormal, uiNumberOfNormals);
    }

    m_kBound.LoadBinary(kStream);

    UInt8 bHasColor;
    if (kStream.GetFileVersion() < 0x04010000)
    {
        NiStreamLoadBinary(kStream, m_pkColor);
        bHasColor = m_pkColor != 0;
    }
    else
        NiStreamLoadBinary(kStream, bHasColor);

    if (bHasColor)
    {
        if (GetGroup())
            m_pkColor = static_cast<NiColorA*>(
                GetGroup()->Allocate(
                    m_usVertices * sizeof(NiColorA)));
        else
            m_pkColor = new NiColorA[m_usVertices];
        NiStreamLoadBinary(kStream, reinterpret_cast<float*>(m_pkColor),
            m_usVertices * 4);
    }

    if (kStream.GetFileVersion() < 0x0500000A)
    {
        UInt16 usNumTextureSets;
        NiStreamLoadBinary(kStream, usNumTextureSets);
        SetNumTextureSets(usNumTextureSets);
    }
    else if (kStream.GetFileVersion() < 0x0A000002)
        NiStreamLoadBinary(kStream, m_usDataFlags);

    if (kStream.GetFileVersion() < 0x04010000)
        NiStreamLoadBinary(kStream, m_pkTexture);

    if (GetTextureSets() > 0)
    {
        UInt32 uiQuantity = GetTextureSets() * m_usVertices;
        if (GetGroup())
            m_pkTexture = static_cast<NiPoint2*>(
                GetGroup()->Allocate(
                    uiQuantity * sizeof(NiPoint2)));
        else
            m_pkTexture = new NiPoint2[uiQuantity];
        NiStreamLoadBinary(kStream, reinterpret_cast<float*>(m_pkTexture),
            uiQuantity * 2);
    }

    if (kStream.GetFileVersion() >= 0x0500000A)
        NiStreamLoadBinary(kStream, m_usDirtyFlags);
    if (kStream.GetFileVersion() >= 0x0A030007)
        kStream.ReadLinkID();
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00728F20 XB1.2.1 0x8261C8C0 PC1.2 0x008F48A0 PC1.1 0x007483B0 PC1.0 0x00748450 XB1.0 ?.
void NiGeometryData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 3, 0, 7))
    {
        m_spAdditionalGeomData = (NiAdditionalGeometryData*) 
            kStream.GetObjectFromLinkID();
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00728F50 XB1.2.1 0x8261BC30 PC1.2 0x008F48D0 PC1.1 0x00748410 PC1.0 0x007484B0 XB1.0 ?.
bool NiGeometryData::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    if (m_spAdditionalGeomData && 
        !m_spAdditionalGeomData->RegisterStreamables(kStream))
        return false;

    return true;
}

// Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00728670 XB1.2.1 0x8261BD78 PC1.2 0x008F3FA0 PC1.1 0x00747AD0 PC1.0 0x00747BC0 XB1.0 ?.
NiGeometryData::NiGeometryData(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod) : m_usVertices(usVertices), m_pkVertex(pkVertex), m_pkNormal(pkNormal), m_pkColor(pkColor), m_pkTexture(pkTexture), m_usDataFlags(0), m_usDirtyFlags(0), m_ucKeepFlags(0), m_ucCompressFlags(0), m_spAdditionalGeomData(0), m_bVBLocked(false), m_bVBLockWrite(false) {
    SetNumTextureSets(usNumTextureSets);
    SetNormalBinormalTangentMethod(eNBTMethod);

    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    unsigned short usActiveVertices = GetActiveVertexCount();
    if (usActiveVertices > 0 && m_pkVertex != NULL)
        m_kBound.ComputeFromData(usActiveVertices, m_pkVertex);

    m_pkBuffData = 0;
    m_usID = ms_usNextID++;
    m_usDirtyFlags &= 0x0FFF;
}

// FUNCTION PC1.2.1 0x00728770 XB1.2.1 0x8261BE60 PC1.2 0x008F40A0 PC1.1 0x00747BC0 PC1.0 0x00747CB0 XB1.0 ?.
NiGeometryData::NiGeometryData()
    : m_usVertices(0), m_pkVertex(0), m_pkNormal(0), m_pkColor(0),
      m_pkTexture(0), m_usDataFlags(0), m_usDirtyFlags(0), m_ucKeepFlags(0),
      m_ucCompressFlags(0), m_spAdditionalGeomData(0)
{
    m_usDirtyFlags &= 0x0FFF;
    m_bVBLocked = false;
    m_bVBLockWrite = false;
    m_pkBuffData = 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007299A0 XB1.2.1 0x8261D5B8 PC1.2 0x008F5320 PC1.1 0x00748E90 PC1.0 0x00748F30 XB1.0 ?.
void NiGeometryData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    unsigned int uiID = kStream.GetIDFromGroup(m_pkGroup);
    NiStreamSaveBinary(kStream, uiID);

    NiStreamSaveBinary(kStream, m_usVertices);
    NiStreamSaveBinary(kStream, m_ucKeepFlags);
    NiStreamSaveBinary(kStream, m_ucCompressFlags);

    UInt8 bHasVertex = m_pkVertex != 0;
    NiStreamSaveBinary(kStream, bHasVertex);
    if (bHasVertex)
        NiStreamSaveBinary(kStream, reinterpret_cast<const float*>(m_pkVertex),
            m_usVertices * 3);

    NiStreamSaveBinary(kStream, m_usDataFlags);
    UInt32 uiNumberOfNormals = m_usVertices;
    if ((m_usDataFlags & NBT_METHOD_MASK) != NBT_METHOD_NONE)
        uiNumberOfNormals *= 3;
    UInt8 bHasNormal = m_pkNormal != 0;
    NiStreamSaveBinary(kStream, bHasNormal);
    if (bHasNormal)
        NiStreamSaveBinary(kStream, reinterpret_cast<const float*>(m_pkNormal),
            uiNumberOfNormals * 3);

    m_kBound.SaveBinary(kStream);
    UInt8 bHasColor = m_pkColor != 0;
    NiStreamSaveBinary(kStream, bHasColor);
    if (bHasColor)
        NiStreamSaveBinary(kStream, reinterpret_cast<const float*>(m_pkColor),
            m_usVertices * 4);

    UInt32 uiQuantity = m_usVertices * GetTextureSets();
    if (uiQuantity)
        NiStreamSaveBinary(kStream, reinterpret_cast<const float*>(m_pkTexture),
            uiQuantity * 2);

    UInt16 consistency = m_usDirtyFlags & CONSISTENCY_MASK;
    NiStreamSaveBinary(kStream, consistency);
    kStream.SaveLinkID(m_spAdditionalGeomData);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00728F90 XB1.2.1 0x8261C920 PC1.2 0x008F4910 PC1.1 0x00748450 PC1.0 0x007484F0 XB1.0 ?.
bool NiGeometryData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;
    NiGeometryData* pkData = (NiGeometryData*)pkObject;
    if (m_usVertices != pkData->m_usVertices)
        return false;
    if ((m_pkVertex && !pkData->m_pkVertex) || (!m_pkVertex && pkData->m_pkVertex))
        return false;
    if (m_ucKeepFlags != pkData->m_ucKeepFlags || m_ucCompressFlags != pkData->m_ucCompressFlags)
        return false;
    unsigned int uiIndex;
    unsigned int uiCount;
    if (m_pkVertex)
    {
        uiCount = m_usVertices;
        for (uiIndex = 0; uiIndex < uiCount; uiIndex++)
        {
            if (m_pkVertex[uiIndex] != pkData->m_pkVertex[uiIndex])
                return false;
        }
    }
    if ((m_pkNormal && !pkData->m_pkNormal) || (!m_pkNormal && pkData->m_pkNormal))
        return false;
    if (m_pkNormal)
    {
        if (GetNormalBinormalTangentMethod() != pkData->GetNormalBinormalTangentMethod())
            return false;
        unsigned int uiQuantity = (GetNormalBinormalTangentMethod() == NBT_METHOD_NONE) ? m_usVertices : 3 * m_usVertices;
        for (uiIndex = 0; uiIndex < uiQuantity; uiIndex++)
        {
            if (m_pkNormal[uiIndex] != pkData->m_pkNormal[uiIndex])
                return false;
        }
    }
    if (!(m_kBound == pkData->m_kBound))
        return false;
    if ((m_pkColor && !pkData->m_pkColor) || (!m_pkTexture && pkData->m_pkTexture))
        return false;
    if (m_pkColor)
    {
        uiCount = m_usVertices;
        for (uiIndex = 0; uiIndex < uiCount; uiIndex++)
        {
            if (m_pkColor[uiIndex] != pkData->m_pkColor[uiIndex])
                return false;
        }
    }
    if ((m_pkTexture && !pkData->m_pkTexture) || (!m_pkTexture && pkData->m_pkTexture))
        return false;
    if (m_pkTexture)
    {
        if (GetTextureSets() != pkData->GetTextureSets())
            return false;
        uiCount = GetTextureSets() * m_usVertices;
        for (uiIndex = 0; uiIndex < uiCount; uiIndex++)
        {
            if (m_pkTexture[uiIndex] != pkData->m_pkTexture[uiIndex])
                return false;
        }
    }
    if ((m_spAdditionalGeomData && !pkData->m_spAdditionalGeomData) || (!m_spAdditionalGeomData && pkData->m_spAdditionalGeomData))
        return false;
    if (m_spAdditionalGeomData && pkData->m_spAdditionalGeomData && !m_spAdditionalGeomData->IsEqual(pkData->m_spAdditionalGeomData))
        return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (0 -> NiGeometryData::NBT_METHOD_NONE).
// FUNCTION PC1.2.1 0x007285E0 XB1.2.1 0x8261BCB0 PC1.2 0x008F3F10 PC1.1 0x00747A40 PC1.0 0x00747B30 XB1.0 ?.
UInt32 NiGeometryData::GetBlockAllocationSize() const
{
    unsigned int uiSize = m_pkVertex ? (m_usVertices*sizeof(NiPoint3)) : 0;

    if (m_pkNormal)
    {
        uiSize += m_usVertices * 
            ((GetNormalBinormalTangentMethod() != NiGeometryData::NBT_METHOD_NONE) ? 3 : 1) * 
            sizeof(NiPoint3);
    }

    if (m_pkColor)
        uiSize += m_usVertices * sizeof(NiColorA);

    if (m_pkTexture)
        uiSize += m_usVertices * GetTextureSets() * sizeof(NiPoint2);

    return NiObject::GetBlockAllocationSize() + uiSize;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728650 XB1.2.1 0x8261B848 PC1.2 0x008F3F80 PC1.1 0x00747AB0 PC1.0 0x00747BA0 XB1.0 ?.
NiObjectGroup* NiGeometryData::GetGroup() const
{
    return m_pkGroup;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728660 XB1.2.1 0x8261B858 PC1.2 0x008F3F90 PC1.1 0x00747AC0 PC1.0 0x00747BB0 XB1.0 ?.
void NiGeometryData::SetGroup(NiObjectGroup* pkGroup)
{
    m_pkGroup = pkGroup;
}

// FUNCTION PC1.2.1 0x00729C30 XB1.2.1 0x8261DC70 PC1.2 0x008F55B0 PC1.1 0x00749100 PC1.0 0x007491A0 XB1.0 ?.

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00729C50 XB1.2.1 0x8261DCC0 PC1.2 0x008F55D0 PC1.1 0x00749120 PC1.0 0x007491C0 XB1.0 ?.
void NiGeometryData::IndexSort(unsigned short*& pusIndex0, unsigned short*& pusIndex1, VertexMask mask) const
{
    // After a call to IndexSort, vertex[pusIndex0[i]] is the ith smallest
    // and pusIndex1[i] tells where the ith vertex ended up in the sorted 
    // array. Therefore pusIndex0[pusIndex1[i]] == i. This function allocates
    // pusIndex0 & pusIndex1. It is the calling function's responsibility to
    // delete them.

    unsigned short usVertices = GetVertexCount();
    pusIndex0 = new unsigned short[usVertices];
    assert(pusIndex0 != NULL);

    pusIndex1 = new unsigned short[usVertices];
    assert(pusIndex1 != NULL);

    unsigned short i;
    for (i = 0; i < usVertices; i++)
    {
        pusIndex0[i] = i;
    }
    
    IndexQSort(pusIndex0, mask, 0, usVertices - 1);

    for (i = 0; i < usVertices; i++)
    {
        pusIndex1[pusIndex0[i]] = i;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004C1440 XB1.2.1 ? PC1.2 0x004C1450 PC1.1 0x004B73C0 PC1.0 0x004B7510 XB1.0 ?.
void NiGeometryDataIteratorNiColorA::Get(ptrdiff_t iIndex, NiColorA& kValue) const
{
    UInt8* pData = (UInt8*)m_pvCurrentPosition + m_iStride * iIndex;
    if (m_bCompressed)
    {
        UInt8 ucG = pData[1];
        UInt8 ucB = pData[0];
        UInt8 ucA = pData[3];
        UInt32 uiR = pData[2];
        kValue.r = (float)(int)uiR / 255.0f;
        kValue.g = (float)(int)(UInt32)ucG / 255.0f;
        kValue.b = (float)(int)(UInt32)ucB / 255.0f;
        kValue.a = (float)(int)(UInt32)ucA / 255.0f;
    }
    else
        kValue = *(NiColorA*)pData;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x006C61E0 XB1.2.1 ? PC1.2 0x008F4330 PC1.1 0x00747E30 PC1.0 F0x006F1D80 XB1.0 ?.
void NiGeometryData::SetAdditionalGeometryData(NiAdditionalGeometryData* pkAddData)
{
    m_spAdditionalGeomData = pkAddData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 BSPackedAdditionalGeometryData::GetShaderDeclarationIndex() const
{
    return m_uiShaderDeclarationIndex;
}
