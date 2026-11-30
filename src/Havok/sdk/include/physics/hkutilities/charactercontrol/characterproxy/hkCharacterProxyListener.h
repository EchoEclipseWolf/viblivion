// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/characterproxy/hkCharacterProxyListener.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_CHARACTERPROXY_HKCHARACTERPROXYLISTENER_H
#define HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_CHARACTERPROXY_HKCHARACTERPROXYLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCharacterProxy;
class hkContactPoint;
struct hkRootCdPoint;
struct hkSimplexSolverInput;

class hkRigidBody;
/* hkCharacterObjectInteractionEvent, hkCharacterObjectInteractionResult: formerly inferred headers; the PDBs list hkCharacterProxy.h, hkCharacterProxyCinfo.h and hkCharacterProxyListener.h in characterproxy/, and the listener's objectInteractionCallback takes both */
// Type location src: inferred.
struct hkCharacterObjectInteractionEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharacterObjectInteractionEvent();
    hkVector4 m_position;  // +0x0. Name src: OR PDB
    hkVector4 m_normal;  // +0x10. Name src: OR PDB
    float m_objectImpulse;  // +0x20. Name src: OR PDB
    float m_timestep;  // +0x24. Name src: OR PDB
    float m_projectedVelocity;  // +0x28. Name src: OR PDB
    float m_objectMassInv;  // +0x2C. Name src: OR PDB
    hkRigidBody* m_body;  // +0x30. Name src: OR PDB
};


// Type location src: inferred.
struct hkCharacterObjectInteractionResult
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharacterObjectInteractionResult();
    hkVector4 m_objectImpulse;  // +0x0. Name src: OR PDB
    hkVector4 m_impulsePosition;  // +0x10. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkCharacterProxyListener. Name src: TDU PDB
class hkCharacterProxyListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008901C0 XB1.2.1 ? PC1.2 0x006E85C0 PC1.1 0x00718F80 PC1.0 0x0071A270 XB1.0 ?.
    virtual ~hkCharacterProxyListener() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void processConstraintsCallback(const hkArray<hkRootCdPoint>& manifold, hkSimplexSolverInput& input) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointAddedCallback(const hkRootCdPoint& point) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointRemovedCallback(const hkRootCdPoint& point) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890B90 XB1.2.1 ? PC1.2 0x0060CE90 PC1.1 0x006FCED0 PC1.0 0x007C8D10 XB1.0 ?.
    virtual void characterInteractionCallback(hkCharacterProxy* proxy, hkCharacterProxy* otherProxy, const hkContactPoint& contact) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void objectInteractionCallback(hkCharacterProxy* proxy, const hkCharacterObjectInteractionEvent& input, hkCharacterObjectInteractionResult& output) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCharacterProxyListener() {}
};


// FUNCTION PC1.2.1 0x0088FE50 XB1.2.1 ? PC1.2 0x006E8250 PC1.1 0x00718C40 PC1.0 0x00719F30 XB1.0 ?.

#endif
