// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/hkConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkConstraintInfo;
class hkConstraintInstance;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkSolverResults;

// Name and values src: OR PDB.
// Type location src: inferred.
enum hkConstraintType
{
	HK_CONSTRAINT_TYPE_BALLANDSOCKET = 0,
	HK_CONSTRAINT_TYPE_HINGE = 1,
	HK_CONSTRAINT_TYPE_LIMITEDHINGE = 2,
	HK_CONSTRAINT_TYPE_POINTTOPATH = 3,
	HK_CONSTRAINT_TYPE_POWEREDHINGE = 4,
	HK_CONSTRAINT_TYPE_POWEREDRAGDOLL = 5,
	HK_CONSTRAINT_TYPE_PRISMATIC = 6,
	HK_CONSTRAINT_TYPE_RAGDOLL = 7,
	HK_CONSTRAINT_TYPE_STIFFSPRING = 8,
	HK_CONSTRAINT_TYPE_WHEEL = 9,
	HK_CONSTRAINT_TYPE_GENERIC = 10,
	HK_CONSTRAINT_TYPE_CONTACT = 11,
	HK_CONSTRAINT_TYPE_BREAKABLE = 12,
	HK_CONSTRAINT_TYPE_MALLEABLE = 13,
	HK_CONSTRAINT_TYPE_POINTTOPLANE = 14
};

// Type location src: OR PDB.
// CLASS hkConstraintData. Name src: TDU PDB
class hkConstraintData : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    struct RuntimeInfo
    {
    public:
        int m_sizeOfExternalRuntime;  // +0x0. Name src: OR PDB
        int m_numSolverResults;  // +0x4. Name src: OR PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkConstraintData() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUserDataUint getUserData() const { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(hkUserDataUint v) { m_userData = v; }
    virtual hkBool isValid() const = 0;
    virtual int getType() const = 0;
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0EC0 XB1.2.1 ? PC1.2 0x007490F0 PC1.1 0x007D7910 PC1.0 0x00846440 XB1.0 ?.
    virtual hkSolverResults* getSolverResults(void*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0EA0 XB1.2.1 ? PC1.2 0x007490D0 PC1.1 0x007D78F0 PC1.0 0x007D78B0 XB1.0 ?.
    virtual void addInstance(hkConstraintInstance*, void*, int) const;
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&) = 0;
    virtual void getConstraintInfo(hkConstraintInfo&) const = 0;
    hkUserDataUint m_userData;  // +0x8. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConstraintData::hkConstraintData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
}

#include <hkdynamics/constraint/hkConstraintData.inl>

#endif
