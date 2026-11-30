// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/mopp/hkMoppUtility.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKMOPPUTILITY_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKMOPPUTILITY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkMoppCode;
class hkMoppFitToleranceRequirements;
class hkShapeCollection;

// Type location src: TDU PDB.
// CLASS hkMoppUtility. Name src: TDU PDB
class hkMoppUtility
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SHAPE, hkMoppUtility)  /* memory class from directory: verify */
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914160 XB1.2.1 0x82831CB0 PC1.2 0x0076C470 PC1.1 0x00805F70 PC1.0 0x00805E50 XB1.0 ?.
    static hkMoppCode* HK_CALL buildCode(const hkShapeCollection*, const hkMoppFitToleranceRequirements&);
};


#endif
