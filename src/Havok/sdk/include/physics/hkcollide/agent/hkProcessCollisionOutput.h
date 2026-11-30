// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkProcessCollisionOutput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCOLLISIONOUTPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCOLLISIONOUTPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkProcessCollisionData.h>
struct hkAgentEntry;
struct hkProcessCdPoint;

// Type location src: TDU PDB.
// CLASS hkProcessCollisionOutput. Name src: TDU PDB
struct hkProcessCollisionOutput : public hkProcessCollisionData
{
    // Type location src: inferred.
    struct ContactRef
    {
    public:
        hkProcessCdPoint* m_contactPoint;  // +0x0. Name src: OR PDB
        hkAgentEntry* m_agentEntry;  // +0x4. Name src: OR PDB
        void* m_agentData;  // +0x8. Name src: OR PDB
    };
    // Type location src: inferred.
    struct PotentialInfo
    {
    public:
        void reset();
        hkProcessCollisionOutput::ContactRef* m_firstFreePotentialContact;  // +0x0. Name src: OR PDB
        hkProcessCdPoint** m_firstFreeRepresentativeContact;  // +0x4. Name src: OR PDB
        hkProcessCdPoint* m_representativeContacts[256];  // +0x8. Name src: OR PDB
        hkProcessCollisionOutput::ContactRef m_potentialContacts[256];  // +0x408. Name src: OR PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)  /* memory class from directory: verify */
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void reset()
    {
        m_firstFreeContactPoint = &m_contactPoints[0];
        m_toi = HK_REAL_MAX;
        m_potentialContacts = HK_NULL;
    }
    // Name src: TDU PDB; exe refresh arms: one load of m_firstFreeContactPoint, point & 1 stored back.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkProcessCdPoint* reserveContactPoints(int);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void commitContactPoints(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkProcessCollisionOutput() {}
    hkProcessCollisionOutput::PotentialInfo* m_potentialContacts;  // +0x3040. Name src: OR PDB
};


#endif
