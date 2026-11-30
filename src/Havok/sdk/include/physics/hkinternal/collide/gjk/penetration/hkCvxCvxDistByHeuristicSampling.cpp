// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkCvxCvxDistByHeuristicSampling.obj).
// Fallback for hkCalculatePenetrationDepth when the polytope expansion fails; samples the three axes then refines the
// best separating direction. ). Name src: TDU PDB hkCvxCvxDistByHeuristicSampling.

#include <string.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkinternal/collide/gjk/penetration/hkConvexPenetrationUtil.h>
#include <math.h>

// Type location src: FNV PDB.
struct hkCvxCvxDistByHeuristicSamplingSample
{
	hkCdVertex m_vertexAinA;        // +0x00. Name src: FNV PDB
	hkCdVertex m_vertexBinB;        // +0x10. Name src: FNV PDB
	hkVector4 m_separatingNormalA;  // +0x20, w = separation distance. Name src: FNV PDB
};

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00959630 XB1.2.1 0x82887A00 PC1.2 0x007B19C0 PC1.1 0x0084C5F0 PC1.0 0x0084C4E0 XB1.0 ?.
static void hkCvxCvxDistByHeuristicSamplingPerformSample(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb, hkCvxCvxDistByHeuristicSamplingSample& sample, const hkVector4& direction)
{
	sample.m_separatingNormalA = direction;
	hkVector4 negDir; negDir.setNeg4(direction);
	shapeA->getSupportingVertex(negDir, sample.m_vertexAinA);
	hkVector4 dirB; dirB._setRotatedInverseDir(aTb.getRotation(), direction);
	shapeB->getSupportingVertex(dirB, sample.m_vertexBinB);
	hkVector4 bInA; bInA._setTransformedPos(aTb, sample.m_vertexBinB);
	hkVector4 delta; delta.setSub4(sample.m_vertexAinA, bInA);
	sample.m_separatingNormalA(3) = delta.dot3(sample.m_separatingNormalA);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00959750 XB1.2.1 0x82887B20 PC1.2 0x007B1AE0 PC1.1 0x0084C710 PC1.0 0x0084C600 XB1.0 ?.
void hkCvxCvxDistByHeuristicSampling(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& aTb, hkCdVertex* pointsAinA, hkCdVertex* pointsBinB, hkGskOut& output)
{
	static const float axes[3][4] = { {1,0,0,0}, {0,1,0,0}, {0,0,1,0} };
	hkCvxCvxDistByHeuristicSamplingSample best, cand;
	best.m_separatingNormalA(3) = -HK_REAL_MAX;

	for (int i = 0; i < 3; i++)
	{
		hkVector4 d; memcpy(&d, axes[i], sizeof(d));
		hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, cand, d);
		if (cand.m_separatingNormalA(3) > best.m_separatingNormalA(3)) best = cand;
		d.setNeg4(d);
		hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, cand, d);
		if (cand.m_separatingNormalA(3) > best.m_separatingNormalA(3)) best = cand;
	}

	hkReal angle = 1.0f;
	do
	{
		angle *= 0.99f;
		const hkVector4& n = best.m_separatingNormalA;
		// Perpendicular from the two largest components (not n x axis: two of the cases flip its sign).
		int small = 0, j = 1, k = 2;
		hkReal smallest = hkMath::fabs(n(0));
		const hkReal a1 = hkMath::fabs(n(1));
		const hkReal a2 = hkMath::fabs(n(2));
		if (a1 < smallest) { j = 0; small = 1; smallest = a1; }
		if (a2 < smallest) { k = small; small = 2; }
		hkVector4 perp;
		perp(small) = 0.0f;
		perp(3) = 0.0f;
		perp(j) = n(k);
		perp(k) = -n(j);
		perp.normalize3();
		hkVector4 perp2; perp2.setCross(n, perp);
		// dir0p/dir0n/dir1p/dir1n, normalizeInv: Name src: TH1 PDB
		hkVector4 dir0p;
		hkVector4 dir0n;
		hkVector4 dir1p;
		hkVector4 dir1n;
		perp.mul4(angle);
		perp2.mul4(angle);
		dir0p.setAdd4(n, perp);
		dir0n.setSub4(n, perp);
		dir1p.setAdd4(n, perp2);
		dir1n.setSub4(n, perp2);
		hkSimdReal normalizeInv = dir0p.lengthInverse3();
		dir0p.mul4(normalizeInv);
		dir0n.mul4(normalizeInv);
		dir1p.mul4(normalizeInv);
		dir1n.mul4(normalizeInv);
		hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, cand, dir0p);
		if (cand.m_separatingNormalA(3) > best.m_separatingNormalA(3))
		{
			best = cand;
			continue;
		}
		hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, cand, dir0n);
		if (cand.m_separatingNormalA(3) > best.m_separatingNormalA(3))
		{
			best = cand;
		}
		else
		{
			hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, cand, dir1p);
			if (cand.m_separatingNormalA(3) > best.m_separatingNormalA(3))
			{
				best = cand;
			}
			else
			{
				hkCvxCvxDistByHeuristicSamplingPerformSample(shapeA, shapeB, aTb, cand, dir1n);
				if (cand.m_separatingNormalA(3) > best.m_separatingNormalA(3))
				{
					best = cand;
				}
				else
				{
					angle *= 0.5f;
				}
			}
		}
	} while (angle > 0.001f);

	*pointsAinA = best.m_vertexAinA;
	*pointsBinB = best.m_vertexBinB;
	output.m_normalInA = best.m_separatingNormalA;
	output.m_pointAinA = best.m_vertexAinA;
	double d = best.m_separatingNormalA(3);
	output.m_distance = (hkReal)d;
	output.m_featureWeight = 0.5f;
}
