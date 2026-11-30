// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/poweredhinge/hkPoweredHingeConstraintData.h).
#ifndef HK_SDK_HKDYNAMICS_CONSTRAINT_BILATERAL_POWEREDHINGE_HKPOWEREDHINGECONSTRAINTDATA_H
#define HK_SDK_HKDYNAMICS_CONSTRAINT_BILATERAL_POWEREDHINGE_HKPOWEREDHINGECONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/motor/hkConstraintMotor.h>
#include <hkmath/hkMath.h>
struct hkConstraintInfo;
class hkConstraintInstance;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;

// Type location src: OR PDB.
class hkPoweredHingeConstraintData : public hkLimitedHingeConstraintData
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkPoweredHingeConstraintCinfo;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)  // Memory class: from ??_G dealloc.
    enum { SOLVER_RESULT_ANG_0 = 0, SOLVER_RESULT_ANG_1 = 1, SOLVER_RESULT_ANG_2 = 2, SOLVER_RESULT_LIN_0 = 3, SOLVER_RESULT_LIN_1 = 4, SOLVER_RESULT_MOTOR = 5, SOLVER_RESULT_FRICTION = 5, SOLVER_RESULT_LIMIT = 6, SOLVER_RESULT_MAX = 7 };
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Type location src: inferred.
    struct Runtime
    {
    public:
        float getCurrentPos() const;
        Runtime();
        hkSolverResults m_solverResults[7];  // +0x0. Name src: OR PDB
        float m_lastAngle;  // +0x38. Name src: OR PDB
        float m_rotations;  // +0x3C. Name src: OR PDB
        float m_motorRuntimeData;  // +0x40. Name src: OR PDB
    };
    hkPoweredHingeConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924930 XB1.2.1 0x8284BD98 PC1.2 0x0077CC20 PC1.1 0x008126A0 PC1.0 0x008125F0 XB1.0 ?.
    hkPoweredHingeConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool getMotorActive() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924960 XB1.2.1 0x8284BE78 PC1.2 0x0077CC50 PC1.1 0x008126D0 PC1.0 0x00812620 XB1.0 ?.
    void setMotor(hkConstraintMotor*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkPoweredHingeConstraintData()
    {
        if (m_motor) m_motor->removeReference();
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008EAAC0 XB1.2.1 ? PC1.2 0x0077CCC0 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009249B0 XB1.2.1 ? PC1.2 0x0077CCA0 PC1.1 0x00812720 PC1.0 0x00812670 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool,hkConstraintData::RuntimeInfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924A60 XB1.2.1 0x8284BFB8 PC1.2 0x0077CD60 PC1.1 0x008127D0 PC1.0 0x00812720 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&,hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00924A30 XB1.2.1 ? PC1.2 0x0077CD30 PC1.1 0x008127A0 PC1.0 0x008126F0 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    hkBool m_motorActive;  // x64 +0xA0. Name src: OR PDB
    hkBool m_ignoreLimits;  // x64 +0xA1. Name src: OR PDB
    float m_targetAngle;  // x64 +0xA4. Name src: OR PDB
protected:
    hkConstraintMotor* m_motor;  // x64 +0xA8. Name src: OR PDB
};


#include <hkdynamics/constraint/bilateral/poweredhinge/hkPoweredHingeConstraintData.inl>

#endif
