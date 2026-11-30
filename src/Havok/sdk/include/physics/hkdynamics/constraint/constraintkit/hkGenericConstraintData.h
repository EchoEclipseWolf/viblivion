// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/constraintkit/hkGenericConstraintData.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKGENERICCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONSTRAINTKIT_HKGENERICCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintScheme.h>
struct hkConstraintInfo;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
class hkFinishLoadedObjectFlag;
class hkGenericConstraintDataParameters;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkGenericConstraintData. Name src: TDU PDB
class hkGenericConstraintData : public hkConstraintData
{
public:
	HK_DECLARE_REFLECTION();
    // Name src: OR PDB.
    typedef int hkParameterIndex;
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkGenericConstraintData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913180 XB1.2.1 0x82837528 PC1.2 0x0076B460 PC1.1 0x00805070 PC1.0 0x00804F40 XB1.0 ?.
    hkGenericConstraintData();
    // FUNCTION PC1.2.1 0x009131D0 XB1.2.1 0x82837598 PC1.2 0x0076B4B0 PC1.1 0x008050C0 PC1.0 0x00804F90 XB1.0 ?.
    virtual ~hkGenericConstraintData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00912020 XB1.2.1 ? PC1.2 F0x0076A2F0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkGenericConstraintDataScheme* getScheme();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912030 XB1.2.1 0x82836430 PC1.2 0x0076A310 PC1.1 0x00803F20 PC1.0 0x00803DF0 XB1.0 ?.
    void constrainAllLinearW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009120D0 XB1.2.1 0x828364F0 PC1.2 0x0076A3B0 PC1.1 0x00803FC0 PC1.0 0x00803E90 XB1.0 ?.
    void constrainLinearW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009121D0 XB1.2.1 0x82836578 PC1.2 0x0076A4B0 PC1.1 0x008040C0 PC1.0 0x00803F90 XB1.0 ?.
    void constrainToAngularW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912280 XB1.2.1 0x82836660 PC1.2 0x0076A560 PC1.1 0x00804170 PC1.0 0x00804040 XB1.0 ?.
    void constrainAllAngularW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912340 XB1.2.1 0x82836750 PC1.2 0x0076A620 PC1.1 0x00804230 PC1.0 0x00804100 XB1.0 ?.
    void setLinearLimitW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    void setAngularLimitW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    void setConeLimitW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009124B0 XB1.2.1 0x82836958 PC1.2 0x0076A790 PC1.1 0x008043A0 PC1.0 0x00804270 XB1.0 ?.
    void setTwistLimitW(int*&, hkVector4*&, const hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    void setAngularMotorW(int*&, hkVector4*&, hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912550 XB1.2.1 0x82836C00 PC1.2 0x0076A830 PC1.1 0x00804440 PC1.0 0x00804310 XB1.0 ?.
    void setLinearMotorW(int*&, hkVector4*&, hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912690 XB1.2.1 0x82836D40 PC1.2 0x0076A970 PC1.1 0x00804580 PC1.0 0x00804450 XB1.0 ?.
    void setAngularFrictionW(int*&, hkVector4*&, hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912710 XB1.2.1 0x82836DE0 PC1.2 0x0076A9F0 PC1.1 0x00804600 PC1.0 0x008044D0 XB1.0 ?.
    void setLinearFrictionW(int*&, hkVector4*&, hkGenericConstraintDataScheme&, hkGenericConstraintDataParameters&, const hkConstraintQueryIn&, hkConstraintQueryOut&) const;
    void hatchScheme(hkGenericConstraintDataScheme*, const hkConstraintQueryIn&, hkConstraintQueryOut&);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00913220 XB1.2.1 0x82837638 PC1.2 0x0076B500 PC1.1 0x00805110 PC1.0 0x00804FE0 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00911FD0 XB1.2.1 ? PC1.2 0x0076A2A0 PC1.1 0x00803EC0 PC1.0 0x00803D80 XB1.0 ?.
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00912000 XB1.2.1 ? PC1.2 0x0076A2D0 PC1.1 0x00803EF0 PC1.0 0x00803DB0 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo&) const;
protected:
    hkGenericConstraintDataScheme m_scheme;  // +0xC. Name src: OR PDB
};


#endif
