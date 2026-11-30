// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppObbVirtualMachine.obj).
// (members and hkMoppObbVirtualMachineQuery). Size 64. Name src: OR PDB TH1 PDB.
#ifndef HK_INTERNAL_HKMOPPOBBVIRTUALMACHINE_H
#define HK_INTERNAL_HKMOPPOBBVIRTUALMACHINE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
#include <hkinternal/collide/mopp/machine/hkMoppVirtualMachine.h>
class hkMoppCode;

/* traversal state handed to queryAabbOnTree: the quantised box and the running offsets */
// Type location src: inferred.
// CLASS hkMoppObbVirtualMachineQuery. Name src: OR PDB
struct hkMoppObbVirtualMachineQuery
{
    int m_xHi;  // Name src: inferred
    int m_yHi;  // Name src: inferred
    int m_zHi;  // Name src: inferred
    int m_HiPadding;  // Name src: inferred
    int m_xLo;  // Name src: inferred
    int m_yLo;  // Name src: inferred
    int m_zLo;  // Name src: inferred
    int m_LoPadding;  // Name src: inferred
    int m_offset_x;  // Name src: inferred
    int m_offset_y;  // Name src: inferred
    int m_offset_z;  // Name src: inferred
    unsigned int m_primitiveOffset;  // Name src: inferred
    int m_shift;  // Name src: inferred
    unsigned int m_properties[1];  // Name src: inferred
};

HK_CLASSALIGN16(class) hkMoppObbVirtualMachine : public hkMoppVirtualMachine
{
public:
    void queryObb(const hkMoppCode* code, const hkTransform& BvToWorld, const hkVector4& extent, const float radius, hkArray<hkMoppPrimitiveInfo>* primitives_out);
    void queryAabb(const hkMoppCode* code, const hkAabb& aabb, hkArray<hkMoppPrimitiveInfo>* primitives_out);
protected:
    void queryAabbOnTree(const hkMoppObbVirtualMachineQuery* query, const unsigned char* PC);

    int m_xHi;                 // +0x10
    int m_yHi;                 // +0x14
    int m_zHi;                 // +0x18
    int m_HiPadding;           // +0x1C
    int m_xLo;                 // +0x20
    int m_yLo;                 // +0x24
    int m_zLo;                 // +0x28
    int m_LoPadding;           // +0x2C
    const hkMoppCode* m_code;  // +0x30
    int m_reindexingMask;      // +0x34
};

#endif
