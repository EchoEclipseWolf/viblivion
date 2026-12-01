// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_CHARACTERPROXY_HKCHARACTERPROXY_H
#define HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_CHARACTERPROXY_HKCHARACTERPROXY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkdynamics/Phantom/hkPhantomListener.h>
class hkAllCdPointCollector;
class hkCharacterProxyCinfo;
class hkCharacterProxyListener;
class hkEntity;
struct hkLinearCastInput;
class hkPhantom;
class hkRigidBody;
struct hkRootCdPoint;
class hkShapePhantom;
struct hkSimplexSolverInput;
struct hkSimplexSolverOutput;
class hkStatisticsCollector;
class hkStepInfo;
struct hkSurfaceConstraintInfo;
struct hkSurfaceInfo;
struct hkSurfaceInfoDeprecated;

// Type location src: TDU PDB.
// CLASS hkCharacterProxy. Name src: TDU PDB
class hkCharacterProxy : public hkReferencedObject, public hkEntityListener, public hkPhantomListener
{
public:
    static int iMaxIterations;
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CHARACTER)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACB10 XB1.2.1 0x827B9F70 PC1.2 0x00704ED0 PC1.1 0x00754550 PC1.0 0x007544F0 XB1.0 ?.
    hkCharacterProxy(const hkCharacterProxyCinfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACBC0 XB1.2.1 0x827BA030 PC1.2 0x00704F80 PC1.1 0x00754600 PC1.0 0x007545A0 XB1.0 ?.
    virtual ~hkCharacterProxy();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC0F0 XB1.2.1 0x827B93B8 PC1.2 0x007044B0 PC1.1 0x00753B30 PC1.0 0x00753AD0 XB1.0 ?.
    void getCinfo(hkCharacterProxyCinfo&) const;
    void updateFromCinfo(const hkCharacterProxyCinfo&);
    void integrateWithCollectors(const hkStepInfo&, const hkVector4&, hkAllCdPointCollector&, hkAllCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AE890 XB1.2.1 0x827BC418 PC1.2 0x00706C50 PC1.1 0x007562D0 PC1.0 0x00756270 XB1.0 ?.
    void checkSupport(const hkVector4&, hkSurfaceInfo&);
    void checkSupportWithCollector(const hkVector4&, hkSurfaceInfo&, hkAllCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AD070 XB1.2.1 0x827BA698 PC1.2 0x00705430 PC1.1 0x00754AB0 PC1.0 0x00754A50 XB1.0 ?.
    void refreshManifold(hkAllCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABDB0 XB1.2.1 ? PC1.2 0x00704170 PC1.1 0x00753810 PC1.0 0x007537D0 XB1.0 ?.
    const hkArray<hkRootCdPoint>& getManifold() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC070 XB1.2.1 0x827B9368 PC1.2 0x00704430 PC1.1 0x00753AD0 PC1.0 0x00753A90 XB1.0 ?.
    const hkVector4& getPosition() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC080 XB1.2.1 ? PC1.2 0x00704440 PC1.1 0x00753AE0 PC1.0 0x00753AA0 XB1.0 ?.
    void setPosition(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC0A0 XB1.2.1 0x828102A8 PC1.2 0x00704460 PC1.1 F0x00429C30 PC1.0 F0x00429D10 XB1.0 ?.
    const hkVector4& getLinearVelocity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC0B0 XB1.2.1 0x827B93A0 PC1.2 0x00704470 PC1.1 0x00753B00 PC1.0 0x00753AC0 XB1.0 ?.
    void setLinearVelocity(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShapePhantom* getShapePhantom() const { return m_shapePhantom; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC0C0 XB1.2.1 0x82286980 PC1.2 0x00704480 PC1.1 0x0061B940 PC1.0 0x0061BBC0 XB1.0 ?.
    hkShapePhantom* getShapePhantom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACD60 XB1.2.1 0x827BA220 PC1.2 0x00705120 PC1.1 0x007547A0 PC1.0 0x00754740 XB1.0 ?.
    void addCharacterProxyListener(hkCharacterProxyListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACAC0 XB1.2.1 0x827B9E00 PC1.2 0x00704E80 PC1.1 0x00754500 PC1.0 0x007544A0 XB1.0 ?.
    void removeCharacterProxyListener(hkCharacterProxyListener*);
protected:
    virtual void updateManifold(const hkAllCdPointCollector&, const hkAllCdPointCollector&);
    void applySurfaceInteractions(const hkStepInfo&, const hkVector4&);
    virtual void extractSurfaceConstraintInfo(const hkRootCdPoint&, hkSurfaceConstraintInfo&, float) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC640 XB1.2.1 0x827B9900 PC1.2 0x00704A00 PC1.1 0x00754080 PC1.0 0x00754020 XB1.0 ?.
    int findSurface(const hkRootCdPoint&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABF70 XB1.2.1 0x827B9280 PC1.2 0x00704330 PC1.1 0x007539D0 PC1.0 0x00753990 XB1.0 ?.
    float surfaceDistance(const hkRootCdPoint&, const hkRootCdPoint&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void extractSurfaceVelocity(const hkRootCdPoint&, hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ABD40 XB1.2.1 ? PC1.2 0x00704100 PC1.1 0x007537A0 PC1.0 0x00753760 XB1.0 ?.
    void convertFractionToDistance(const hkRootCdPoint*, int, const hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void fireContactAdded(const hkRootCdPoint&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void fireContactRemoved(const hkRootCdPoint&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void fireConstraintsProcessed(const hkArray<hkRootCdPoint>&, hkSimplexSolverInput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AC530 XB1.2.1 0x827B9818 PC1.2 0x007048F0 PC1.1 0x00753F70 PC1.0 0x00753F10 XB1.0 ?.
    float moveToLinearCastHitPosition(const hkSimplexSolverOutput&, const hkAllCdPointCollector&, const hkLinearCastInput&, hkVector4&);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACDA0 XB1.2.1 ? PC1.2 0x00705160 PC1.1 0x007547E0 PC1.0 0x00754780 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACE80 XB1.2.1 ? PC1.2 0x00705240 PC1.1 0x007548C0 PC1.0 0x00754860 XB1.0 ?.
    virtual void phantomRemovedCallback(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ACF60 XB1.2.1 0x827BA520 PC1.2 0x00705320 PC1.1 0x007549A0 PC1.0 0x00754940 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    hkVector4 m_velocity;  // +0x10. Name src: OR PDB
    hkVector4 m_oldDisplacement;  // +0x20. Name src: OR PDB
    hkShapePhantom* m_shapePhantom;  // +0x30. Name src: OR PDB
    float m_dynamicFriction;  // +0x34. Name src: OR PDB
    float m_staticFriction;  // +0x38. Name src: OR PDB
    hkVector4 m_up;  // +0x40. Name src: OR PDB
    float m_extraUpStaticFriction;  // +0x50. Name src: OR PDB
    float m_extraDownStaticFriction;  // +0x54. Name src: OR PDB
    float m_keepDistance;  // +0x58. Name src: OR PDB
    float m_keepContactTolerance;  // +0x5C. Name src: OR PDB
    float m_characterRadius;  // +0x60. Name src: OR PDB
    int m_userPlanes;  // +0x64. Name src: OR PDB
    float m_maxCharacterSpeedForSolver;  // +0x68. Name src: OR PDB
    float m_characterStrength;  // +0x6C. Name src: OR PDB
    float m_characterMass;  // +0x70. Name src: OR PDB
    hkArray<hkRootCdPoint> m_manifold;  // +0x74. Name src: OR PDB
    hkArray<hkCharacterProxyListener*> m_listeners;  // +0x80. Name src: OR PDB
    hkArray<hkRigidBody*> m_bodies;  // +0x8C. Name src: OR PDB
    hkArray<hkPhantom*> m_phantoms;  // +0x98. Name src: OR PDB
    float m_maxSlopeCosine;  // +0xA4. Name src: OR PDB
    float m_penetrationRecoverySpeed;  // +0xA8. Name src: OR PDB
public:
	void SetMaxIterations(int);
};


extern int hkCharacterProxy_maxCastIterations;

#endif
