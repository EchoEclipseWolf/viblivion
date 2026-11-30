// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/accumulator/hkVelocityAccumulator.h).
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_ACCUMULATOR_HKVELOCITYACCUMULATOR_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_ACCUMULATOR_HKVELOCITYACCUMULATOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
// CLASS hkVelocityAccumulator. Name src: TDU PDB
class hkVelocityAccumulator
{
public:
    // Type location src: inferred.
    enum hkAccumulatorType 
    {
        HK_RIGID_BODY = 0, HK_KEYFRAMED_RIGID_BODY = 1, HK_END = 2
    };
    hkEnum<hkVelocityAccumulator::hkAccumulatorType,unsigned char> m_type;  // +0x0. Name src: OR PDB
};


#endif
