// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppAabbCastVirtualMachine.obj).
// (hkMoppAabbCastVirtualMachine::aabbCast, ::queryRayOnTree, ::addHit). Name src: TDU PDB.
#ifndef HK_INTERNAL_HKMOPPAABBCASTVIRTUALMACHINE_H
#define HK_INTERNAL_HKMOPPAABBCASTVIRTUALMACHINE_H
#include <hkbase/hkBase.h>
#include <hkinternal/collide/mopp/machine/hkMoppVirtualMachine.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeType.h>
class hkMoppCode;
class hkCdBody;
class hkCdPointCollector;
struct hkLinearCastCollisionInput;

HK_CLASSALIGN16(struct) hkMoppAabbCastVirtualMachineQueryInt
{
	hkVector4 m_FtoBoffset;     // +0x00
	hkVector4 m_extents;        // +0x10
	hkReal m_extentsSum3;       // +0x20
	int m_shift;                // +0x24
	hkReal m_FtoBScale;         // +0x28
	unsigned int m_primitiveOffset;  // +0x2C
	unsigned int m_properties[1];    // +0x30
};

HK_CLASSALIGN16(struct) hkMoppAabbCastVirtualMachineQueryFloat
{
	hkVector4 m_rayEnds[2];
};

// Type location src: TDU PDB.
// CLASS hkMoppAabbCastVirtualMachine. Name src: TDU PDB
class hkMoppAabbCastVirtualMachine : public hkMoppVirtualMachine
{
public:
	HK_CLASSALIGN16(struct) hkAabbCastInput
	{
		hkVector4 m_from;
		hkVector4 m_to;
		hkVector4 m_extents;
		const hkLinearCastCollisionInput* m_collisionInput;
		const hkCdBody* m_castBody;
		const hkCdBody* m_moppBody;
	};

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00940A30 XB1.2.1 0x8286A990 PC1.2 0x00798D60 PC1.1 0x00833960 PC1.0 0x008338A0 XB1.0 ?.
	void aabbCast(const hkAabbCastInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector);

protected:
	void queryRayOnTree(const hkMoppAabbCastVirtualMachineQueryInt* query, const unsigned char* PC, hkMoppAabbCastVirtualMachineQueryFloat* const fQuery);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	void addHit(unsigned int key, const unsigned int properties[1]);

public:
	const hkMoppCode* m_code;               // +0x10. Name src: inferred
	hkReal m_ItoFScale;                     // +0x14. Name src: inferred
	hkShapeType m_castObjectType;           // +0x18. Name src: inferred
	hkReal m_earlyOutFraction;              // +0x1C. Name src: inferred
	hkReal m_refEarlyOutFraction;           // +0x20. Name src: inferred
	hkCdPointCollector* m_castCollector;    // +0x24. Name src: inferred
	hkCdPointCollector* m_startPointCollector;  // +0x28. Name src: inferred
	const hkAabbCastInput* m_input;         // +0x2C. Name src: inferred
};

#endif
