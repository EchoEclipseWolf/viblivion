// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/malleable/hkMalleableConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MALLEABLE_HKMALLEABLECONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_MALLEABLE_HKMALLEABLECONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: OR PDB.
// CLASS hkMalleableConstraintData. Name src: TDU PDB
class hkMalleableConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkMalleableConstraintCinfo;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMalleableConstraintData(hkFinishLoadedObjectFlag);
    // Only the wrapped data is stored (no reference is added); see ahkMalleableConstraintData.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMalleableConstraintData(hkConstraintData* cd) { m_constraintData = cd; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910520 XB1.2.1 ? PC1.2 0x007687B0 PC1.1 0x00802470 PC1.0 0x00802300 XB1.0 ?.
    virtual ~hkMalleableConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setDamping(float v) { m_damping = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getDamping() const { return m_damping; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910580 XB1.2.1 0x828346A0 PC1.2 0x00768810 PC1.1 F0x00802430 PC1.0 F0x008022B0 XB1.0 ?.
    virtual hkBool isValid() const;
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910470 XB1.2.1 0x828345B0 PC1.2 0x007686F0 PC1.1 0x008023A0 PC1.0 0x00802220 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkConstraintData* getWrappedConstraintData() const { return m_constraintData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0088D370 XB1.2.1 ? PC1.2 F0x00714430 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    hkConstraintData* getWrappedConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009104B0 XB1.2.1 0x82834620 PC1.2 0x00768730 PC1.1 0x008023E0 PC1.0 0x00802260 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009104A0 XB1.2.1 ? PC1.2 0x00768720 PC1.1 0x008023D0 PC1.0 0x00802250 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
protected:
    hkConstraintData* m_constraintData;  // +0xC. Name src: OR PDB
public:
    float m_tau;  // +0x10. Name src: OR PDB
    float m_damping;  // +0x14. Name src: OR PDB
	void SetWrappedConstraintData(hkConstraintData*);
};


// FUNCTION PC1.2.1 0x008BF160 XB1.2.1 ? PC1.2 0x00717430 PC1.1 0x00790380 PC1.0 0x00790610 XB1.0 ?.

#endif
