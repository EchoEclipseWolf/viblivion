// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/pointtopath/hkPointToPathConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_POINTTOPATH_HKPOINTTOPATHCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_POINTTOPATH_HKPOINTTOPATHCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkconstraintsolver/solve/hkSolverResults.h>
#include <hkdynamics/constraint/bilateral/pointtopath/hkParametricCurve.h>
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkParametricCurve;

// Type location src: TDU PDB.
// CLASS hkPointToPathConstraintData. Name src: TDU PDB
class hkPointToPathConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    enum OrientationConstraintType 
    {
        CONSTRAIN_ORIENTATION_INVALID = 0, CONSTRAIN_ORIENTATION_NONE = 1, CONSTRAIN_ORIENTATION_ALLOW_SPIN = 2, CONSTRAIN_ORIENTATION_TO_PATH = 3, CONSTRAIN_ORIENTATION_MAX_ID = 4
    };
    enum 
    {
        SOLVER_RESULT_FRICTION = 0, SOLVER_RESULT_1 = 1, SOLVER_RESULT_2 = 2, SOLVER_RESULT_3 = 3, SOLVER_RESULT_4 = 4, SOLVER_RESULT_5 = 5, SOLVER_RESULT_6 = 6, SOLVER_RESULT_MAX = 7
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        Runtime();
        hkSolverResults m_solverResults[7];  // +0x0. Name src: OR PDB
        float m_parametricPosition;  // +0x38. Name src: OR PDB
    };
    hkPointToPathConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009285E0 XB1.2.1 ? PC1.2 0x00780950 PC1.1 0x00815150 PC1.0 0x00815110 XB1.0 ?.
    hkPointToPathConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkPointToPathConstraintData()
    {
        if (m_path) m_path->removeReference();
    }
    void setInWorldSpace(const hkTransform&, const hkTransform&, const hkVector4&, hkParametricCurve*, const hkTransform&);
    void setInBodySpace(const hkVector4&, const hkVector4&, hkParametricCurve*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setOrientationType(hkPointToPathConstraintData::OrientationConstraintType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMaxFrictionForce(float v) { m_maxFrictionForce = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getMaxFrictionForce() { return m_maxFrictionForce; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928590 XB1.2.1 ? PC1.2 0x00780900 PC1.1 0x00815100 PC1.0 0x008150C0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setPath(hkParametricCurve* v) { m_path = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkParametricCurve* getPath() { return m_path; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092B530 XB1.2.1 ? PC1.2 F0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B2350 XB1.2.1 ? PC1.2 F0x00780860 PC1.1 F0x00759B40 PC1.0 0x00815030 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928570 XB1.2.1 ? PC1.2 0x007808E0 PC1.1 0x008150E0 PC1.0 0x008150A0 XB1.0 ?.
    void calcPivot(const hkTransform&, hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00928640 XB1.2.1 0x82859338 PC1.2 0x007809B0 PC1.1 0x008151B0 PC1.0 0x00815170 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009284F0 XB1.2.1 ? PC1.2 0x00780830 PC1.1 0x00815060 PC1.0 0x00815000 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
protected:
    hkParametricCurve* m_path;  // +0xC. Name src: OR PDB
public:
    float m_maxFrictionForce;  // +0x10. Name src: OR PDB
    hkEnum<hkPointToPathConstraintData::OrientationConstraintType,signed char> m_angularConstrainedDOF;  // +0x14. Name src: OR PDB
    hkTransform m_transform_OS_KS[2];  // +0x20. Name src: OR PDB
};


#include <hkdynamics/constraint/bilateral/pointtopath/hkPointToPathConstraintData.inl>

#endif
