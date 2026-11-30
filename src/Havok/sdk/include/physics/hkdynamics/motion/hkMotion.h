// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/motion/hkMotion.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_MOTION_HKMOTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_MOTION_HKMOTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkStepInfo;
class hkVelocityAccumulator;

// Type location src: TDU PDB.
// CLASS hkMotion. Name src: TDU PDB
class hkMotion : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    enum MotionType 
    {
        MOTION_INVALID = 0, MOTION_DYNAMIC = 1, MOTION_SPHERE_INERTIA = 2, MOTION_STABILIZED_SPHERE_INERTIA = 3, MOTION_BOX_INERTIA = 4, MOTION_STABILIZED_BOX_INERTIA = 5, MOTION_KEYFRAMED = 6, MOTION_FIXED = 7, MOTION_MAX_ID = 8
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MOTION)
    virtual hkMotion::MotionType getType() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMotion(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMotion();
    virtual void step(const hkStepInfo&) = 0;
    virtual void applyForcesAndStep(const hkStepInfo&, const hkVector4&) = 0;
	friend class hkConstraintSolverSetup;
protected:
    virtual hkVelocityAccumulator* applyForcesAndBuildAccumulator(const hkStepInfo&, hkVelocityAccumulator*) = 0;
public:
    virtual const hkVelocityAccumulator* applyAccumulator(const hkStepInfo&, float, const hkVelocityAccumulator*) = 0;
    virtual int getAccumulatorSize() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkMotion();
    int m_solverData;  // +0x8. Name src: OR PDB
};


#include <hkdynamics/motion/hkMotion.inl>

#endif
