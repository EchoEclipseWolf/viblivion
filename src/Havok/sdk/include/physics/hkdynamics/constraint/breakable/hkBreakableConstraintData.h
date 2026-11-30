// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkDynamics/constraint/breakable/hkBreakableConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BREAKABLE_HKBREAKABLECONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BREAKABLE_HKBREAKABLECONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
class hkBreakableListener;
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkWorld;

// Type location src: OR PDB.
// CLASS hkBreakableConstraintData. Name src: TDU PDB
class hkBreakableConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkBreakableConstraintCinfo;
	friend class hkConstraintViewer;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBreakableConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBreakableConstraintData(hkConstraintData* cd, hkWorld* world)
    {
        m_world = world;
        m_constraintData = cd;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009105C0 XB1.2.1 ? PC1.2 0x00768850 PC1.1 0x00802500 PC1.0 0x00802390 XB1.0 ?.
    virtual ~hkBreakableConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setIsBroken(hkBool v) { m_isBroken = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRemoveWhenBroken(hkBool v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool getRemoveWhenBroken();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool getIsBroken();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00910580 XB1.2.1 ? PC1.2 F0x00768810 PC1.1 0x00802430 PC1.0 0x008022B0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E87A0 XB1.2.1 ? PC1.2 0x00740980 PC1.1 0x008024D0 PC1.0 0x00802360 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00910560 XB1.2.1 0x82834780 PC1.2 0x007687F0 PC1.1 0x008024B0 PC1.0 0x00802340 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    const hkConstraintData* getWrappedConstraintData() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintData* getWrappedConstraintData();
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00910550 XB1.2.1 ? PC1.2 F0x007687E0 PC1.1 F0x008024A0 PC1.0 F0x00802330 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
protected:
    hkConstraintData* m_constraintData;  // +0xC. Name src: OR PDB
    hkWorld* m_world;  // +0x10. Name src: OR PDB
public:
    float m_solverResultLimit;  // +0x14. Name src: OR PDB
    hkBool m_isBroken;  // +0x18. Name src: OR PDB
    hkBool m_removeWhenBroken;  // +0x19. Name src: OR PDB
    hkBool m_breakNonRemovedInstances;  // +0x1A. Name src: OR PDB
    hkBreakableListener* m_listener;  // +0x1C. Name src: OR PDB
	void SetWrappedConstraintData(hkConstraintData*);
};


// FUNCTION PC1.2.1 0x008BF830 XB1.2.1 0x827D1550 PC1.2 0x00717B80 PC1.1 0x00790BC0 PC1.0 0x00790E50 XB1.0 ?.

#include <hkdynamics/constraint/breakable/hkBreakableConstraintData.inl>

#endif
