// File src: inferred.
// One linear and two angular rows (three hkVector4, 0x30 bytes). Name src: Godfather map.
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_JACOBIAN_HK1LIN2ANGJACOBIAN_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_JACOBIAN_HK1LIN2ANGJACOBIAN_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
class hkJacobianElement;

// Type location src: inferred.
class hk1Lin2AngJacobian
{
public:
    // Name src: TDU map.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal getNonDiagOptimized(const hkRigidAccumulator& mA, const hkRigidAccumulator& mB, const hk1Lin2AngJacobian& other) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008F0EE0 XB1.2.1 ? PC1.2 0x00749110 PC1.1 0x007D7930 PC1.0 0x007D78E0 XB1.0 ?.
    hkJacobianElement* next(int numElements);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getRHS() { return m_linear0(3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkReal& getRHS() const { return m_linear0(3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getUserValue() { return m_angular[1](3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkReal& getUserValue() const { return m_angular[1](3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getInvJacDiag() { return m_angular[0](3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkReal& getInvJacDiag() const { return m_angular[0](3); }
    hkVector4 m_linear0;  // +0x0
    hkVector4 m_angular[2];  // +0x10. Name src: TH1 PDB
};


class hkJacobianElement;

// Type location src: inferred.
class hk2AngJacobian
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008F0ED0 XB1.2.1 ? PC1.2 0x00749100 PC1.1 0x007D7920 PC1.0 0x007D78D0 XB1.0 ?.
    hkJacobianElement* next(int numElements);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getAngularRhs() { return m_angular[1](3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkReal& getAngularRhs() const { return m_angular[1](3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getInvJacDiag() { return m_angular[0](3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkReal& getInvJacDiag() const { return m_angular[0](3); }
    hkVector4 m_angular[2];  // +0x0
};

// Name src: TDU PDB.
// Type location src: inferred.
class hkJacTriple2Bil1ang
{
public:
    hk1Lin2AngJacobian m_bil[2];  // Name src: inferred
    hk2AngJacobian m_ang;  // Name src: inferred
};

// The untyped jacobian stream element; only its typed views are known.
// Type location src: TDU PDB.
class hkJacobianElement
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hk1Lin2AngJacobian* as1Lin2Ang() { return reinterpret_cast<hk1Lin2AngJacobian*>(this); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hk2AngJacobian* as2Ang() { return reinterpret_cast<hk2AngJacobian*>(this); }
};

// Name src: TDU map.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hk1Lin2AngJacobian::getNonDiagOptimized(const hkRigidAccumulator& mA, const hkRigidAccumulator& mB, const hk1Lin2AngJacobian& other) const
{
	hkVector4 lin; lin.setMul4(m_linear0, other.m_linear0);
	hkVector4 bB; bB.setBroadcast(mB.m_invMasses, 3);
	hkVector4 linB; linB.setMul4(bB, lin);
	hkVector4 bA; bA.setBroadcast(mA.m_invMasses, 3);
	hkVector4 linA; linA.setMul4(bA, lin);
	linA.add4(linB);
	hkVector4 bb; bb.setMul4(m_angular[1], other.m_angular[1]); bb.mul4(mB.m_invMasses);
	hkVector4 aa; aa.setMul4(m_angular[0], other.m_angular[0]); aa.mul4(mA.m_invMasses);
	aa.add4(bb);
	aa.add4(linA);
	return aa.horizontalAdd3();
}

#endif
