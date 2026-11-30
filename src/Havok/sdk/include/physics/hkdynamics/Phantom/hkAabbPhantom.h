// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/Phantom/hkAabbPhantom.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKAABBPHANTOM_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKAABBPHANTOM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/phantom/hkPhantom.h>
class hkCollidable;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
#include <hkdynamics/phantom/hkPhantomType.h>
class hkRayHitCollector;
class hkStatisticsCollector;
struct hkWorldRayCastInput;
struct hkWorldRayCastOutput;

// Type location src: TDU PDB.
// CLASS hkAabbPhantom. Name src: TDU PDB
class hkAabbPhantom : public hkPhantom
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class PathAvoider;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAabbPhantom(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDCB0 XB1.2.1 0x827E3628 PC1.2 0x00725F80 PC1.1 0x0079EE30 PC1.0 0x0079F090 XB1.0 ?.
    hkAabbPhantom(const hkAabb&, unsigned int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDAA0 XB1.2.1 0x827E3300 PC1.2 0x00725D70 PC1.1 0x0079EC20 PC1.0 0x0079EE80 XB1.0 ?.
    virtual ~hkAabbPhantom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkPhantomType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkArray<hkCollidable*>& getOverlappingCollidables();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CD9B0 XB1.2.1 ? PC1.2 0x00725C80 PC1.1 0x0079EB30 PC1.0 0x0079ED90 XB1.0 ?.
    virtual void calcAabb(hkAabb&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDB00 XB1.2.1 0x827E3380 PC1.2 0x00725DD0 PC1.1 0x0079EC80 PC1.0 0x0079EEE0 XB1.0 ?.
    virtual void addOverlappingCollidable(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CD9F0 XB1.2.1 0x827E3208 PC1.2 0x00725CC0 PC1.1 0x0079EB70 PC1.0 0x0079EDD0 XB1.0 ?.
    virtual hkBool isOverlappingCollidableAdded(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDA30 XB1.2.1 0x827E3250 PC1.2 0x00725D00 PC1.1 0x0079EBB0 PC1.0 0x0079EE10 XB1.0 ?.
    virtual void removeOverlappingCollidable(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDD20 XB1.2.1 0x827E3698 PC1.2 0x00725FF0 PC1.1 0x0079EEA0 PC1.0 0x0079F100 XB1.0 ?.
    virtual hkPhantom* clone();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CD9D0 XB1.2.1 ? PC1.2 0x00725CA0 PC1.1 0x0079EB50 PC1.0 0x0079EDB0 XB1.0 ?.
    void setAabb(const hkAabb& aabb);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkAabb& getAabb() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDB50 XB1.2.1 0x827E3400 PC1.2 0x00725E20 PC1.1 0x0079ECD0 PC1.0 0x0079EF30 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkMotionState* getMotionState() { return 0; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CDBB0 XB1.2.1 0x827E34B8 PC1.2 0x00725E80 PC1.1 0x0079ED30 PC1.0 0x0079EF90 XB1.0 ?.
    virtual void deallocateInternalArrays();
protected:
    hkAabb m_aabb;  // +0x70. Name src: OR PDB
    hkArray<hkCollidable*> m_overlappingCollidables;  // +0x90. Name src: OR PDB
};


#include <hkdynamics/phantom/hkAabbPhantom.inl>

#endif
