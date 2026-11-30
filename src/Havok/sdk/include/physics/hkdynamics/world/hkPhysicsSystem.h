// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/hkPhysicsSystem.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKPHYSICSSYSTEM_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKPHYSICSSYSTEM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkAction;
class hkConstraintInstance;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkPhantom;
class hkRigidBody;

// Type location src: TDU PDB.
// CLASS hkPhysicsSystem. Name src: TDU PDB
class hkPhysicsSystem : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkPhysicsContext;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_WORLD)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPhysicsSystem(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9EC0 XB1.2.1 ? PC1.2 0x00732100 PC1.1 0x007C31C0 PC1.0 0x007C3140 XB1.0 ?.
    hkPhysicsSystem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9F00 XB1.2.1 0x827F10A0 PC1.2 0x00732140 PC1.1 0x007C3200 PC1.0 0x007C3180 XB1.0 ?.
    virtual ~hkPhysicsSystem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA080 XB1.2.1 0x827F12E0 PC1.2 0x007322C0 PC1.1 0x007C3380 PC1.0 0x007C3300 XB1.0 ?.
    void addRigidBody(hkRigidBody*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA0C0 XB1.2.1 0x827F1368 PC1.2 0x00732300 PC1.1 0x007C33C0 PC1.0 0x007C3340 XB1.0 ?.
    void addPhantom(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA100 XB1.2.1 0x827F13F0 PC1.2 0x00732340 PC1.1 0x007C3400 PC1.0 0x007C3380 XB1.0 ?.
    void addConstraint(hkConstraintInstance*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA150 XB1.2.1 0x827F1480 PC1.2 0x00732390 PC1.1 0x007C3450 PC1.0 0x007C33D0 XB1.0 ?.
    void addAction(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkRigidBody*>& getRigidBodies() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkPhantom*>& getPhantoms() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkConstraintInstance*>& getConstraints() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkAction*>& getActions() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setName(const char* v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getUserData() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(void* v);
protected:
    hkArray<hkRigidBody*> m_rigidBodies;  // +0x8. Name src: OR PDB
    hkArray<hkConstraintInstance*> m_constraints;  // +0x14. Name src: OR PDB
    hkArray<hkAction*> m_actions;  // +0x20. Name src: OR PDB
    hkArray<hkPhantom*> m_phantoms;  // +0x2C. Name src: OR PDB
    const char* m_name;  // +0x38. Name src: OR PDB
    void* m_userData;  // +0x3C. Name src: OR PDB
};


#include <hkdynamics/world/hkPhysicsSystem.inl>

#endif
