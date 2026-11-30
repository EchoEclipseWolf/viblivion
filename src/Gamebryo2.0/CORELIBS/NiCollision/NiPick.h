// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiPick.h).
#ifndef GAMEBRYO_NIPICK_H
#define GAMEBRYO_NIPICK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.h"

// Typed interface used by Gamebryo collision picking.
// Type location src: OR PDB.
// CLASS NiPick. Name src: Gamebryo 1.2.2.6
class NiPick
{
    friend bool NiCollisionTraversals::FindIntersectionsNode(const NiPoint3&, const NiPoint3&, NiPick&, NiNode*);
    friend bool NiCollisionTraversals::FindIntersectionsTriBasedGeom(const NiPoint3&, const NiPoint3&, NiPick&, NiTriBasedGeom*);
    friend bool NiCollisionTraversals::FindIntersectionsOneStripFastPath(const NiPoint3&, const NiPoint3&, NiPick&, NiTriStrips*);
    friend bool NiCollisionTraversals::FindIntersectionsTriShapeFastPath(const NiPoint3&, const NiPoint3&, NiPick&, NiTriShape*);
    friend bool PickDistance(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject, bool abClear);
    friend class InterfaceManager;
    friend class TES;
    friend class TESTerrainLODQuad;
public:
    // Type location src: OR PDB.
    // CLASS Record. Name src: Gamebryo 1.2.2.6
    class Record
    {
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0095A2D0 XB1.2.1 0x82888818 PC1.2 0x006BB410 PC1.1 0x006A2730 PC1.0 0x006A25A0 XB1.0 ?.
        __declspec(nothrow) Record(NiAVObject* object);
        __declspec(nothrow) ~Record();
        // Name src: inferred.
        // FUNCTION PC1.2.1 0x00959C40 XB1.2.1 ? PC1.2 0x006BAD50 PC1.1 0x006A2080 PC1.0 0x006A1EF0 XB1.0 ?.
        Record* DestroyRecord(UInt32 flags);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetDistance() const { return m_fDistance; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetIntersection(const NiPoint3& intersection)
            { m_intersect = intersection; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetDistance(float distance) { m_fDistance = distance; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetNormal(const NiPoint3& normal) { m_normal = normal; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetVertexIndices(unsigned short usIndex0, unsigned short usIndex1, unsigned short usIndex2)
            { m_usVertexIndex[0] = usIndex0; m_usVertexIndex[1] = usIndex1; m_usVertexIndex[2] = usIndex2; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetTexture(const NiPoint2& texture) { m_texture = texture; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetColor(const NiColorA& color) { m_color = color; }

    protected:
        NiPointer<NiAVObject> m_spObject;    // 00. Name src: Gamebryo 1.2.2.6
        NiPointer<NiNode> m_spProxyParent;   // 04. Name src: Gamebryo 1.2.2.6
        NiPoint3 m_intersect;        // 08. Name src: Gamebryo 1.2.2.6
        float m_fDistance;               // 14. Name src: Gamebryo 1.2.2.6
        UInt16 m_usTriangleIndex;        // 18. Name src: Gamebryo 1.2.2.6
        UInt16 m_usVertexIndex[3];       // 1A. Name src: Gamebryo 1.2.2.6
        NiPoint2 m_texture;             // 20. Name src: Gamebryo 1.2.2.6
        NiPoint3 m_normal;              // 28. Name src: Gamebryo 1.2.2.6
        NiColorA m_color;               // 34. Name src: Gamebryo 1.2.2.6
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiAVObject* GetAVObject() { return m_spObject; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const NiPoint3& GetIntersection() const { return m_intersect; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const NiPoint3& GetNormal() const { return m_normal; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt16 GetTriangleIndex() const { return m_usTriangleIndex; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetTriangleIndex(UInt16 usIndex) { m_usTriangleIndex = usIndex; }
    };

    typedef enum { FIND_ALL, FIND_FIRST } PickType;
    typedef enum { SORT, NO_SORT } SortType;
    typedef enum { BOUND_INTERSECT, TRIANGLE_INTERSECT } IntersectType;
    typedef enum { MODEL_COORDINATES, WORLD_COORDINATES } CoordinateType;

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00959BC0 XB1.2.1 0x82887F48 PC1.2 0x006BACD0 PC1.1 0x006A2000 PC1.0 0x006A1E70 XB1.0 ?.
    NiPick();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00959EC0 XB1.2.1 0x82888270 PC1.2 0x006BAFD0 PC1.1 0x006A22F0 PC1.0 0x006A2160 XB1.0 ?.
    ~NiPick();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095A360 XB1.2.1 ? PC1.2 0x006BB4A0 PC1.1 0x006A27B0 PC1.0 0x006A2620 XB1.0 ?.
    void Add(Record* pNewRecord);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00959D60 XB1.2.1 0x82888090 PC1.2 0x006BAE70 PC1.1 0x006A21A0 PC1.0 0x006A2010 XB1.0 ?.
    bool PickObjects(const NiPoint3& origin, const NiPoint3& dir,
        bool bAppend);

protected:
    PickType m_ePickType;                // 00. Name src: Gamebryo 1.2.2.6
    SortType m_eSortType;                // 04. Name src: Gamebryo 1.2.2.6
    IntersectType m_eIntersectType;      // 08. Name src: Gamebryo 1.2.2.6
    CoordinateType m_eCoordinateType;    // 0C. Name src: Gamebryo 1.2.2.6
    bool m_bFrontOnly;                   // 10. Name src: Gamebryo 1.2.2.6
    bool m_bObserveAppCullFlag;          // 11. Name src: Gamebryo 1.2.2.6
    NiPointer<NiAVObject> m_spRoot;      // 14. Name src: Gamebryo 1.2.2.6
    NiTArray<Record*> m_pickResults;        // 18. Name src: Gamebryo 1.2.2.6
protected:
    Record* m_pLastAddedRecord;               // 28. Name src: Gamebryo 1.2.2.6
protected:
    bool m_bReturnTexture;               // 2C. Name src: Gamebryo 1.2.2.6
    bool m_bReturnNormal;                // 2D. Name src: Gamebryo 1.2.2.6
    bool m_bReturnSmoothNormal;          // 2E. Name src: Gamebryo 1.2.2.6
    bool m_bReturnColor;                 // 2F. Name src: Gamebryo 1.2.2.6
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CoordinateType GetCoordinateType() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IntersectType GetIntersectType() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetObserveAppCullFlag() const;
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00959CA0 XB1.2.1 0x82887FE0 PC1.2 0x006BADB0 PC1.1 0x006A20E0 PC1.0 0x006A1F50 XB1.0 ?.
    void ClearResultsArray();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PickType GetPickType() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReturnColor() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReturnSmoothNormal() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReturnTexture() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SortType GetSortType() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCoordinateType(CoordinateType v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFrontOnly(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIntersectType(IntersectType v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetObserveAppCullFlag(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPickType(PickType v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetReturnColor(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetReturnNormal(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetReturnSmoothNormal(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetReturnTexture(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSortType(SortType v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFrontOnly() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReturnNormal() const;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00441920 XB1.2.1 ? PC1.2 0x00441BC0 PC1.1 0x0043B970 PC1.0 0x0043B990 XB1.0 ?.
    void SetTarget (NiAVObject* pObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveTarget ();
    typedef NiTArray<Record*> Results;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTArray<Record*>& GetResults() { return m_pickResults; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPick::Record* GetLastAddedRecord() { return m_pLastAddedRecord; }

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetSize ();
};

#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.inl"

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00441920 XB1.2.1 ? PC1.2 0x00441BC0 PC1.1 0x0043B970 PC1.0 0x0043B990 XB1.0 ?.
inline void NiPick::SetTarget(NiAVObject* pObject)
{
    m_spRoot = pObject;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiPick::GetSize()
{ 
    return m_pickResults.GetEffectiveSize();
}

#endif
