// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBoxBoxManifold.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_BOXBOX_HKBOXBOXMANIFOLD_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_CONVEXAGENT_BOXBOX_HKBOXBOXMANIFOLD_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
// Type location src: inferred.
class hkFeatureContactPoint
{
public:
	hkUint8 m_featureIdA;  // +0x0. Name src: inferred
	hkUint8 m_featureIdB;  // +0x1. Name src: inferred
	hkContactPointId m_contactPointId;  // Name src: inferred
};
class hkCdBody;
struct hkProcessCollisionOutput;
struct hkCollisionInput;
#define HK_BOXBOX_MANIFOLD_MAX_POINTS 8
// Type location src: TDU PDB.
class hkBoxBoxManifold
{
	public:
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkBoxBoxManifold );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00936420 XB1.2.1 0x8285F690 PC1.2 0x0078E740 PC1.1 0x00829350 PC1.0 0x008292D0 XB1.0 ?.
		hkBoxBoxManifold();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00936460 XB1.2.1 ? PC1.2 0x0078E780 PC1.1 0x00829390 PC1.0 0x00829310 XB1.0 ?.
		int addPoint( const hkCdBody& bodyA, const hkCdBody& bodyB, hkFeatureContactPoint& fcp );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x009363C0 XB1.2.1 ? PC1.2 0x0078E6E0 PC1.1 0x008292F0 PC1.0 0x00829270 XB1.0 ?.
		void removePoint( int index );
		inline int getNumPoints();
		inline hkFeatureContactPoint& operator[]( int index );
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline hkBool findInManifold( const hkFeatureContactPoint& fcp );
		inline hkBool isComplete();
		// Name src: TDU PDB; checkCompleteness 0x009365A0.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline void setComplete( hkBool complete );
		inline hkBool hasNoPointsLeft();
	public:
		hkFeatureContactPoint m_contactPoints[HK_BOXBOX_MANIFOLD_MAX_POINTS];  // Name src: inferred
		hkUchar  m_faceVertexFeatureCount;  // Name src: inferred
		hkUchar  m_numPoints;  // Name src: inferred
		hkBool m_isComplete;  // Name src: inferred
		hkBool m_manifoldNormalInitialized;  // Name src: inferred
		hkUint32 m_manifoldNormalB;  // Name src: inferred
		hkVector4 m_manifoldNormalA;  // Name src: inferred
		hkVector4 m_manifoldNormalInB;  // +0x40. : the manifold normal in B space. Name src: inferred
};
// Name src: TDU PDB; checkCompleteness 0x009365A0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkBoxBoxManifold::setComplete(hkBool complete)
{
	m_isComplete = complete;
}
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkBoxBoxManifold::findInManifold(const hkFeatureContactPoint& fcp)
{
	for (int i = m_numPoints - 1; i >= 0; i--)
	{
		if (m_contactPoints[i].m_featureIdA == fcp.m_featureIdA && m_contactPoints[i].m_featureIdB == fcp.m_featureIdB)
		{
			return true;
		}
	}
	return false;
}
#endif
