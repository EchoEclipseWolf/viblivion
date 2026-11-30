// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <new>
#include "Oblivion/Interface/Tile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"

// INIT PC1.2.1 0x00A0A520 XB1.2.1 ? PC1.2 0x00A062D0 PC1.1 0x009EA700 PC1.0 0x009D90B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40138 XB1.2.1 0x82A859F4 PC1.2 0x00BA4E48 PC1.1 0x00B67130 PC1.0 0x00B4D4A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenSpaceCamera, NiCamera);

// INIT PC1.2.1 0x00A0A500 XB1.2.1 ? PC1.2 0x00A062B0 PC1.1 0x009EA6E0 PC1.0 0x009D9090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40148 XB1.2.1 0x82A859EC PC1.2 0x00BA4E58 PC1.1 0x00B67148 PC1.0 0x00B4D4C0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenPolygon, NiObject);

// INIT PC1.2.1 0x00A0A4E0 XB1.2.1 ? PC1.2 0x00A06290 PC1.1 0x009EA6C0 PC1.0 0x009D9070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40140 XB1.2.1 0x82A859E4 PC1.2 0x00BA4E50 PC1.1 0x00B67140 PC1.0 0x00B4D4B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenGeometry, NiTriShape);

// INIT PC1.2.1 0x00A0A4C0 XB1.2.1 ? PC1.2 0x00A06270 PC1.1 0x009EA6A0 PC1.0 0x009D9050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40150 XB1.2.1 0x82A859DC PC1.2 0x00BA4E60 PC1.1 0x00B67138 PC1.0 0x00B4D4B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenGeometryData, NiTriShapeData);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007397E0 XB1.2.1 ? PC1.2 0x008FC860 PC1.1 0x007E0270 PC1.0 0x007E01A0 XB1.0 ?.
template <>
NiTArray<NiPointer<NiScreenPolygon> >::~NiTArray()
{
    delete[] m_pBase;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00739570 XB1.2.1 ? PC1.2 0x008FC5F0 PC1.1 0x007E06A0 PC1.0 0x007E0330 XB1.0 ?.
template <>
NiTArray<NiPointer<NiScreenTexture> >::~NiTArray()
{
    delete[] m_pBase;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007388D0 XB1.2.1 ? PC1.2 0x008FB8F0 PC1.1 0x007DF630 PC1.0 0x007DF560 XB1.0 ?.
template <>
NiTArray<NiScreenGeometryData::ScreenElement * >::~NiTArray()
{
    delete[] m_pBase;
}

// FUNCTION PC1.2.1 0x007387D0 XB1.2.1 ? PC1.2 0x008FB7B0 PC1.1 0x007DF4B0 PC1.0 0x007DF410 XB1.0 ?.
NiScreenGeometryData::ScreenElement::ScreenElement()
    : m_usNumVerts(0), m_usNumTexCoordSets(0), m_pkVerts(0),
      m_pkColors(0), m_pkTexCoords(0)
{
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007395A0 XB1.2.1 0x82634E78 PC1.2 0x008FC620 PC1.1 0x007E06D0 PC1.0 0x007E0570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4015C XB1.2.1 ? PC1.2 0x00BA4E6C PC1.1 0x00B6715C PC1.0 0x00B4D4D4 XB1.0 ? `NiTArray<NiPointer<NiScreenTexture> >::SetAt'::`2'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00B40158 XB1.2.1 ? PC1.2 0x00BA4E68 PC1.1 0x00B67158 PC1.0 0x00B4D4D0 XB1.0 ? `NiTArray<NiPointer<NiScreenTexture> >::SetAt'::`2'::null. Name src: inferred
template <>
void NiTArray<NiPointer<NiScreenTexture> >::SetAt(
    unsigned int uiIndex, const NiPointer<NiScreenTexture>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26B90 XB1.2.1 ? PC1.2 0x00A27400 PC1.1 0x009FAA60 PC1.0 0x009E93F0 XB1.0 ?.
    static NiPointer<NiScreenTexture> tcmp;
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != tcmp)
            ++m_usESize;
    }
    else if (element != tcmp)
    {
        if (m_pBase[uiIndex] == tcmp)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[uiIndex] != tcmp)
            --m_usESize;
    }
    m_pBase[uiIndex] = element;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00739810 XB1.2.1 0x82634F78 PC1.2 0x008FC890 PC1.1 0x007E04B0 PC1.0 0x007E01D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40164 XB1.2.1 ? PC1.2 0x00BA4E74 PC1.1 0x00B67154 PC1.0 0x00B4D4CC XB1.0 ? `NiTArray<NiPointer<NiScreenPolygon> >::SetAt'::`2'::$S2. Name src: inferred
// GLOBAL PC1.2.1 0x00B40160 XB1.2.1 ? PC1.2 0x00BA4E70 PC1.1 0x00B67150 PC1.0 0x00B4D4C8 XB1.0 ? `NiTArray<NiPointer<NiScreenPolygon> >::SetAt'::`2'::null. Name src: inferred
template <>
void NiTArray<NiPointer<NiScreenPolygon> >::SetAt(
    unsigned int uiIndex, const NiPointer<NiScreenPolygon>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26B60 XB1.2.1 ? PC1.2 0x00A273D0 PC1.1 0x009FAA90 PC1.0 0x009E9420 XB1.0 ?.
    static NiPointer<NiScreenPolygon> tcmp;
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != tcmp)
            ++m_usESize;
    }
    else if (element != tcmp)
    {
        if (m_pBase[uiIndex] == tcmp)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[uiIndex] != tcmp)
            --m_usESize;
    }
    m_pBase[uiIndex] = element;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007387F0 XB1.2.1 ? PC1.2 0x008FB7D0 PC1.1 0x007DF4D0 PC1.0 0x007DF430 XB1.0 ?.
NiScreenGeometryData::ScreenElement::~ScreenElement()
{
    delete[] m_pkVerts;
    delete[] m_pkColors;
    delete[] m_pkTexCoords;
}

// FUNCTION PC1.2.1 0x007389C0 XB1.2.1 0x82634510 PC1.2 0x008FBA40 PC1.1 0x007DF760 PC1.0 0x007DF690 XB1.0 ?.

void NiScreenGeometryData::ScreenElement::SetScreenElement(
    UInt32 vertexCount, NiPoint2* vertices, NiColorA* colors,
    NiPoint2* textures, UInt16 textureSets)
{
    if (vertexCount != m_usNumVerts)
    {
        delete[] m_pkVerts;
        delete[] m_pkColors;
        delete[] m_pkTexCoords;
        m_pkVerts = 0;
        m_pkColors = 0;
        m_pkTexCoords = 0;
        m_usNumVerts = static_cast<UInt16>(vertexCount);
    }
    if (m_pkVerts != vertices)
    {
        delete[] m_pkVerts;
        m_pkVerts = vertices;
    }
    if (m_pkColors != colors)
    {
        delete[] m_pkColors;
        m_pkColors = colors;
    }
    if (m_pkTexCoords != textures || m_usNumTexCoordSets != textureSets)
    {
        delete[] m_pkTexCoords;
        m_pkTexCoords = textures;
        m_usNumTexCoordSets = textureSets;
    }
}

// FUNCTION PC1.2.1 0x00738920 XB1.2.1 0x82634450 PC1.2 0x008FB9A0 PC1.1 0x007DF6E0 PC1.0 0x007DF610 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0073A510 XB1.2.1 0x82635078 PC1.2 0x008FD590 PC1.1 0x007E13B0 PC1.0 0x007E12E0 XB1.0 ?.
// Out-of-line template copies in 1.0/1.1 only (1.2 inlines them; called from NiScreenPolygon CopyMembers and _SDMShutdown).
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007E02A0 PC1.0 0x007E0360 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007E07A0 PC1.0 0x007E06D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40134 XB1.2.1 0x82A859D8 PC1.2 0x00BA4E44 PC1.1 0x00B6712C PC1.0 0x00B4D4A4 XB1.0 ?. Name src: OR PDB
NiTObjectPool<NiScreenGeometryData::ScreenElement>* NiScreenGeometryData::ms_pkScreenElementPool;

// Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0073AB30 XB1.2.1 0x826361F0 PC1.2 0x008FDB50 PC1.1 0x007E1960 PC1.0 0x007E1890 XB1.0 ?.
NiScreenGeometryData::~NiScreenGeometryData()
{
    for (unsigned int i = 0; i < m_kScreenElements.GetSize(); i++)
    {
        ScreenElement* pkElement = m_kScreenElements.GetAt(i);
        m_kScreenElements.SetAt(i, 0);
        if (pkElement)
        {
            delete[] pkElement->m_pkVerts;
            delete[] pkElement->m_pkColors;
            delete[] pkElement->m_pkTexCoords;
            ms_pkScreenElementPool->ReleaseObject(pkElement);
        }
    }

    m_kScreenElements.SetSize(0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiScreenGeometryData::RemoveScreenElement(UInt32 uiIndex)
{
    ScreenElement* pkElement = GetScreenElement(uiIndex);
    m_kScreenElements.SetAt(uiIndex, 0);
    if (pkElement)
    {
        pkElement->SetScreenElement(0, NULL, NULL, NULL, 0);
        ms_pkScreenElementPool->ReleaseObject(pkElement);
        return true;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiScreenGeometryData::RemoveAllScreenElements()
{
    for (UInt32 i = 0; i < m_kScreenElements.GetSize(); i++)
        RemoveScreenElement(i);

    m_kScreenElements.SetSize(0);
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiTPool -> NiTObjectPool).
// FUNCTION PC1.2.1 0x00739980 XB1.2.1 0x826345F0 PC1.2 0x008FCA00 PC1.1 0x007E08D0 PC1.0 0x007E0800 XB1.0 ?.
void NiScreenGeometryData::_SDMInit()
{
    ms_pkScreenElementPool = new NiTObjectPool<ScreenElement>;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073A640 XB1.2.1 0x82635148 PC1.2 0x008FD660 PC1.1 0x007E1480 PC1.0 0x007E13B0 XB1.0 ?.
void NiScreenGeometryData::_SDMShutdown()
{
    delete ms_pkScreenElementPool;
}

// FUNCTION PC1.2.1 0x00738A40 XB1.2.1 0x826340E0 PC1.2 0x008FBAC0 PC1.1 0x007DF7E0 PC1.0 0x007DF710 XB1.0 ?.
NiScreenGeometryData::NiScreenGeometryData()
    : m_bPixelAccurate(false), m_bUnorderedElements(false),
      m_uiScreenElementFlags(0),
      m_kScreenElements(4, 4)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738AE0 XB1.2.1 0x82634170 PC1.2 0x008FBB60 PC1.1 0x007DF870 PC1.0 0x007DF7A0 XB1.0 ?.
NiObject* NiScreenGeometryData::CreateObject()
{
    return new NiScreenGeometryData;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073AC20 XB1.2.1 0x82636330 PC1.2 0x008FDC40 PC1.1 0x007E1A50 PC1.0 0x007E1980 XB1.0 ?.
void NiScreenGeometryData::LoadBinary(NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
        NiGeometryData::LoadBinary(kStream);
    else
        NiTriShapeData::LoadBinary(kStream);

    NiBool bPixelAccurate;
    NiStreamLoadBinary(kStream, bPixelAccurate);
    m_bPixelAccurate = (bPixelAccurate != 0);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
    {
        unsigned short usVertexCount;
        NiStreamLoadBinary(kStream, usVertexCount);
        m_usVertices = usVertexCount;
        NiStreamLoadBinary(kStream, m_usTriangles);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 0, 1, 15))
    {
        unsigned short usTriListLength;
        NiStreamLoadBinary(kStream, usTriListLength);
        m_uiTriListLength = usTriListLength;
        if (usTriListLength > 0)
        {
            m_pusTriList = new unsigned short[usTriListLength];
            NiStreamLoadBinary(kStream, m_pusTriList, usTriListLength);
        }
    }

    unsigned int uiArraySize = 0;
    NiStreamLoadBinary(kStream, uiArraySize);
    if (uiArraySize != 0)
    {
        m_kScreenElements.SetSize(uiArraySize);

        for (unsigned int i = 0; i < uiArraySize; i++)
        {
            unsigned short usNumVerts = 0;
            NiStreamLoadBinary(kStream, usNumVerts);
            if (usNumVerts != 0)
            {
                NiPoint2* pkVertex = NULL;
                NiColorA* pkColor = NULL;
                NiPoint2* pkTexture = NULL;
                unsigned short usNumTextureSets = 0;

                // Vertices
                NiBool bHasVertex;
                NiStreamLoadBinary(kStream, bHasVertex);
                if (bHasVertex != 0)
                {
                    pkVertex = new NiPoint2[usNumVerts];
                    assert(pkVertex);
#if !defined(NGC)
                    NiStreamLoadBinary(kStream, pkVertex, usNumVerts);
#else //#if !defined(NGC)
                    // Container elements must currently be loaded individually
                    // based on the current code arrangement on NGC for 
                    // byte-swapping.
                    for (unsigned int j = 0; j < usNumVerts; j++)
                        pkVertex[j].LoadBinary(kStream);
#endif //#if !defined(NGC)
                }

                // Colors
                NiBool bHasColor;
                NiStreamLoadBinary(kStream, bHasColor);
                if (bHasColor != 0)
                {
                    pkColor = new NiColorA[usNumVerts];
                    assert(pkColor);
#if !defined(NGC)
                    NiStreamLoadBinary(kStream, pkColor, usNumVerts);
#else //#if !defined(NGC)
                    // Container elements must currently be loaded individually
                    // based on the current code arrangement on NGC for 
                    // byte-swapping.
                    for (unsigned int j = 0; j < usNumVerts; j++)
                        pkColor[j].LoadBinary(kStream);
#endif //#if !defined(NGC)
                }

                // TexCoords
                NiStreamLoadBinary(kStream, usNumTextureSets);
                if (usNumTextureSets != 0)
                {
                    unsigned int uiNumCoords = usNumVerts * usNumTextureSets;
                    pkTexture = new NiPoint2[uiNumCoords];
                    assert(pkTexture);
#if !defined(NGC)
                    NiStreamLoadBinary(kStream, pkTexture, uiNumCoords);
#else //#if !defined(NGC)
                    // Container elements must currently be loaded individually
                    // based on the current code arrangement on NGC for 
                    // byte-swapping.
                    for (unsigned int j = 0; j < uiNumCoords; j++)
                        pkTexture[j].LoadBinary(kStream);
#endif //#if !defined(NGC)
                }

                ScreenElement* pkScreenElement = 
                    ms_pkScreenElementPool->GetFreeObject();

                delete[] pkScreenElement->m_pkVerts;
                pkScreenElement->m_usNumVerts = usNumVerts;
                pkScreenElement->m_pkVerts = pkVertex;

                delete[] pkScreenElement->m_pkColors;
                pkScreenElement->m_pkColors = pkColor;

                delete[] pkScreenElement->m_pkTexCoords;
                pkScreenElement->m_pkTexCoords = pkTexture;
                pkScreenElement->m_usNumTexCoordSets = usNumTextureSets;

                m_kScreenElements.SetAt(i, pkScreenElement);
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00739A00 XB1.2.1 0x826351B8 PC1.2 0x008FCA80 PC1.1 0x007E0940 PC1.0 0x007E0870 XB1.0 ?.
void NiScreenGeometryData::SaveBinary(NiStream& kStream)
{
    NiTriShapeData::SaveBinary(kStream);

    NiBool bPixelAccurate = m_bPixelAccurate;
    NiStreamSaveBinary(kStream, bPixelAccurate);

    unsigned int uiArraySize = m_kScreenElements.GetSize();
    NiStreamSaveBinary(kStream, uiArraySize);
    for (unsigned int i = 0; i < uiArraySize; i++)
    {
        ScreenElement* pkScreenElement = 
            m_kScreenElements.GetAt(i);

        unsigned short usNumVerts = 
            (pkScreenElement ? pkScreenElement->m_usNumVerts : 0);
        NiStreamSaveBinary(kStream, usNumVerts);

        if (usNumVerts != 0)
        {
            NiPoint2* pkVertex = (NiPoint2*)pkScreenElement->m_pkVerts;
            NiColorA* pkColor = (NiColorA*)pkScreenElement->m_pkColors;
            NiPoint2* pkTexture = (NiPoint2*)pkScreenElement->m_pkTexCoords;
            unsigned short usNumTextureSets = 
                pkScreenElement->m_usNumTexCoordSets;

            // Vertices
            NiBool bHasVertex = (pkVertex != NULL);
            NiStreamSaveBinary(kStream, bHasVertex);
            if (bHasVertex != 0)
            {
                for (unsigned int j = 0; j < usNumVerts; j++)
                    pkVertex[j].SaveBinary(kStream);
            }

            // Colors
            NiBool bHasColor = (pkColor != NULL);
            NiStreamSaveBinary(kStream, bHasColor);
            if (bHasColor != 0)
            {
                for (unsigned int j = 0; j < usNumVerts; j++)
                    pkColor[j].SaveBinary(kStream);
            }

            // TexCoords
            NiStreamSaveBinary(kStream, usNumTextureSets);
            if (usNumTextureSets != 0)
            {
                unsigned int uiNumCoords = usNumVerts * usNumTextureSets;
                for (unsigned int j = 0; j < uiNumCoords; j++)
                    pkTexture[j].SaveBinary(kStream);
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00738B50 XB1.2.1 0x82634660 PC1.2 0x008FBBD0 PC1.1 0x007DF8D0 PC1.0 0x007DF800 XB1.0 ?.
bool NiScreenGeometryData::IsEqual(NiObject* pkObject)
{
    if (!NiTriShapeData::IsEqual(pkObject)) return false;
    NiScreenGeometryData* data =
        static_cast<NiScreenGeometryData*>(pkObject);
    if (data->m_bPixelAccurate != m_bPixelAccurate)
        return false;
    UInt32 uiEffSize0 = data->m_kScreenElements.GetEffectiveSize();
    if (uiEffSize0 != m_kScreenElements.GetEffectiveSize() ||
        data->m_kScreenElements.GetSize() != m_kScreenElements.GetSize())
        return false;
    UInt32 i = 0;
    if (i < uiEffSize0)
    {
        ScreenElement** dataBase = data->m_kScreenElements.m_pBase;
        ScreenElement** myBase = m_kScreenElements.m_pBase;
        for (; i < uiEffSize0; ++i)
        {
            ScreenElement* a = dataBase[i];
            ScreenElement* b = myBase[i];
            if (a)
            {
                if (!b)
                    return false;
                UInt32 uiNumVerts0 = a->m_usNumVerts;
                UInt32 uiNumVerts1 = b->m_usNumVerts;
                UInt32 uiNumSets0 = a->m_usNumTexCoordSets;
                UInt32 uiNumSets1 = b->m_usNumTexCoordSets;
                if (uiNumVerts0 != uiNumVerts1 || uiNumSets0 != uiNumSets1)
                    return false;
                NiPoint2* pkVerts0 = a->m_pkVerts;
                NiPoint2* pkVerts1 = b->m_pkVerts;
                NiColorA* pkColors0 = a->m_pkColors;
                NiColorA* pkColors1 = b->m_pkColors;
                NiPoint2* pkTexSets0 = a->m_pkTexCoords;
                NiPoint2* pkTexSets1 = b->m_pkTexCoords;
                for (UInt32 j = 0; j < uiNumVerts0; ++j)
                {
                    if (pkVerts0[j] != pkVerts1[j] || pkColors0[j] != pkColors1[j])
                        return false;
                    for (UInt32 k = 0; k < uiNumSets0; ++k)
                    {
                        if (pkTexSets0[j * uiNumSets0 + k] != pkTexSets1[j * uiNumSets0 + k])
                            return false;
                    }
                }
            }
            else if (b)
                return false;
        }
    }
    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073A660 XB1.2.1 0x82635410 PC1.2 0x008FD680 PC1.1 0x007E14A0 PC1.0 0x007E13D0 XB1.0 ?.
void NiScreenGeometryData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenGeometryData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bPixelAccurate", m_bPixelAccurate));
    pkStrings->Add(NiGetViewerString("Num Elements",
        m_kScreenElements.GetEffectiveSize()));
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiScreenPolygon::NiScreenPolygon()
    : m_spPropertyState(0), m_usVertices(0),
      m_pkVertex(0), m_pkTexture(0), m_pkColor(0)
{
}

// Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00738DC0 XB1.2.1 0x82634860 PC1.2 0x008FBE40 PC1.1 0x007DFB50 PC1.0 0x007DFA80 XB1.0 ?.
NiScreenPolygon::NiScreenPolygon(UInt16 usVertices, const NiPoint3* pVertex, const NiPoint2* pTexture, const NiColorA* pColor)
{
    m_usVertices = usVertices;

    m_pkVertex = new NiPoint3[usVertices];
    unsigned int uiDestSize = usVertices * sizeof(NiPoint3);

    NiMemcpy(m_pkVertex, pVertex, uiDestSize);
    
    if (pTexture)
    {
        m_pkTexture = new NiPoint2[usVertices];
        uiDestSize = usVertices * sizeof(NiPoint2);
        NiMemcpy(m_pkTexture, pTexture, uiDestSize);
    }
    else
    {
        m_pkTexture = NULL;
    }

    if (pColor)
    {
        m_pkColor = new NiColorA[usVertices];
        uiDestSize = usVertices * sizeof(NiColorA);
        NiMemcpy(m_pkColor, pColor, uiDestSize);
    }
    else
    {
        m_pkColor = NULL;
    }

    m_spPropertyState = new NiPropertyState;
}

// FUNCTION PC1.2.1 0x00738F70 XB1.2.1 0x82634278 PC1.2 0x008FBFF0 PC1.1 0x007DFD10 PC1.0 0x007DFC40 XB1.0 ?.
NiScreenPolygon::~NiScreenPolygon()
{
    delete[] m_pkVertex;
    delete[] m_pkTexture;
    delete[] m_pkColor;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiScreenPolygon::AttachPropertyAt(UInt32 index, NiProperty* property)
{
    m_spPropertyState->SetAt(index, property);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiScreenPolygon::DetachAllProperties()
{
    m_spPropertyState->Reset();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00739010 XB1.2.1 ? PC1.2 0x008FC090 PC1.1 0x007DFDA0 PC1.0 0x007DFCD0 XB1.0 ?.
void NiScreenPolygon::CopyMembers(NiScreenPolygon* pDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pDest, kCloning);

    // share properties
    pDest->m_spPropertyState = new NiPropertyState(*m_spPropertyState);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00739C40 XB1.2.1 0x82634A50 PC1.2 0x008FCCC0 PC1.1 0x007E0B70 PC1.0 0x007E0AA0 XB1.0 ?.
NiObject* NiScreenPolygon::CreateClone(NiCloningProcess& kCloning)
{
    NiScreenPolygon* pClone = new NiScreenPolygon(m_usVertices,
        m_pkVertex, m_pkTexture, m_pkColor);
    assert(pClone);
    CopyMembers(pClone, kCloning);
    return pClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007390D0 XB1.2.1 0x82634AF0 PC1.2 0x008FC150 PC1.1 0x007DFE50 PC1.0 0x007DFD80 XB1.0 ?.
NiObject* NiScreenPolygon::CreateObject()
{
    return new NiScreenPolygon;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00739CD0 XB1.2.1 0x82635570 PC1.2 0x008FCD50 PC1.1 0x007E0BF0 PC1.0 0x007E0B20 XB1.0 ?.
void NiScreenPolygon::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    unsigned short i;

    // flag to indicate existence of vertices (always true)
    NiStreamLoadBinary(stream, m_usVertices);
    assert(m_usVertices);
    m_pkVertex = new NiPoint3[m_usVertices];
    assert(m_pkVertex);
    for (i = 0; i < m_usVertices; i++)
    {
        m_pkVertex[i].LoadBinary(stream);
    }

    // flag to indicate existence of texture coordinates
    NiBool bHasTexture;
    if (stream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
    {
        NiStreamLoadBinary(stream, m_pkTexture);
        bHasTexture = (m_pkTexture != NULL);
    }
    else
    {
        NiStreamLoadBinary(stream, bHasTexture);
    }

    if (bHasTexture)
    {
        m_pkTexture = new NiPoint2[m_usVertices];
        assert(m_pkTexture);
        for (i = 0; i < m_usVertices; i++)
        {
            m_pkTexture[i].LoadBinary(stream);
        }
    }

    // flag to indicate existence of colors
    NiBool bHasColor;
    if (stream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
    {
        NiStreamLoadBinary(stream, m_pkColor);
        bHasColor = (m_pkColor != NULL);
    }
    else
    {
        NiStreamLoadBinary(stream, bHasColor);
    }

    if (bHasColor)
    {
        m_pkColor = new NiColorA[m_usVertices];
        assert(m_pkColor);
        for (i = 0; i < m_usVertices; i++)
        {
            m_pkColor[i].LoadBinary(stream);
        }
    }

    stream.ReadMultipleLinkIDs();   // m_spPropertyState
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00739160 XB1.2.1 0x82634B70 PC1.2 0x008FC1E0 PC1.1 0x007DFED0 PC1.0 0x007DFE00 XB1.0 ?.
void NiScreenPolygon::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);

    // link properties
    unsigned int uiListSize = stream.GetNumberOfLinkIDs();
    while (uiListSize--)
    {
        m_spPropertyState->SetProperty(
            (NiProperty*) stream.GetObjectFromLinkID());
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00739200 XB1.2.1 0x82634330 PC1.2 0x008FC280 PC1.1 0x007DFF60 PC1.0 0x007DFE90 XB1.0 ?.
bool NiScreenPolygon::RegisterStreamables(NiStream& stream)
{
    if(!NiObject::RegisterStreamables(stream))
        return false;
    for (UInt32 i = 0; i < NiPropertyState::PROPERTY_COUNT; ++i)
        m_spPropertyState->m_aspProps[i]->RegisterStreamables(stream);
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00739EC0 XB1.2.1 0x82635830 PC1.2 0x008FCF40 PC1.1 0x007E0DB0 PC1.0 0x007E0CE0 XB1.0 ?.
void NiScreenPolygon::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    unsigned short i;

    // flag to indicate existence of vertices (always true)
    assert(m_usVertices);    
    NiStreamSaveBinary(stream, m_usVertices);
    for (UInt16 i = 0; i < m_usVertices; ++i)
        m_pkVertex[i].SaveBinary(stream);
    bool bHasTexture = m_pkTexture != 0;
    NiStreamSaveBinary(stream, bHasTexture);
    if (bHasTexture)
        for (UInt16 i = 0; i < m_usVertices; ++i)
            m_pkTexture[i].SaveBinary(stream);
    bool bHasColor = m_pkColor != 0;
    NiStreamSaveBinary(stream, bHasColor);
    if (bHasColor)
        for (UInt16 i = 0; i < m_usVertices; ++i)
            m_pkColor[i].SaveBinary(stream);
    UInt32 uiListSize = NiPropertyState::PROPERTY_COUNT;
    NiStreamSaveBinary(stream, uiListSize);
    if (uiListSize > 0)
    {
        for (UInt16 i = 0; i < uiListSize; ++i)
            stream.SaveLinkID((*m_spPropertyState)[i]);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00739240 XB1.2.1 0x82634C08 PC1.2 0x008FC2C0 PC1.1 0x007DFFA0 PC1.0 0x007DFED0 XB1.0 ?.
bool NiScreenPolygon::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiScreenPolygon* pkPoly = (NiScreenPolygon*)pkObject;

    unsigned short i;

    if (m_usVertices != pkPoly->m_usVertices)
        return false;

    for (i = 0; i < m_usVertices; i++)
    {
        const NiPoint3& c = pkPoly->m_pkVertex[i];
        const NiPoint3& a = m_pkVertex[i];
        if (a != c)
            return false;
    }

    if ((m_pkTexture && !pkPoly->m_pkTexture) ||
        (!m_pkTexture && pkPoly->m_pkTexture))
    {
        return false;
    }

    if (m_pkTexture)
    {
        for (i = 0; i < m_usVertices; i++)
        {
            if (m_pkTexture[i] != pkPoly->m_pkTexture[i])
                return false;
        }
    }

    if ((m_pkColor && !pkPoly->m_pkColor) ||
        (!m_pkColor && pkPoly->m_pkColor))
    {
        return false;
    }

    if (m_pkColor)
    {
        for (i = 0; i < m_usVertices; i++)
        {
            const NiColorA& a = m_pkColor[i];
            const NiColorA& c = pkPoly->m_pkColor[i];
            if (a.r != c.r || a.g != c.g || a.b != c.b || a.a != c.a)
                return false;
        }
    }

    for (i = 0; i < NiPropertyState::PROPERTY_COUNT; i++)
    {
        NiProperty* pkP1 = (*m_spPropertyState)[i];
        NiProperty* pkP2 = (*(pkPoly->m_spPropertyState))[i];
        if (pkP1 != pkP2)
            return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0073A780 XB1.2.1 0x82635A30 PC1.2 0x008FD7A0 PC1.1 0x007E15C0 PC1.0 0x007E14F0 XB1.0 ?.
void NiScreenPolygon::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenPolygon::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usVertices", m_usVertices));
    pkStrings->Add(NiGetViewerString("m_pkVertex", m_pkVertex));
    pkStrings->Add(NiGetViewerString("m_pkTexture", m_pkTexture));
    pkStrings->Add(NiGetViewerString("m_pkColor", m_pkColor));
    for (UInt32 i = 0; i < NiPropertyState::PROPERTY_COUNT; ++i)
    {
        NiProperty* pkProperty = (*m_spPropertyState)[i];
        pkStrings->Add(NiGetViewerString(
            pkProperty->GetRTTI()->GetName(), pkProperty));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073A4A0 XB1.2.1 0x82636130 PC1.2 0x008FD520 PC1.1 0x007E1350 PC1.0 0x007E1280 XB1.0 ?.
NiObject* NiScreenSpaceCamera::CreateObject()
{
    return new NiScreenSpaceCamera;
}

// FUNCTION PC1.2.1 0x00739C20 XB1.2.1 0x82634A00 PC1.2 0x008FCCA0 PC1.1 0x007E0B50 PC1.0 0x007E0A80 XB1.0 ?.

// FUNCTION PC1.2.1 0x0073B050 XB1.2.1 0x82636958 PC1.2 0x008FE070 PC1.1 0x007E1E80 PC1.0 0x007E1DB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00739710 XB1.2.1 ? PC1.2 0x008FC790 PC1.1 0x007E01E0 PC1.0 0x007E0110 XB1.0 ?.
template <>
NiTArray<NiPointer<NiScreenPolygon> >::NiTArray(
    unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new NiPointer<NiScreenPolygon>[m_usMaxSize];
    else
        m_pBase = 0;
}

// FUNCTION PC1.2.1 0x007394A0 XB1.2.1 ? PC1.2 0x008FC520 PC1.1 0x007E0610 PC1.0 0x007E02A0 XB1.0 ?.
template <>
NiTArray<NiPointer<NiScreenTexture> >::NiTArray(
    unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new NiPointer<NiScreenTexture>[m_usMaxSize];
    else
        m_pBase = 0;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073A030 XB1.2.1 0x82635C78 PC1.2 0x008FD0B0 PC1.1 0x007E0F20 PC1.0 0x007E0E50 XB1.0 ?.
NiScreenSpaceCamera::NiScreenSpaceCamera()
    : m_kScreenPolygons(5, 5), m_kScreenTextures(5, 5)
{
    m_kViewFrustum.m_bOrtho = true;
    UpdateWorldData();
    UpdateWorldBound();
}

// Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073A0D0 XB1.2.1 0x82635D00 PC1.2 0x008FD150 PC1.1 0x007E0FB0 PC1.0 0x007E0EE0 XB1.0 ?.
NiScreenSpaceCamera::~NiScreenSpaceCamera()
{
    unsigned int i;
    for (i = 0; i < m_kScreenPolygons.GetSize(); i++)
        m_kScreenPolygons.SetAt(i,0);
    m_kScreenPolygons.RemoveAll();

    for (i = 0; i < m_kScreenTextures.GetSize(); i++)
        m_kScreenTextures.SetAt(i,0);
    m_kScreenTextures.RemoveAll();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073A980 XB1.2.1 0x826367E0 PC1.2 0x008FD9A0 PC1.1 0x007E17C0 PC1.0 0x007E16F0 XB1.0 ?.
NiObject* NiScreenSpaceCamera::CreateClone(NiCloningProcess& kCloning)
{
    NiScreenSpaceCamera* pkCamera = new NiScreenSpaceCamera;
    assert(pkCamera);
    CopyMembers(pkCamera, kCloning);
    return pkCamera;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073A220 XB1.2.1 0x82635E38 PC1.2 0x008FD2A0 PC1.1 0x007E10F0 PC1.0 0x007E1020 XB1.0 ?.
void NiScreenSpaceCamera::CopyMembers(NiScreenSpaceCamera* pkDest, NiCloningProcess& kCloning)
{
    NiCamera::CopyMembers(pkDest, kCloning);

    pkDest->m_kScreenPolygons.SetSize(m_kScreenPolygons.GetSize());
    UInt32 polygonBlockSize = m_kScreenPolygons.m_usGrowBy;
    pkDest->m_kScreenPolygons.m_usGrowBy = polygonBlockSize;
    for (UInt32 i = 0; i < m_kScreenPolygons.GetSize(); ++i)
    {
        NiPointer<NiScreenPolygon> spPoly = m_kScreenPolygons.GetAt(i);
        if (spPoly)
        {
            NiScreenPolygon* pkClone =
                (NiScreenPolygon*) spPoly->CreateClone(kCloning);
            assert(pkClone);
            pkDest->m_kScreenPolygons.SetAt(i, pkClone);
        }
        else
            pkDest->m_kScreenPolygons.SetAt(i, 0);
    }
    pkDest->m_kScreenTextures.SetSize(m_kScreenTextures.GetSize());
    UInt32 textureBlockSize = m_kScreenTextures.m_usGrowBy;
    pkDest->m_kScreenTextures.m_usGrowBy = textureBlockSize;
    for (UInt32 i = 0; i < m_kScreenTextures.GetSize(); ++i)
    {
        NiPointer<NiScreenTexture> spTexture = m_kScreenTextures.GetAt(i);
        if (spTexture)
        {
            NiScreenTexture* pkClone =
                (NiScreenTexture*) spTexture->CreateClone(kCloning);
            assert(pkClone);
            pkDest->m_kScreenTextures.SetAt(i, pkClone);
        }
        else
            pkDest->m_kScreenTextures.SetAt(i, 0);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00739420 XB1.2.1 0x82634398 PC1.2 0x008FC4A0 PC1.1 0x007E0160 PC1.0 0x007E0090 XB1.0 ?.
void NiScreenSpaceCamera::ProcessClone(NiCloningProcess& kCloning)
{
    NiCamera::ProcessClone(kCloning);

    unsigned int i;
    for (i = 0; i < m_kScreenPolygons.GetSize(); i++)
    {
        NiScreenPolygon* pkPoly = m_kScreenPolygons.GetAt(i);
        if (pkPoly)
        {
            pkPoly->ProcessClone(kCloning);
        }
    }
    for (i = 0; i < m_kScreenTextures.GetSize(); i++)
    {
        NiScreenTexture* pkTexture = m_kScreenTextures.GetAt(i);
        if (pkTexture)
        {
            pkTexture->ProcessClone(kCloning);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007388A0 XB1.2.1 0x82634048 PC1.2 0x008FB8C0 PC1.1 0x007DF5F0 PC1.0 0x007DF520 XB1.0 ?.
void NiScreenSpaceCamera::LoadBinary(NiStream& kStream)
{
    NiCamera::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073AA00 XB1.2.1 0x82636830 PC1.2 0x008FDA20 PC1.1 0x007E1830 PC1.0 0x007E1760 XB1.0 ?.
void NiScreenSpaceCamera::LinkObject(NiStream& kStream)
{
    NiCamera::LinkObject(kStream);

    // Copy the screen polygons and screen textures from the temporary
    // NiCamera members.
    unsigned int i, uiSize = m_kScreenPolygons.GetSize();
    for (i = 0; i < uiSize; i++)
    {
        m_kScreenPolygons.Add(m_kScreenPolygons.GetAt(i));
    }
    m_kScreenPolygons.RemoveAll();

    uiSize = m_kScreenTextures.GetSize();
    for (i = 0; i < uiSize; i++)
    {
        m_kScreenTextures.Add(m_kScreenTextures.GetAt(i));
    }
    m_kScreenTextures.RemoveAll();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007388B0 XB1.2.1 0x82634050 PC1.2 0x008FB8D0 PC1.1 0x007DF610 PC1.0 0x007DF540 XB1.0 ?.
void NiScreenSpaceCamera::SaveBinary(NiStream& kStream)
{
    NiCamera::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007388C0 XB1.2.1 0x82634058 PC1.2 0x008FB8E0 PC1.1 0x007DF620 PC1.0 0x007DF550 XB1.0 ?.
bool NiScreenSpaceCamera::IsEqual(NiObject* pkObject)
{
    return NiCamera::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073AAE0 XB1.2.1 0x82636178 PC1.2 0x008FDB00 PC1.1 0x007E1910 PC1.0 0x007E1840 XB1.0 ?.
void NiScreenSpaceCamera::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiCamera::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenSpaceCamera::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0071A640 XB1.2.1 0x8261B3D0 PC1.2 F0x008E6010 PC1.1 0x007DF600 PC1.0 0x007DF530 XB1.0 ?.
bool NiScreenSpaceCamera::RegisterStreamables(NiStream& kStream)
{
    return NiCamera::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x00738D10 XB1.2.1 ? PC1.2 0x008FBD90 PC1.1 0x007DFAB0 PC1.0 0x007DF9E0 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738D40 XB1.2.1 ? PC1.2 F0x008D54B0 PC1.1 0x007DFAD0 PC1.0 0x007DFA00 XB1.0 ?.
NiObject* NiScreenGeometry::CreateClone(NiCloningProcess& kCloning)
{
    NiScreenGeometry* pkShape = new NiScreenGeometry;
    assert(pkShape);
    CopyMembers(pkShape, kCloning);
    return pkShape;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiScreenGeometry::CopyMembers(
    NiScreenGeometry* destination, NiCloningProcess& cloning)
{
    NiTriShape::CopyMembers(destination, cloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738830 XB1.2.1 0x82633FD8 PC1.2 0x008FB810 PC1.1 0x007DF540 PC1.0 0x007DF480 XB1.0 ?.
NiObject* NiScreenGeometry::CreateObject()
{
    return new NiScreenGeometry;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073A730 XB1.2.1 0x826354F8 PC1.2 F0x008D5530 PC1.1 0x007E1570 PC1.0 0x007E14A0 XB1.0 ?.
void NiScreenGeometry::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriShape::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenGeometry::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x0056B680 XB1.2.1 ? PC1.2 0x008FB940 PC1.1 0x007B3CF0 PC1.0 0x007B3E70 XB1.0 ?.

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"

// FUNCTION PC1.2.1 0x007388F0 XB1.2.1 ? PC1.2 0x008FB910 PC1.1 0x007DF650 PC1.0 0x007DF580 XB1.0 ?.
template class NiTArray<NiScreenGeometryData::ScreenElement *>;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0056B6A0 XB1.2.1 ? PC1.2 F0x008FB960 PC1.1 0x007DF6A0 PC1.0 0x007DF5D0 XB1.0 ? NiTPoolContainer<NiScreenGeometryData::ScreenElement,NiTNewInterface<NiScreenGeometryData::ScreenElement> >::~NiTPoolContainer<NiScreenGeometryData::ScreenElement,NiTNewInterface<NiScreenGeometryData::ScreenElement> >.

// FUNCTION PC1.2.1 0x007398E0 XB1.2.1 ? PC1.2 0x008FC960 PC1.1 0x007E0880 PC1.0 0x007E07B0 XB1.0 ?.
template class NiTArray<NiPointer<NiScreenTexture> >;

// FUNCTION PC1.2.1 0x00739930 XB1.2.1 ? PC1.2 0x008FC9B0 PC1.1 0x007E0830 PC1.0 0x007E0760 XB1.0 ?.
template class NiTArray<NiPointer<NiScreenPolygon> >;
// FUNCTION PC1.2.1 0x006C4910 XB1.2.1 ? PC1.2 0x0095FA20 PC1.1 0x007039A0 PC1.0 0x00703C00 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiControllerSequence * >;

class NiControllerSequence;
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073A5E0 XB1.2.1 0x8266A5D8 PC1.2 0x008AB2B0 PC1.1 0x006D7890 PC1.0 0x00714C20 XB1.0 ?.
template void NiTSet<NiControllerSequence*>::AddUnique(NiControllerSequence* const& element);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709CD0 XB1.2.1 ? PC1.2 F0x008FB870 PC1.1 F0x007DF5A0 PC1.0 F0x00700560 XB1.0 ?.
void NiScreenGeometry::LoadBinary(NiStream& kStream)
{
    NiTriShape::LoadBinary(kStream);
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709D00 XB1.2.1 ? PC1.2 F0x008FB8B0 PC1.1 F0x007DF5E0 PC1.0 F0x007DF510 XB1.0 ?.
bool NiScreenGeometry::IsEqual(NiObject* pkObject)
{
    return NiTriShape::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00732E00 XB1.2.1 ? PC1.2 F0x00902EC0 PC1.1 F0x007DF500 PC1.0 F0x00765E80 XB1.0 ?.
void NiScreenGeometryData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00732B80 XB1.2.1 ? PC1.2 F0x00902ED0 PC1.1 F0x007DF510 PC1.0 F0x007B3CA0 XB1.0 ?.
bool NiScreenGeometryData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}
