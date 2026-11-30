// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/mopp/hkmoppfittolerancerequirements.h).

// The getter returns its vector with a memberwise (compiler generated) copy in the game, unlike the movaps copy used
// by the caller hkMoppUtility::buildCode: this unit sees hkVector4 without the user copy constructor.
#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkcollide/shape/Mopp/hkMoppFitToleranceRequirements.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009142E0 XB1.2.1 ? PC1.2 0x0076C5F0 PC1.1 F0x00646100 PC1.0 F0x0061BB90 XB1.0 ?.
float hkMoppFitToleranceRequirements::getAbsoluteFitToleranceOfTriangles() const
{
	return m_absoluteFitToleranceOfTriangles;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009142F0 XB1.2.1 ? PC1.2 0x0076C600 PC1.1 0x008060F0 PC1.0 0x00805FD0 XB1.0 ?.
hkVector4 hkMoppFitToleranceRequirements::getAbsoluteFitToleranceOfAxisAlignedTriangles() const
{
	return m_absoluteFitToleranceOfAxisAlignedTriangles;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914320 XB1.2.1 ? PC1.2 0x0076C630 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
float hkMoppFitToleranceRequirements::getRelativeFitToleranceOfInternalNodes() const
{
	return m_relativeFitToleranceOfInternalNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00914330 XB1.2.1 ? PC1.2 0x0076C640 PC1.1 F0x004A1FA0 PC1.0 F0x004A20E0 XB1.0 ?.
float hkMoppFitToleranceRequirements::getAbsoluteFitToleranceOfInternalNodes() const
{
	return m_absoluteFitToleranceOfInternalNodes;
}

// FUNCTION PC1.2.1 0x00914340 XB1.2.1 ? PC1.2 0x0076C650 PC1.1 0x00806120 PC1.0 0x00806000 XB1.0 ?.
hkMoppFitToleranceRequirements::hkMoppFitToleranceRequirements()
{
	m_absoluteFitToleranceOfTriangles = 0.3f;
	m_relativeFitToleranceOfInternalNodes = 0.4f;
	m_absoluteFitToleranceOfInternalNodes = 0.1f;
	m_absoluteFitToleranceOfAxisAlignedTriangles.set(0.05f, 0.05f, 0.05f);
	m_useShapeKeys = true;
	m_enablePrimitiveSplitting = true;
}

