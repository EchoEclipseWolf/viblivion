// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/phantom/hkPhantom.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKPHANTOM_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKPHANTOM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/Phantom/hkPhantomOverlapListener.h>
class hkCollidable;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkPhantomListener;
#include <hkdynamics/Phantom/hkPhantomType.h>
class hkShape;
class hkStatisticsCollector;

// Type location src: OR PDB.
// CLASS hkPhantom. Name src: TDU PDB
class hkPhantom : public hkWorldObject
{
public:
	HK_DECLARE_REFLECTION();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_PHANTOM)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE8B0 XB1.2.1 0x827F65E8 PC1.2 0x00736AF0 PC1.1 0x007C6DA0 PC1.0 0x007C6D00 XB1.0 ?.
    virtual ~hkPhantom();
    virtual hkPhantomType getType() const = 0;
    virtual void calcAabb(hkAabb&) = 0;
    virtual void addOverlappingCollidable(hkCollidable*) = 0;
    virtual hkBool isOverlappingCollidableAdded(hkCollidable*) = 0;
    virtual void removeOverlappingCollidable(hkCollidable*) = 0;
    virtual hkPhantom* clone() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE710 XB1.2.1 0x827F6370 PC1.2 0x00736950 PC1.1 0x007C6C00 PC1.0 0x007C6B60 XB1.0 ?.
    void addPhantomListener(hkPhantomListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE670 XB1.2.1 ? PC1.2 0x007368B0 PC1.1 0x007C6B60 PC1.0 0x007C6AC0 XB1.0 ?.
    void removePhantomListener(hkPhantomListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE750 XB1.2.1 0x827F63E0 PC1.2 0x00736990 PC1.1 0x007C6C40 PC1.0 0x007C6BA0 XB1.0 ?.
    void addPhantomOverlapListener(hkPhantomOverlapListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE6C0 XB1.2.1 ? PC1.2 0x00736900 PC1.1 0x007C6BB0 PC1.0 0x007C6B10 XB1.0 ?.
    void removePhantomOverlapListener(hkPhantomOverlapListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE790 XB1.2.1 0x827F6450 PC1.2 0x007369D0 PC1.1 0x007C6C80 PC1.0 0x007C6BE0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void updateShapeCollectionFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE590 XB1.2.1 0x827F61B0 PC1.2 0x007367D0 PC1.1 0x007C6A80 PC1.0 0x007C69E0 XB1.0 ?.
    void firePhantomAdded();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE520 XB1.2.1 0x827F6148 PC1.2 0x00736760 PC1.1 0x007C6A10 PC1.0 0x007C6970 XB1.0 ?.
    void firePhantomRemoved();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE600 XB1.2.1 0x827F6218 PC1.2 0x00736840 PC1.1 0x007C6AF0 PC1.0 0x007C6A50 XB1.0 ?.
    void firePhantomShapeSet();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPhantom(hkFinishLoadedObjectFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkPhantom(const hkShape* shape) : hkWorldObject(shape, BROAD_PHASE_PHANTOM)
    {
        m_collidable.setOwner(this);
    }
public:
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D780 XB1.2.1 0x82795D18 PC1.2 0x006E5BB0 PC1.1 0x00704D90 PC1.0 0x00704FE0 XB1.0 ?.
    hkCollidableAccept fireCollidableAdded(const hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D7D0 XB1.2.1 0x82795D90 PC1.2 0x006E5C00 PC1.1 0x00704DE0 PC1.0 0x00705030 XB1.0 ?.
    void fireCollidableRemoved(const hkCollidable*, hkBool);
public:
    void updateBroadPhase(const hkAabb&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE800 XB1.2.1 0x827F6500 PC1.2 0x00736A40 PC1.1 0x007C6CF0 PC1.0 0x007C6C50 XB1.0 ?.
    virtual void deallocateInternalArrays();
protected:
    hkArray<hkPhantomOverlapListener*> m_overlapListeners;  // +0x50. Name src: OR PDB
    hkArray<hkPhantomListener*> m_phantomListeners;  // +0x5C. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047DDE0 XB1.2.1 ? PC1.2 0x0047DC10 PC1.1 0x004764A0 PC1.0 0x00476580 XB1.0 ?.
inline hkPhantom* HK_CALL hkGetPhantom(const hkCollidable* collidable);

#include <hkdynamics/Phantom/hkPhantomListener.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004CA2A0 XB1.2.1 ? PC1.2 F0x004CA2B0 PC1.1 F0x0052B350 PC1.0 F0x004C05C0 XB1.0 ?.
inline void hkPhantomListener::phantomShapeSetCallback(hkPhantom* phantom)
{
    if (phantom->getWorld())
    {
        phantomRemovedCallback(phantom);
        phantomAddedCallback(phantom);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPhantom::hkPhantom(hkFinishLoadedObjectFlag flag) : hkWorldObject(flag)
{
}

#include <hkdynamics/Phantom/hkPhantom.inl>

#endif
