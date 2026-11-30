// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/box/hkboxshape.h).

#include <string.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/hkCdVertex.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkVector4Util.h>
/* the eight box corner sign patterns, w = 0 for vertices and w = 1 for the sphere representation; whole constants
   so the hkVector4 copies below are emitted as static data */
static const hkQuadReal hkBoxSign_ppp0 = {  1.0f,  1.0f,  1.0f, 0.0f };
static const hkQuadReal hkBoxSign_npp0 = { -1.0f,  1.0f,  1.0f, 0.0f };
static const hkQuadReal hkBoxSign_pnp0 = {  1.0f, -1.0f,  1.0f, 0.0f };
static const hkQuadReal hkBoxSign_nnp0 = { -1.0f, -1.0f,  1.0f, 0.0f };
static const hkQuadReal hkBoxSign_ppn0 = {  1.0f,  1.0f, -1.0f, 0.0f };
static const hkQuadReal hkBoxSign_npn0 = { -1.0f,  1.0f, -1.0f, 0.0f };
static const hkQuadReal hkBoxSign_pnn0 = {  1.0f, -1.0f, -1.0f, 0.0f };
static const hkQuadReal hkBoxSign_nnn0 = { -1.0f, -1.0f, -1.0f, 0.0f };
static const hkQuadReal hkBoxSign_ppp1 = {  1.0f,  1.0f,  1.0f, 1.0f };
static const hkQuadReal hkBoxSign_npp1 = { -1.0f,  1.0f,  1.0f, 1.0f };
static const hkQuadReal hkBoxSign_pnp1 = {  1.0f, -1.0f,  1.0f, 1.0f };
static const hkQuadReal hkBoxSign_nnp1 = { -1.0f, -1.0f,  1.0f, 1.0f };
static const hkQuadReal hkBoxSign_ppn1 = {  1.0f,  1.0f, -1.0f, 1.0f };
static const hkQuadReal hkBoxSign_npn1 = { -1.0f,  1.0f, -1.0f, 1.0f };
static const hkQuadReal hkBoxSign_pnn1 = {  1.0f, -1.0f, -1.0f, 1.0f };
static const hkQuadReal hkBoxSign_nnn1 = { -1.0f, -1.0f, -1.0f, 1.0f };
// GLOBAL PC1.2.1 0x00A99C50 XB1.2.1 ? PC1.2 0x00A7DB30 PC1.1 0x00A569D0 PC1.0 0x00A45E70 XB1.0 ? hkBoxVertexSigns. Name src: Havok 3.1
extern const hkVector4 hkBoxVertexSigns[8] =
{
	hkBoxSign_ppp0,
	hkBoxSign_npp0,
	hkBoxSign_pnp0,
	hkBoxSign_nnp0,
	hkBoxSign_ppn0,
	hkBoxSign_npn0,
	hkBoxSign_pnn0,
	hkBoxSign_nnn0,
};
// GLOBAL PC1.2.1 0x00A99CD0 XB1.2.1 ? PC1.2 0x00A7DBB0 PC1.1 0x00A56A50 PC1.0 0x00A45EF0 XB1.0 ? hkBoxSphereSigns. Name src: Havok 3.1
extern const hkVector4 hkBoxSphereSigns[8] =
{
	hkBoxSign_ppp1,
	hkBoxSign_npp1,
	hkBoxSign_pnp1,
	hkBoxSign_nnp1,
	hkBoxSign_ppn1,
	hkBoxSign_npn1,
	hkBoxSign_pnn1,
	hkBoxSign_nnn1,
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDFE0 XB1.2.1 ? PC1.2 0x007262B0 PC1.1 0x0079F150 PC1.0 0x0079F3C0 XB1.0 ?.
hkBoxShape::hkBoxShape(const hkVector4& halfExtents, hkReal radius)
    : hkConvexShape(radius)
{
    /* plain-data copy: the target moves the extents as four dwords */
    memcpy(&m_halfExtents, &halfExtents, sizeof(m_halfExtents));
    m_halfExtents(3) = m_halfExtents(0) < m_halfExtents(1) ? m_halfExtents(0) : m_halfExtents(1);
    m_halfExtents(3) = m_halfExtents(2) < m_halfExtents(3) ? m_halfExtents(2) : m_halfExtents(3);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDF00 XB1.2.1 ? PC1.2 0x007261D0 PC1.1 F0x00412350 PC1.0 0x0079F2E0 XB1.0 ?.
hkShapeType hkBoxShape::getType() const { return HK_SHAPE_BOX; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDEE0 XB1.2.1 0x827E38D8 PC1.2 0x007261B0 PC1.1 0x0079F060 PC1.0 0x0079F2C0 XB1.0 ?.
void hkBoxShape::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("BoxShape", hkStatisticsCollector::MEMORY_SHARED, this);
    return collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDF10 XB1.2.1 ? PC1.2 0x007261E0 PC1.1 0x0079F080 PC1.0 0x0079F2F0 XB1.0 ?.
void hkBoxShape::getCollisionSpheresInfo(hkSphereRepShape::hkCollisionSpheresInfo& info) const
{
    info.m_numSpheres = 8;
    info.m_useBuffer = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE090 XB1.2.1 ? PC1.2 0x00726360 PC1.1 0x0079F1F0 PC1.0 0x0079F470 XB1.0 ?.
void hkBoxShape::getSupportingVertex(
    const hkVector4& direction, hkCdVertex& vertexOut) const
{
    vertexOut.getQuad() = m_halfExtents.getQuad();
    hkVector4Util::mulSigns4(vertexOut, direction);
    vertexOut.setInt24W(
        static_cast<hkUint32>(_mm_movemask_ps(vertexOut.getQuad())) & 7);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE0D0 XB1.2.1 ? PC1.2 0x007263A0 PC1.1 0x0079F230 PC1.0 0x0079F4B0 XB1.0 ?.
void hkBoxShape::convertVertexIdsToVertices(
    const hkUint16* ids, int count, hkCdVertex* verticesOut) const
{
    for (int i = count - 1; i >= 0; --i)
    {
        verticesOut->setMul4(m_halfExtents, hkBoxVertexSigns[*ids]);
        verticesOut->setInt24W(*ids);
        ++verticesOut;
        ++ids;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE060 XB1.2.1 ? PC1.2 0x00726330 PC1.1 0x0079F1C0 PC1.0 0x0079F440 XB1.0 ?.
void hkBoxShape::getAabb(
    const hkTransform& localToWorld,
    float tolerance,
    hkAabb& out) const
{
    const float extraRadius = tolerance + m_radius;
    hkAabbUtil::calcAabb(localToWorld, m_halfExtents, extraRadius, out);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CDF30 XB1.2.1 ? PC1.2 0x00726200 PC1.1 0x0079F0A0 PC1.0 0x0079F310 XB1.0 ?.
void HK_CALL hkAabbUtil::calcAabb(const hkTransform& vertexArray, const hkVector4& numVertices, hkReal striding, hkAabb& aabbOut)
{
    hkVector4 he2; he2.setBroadcast(numVertices, 2);
    hkVector4 transformedZ; transformedZ.setMul4(he2, vertexArray.getRotation().getColumn(2));
    transformedZ.setAbs4(transformedZ);
    hkVector4 extra; extra.setAll3(striding);
    transformedZ.add4(extra);
    hkVector4 he1; he1.setBroadcast(numVertices, 1);
    hkVector4 transformedY; transformedY.setMul4(he1, vertexArray.getRotation().getColumn(1));
    transformedY.setAbs4(transformedY);
    hkVector4 he0; he0.setBroadcast(numVertices, 0);
    hkVector4 transformedX; transformedX.setMul4(he0, vertexArray.getRotation().getColumn(0));
    transformedX.setAbs4(transformedX);
    hkVector4 maximum;
    maximum.setAdd4(transformedX, transformedY);
    maximum.add4(transformedZ);

    hkVector4 minimum;
    minimum.setNeg4(maximum);
    minimum.add4(vertexArray.getTranslation());
    aabbOut.m_max.setAdd4(maximum, vertexArray.getTranslation());
    aabbOut.m_min = minimum;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE130 XB1.2.1 ? PC1.2 0x00726400 PC1.1 0x0079F290 PC1.0 0x0079F510 XB1.0 ?.
const hkSphere* hkBoxShape::getCollisionSpheres(
    hkSphere* sphereBuffer) const
{
    /* four-dword copy (the target moves x,y,z,w through integer registers, then overwrites w) */
    hkVector4 sphereExtent;
    memcpy(&sphereExtent, &m_halfExtents, sizeof(sphereExtent));
    sphereExtent(3) = m_radius;
    int pairCount = 4;
    int sphereIndex = 0;
    hkSphere* oddSphere = sphereBuffer + 1;
    do
    {
        hkVector4 evenProduct;
        evenProduct.setMul4(sphereExtent, hkBoxSphereSigns[sphereIndex]);
        hkVector4 oddProduct;
        oddProduct.setMul4(sphereExtent, hkBoxSphereSigns[sphereIndex + 1]);
        sphereBuffer[sphereIndex].getPositionAndRadius().getQuad() = evenProduct.getQuad();
        oddSphere->getPositionAndRadius().getQuad() = oddProduct.getQuad();
        sphereIndex += 2;
        oddSphere += 2;
    } while (--pairCount);
    return sphereBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE1B0 XB1.2.1 0x827E3C28 PC1.2 0x00726480 PC1.1 0x0079F310 PC1.0 0x0079F590 XB1.0 ?.
hkBool hkBoxShape::castRay(
    const hkShapeRayCastInput& input,
    hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcBox", HK_NULL);

    hkVector4 extent;
    hkVector4 radius4; radius4.setAll(m_radius);
    extent.setAdd4(m_halfExtents, radius4);
    hkVector4 negativeExtent;
    negativeExtent.setNeg4(extent);

    const int startMax =
        (extent.compareLessThanEqual4(input.m_from) & HK_VECTOR3_COMPARE_MASK_XYZ);
    const int startMin =
        input.m_from.compareLessThanEqual4(negativeExtent) & HK_VECTOR3_COMPARE_MASK_XYZ;
    const int endMax =
        extent.compareLessThanEqual4(input.m_to) & HK_VECTOR3_COMPARE_MASK_XYZ;
    const int endMin =
        input.m_to.compareLessThanEqual4(negativeExtent) & HK_VECTOR3_COMPARE_MASK_XYZ;

    if ((startMax & endMax) == 0)
    {
        if ((startMin & endMin) == 0)
        {
            if ((startMax | startMin) != 0)
                goto ray_intersects_box;
        }
    }
    HK_TIMER_END();
    return hkBool(false);

ray_intersects_box:

    hkVector4 entryNormal;
    const int axisBits[3] = { 1, 2, 4 };
    float normalSign = 1.0f;
    int touchedMask = startMax | endMax;
    int enteringMask = startMax;
    float entryFraction = 0.0f;
    float exitFraction = output.m_hitFraction;
    int remainingSides = 1;
    do
    {
        for (int axis = 2; axis >= 0; --axis)
        {
            // bit local + shared offset local: keeps the single byte-offset
            // induction (ecx) for axisBits/from/to/negativeExtent/entryNormal
            // and loads negativeExtent(axis) once (80% -> exact).
            const int bit = axisBits[axis];
            if ((bit & touchedMask) == 0)
                continue;

            const float offset = negativeExtent(axis);
            const float startDistance = normalSign * input.m_from(axis) + offset;
            const float endDistance = normalSign * input.m_to(axis) + offset;
            const float fraction =
                startDistance / (startDistance - endDistance);

            if ((bit & enteringMask) != 0)
            {
                if (fraction >= entryFraction)
                {
                    entryFraction = fraction;
                    entryNormal.getQuad() = _mm_setzero_ps();
                    entryNormal(axis) = normalSign;
                }
            }
            else if (!(exitFraction < fraction))
            {
                exitFraction = fraction;
            }

            if (exitFraction < entryFraction)
            {
                HK_TIMER_END();
                return hkBool(false);
            }
        }

        normalSign = -1.0f;
        touchedMask = startMin | endMin;
        enteringMask = startMin;
    }
    while (--remainingSides >= 0);

    output.m_normal.getQuad() = entryNormal.getQuad();
    output.m_shapeKey = 0xffffffffu;
    output.m_hitFraction = entryFraction;
    HK_TIMER_END();
    return hkBool(true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE050 XB1.2.1 ? PC1.2 0x00726320 PC1.1 F0x00806700 PC1.0 0x0079F430 XB1.0 ?.
void hkBoxShape::getFirstVertex(hkVector4& v) const
{
    v.getQuad() = m_halfExtents.getQuad();
}
