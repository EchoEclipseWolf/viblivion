// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/Phantom/hkShapePhantom.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKSHAPEPHANTOM_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKSHAPEPHANTOM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/Phantom/hkPhantom.h>
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkLinearCastInput;
class hkShape;
#include <hkdynamics/world/hkWorldObject.h>

// Type location src: TDU PDB.
// CLASS hkShapePhantom. Name src: TDU PDB
class hkShapePhantom : public hkPhantom
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkCharacterController;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapePhantom(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABC40 XB1.2.1 0x827BC7B8 PC1.2 0x00704000 PC1.1 0x007536A0 PC1.0 0x00753690 XB1.0 ?.
    hkShapePhantom(const hkShape*, const hkTransform&);
    virtual void setPositionAndLinearCast(const hkVector4&, const hkLinearCastInput&, hkCdPointCollector&, hkCdPointCollector*) = 0;
    virtual void getClosestPoints(hkCdPointCollector&) = 0;
    virtual void getPenetrations(hkCdBodyPairCollector&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkTransform& getTransform() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABA40 XB1.2.1 0x827BC480 PC1.2 0x00703E00 PC1.1 0x007534A0 PC1.0 0x00753460 XB1.0 ?.
    void setTransform(const hkTransform&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABAC0 XB1.2.1 0x827BC528 PC1.2 0x00703E80 PC1.1 0x00753520 PC1.0 0x007534E0 XB1.0 ?.
    void setPosition(const hkVector4&, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABB50 XB1.2.1 0x827BC5E8 PC1.2 0x00703F10 PC1.1 0x007535B0 PC1.0 0x00753570 XB1.0 ?.
    virtual hkWorldOperation::Result setShape(hkShape* shape);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABB20 XB1.2.1 ? PC1.2 0x00703EE0 PC1.1 0x00753580 PC1.0 0x00753540 XB1.0 ?.
    virtual void calcAabb(hkAabb&);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009492D0 XB1.2.1 ? PC1.2 0x007A1670 PC1.1 0x0083C310 PC1.0 0x00753440 XB1.0 ?.
    virtual hkMotionState* getMotionState();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABA30 XB1.2.1 0x827BC5E0 PC1.2 0x00703DF0 PC1.1 0x00753490 PC1.0 0x00753450 XB1.0 ?.
    virtual void deallocateInternalArrays();
    // FUNCTION PC1.2.1 F0x008DE8B0 XB1.2.1 ? PC1.2 F0x00736AF0 PC1.1 F0x007C6DA0 PC1.0 F0x007C6D00 XB1.0 ?.
    virtual ~hkShapePhantom();
protected:
    hkMotionState m_motionState;  // +0x70. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkShapePhantom::hkShapePhantom(hkFinishLoadedObjectFlag flag) : hkPhantom(flag)
{
}

#include <hkdynamics/Phantom/hkShapePhantom.inl>

#endif
