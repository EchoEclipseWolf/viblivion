// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppCodeGenerator.obj).
// The byte sink of the MOPP compiler (writes the code backwards into a growing buffer). ); the game's historical
// names were emitByte/emitCommandSum/emitPair/emitInt8Command/emitInt16Command/
// emitInt24/emitInt32Command/finalize/growBuffer. Name src: TDU map addParam24, compileCode.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPCODEGENERATOR_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPCODEGENERATOR_H
#include <hkbase/hkBase.h>

class hkMoppCode;

// Type location src: OR PDB.
class hkMoppCodeGenerator : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MOPP)
	// FUNCTION PC1.2.1 0x00956490 XB1.2.1 0x82884128 PC1.2 0x007AE7C0 PC1.1 0x00849420 PC1.0 0x00849340 XB1.0 ?.
	explicit hkMoppCodeGenerator(int capacity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual __forceinline ~hkMoppCodeGenerator() {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00956520 XB1.2.1 0x82884220 PC1.2 0x007AE880 PC1.1 0x008494E0 PC1.0 0x008493D0 XB1.0 ?.
	void addCode(int code);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x00956550 XB1.2.1 ? PC1.2 F0x007AE8B0 PC1.1 F0x00849510 PC1.0 F0x00849400 XB1.0 ?.
	void addCommand4(int command, int offset);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00956580 XB1.2.1 0x82884298 PC1.2 0x007AE8E0 PC1.1 0x00849540 PC1.0 0x00849430 XB1.0 ?.
	void addCommand8(int command, int param);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009565E0 XB1.2.1 0x82884338 PC1.2 0x007AE940 PC1.1 0x008495A0 PC1.0 0x00849490 XB1.0 ?.
	void addCommand16(int command, int param);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00956670 XB1.2.1 0x82884400 PC1.2 0x007AE9D0 PC1.1 0x00849630 PC1.0 0x00849520 XB1.0 ?.
	void addCommand24(int command, int param);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00956730 XB1.2.1 0x82884508 PC1.2 0x007AEA90 PC1.1 0x008496F0 PC1.0 0x008495E0 XB1.0 ?.
	void addParam24(int param);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009567C0 XB1.2.1 0x828845E8 PC1.2 0x007AEB20 PC1.1 0x00849780 PC1.0 0x00849670 XB1.0 ?.
	void addCommand32(int command, unsigned int param);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x009568A0 XB1.2.1 0x82884728 PC1.2 0x007AEC00 PC1.1 0x00849860 PC1.0 0x00849750 XB1.0 ?.
	hkMoppCode* compileCode();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x009564D0 XB1.2.1 0x828841A8 PC1.2 0x007AE830 PC1.1 0x00849490 PC1.0 0x00849380 XB1.0 ?.
	void resize();

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int getPos() { return m_writeOffset; }

	int m_capacity;			// +0x08. Name src: inferred
	int m_writeOffset;		// +0x0C. Name src: inferred
	unsigned char* m_buffer;	// +0x10. Name src: inferred
};


#endif
