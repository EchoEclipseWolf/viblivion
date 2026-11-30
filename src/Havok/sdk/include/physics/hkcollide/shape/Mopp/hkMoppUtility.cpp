// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/mopp/hkmopputility.h).
// Builds the MOPP code for a shape collection. The fit tolerance accessors follow buildCode in the game.

#include <hkcollide/shape/Mopp/hkMoppFitToleranceRequirements.h>
#include <hkcollide/shape/Mopp/hkMoppUtility.h>
#include <hkinternal/collide/mopp/builder/hkMoppCompiler.h>
#include <hkinternal/collide/mopp/builder/hkMoppShapeMediator.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914160 XB1.2.1 0x82831CB0 PC1.2 0x0076C470 PC1.1 0x00805F70 PC1.0 0x00805E50 XB1.0 ?.
hkMoppCode* HK_CALL hkMoppUtility::buildCode(const hkShapeCollection* shapeCollection, const hkMoppFitToleranceRequirements& requirements)
{
	hkMoppShapeMediator mediator(shapeCollection);
	hkMoppCompiler compiler(0);
	{
		hkMoppCostFunction::hkMoppSplitCostParams costParams(0);
		costParams.m_weightPrimitiveSplit = 1.0f;
		if (requirements.m_useShapeKeys == false)
		{
			costParams.m_weightPrimitiveIdSpread = 0.0f;
		}
		compiler.setCostParams(costParams);
	}
	{
		hkMoppAssembler::hkMoppAssemblerParams assemblerParams;
		assemblerParams.m_relativeFitToleranceOfInternalNodes = requirements.getRelativeFitToleranceOfInternalNodes();
		assemblerParams.m_absoluteFitToleranceOfTriangles = requirements.getAbsoluteFitToleranceOfInternalNodes();
		assemblerParams.m_relativeFitToleranceOfTriangles = requirements.getAbsoluteFitToleranceOfTriangles();
		assemblerParams.m_absoluteFitToleranceOfAxisAlignedTriangles = requirements.getAbsoluteFitToleranceOfAxisAlignedTriangles();
		compiler.setAssemblerParams(assemblerParams);
	}
	{
		hkMoppSplitter::hkMoppSplitParams splitParams(0);
		if (requirements.m_enablePrimitiveSplitting)
		{
			splitParams.m_maxPrimitiveSplitsPerNode = 50;
		}
		else
		{
			splitParams.m_maxPrimitiveSplits = 0;
			splitParams.m_maxPrimitiveSplitsPerNode = 0;
		}
		splitParams.m_minRangeMaxListCheck = 5;
		compiler.setSplitParams(splitParams);
	}
	int bufferSize = compiler.calculateRequiredBufferSize(&mediator);
	char* buffer = static_cast<char*>(hkMemory::getInstance().allocate(bufferSize, HK_MEMORY_CLASS_MOPP));
	hkMoppCode* code = compiler.compile(&mediator, buffer, bufferSize);
	hkMemory::getInstance().deallocate(buffer);
	return code;
}
