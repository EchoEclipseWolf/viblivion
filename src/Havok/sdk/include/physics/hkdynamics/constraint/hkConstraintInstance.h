// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/hkConstraintInstance.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTINSTANCE_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTINSTANCE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkConstraintData;
struct hkConstraintInternal;
class hkConstraintOwner;
class hkEntity;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRigidBody;

// Type location src: OR PDB.
// CLASS hkConstraintInstance. Name src: TDU PDB
class hkConstraintInstance : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkWorld;
	friend class hkConstrainedSystemFilter;
	friend class hkConstraintDrawer;
	friend class hkConstraintViewer;
	friend class hkPointToPathDrawer;
	friend class hkSimpleConstraintContactMgr;
	friend class hkSimpleContactConstraintData;
	friend class hkWorldConstraintUtil;
	friend class hkWorldOperationQueue;
public:
    // Type location src: inferred.
    enum ConstraintPriority 
    {
        PRIORITY_INVALID = 0, PRIORITY_PSI = 1, PRIORITY_TOI = 2, PRIORITY_TOI_HIGHER = 3, PRIORITY_TOI_FORCED = 4
    };
    // Type location src: inferred.
    enum AddReferences 
    {
        DO_NOT_ADD_REFERENCES = 0, DO_ADD_REFERENCES = 1
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)
private:
    hkConstraintInstance();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintInstance(hkFinishLoadedObjectFlag);
    hkConstraintInstance(hkEntity*, hkEntity*, hkConstraintData*, hkConstraintInstance::ConstraintPriority, hkConstraintInstance::AddReferences);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D98E0 XB1.2.1 0x827F0898 PC1.2 0x00731B20 PC1.1 0x007B5370 PC1.0 0x007B52C0 XB1.0 ?.
    virtual ~hkConstraintInstance();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkEntity* getEntityA() const { return m_entities[0]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkEntity* getEntityB() const { return m_entities[1]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkEntity* getOtherEntity(const hkEntity* e)
    {
        return reinterpret_cast<hkEntity*>(hkUlong(m_entities[1]) ^ hkUlong(m_entities[0]) ^ hkUlong(e));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintData* getData() const { return m_data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setWantRuntime(hkBool v) { m_wantRuntime = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool getWantRuntime() const { return m_wantRuntime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUserDataUint getUserData() const { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(hkUserDataUint v) { m_userData = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintInstance::ConstraintPriority getPriority() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9A10 XB1.2.1 ? PC1.2 0x00731C50 PC1.1 0x007B54A0 PC1.0 0x007B53F0 XB1.0 ?.
    void setPriority(hkConstraintInstance::ConstraintPriority);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const { return m_name; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setName(const char* v) { m_name = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintOwner* getOwner() const { return m_owner; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9A30 XB1.2.1 0x827F0A68 PC1.2 0x00731C70 PC1.1 0x007B54C0 PC1.0 0x007B5410 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setOwner(hkConstraintOwner* v) { m_owner = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConstraintInternal* getInternal() { return m_internal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9A50 XB1.2.1 ? PC1.2 0x00731C90 PC1.1 0x007B54E0 PC1.0 0x007B5430 XB1.0 ?.
    void pointNullsToFixedRigidBody();
protected:
    hkConstraintOwner* m_owner;  // +0x8. Name src: OR PDB
    hkConstraintData* m_data;  // +0xC. Name src: OR PDB
    hkEntity* m_entities[2];  // +0x10. Name src: OR PDB
    hkEnum<hkConstraintInstance::ConstraintPriority,unsigned char> m_priority;  // +0x18. Name src: OR PDB
    hkBool m_wantRuntime;  // +0x19. Name src: OR PDB
    const char* m_name;  // +0x1C. Name src: OR PDB
public:
    hkUserDataUint m_userData;  // +0x20. Name src: OR PDB
protected:
    hkConstraintInternal* m_internal;  // +0x24. Name src: OR PDB
};


#include <hkdynamics/constraint/hkConstraintInstance.inl>

class hkConstraintData;
#include <hkdynamics/constraint/hkConstraintInstance.h>
class hkEntity;

// Type location src: inferred.
struct hkConstraintInternal
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintInternal();
    hkConstraintInstance* m_constraint;  // +0x0. Name src: OR PDB
    hkEntity* m_entities[2];  // +0x4. Name src: OR PDB
    hkConstraintData* m_data;  // +0xC. Name src: OR PDB
    hkEnum<hkConstraintInstance::ConstraintPriority,unsigned char> m_priority;  // +0x10. Name src: OR PDB
    unsigned char m_whoIsMaster;  // +0x11. Name src: OR PDB
    unsigned short m_slaveIndex;  // +0x12. Name src: OR PDB
    unsigned short m_runtimeSize;  // +0x14. Name src: OR PDB
    void* m_runtime;  // +0x18. Name src: OR PDB
};

#endif
