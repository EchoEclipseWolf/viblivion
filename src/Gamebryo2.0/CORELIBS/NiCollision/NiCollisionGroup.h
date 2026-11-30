// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionGroup.h).
#ifndef GAMEBRYO_NICOLLISIONGROUP_H
#define GAMEBRYO_NICOLLISIONGROUP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiAVObject;

// Type location src: FNV PDB.
// CLASS NiCollisionGroup. Name src: Gamebryo 1.2.2.6
class NiCollisionGroup
{
public:
    enum { CONTINUE_COLLISIONS, TERMINATE_COLLISIONS, BREAKOUT_COLLISIONS };

    // Type location src: FNV PDB.
    // CLASS Intersect. Name src: Gamebryo 1.2.2.6
    class Intersect
    {
    public:
        NiAVObject* pkRoot0;        // 00. Name src: Gamebryo 1.2.2.6
        NiAVObject* pkRoot1;        // 04. Name src: Gamebryo 1.2.2.6
        NiAVObject* pkObj0;         // 08. Name src: Gamebryo 1.2.2.6
        NiAVObject* pkObj1;         // 0C. Name src: Gamebryo 1.2.2.6
        float fTime;                // 10. Name src: Gamebryo 1.2.2.6
        NiPoint3 kPoint;            // 14. Name src: Gamebryo 1.2.2.6
        NiPoint3 kNormal0;          // 20. Name src: Gamebryo 1.2.2.6
        NiPoint3 kNormal1;          // 2C. Name src: Gamebryo 1.2.2.6
        const NiPoint3** appkTri1;  // 38. Name src: Gamebryo 1.2.2.6
        const NiPoint3** appkTri2;  // 3C. Name src: Gamebryo 1.2.2.6

        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Intersect() { appkTri1 = 0; appkTri2 = 0; }
    };

    typedef int (*Callback)(Intersect&);

    // Type location src: FNV PDB.
    // CLASS Record. Name src: Gamebryo 1.2.2.6
    class Record
    {
    public:
        bool m_bLocked;  // Name src: Gamebryo 1.2.2.6

        // Type location src: Gamebryo 1.2.2.6.
        enum IntersectCacheMode { NO_INTERSECT = 0, INTERSECT, NEED_TEST };
        IntersectCacheMode m_eIntersectCache;  // Name src: Gamebryo 1.2.2.6

        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth,
            int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiAVObject* GetRoot() { return m_pkRoot; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetAVObject(NiAVObject* pkObject) { m_pkObject = pkObject; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiAVObject* GetAVObject() { return m_pkObject; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int GetMaxDepth() { return m_iMaxDepth; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int GetBinSize() { return m_iBinSize; }

    protected:
        NiAVObject* m_pkRoot;  // Name src: Gamebryo 1.2.2.6
        NiAVObject* m_pkObject;  // Name src: Gamebryo 1.2.2.6
        int m_iMaxDepth;  // Name src: Gamebryo 1.2.2.6
        int m_iBinSize;  // Name src: Gamebryo 1.2.2.6
    };
};

#endif
