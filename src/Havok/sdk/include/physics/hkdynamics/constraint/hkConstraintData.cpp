// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/hkconstraintdata.h).

#include <hkbase/string/hkString.h>
#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
#include <hkdynamics/constraint/hkConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0EA0 XB1.2.1 ? PC1.2 0x007490D0 PC1.1 0x007D78F0 PC1.0 0x007D78B0 XB1.0 ?.
void hkConstraintData::addInstance(hkConstraintInstance* constraint, void* runtime, int sizeOfRuntime) const
{
    if (runtime)
    {
        hkString::memSet(runtime, 0, sizeOfRuntime);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F0EC0 XB1.2.1 ? PC1.2 0x007490F0 PC1.1 0x007D7910 PC1.0 0x00846440 XB1.0 ?.
hkSolverResults* hkConstraintData::getSolverResults(void* runtime)
{
    return static_cast<hkSolverResults*>(runtime);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008F0ED0 XB1.2.1 ? PC1.2 0x00749100 PC1.1 0x007D7920 PC1.0 0x007D78D0 XB1.0 ?.
hkJacobianElement* hk2AngJacobian::next(int numElements)
{
    return reinterpret_cast<hkJacobianElement*>(this + numElements);
}
