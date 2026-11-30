// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkAabbUtil.obj).

#include <hkcollide/util/hkAabbUtil.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B8800 XB1.2.1 ? PC1.2 0x00710BB0 PC1.1 0x0076C4F0 PC1.0 0x0076C7F0 XB1.0 ?.
void hkAabbUtil::calcAabb(const hkReal* vertexArray, int numVertices, int striding, hkAabb& aabbOut)
{
	aabbOut.m_min(0) = vertexArray[0];
	aabbOut.m_min(1) = vertexArray[1];
	aabbOut.m_min(2) = vertexArray[2];
	aabbOut.m_min(3) = 0.0f;
	aabbOut.m_max.getQuad() = aabbOut.m_min.getQuad();

	const char* vertex = reinterpret_cast<const char*>(vertexArray);
	for (int i = 0; i < numVertices; ++i)
	{
		const float* value = reinterpret_cast<const float*>(vertex);
		aabbOut.m_max(0) = hkMath::max2(aabbOut.m_max(0), value[0]);
		aabbOut.m_max(1) = hkMath::max2(aabbOut.m_max(1), value[1]);
		aabbOut.m_max(2) = hkMath::max2(aabbOut.m_max(2), value[2]);
		aabbOut.m_min(0) = hkMath::min2(aabbOut.m_min(0), value[0]);
		aabbOut.m_min(1) = hkMath::min2(aabbOut.m_min(1), value[1]);
		aabbOut.m_min(2) = hkMath::min2(aabbOut.m_min(2), value[2]);
		vertex += striding;
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F00E0 XB1.2.1 ? PC1.2 0x00748310 PC1.1 0x007D6B30 PC1.0 0x007D6AF0 XB1.0 ?.
void HK_CALL hkAabbUtil::calcAabb(const hkTransform& localToWorld, const hkVector4& halfExtents, const hkVector4& center, hkReal extraRadius, hkAabb& aabbOut)
{
    hkVector4 he2; he2.setBroadcast3clobberW(halfExtents, 2);
    hkVector4 transformedZ; transformedZ.setMul4(he2, localToWorld.getRotation().getColumn(2));
    transformedZ.setAbs4(transformedZ);
    hkVector4 extra; extra.setAll3(extraRadius);
    transformedZ.add4(extra);
    hkVector4 he1; he1.setBroadcast3clobberW(halfExtents, 1);
    hkVector4 transformedY; transformedY.setMul4(he1, localToWorld.getRotation().getColumn(1));
    transformedY.setAbs4(transformedY);
    hkVector4 he0; he0.setBroadcast3clobberW(halfExtents, 0);
    hkVector4 transformedX; transformedX.setMul4(he0, localToWorld.getRotation().getColumn(0));
    transformedX.setAbs4(transformedX);
    hkVector4 maximum;
    maximum.setAdd4(transformedX, transformedY);
    maximum.add4(transformedZ);

    hkVector4 cx; cx.setBroadcast(center, 0);
    hkVector4 cy; cy.setBroadcast(center, 1);
    hkVector4 cz; cz.setBroadcast(center, 2);
    hkVector4 temp; temp.setMul4(localToWorld.getRotation().getColumn(2), cz);
    temp.add4(localToWorld.getTranslation());
    hkVector4 ty; ty.setMul4(localToWorld.getRotation().getColumn(1), cy);
    hkVector4 tx; tx.setMul4(localToWorld.getRotation().getColumn(0), cx);
    tx.add4(ty);
    temp.setAdd4(tx, temp);
    hkVector4 minimum;
    minimum.setNeg4(maximum);
    minimum.add4(temp);
    aabbOut.m_max.setAdd4(maximum, temp);
    aabbOut.m_min = minimum;
}
