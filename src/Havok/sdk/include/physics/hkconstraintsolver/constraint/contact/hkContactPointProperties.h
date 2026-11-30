// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/constraint/contact/hkContactPointProperties.h).
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_CONSTRAINT_CONTACT_HKCONTACTPOINTPROPERTIES_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_CONSTRAINT_CONTACT_HKCONTACTPOINTPROPERTIES_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkContactPointMaterial.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>

// Type location src: TDU PDB.
// CLASS hkContactPointProperties. Name src: TDU PDB
class hkContactPointProperties : public hkSolverResults, public hkContactPointMaterial
{
public:
    float m_internalDataA;  // +0x10. Name src: OR PDB
};


#endif
