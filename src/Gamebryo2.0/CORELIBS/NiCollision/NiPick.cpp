// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiPick.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00959CA0 XB1.2.1 0x82887FE0 PC1.2 0x006BADB0 PC1.1 0x006A20E0 PC1.0 0x006A1F50 XB1.0 ?.
void NiPick::ClearResultsArray()
{
    if (m_pickResults.GetSize())
    {
        for (unsigned int i = 0; i < m_pickResults.GetSize(); i++)
            delete m_pickResults.RemoveAt(i);
    }
}

#if !DECOMP_LTCG
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPick::Record::~Record() throw()
{
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x00959C40 XB1.2.1 ? PC1.2 0x006BAD50 PC1.1 0x006A2080 PC1.0 0x006A1EF0 XB1.0 ?.
NiPick::Record* NiPick::Record::DestroyRecord(UInt32 flags)
{
    this->~Record();
    if (flags & 1)
        operator delete(this);
    return this;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00959BC0 XB1.2.1 0x82887F48 PC1.2 0x006BACD0 PC1.1 0x006A2000 PC1.0 0x006A1E70 XB1.0 ?.
NiPick::NiPick() throw()
{
    m_ePickType = FIND_ALL;
    m_eSortType = SORT;
    m_eIntersectType = TRIANGLE_INTERSECT;
    m_eCoordinateType = WORLD_COORDINATES;
    m_bFrontOnly = true;
    m_bObserveAppCullFlag = false;
    m_spRoot = 0;
    m_bReturnTexture = false;
    m_bReturnNormal = false;
    m_bReturnSmoothNormal = false;
    m_bReturnColor = false;
    m_pLastAddedRecord = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00959EC0 XB1.2.1 0x82888270 PC1.2 0x006BAFD0 PC1.1 0x006A22F0 PC1.0 0x006A2160 XB1.0 ?.
NiPick::~NiPick() throw()
{
    ClearResultsArray();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00959D60 XB1.2.1 0x82888090 PC1.2 0x006BAE70 PC1.1 0x006A21A0 PC1.0 0x006A2010 XB1.0 ?.
bool NiPick::PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend)
{
    ((void)0);

    // If not appending, clear earlier pick results.
    if (!bAppend)
        ClearResultsArray();

#if NIMETRICS
    unsigned int uiMetricsPreviousPickSize = m_pickResults.GetEffectiveSize();
    m_uiNodeComparisons = 0;
    m_uiTriComparisons = 0;
#endif
    // Find intersections.
    if (!NiCollisionTraversals::FindIntersections(kOrigin, kDir, *this,
        m_spRoot))
    {
        return false;
    }
    if (!m_pickResults.GetEffectiveSize())
        return false;

    // When using BOUND_INTERSECT, sort mode is ignored.
    if (m_eSortType == NO_SORT || m_eIntersectType == BOUND_INTERSECT)
        return true;

    if (m_pickResults.GetEffectiveSize() > 1)
    {
        unsigned int uiSize = m_pickResults.GetSize();
        unsigned int i;
        Record* pRecord0;
        Record* pRecord1;
        Record* pSave;

        if (m_ePickType == FIND_ALL)
        {
            // Sort array by intersection distance from viewer, closest to
            // farthest.  Uses bubble sort since number of intersections is
            // typically small.
            for (i = 0; i < uiSize; i++)
            {
                pRecord0 = m_pickResults.GetAt(i);
                if (!pRecord0)
                    continue;

                for (unsigned int j = i+1; j < uiSize; j++)
                {
                    pRecord1 = m_pickResults.GetAt(j);
                    if (!pRecord1)
                        continue;

                    if (pRecord1->GetDistance() < pRecord0->GetDistance())
                    {
                        pSave = pRecord0;
                        pRecord0 = pRecord1;
                        pRecord1 = pSave;
                        m_pickResults.SetAt(i,pRecord0);
                        m_pickResults.SetAt(j,pRecord1);
                    }
                }
            }
        }
        else 
        {
            // Sort array by intersection distance from viewer.  Eliminate all
            // but the closest intersected object.
            pRecord0 = m_pickResults.GetAt(0);
            assert(pRecord0);

            for (i = 1; i < uiSize; i++)
            {
                pRecord1 = m_pickResults.RemoveAt(i);
                if (pRecord1)
                {
                    if (pRecord1->GetDistance() < pRecord0->GetDistance())
                    {
                        pSave = pRecord0;
                        pRecord0 = pRecord1;
                        delete pSave;
                    }
                    else
                    {
                        delete pRecord1;
                    }
                }
            }
            m_pickResults.SetAt(0,pRecord0);
        }
    }

    return true;
}

// FUNCTION PC1.2.1 0x00959B90 XB1.2.1 ? PC1.2 0x006BACA0 PC1.1 F0x006A1FD0 PC1.0 0x006A1E40 XB1.0 ?.
template class NiTArray<NiPick::Record * >;
