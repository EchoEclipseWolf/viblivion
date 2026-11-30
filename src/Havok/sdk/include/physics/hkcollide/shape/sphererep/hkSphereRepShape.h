// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/sphererep/hkSphereRepShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SPHEREREP_HKSPHEREREPSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SPHEREREP_HKSPHEREREPSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkSphere;

// Type location src: OR PDB.
// CLASS hkSphereRepShape. Name src: TDU PDB
class hkSphereRepShape : public hkShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    struct hkCollisionSpheresInfo
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE hkCollisionSpheresInfo() {}
        int m_numSpheres;  // +0x0. Name src: OR PDB
        hkBool m_useBuffer;  // +0x4. Name src: OR PDB
    };
    virtual void getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo&) const = 0;
    virtual const hkSphere* getCollisionSpheres(hkSphere*) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSphereRepShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSphereRepShape() {}
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSphereRepShape::hkSphereRepShape(hkFinishLoadedObjectFlag flag) : hkShape(flag)
{
}

#endif
