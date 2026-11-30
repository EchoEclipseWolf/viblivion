// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppLongRayVirtualMachine.obj).
#ifndef HK_INTERNAL_HKMOPPLONGRAYVIRTUALMACHINE_H
#define HK_INTERNAL_HKMOPPLONGRAYVIRTUALMACHINE_H
#include <hkinternal/collide/mopp/machine/hkMoppVirtualMachine.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
class hkMoppCode;
class hkShapeCollection;

struct hkShapeRayCastOutput;
class hkRayHitCollector;
class hkCdBody;
HK_CLASSALIGN16(struct) hkMoppLongRayVirtualMachineQueryInt
{
    hkVector4 m_offset;
    hkUint32 m_shift;
    hkReal m_scale;
    hkUint32 m_primitiveOffset;
    hkUint32 m_properties[1];
    // Name src: Godfather PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppLongRayVirtualMachineQueryInt() {}
    hkMoppLongRayVirtualMachineQueryInt& operator=(const hkMoppLongRayVirtualMachineQueryInt& other);
};
HK_CLASSALIGN16(struct) hkMoppLongRayVirtualMachineQueryFloat
{
    hkVector4 m_ray[2];
    // Name src: Godfather PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppLongRayVirtualMachineQueryFloat() {}
};

// Type location src: TDU PDB.
class hkMoppLongRayVirtualMachine : public hkMoppVirtualMachine
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMoppLongRayVirtualMachine() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00945880 XB1.2.1 0x828709C8 PC1.2 0x0079DC00 PC1.1 0x00838810 PC1.0 0x00838710 XB1.0 ?.
    hkBool queryLongRay(const hkShapeCollection* collection, const hkMoppCode* code, const hkShapeRayCastInput& input, hkShapeRayCastOutput& output);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00945960 XB1.2.1 0x82870AE8 PC1.2 0x0079DCE0 PC1.1 0x008388F0 PC1.0 0x008387F0 XB1.0 ?.
    void queryLongRay(const hkShapeCollection* collection, const hkMoppCode* code, const hkShapeRayCastInput& input, const hkCdBody& body, hkRayHitCollector& collector);
protected:
    // Name src: TDU map.
    // FUNCTION PC1.2.1 0x00944AC0 XB1.2.1 0x8286FB30 PC1.2 0x0079CE40 PC1.1 0x00837A50 PC1.0 0x00837950 XB1.0 ?.
    void queryRayOnTree(const hkMoppLongRayVirtualMachineQueryInt* query, const unsigned char* code, hkMoppLongRayVirtualMachineQueryFloat* const scaledRay);
    // Name src: TDU map.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void addHit(unsigned int key, const unsigned int properties[1]);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void queryLongRaySub(const hkMoppCode* code, const hkShapeRayCastInput& input);

private:
    const hkMoppCode* m_code;  // Name src: inferred
    hkReal m_inverseScale;  // Name src: inferred
    hkUint32 m_terminalOffset;  // Name src: inferred
    hkUint32 m_terminalFlags;  // Name src: inferred
    hkShapeRayCastInput m_input;  // Name src: inferred
    hkBool m_hitFound;  // Name src: inferred
    unsigned char m_hitState1;  // Name src: inferred
    unsigned char m_hitState2;  // Name src: inferred
    unsigned char m_hitState3;  // Name src: inferred
    hkReal m_hitFraction;  // Name src: inferred
    hkShapeRayCastOutput* m_output;  // Name src: inferred
    hkRayHitCollector* m_collector;  // Name src: inferred
    const hkCdBody* m_body;  // Name src: inferred
    const hkShapeCollection* m_collection;  // Name src: inferred
    hkUint32 m_terminalUserData;  // Name src: inferred
    hkUint32 m_terminalCache;  // Name src: inferred
};

#endif
