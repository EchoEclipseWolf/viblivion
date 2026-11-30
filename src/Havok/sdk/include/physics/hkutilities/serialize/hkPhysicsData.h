// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkutilities/serialize/hkphysicsdata.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_SERIALIZE_HKPHYSICSDATA_H
#define HK_SDK_PHYSICS_HKUTILITIES_SERIALIZE_HKPHYSICSDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkPhysicsSystem;
class hkWorld;
class hkWorldCinfo;

// Type location src: TDU PDB.
// CLASS hkPhysicsData. Name src: TDU PDB
class hkPhysicsData : public hkReferencedObject
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    // Type location src: inferred.
    struct SplitPhysicsSystemsOutput
    {
    public:
        SplitPhysicsSystemsOutput(const hkPhysicsData::SplitPhysicsSystemsOutput&);
        SplitPhysicsSystemsOutput();
        ~SplitPhysicsSystemsOutput();
        hkPhysicsData::SplitPhysicsSystemsOutput& operator=(const hkPhysicsData::SplitPhysicsSystemsOutput&);
        hkPhysicsSystem* m_unconstrainedFixedBodies;  // +0x0. Name src: TDU PDB
        hkPhysicsSystem* m_unconstrainedKeyframedBodies;  // +0x4. Name src: TDU PDB
        hkPhysicsSystem* m_unconstrainedMovingBodies;  // +0x8. Name src: TDU PDB
        hkPhysicsSystem* m_phantoms;  // +0xC. Name src: TDU PDB
        hkArray<hkPhysicsSystem*> m_constrainedSystems;  // +0x10. Name src: TDU PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_UTILITIES)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPhysicsData(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F080 XB1.2.1 ? PC1.2 0x00767300 PC1.1 0x00800FB0 PC1.0 0x00800E20 XB1.0 ?.
    hkPhysicsData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F130 XB1.2.1 0x82831778 PC1.2 0x007673B0 PC1.1 0x00801060 PC1.0 0x00800ED0 XB1.0 ?.
    virtual ~hkPhysicsData();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorldCinfo* getWorldCinfo();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setWorldCinfo(hkWorldCinfo* v);
    void addPhysicsSystem(hkPhysicsSystem*);
    void removePhysicsSystem(int);
    const hkArray<hkPhysicsSystem*>& getPhysicsSystems() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F0B0 XB1.2.1 0x828316B0 PC1.2 0x00767330 PC1.1 0x00800FE0 PC1.0 0x00800E50 XB1.0 ?.
    void populateFromWorld(const hkWorld*);
    hkWorld* createWorld(hkBool);
    void splitPhysicsSystems(const hkPhysicsSystem*, hkPhysicsData::SplitPhysicsSystemsOutput&);
    hkWorldCinfo* m_worldCinfo;  // +0x8. Name src: TDU PDB
    hkArray<hkPhysicsSystem*> m_systems;  // +0xC. Name src: TDU PDB
};


#include <hkutilities/serialize/hkPhysicsData.inl>

#endif
