// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleContactConstraintData.obj).
// The destructor is compiler-generated. Name src: OR PDB.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONTACT_HKSIMPLECONTACTCONSTRAINTDATA_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONTACT_HKSIMPLECONTACTCONSTRAINTDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkconstraintsolver/constraint/contact/hkContactPointProperties.h>
#include <hkdynamics/constraint/contact/hkDynamicsCpIdMgr.h>
#include <hkdynamics/constraint/hkConstraintData.h>
class hkConstraintInstance;
class hkConstraintQueryIn;
class hkConstraintQueryOut;
struct hkConstraintInfo;

// Type location src: inferred.
struct hkSimpleContactConstraintDataInfo
{
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkSimpleContactConstraintDataInfo()
    {
        m_flags = 0;
        m_index = 3;
        for (int i = 0; i < 7; ++i)
        {
            m_data[i] = 0;
        }
    }

    hkUint16 m_flags;  // Name src: inferred
    hkUint16 m_index;  // Name src: inferred
    hkUint32 m_data[7];  // Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBCE0 XB1.2.1 0x827F34E8 PC1.2 0x00733F20 PC1.1 0x007C4FD0 PC1.0 0x007C4F40 XB1.0 ?.
// Type location src: TDU PDB.
// CLASS hkSimpleContactConstraintData. Name src: OR PDB
class hkSimpleContactConstraintData : public hkConstraintData
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00925DA0 XB1.2.1 0x8284D4A0 PC1.2 0x0077E0A0 PC1.1 0x0081DAA0 PC1.0 0x0081DA30 XB1.0 ?.
    hkSimpleContactConstraintData(hkConstraintInstance* constraint);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool isValid() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008F5290 XB1.2.1 ? PC1.2 0x0077DA20 PC1.1 ? PC1.0 ? XB1.0 ?.
    virtual int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00925710 XB1.2.1 ? PC1.2 0x0077DA00 PC1.1 0x0081D400 PC1.0 0x0081D3A0 XB1.0 ?.
    virtual void getRuntimeInfo(hkBool wantRuntime, hkConstraintData::RuntimeInfo& infoOut) const;
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual hkSolverResults* getSolverResults(void* runtime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00925790 XB1.2.1 0x8284CD58 PC1.2 0x0077DA90 PC1.1 0x0081D490 PC1.0 0x0081D420 XB1.0 ?.
    virtual void buildJacobian(const hkConstraintQueryIn&, hkConstraintQueryOut&);
    virtual void getConstraintInfo(hkConstraintInfo&) const;
    hkUint16 allocateContactPoint(hkContactPoint*& contactPointOut, hkContactPointProperties*& propertiesOut);
    void freeContactPoint(hkUint16 contactPointId);

    hkDynamicsCpIdMgr m_idMgrA;  // +0xC. Name src: inferred
    hkArray<hkContactPoint> m_contactPoints;  // +0x20. Name src: inferred
    void* m_clientData;  // +0x2C. Name src: inferred
    hkUint32 m_pad30;  // +0x30. Name src: inferred
    hkConstraintInstance* m_constraint;  // +0x34. Name src: inferred
    hkArray<hkContactPointProperties> m_properties;  // +0x38. Name src: inferred
    hkSimpleContactConstraintDataInfo m_info;  // +0x44. Name src: inferred
};


#endif
