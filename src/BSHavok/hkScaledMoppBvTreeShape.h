// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkScaledMoppBvTreeShape.h).
// hkMoppBvTreeShape (0x14) plus fScale at +0x14, size 0x18. Every query temporarily scales the shared hkMoppCode's
// info vector under a global critical section. Name src: EXE.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKSCALEDMOPPBVTREESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKSCALEDMOPPBVTREESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>

// Type location src: OR PDB.
// CLASS hkScaledMoppBvTreeShape. Name src: EXE
class hkScaledMoppBvTreeShape : public hkMoppBvTreeShape
{
public:
    /* Bethesda constructor (src/BSHavok/hkScaledMoppBvTreeShape.cpp). */
    // FUNCTION PC1.2.1 0x008C3810 XB1.2.1 ? PC1.2 0x0071BAF0 PC1.1 0x007949F0 PC1.0 0x00794C20 XB1.0 ?.
    hkScaledMoppBvTreeShape(const hkShapeCollection* collection, const hkMoppCode* code, float scale);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00913DB0 XB1.2.1 0x82831980 PC1.2 0x0076C0C0 PC1.1 0x00805CB0 PC1.0 0x00805B90 XB1.0 ?.
    virtual void querySphere(const hkSphere& arSphere, hkArray<unsigned int>& arHits) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00913E40 XB1.2.1 0x828319F8 PC1.2 0x0076C150 PC1.1 0x00805D20 PC1.0 0x00805C00 XB1.0 ?.
    virtual void queryObb(const hkTransform& arBvToWorld, const hkVector4& arExtent, float afTolerance, hkArray<unsigned int>& arHits) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00913EE0 XB1.2.1 0x82831A88 PC1.2 0x0076C1F0 PC1.1 0x00805DA0 PC1.0 0x00805C80 XB1.0 ?.
    virtual void queryAabb(const hkAabb& arAabb, hkArray<unsigned int>& arHits) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00913F70 XB1.2.1 0x82831B00 PC1.2 0x0076C280 PC1.1 0x00805E10 PC1.0 0x00805CF0 XB1.0 ?.
    virtual void getAabb(const hkTransform& arLocalToWorld, float afTolerance, hkAabb& arOut) const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00914010 XB1.2.1 0x82831B88 PC1.2 0x0076C320 PC1.1 0x00805E80 PC1.0 0x00805D60 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput& arInput, hkShapeRayCastOutput& arResults) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x009140C0 XB1.2.1 0x82831C30 PC1.2 0x0076C3D0 PC1.1 0x00805F00 PC1.0 0x00805DE0 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput& arInput, const hkCdBody& arCdBody, hkRayHitCollector& arCollector) const;

    // Takes (true) or releases (false) the shared MOPP code lock. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void LockMopp(bool abLock);

protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00913D30 XB1.2.1 0x828318F8 PC1.2 0x0076C040 PC1.1 0x00805C20 PC1.0 0x00805B00 XB1.0 ?.
    void ChangeScaleOfMoppBeforeQuery(hkVector4& arOldOffset, float& arOldScale) const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void RestoreScaleOfMoppBackAfterQuery(const hkVector4& savedInfo, float savedScale) const;

    float fScale;  // +0x14. Name src: OR PDB
};


#endif
