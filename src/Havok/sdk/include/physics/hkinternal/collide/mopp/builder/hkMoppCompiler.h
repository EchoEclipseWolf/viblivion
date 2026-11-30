// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppCompiler.obj).
// Owns the three parameter blocks and drives splitter + assembler to produce an hkMoppCode. ). Name src: TDU map
// calculateRequiredBufferSize / compile.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPCOMPILER_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPCOMPILER_H
#include <hkinternal/collide/mopp/builder/hkMoppDefaultSplitter.h>
#include <hkinternal/collide/mopp/builder/hkMoppAssembler.h>
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/builder/hkMoppCodeGenerator.h>

class hkMoppCode;

HK_CLASSALIGN16(class) hkMoppCompiler
{
public:
	hkMoppCompiler(int meshType);
	~hkMoppCompiler();
	void setSplitParams(const hkMoppSplitter::hkMoppSplitParams& params);
	void setCostParams(const hkMoppCostFunction::hkMoppSplitCostParams& params);
	void setAssemblerParams(const hkMoppAssembler::hkMoppAssemblerParams& params);
	int calculateRequiredBufferSize(hkMoppMediator* mediator);
	hkMoppCode* compile(hkMoppMediator* mediator, char* buffer, int bufferSize);

	hkMoppTreeNode* m_root;				// +0x00
	hkMoppSplitter::hkMoppSplitParams m_splitParams;		// +0x04
	hkMoppCostFunction::hkMoppSplitCostParams m_costParams;		// +0x18
	hkMoppAssembler::hkMoppAssemblerParams m_assemblerParams;	// +0x30
};


#endif
