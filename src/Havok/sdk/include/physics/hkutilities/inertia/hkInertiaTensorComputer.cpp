// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkutilities/inertia/hkinertiatensorcomputer.h).

#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/bvtree/hkBvTreeShape.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/convextranslate/hkConvexTranslateShape.h>
#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkcollide/shape/bv/hkBvShape.h>
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkutilities/inertia/hkInertiaTensorComputer.h>
#include <math.h>

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMassProperties& hkMassProperties::operator=(const hkMassProperties& other)
{
	m_volume = other.m_volume;
	m_mass = other.m_mass;
	m_centerOfMass = other.m_centerOfMass;
	m_inertiaTensor = other.m_inertiaTensor;
	return *this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMassElement::hkMassElement()
{
	m_transform.setIdentity();
}

void computeRecursiveShapeVolumeMassProperties(const hkShape* shape, const hkTransform& transform, hkMassProperties& massPropertiesOut);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B3550 XB1.2.1 ? PC1.2 0x0070B970 PC1.1 0x0075ADA0 PC1.0 0x0075ADE0 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(hkReal radius, hkReal mass, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}

	if (radius <= 0.0f)
	{
		return HK_FAILURE;
	}

	hkReal k = mass * radius * radius * 0.4f;

	result.m_inertiaTensor.setIdentity();

	result.m_inertiaTensor(0, 0) = k;
	result.m_inertiaTensor(1, 1) = k;
	result.m_inertiaTensor(2, 2) = k;

	result.m_centerOfMass.setZero4();
	result.m_volume = 4.0f / 3.0f * 3.14159265358979323846f * radius * radius * radius;
	result.m_mass = mass;

	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B35E0 XB1.2.1 ? PC1.2 0x0070BA00 PC1.1 0x0075AE30 PC1.0 0x0075AE70 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(const hkVector4& halfExtents, hkReal mass, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}

	hkReal x = halfExtents(0);
	hkReal y = halfExtents(1);
	hkReal z = halfExtents(2);

	hkReal k = mass * (1.0f / 3.0f);

	result.m_inertiaTensor.setIdentity();

	result.m_inertiaTensor(0, 0) = (y * y + z * z) * k;
	result.m_inertiaTensor(1, 1) = (x * x + z * z) * k;
	result.m_inertiaTensor(2, 2) = (x * x + y * y) * k;

	result.m_centerOfMass.setZero4();
	result.m_volume = x * y * z * 8.0f;
	result.m_mass = mass;

	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B36D0 XB1.2.1 ? PC1.2 0x0070BAF0 PC1.1 0x0075AF20 PC1.0 0x0075AF60 XB1.0 ?.
void hkInertiaTensorComputer::shiftInertiaToCom(hkVector4& shift, hkReal mass, hkMatrix3& inertia)
{
	inertia(0, 0) -= mass * (shift(1) * shift(1) + shift(2) * shift(2));
	inertia(1, 1) -= mass * (shift(2) * shift(2) + shift(0) * shift(0));
	inertia(2, 2) -= mass * (shift(0) * shift(0) + shift(1) * shift(1));
	inertia(0, 1) = inertia(1, 0) += mass * shift(0) * shift(1);
	inertia(1, 2) = inertia(2, 1) += mass * shift(1) * shift(2);
	inertia(2, 0) = inertia(0, 2) += mass * shift(2) * shift(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B3770 XB1.2.1 ? PC1.2 0x0070BB90 PC1.1 0x0075AFC0 PC1.0 0x0075B000 XB1.0 ?.
void hkInertiaTensorComputer::shiftInertiaFromCom(hkVector4& shift, hkReal mass, hkMatrix3& inertia)
{
	inertia(0, 0) += mass * (shift(1) * shift(1) + shift(2) * shift(2));
	inertia(1, 1) += mass * (shift(2) * shift(2) + shift(0) * shift(0));
	inertia(2, 2) += mass * (shift(0) * shift(0) + shift(1) * shift(1));
	inertia(0, 1) = inertia(1, 0) -= mass * shift(0) * shift(1);
	inertia(1, 2) = inertia(2, 1) -= mass * shift(1) * shift(2);
	inertia(2, 0) = inertia(0, 2) -= mass * shift(2) * shift(0);
}

// Type location src: inferred.
struct InternalInertiaTensorComputer
{
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B3850 XB1.2.1 0x827C2A38 PC1.2 0x0070BC70 PC1.1 0x0075B0A0 PC1.0 0x0075B0E0 XB1.0 ?.
    void compProjectionIntegrals(const hkVector4* v);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B3B50 XB1.2.1 0x827C2CF0 PC1.2 0x0070BF70 PC1.1 0x0075B3A0 PC1.0 0x0075B3E0 XB1.0 ?.
    void compFaceIntegrals(const hkVector4* v, const hkVector4& n);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B4020 XB1.2.1 0x827C3320 PC1.2 0x0070C440 PC1.1 0x0075B870 PC1.0 0x0075B8B0 XB1.0 ?.
    void compVolumeIntegrals(const hkGeometry* geometry, const hkVector4& shift);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B3D50 XB1.2.1 ? PC1.2 0x0070C170 PC1.1 0x0075B5A0 PC1.0 0x0075B5E0 XB1.0 ?.
    void computeInertialTensorInternal(
        hkReal mass, hkReal density, hkVector4& r, hkMatrix3& J);

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008B4350 XB1.2.1 ? PC1.2 0x0070C770 PC1.1 0x0075BBA0 PC1.0 0x0075BBE0 XB1.0 ?.
    static hkVector4 HK_CALL compShift(const hkGeometry* geometry);

    int A;  // Name src: FNV PDB
    int B;  // Name src: FNV PDB
    int C;  // Name src: FNV PDB

    hkReal P1, Pa, Pb, Paa, Pab, Pbb, Paaa, Paab, Pabb, Pbbb;  // Name src: FNV PDB
    hkReal Fa, Fb, Fc, Faa, Fbb, Fcc, Faaa, Fbbb, Fccc, Faab, Fbbc, Fcca;  // Name src: FNV PDB
    hkReal T0, T1[3], T2[3], TP[3];  // Name src: FNV PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __forceinline hkReal sqr(hkReal x)
    {
        return x * x;
    }

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __forceinline hkReal cube(hkReal x)
    {
        return x * x * x;
    }
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B3850 XB1.2.1 0x827C2A38 PC1.2 0x0070BC70 PC1.1 0x0075B0A0 PC1.0 0x0075B0E0 XB1.0 ?.
void InternalInertiaTensorComputer::compProjectionIntegrals(
    const hkVector4* v)
{
    hkReal a0, a1, da;
    hkReal b0, b1, db;
    hkReal a0_2, a0_3, a0_4, b0_2, b0_3, b0_4;
    hkReal a1_2, a1_3, b1_2, b1_3;
    hkReal C1, Ca, Caa, Caaa, Cb, Cbb, Cbbb;
    hkReal Cab, Kab, Caab, Kaab, Cabb, Kabb;
    int i;

    P1 = Pa = Pb = Paa = Pab = Pbb = Paaa = Paab = Pabb = Pbbb = 0.0f;

    for (i = 0; i < 3; i++)
    {
        a0 = v[i](A);
        b0 = v[i](B);

        a1 = v[(i + 1) % 3](A);
        b1 = v[(i + 1) % 3](B);

        da = a1 - a0;
        db = b1 - b0;
        a0_2 = a0 * a0; a0_3 = a0_2 * a0; a0_4 = a0_3 * a0;
        b0_2 = b0 * b0; b0_3 = b0_2 * b0; b0_4 = b0_3 * b0;
        a1_2 = a1 * a1; a1_3 = a1_2 * a1;
        b1_2 = b1 * b1; b1_3 = b1_2 * b1;

        C1 = a1 + a0;
        Ca = a1 * C1 + a0_2; Caa = a1 * Ca + a0_3;
        Caaa = a1 * Caa + a0_4;
        Cb = b1 * (b1 + b0) + b0_2; Cbb = b1 * Cb + b0_3;
        Cbbb = b1 * Cbb + b0_4;
        Cab = 3 * a1_2 + 2 * a1 * a0 + a0_2;
        Kab = a1_2 + 2 * a1 * a0 + 3 * a0_2;
        Caab = a0 * Cab + 4 * a1_3; Kaab = a1 * Kab + 4 * a0_3;
        Cabb = 4 * b1_3 + 3 * b1_2 * b0 + 2 * b1 * b0_2 + b0_3;
        Kabb = b1_3 + 2 * b1_2 * b0 + 3 * b1 * b0_2 + 4 * b0_3;

        P1 += db * C1;
        Pa += db * Ca;
        Paa += db * Caa;
        Paaa += db * Caaa;
        Pb += da * Cb;
        Pbb += da * Cbb;
        Pbbb += da * Cbbb;
        Pab += db * (b1 * Cab + b0 * Kab);
        Paab += db * (b1 * Caab + b0 * Kaab);
        Pabb += da * (a1 * Cabb + a0 * Kabb);
    }

    P1 /= 2.0f;
    Pa /= 6.0f;
    Paa /= 12.0f;
    Paaa /= 20.0f;
    Pb /= -6.0f;
    Pbb /= -12.0f;
    Pbbb /= -20.0f;
    Pab /= 24.0f;
    Paab /= 60.0f;
    Pabb /= -60.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B3B50 XB1.2.1 0x827C2CF0 PC1.2 0x0070BF70 PC1.1 0x0075B3A0 PC1.0 0x0075B3E0 XB1.0 ?.
void InternalInertiaTensorComputer::compFaceIntegrals(
    const hkVector4* v, const hkVector4& n)
{
    hkReal w;
    hkReal k1, k2, k3, k4;

    compProjectionIntegrals(v);

    w = -n(0) * v[0](0)
        - n(1) * v[0](1)
        - n(2) * v[0](2);

    k1 = 1 / n(C); k2 = k1 * k1; k3 = k2 * k1; k4 = k3 * k1;

    Fa = k1 * Pa;
    Fb = k1 * Pb;
    Fc = -k2 * (n(A) * Pa + n(B) * Pb + w * P1);

    Faa = k1 * Paa;
    Fbb = k1 * Pbb;
    Fcc = k3 * (sqr(n(A)) * Paa + 2 * n(A) * n(B) * Pab
        + sqr(n(B)) * Pbb
        + w * (2 * (n(A) * Pa + n(B) * Pb) + w * P1));

    Faaa = k1 * Paaa;
    Fbbb = k1 * Pbbb;
    Fccc = -k4 * (cube(n(A)) * Paaa
        + 3 * sqr(n(A)) * n(B) * Paab
        + 3 * n(A) * sqr(n(B)) * Pabb
        + cube(n(B)) * Pbbb
        + 3 * w * (sqr(n(A)) * Paa
        + 2 * n(A) * n(B) * Pab + sqr(n(B)) * Pbb)
        + w * w * (3 * (n(A) * Pa + n(B) * Pb) + w * P1));

    Faab = k1 * Paab;
    Fbbc = -k2 * (n(A) * Pabb + n(B) * Pbbb + w * Pbb);
    Fcca = k3 * (sqr(n(A)) * Paaa
        + 2 * n(A) * n(B) * Paab + sqr(n(B)) * Pabb
        + w * (2 * (n(A) * Paa + n(B) * Pab) + w * Pa));
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B3D50 XB1.2.1 ? PC1.2 0x0070C170 PC1.1 0x0075B5A0 PC1.0 0x0075B5E0 XB1.0 ?.
void InternalInertiaTensorComputer::computeInertialTensorInternal(
    hkReal mass, hkReal density, hkVector4& r, hkMatrix3& J)
{
    r(0) = T1[0] / T0;
    r(1) = T1[1] / T0;
    r(2) = T1[2] / T0;

    J(0, 0) = density * (T2[1] + T2[2]);
    J(1, 1) = density * (T2[2] + T2[0]);
    J(2, 2) = density * (T2[0] + T2[1]);
    J(0, 1) = J(1, 0) = -density * TP[0];
    J(1, 2) = J(2, 1) = -density * TP[1];
    J(2, 0) = J(0, 2) = -density * TP[2];

    J(0, 0) -= mass * (r(1) * r(1) + r(2) * r(2));
    J(1, 1) -= mass * (r(2) * r(2) + r(0) * r(0));
    J(2, 2) -= mass * (r(0) * r(0) + r(1) * r(1));
    J(0, 1) = J(1, 0) += mass * r(0) * r(1);
    J(1, 2) = J(2, 1) += mass * r(1) * r(2);
    J(2, 0) = J(0, 2) += mass * r(2) * r(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B3E60 XB1.2.1 0x827C3128 PC1.2 0x0070C280 PC1.1 0x0075B6B0 PC1.0 0x0075B6F0 XB1.0 ?.
hkResult hkInertiaTensorComputer::combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result)
{
	hkVector4 groupCenterOfMass;
	groupCenterOfMass.setZero4();
	hkReal groupMass = 0.0f;
	hkReal groupVolume = 0.0f;
	int i;
	for (i = 0; i < elements.getSize(); i++)
	{
		hkVector4 centerOfMassInCommon;
		centerOfMassInCommon.setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
		groupCenterOfMass.addMul4(elements[i].m_properties.m_mass, centerOfMassInCommon);
		groupMass += elements[i].m_properties.m_mass;
		groupVolume += elements[i].m_properties.m_volume;
	}
	if (groupMass <= 0.0f)
	{
		return HK_FAILURE;
	}
	groupCenterOfMass.setMul4(1.0f / groupMass, groupCenterOfMass);
	result.m_centerOfMass.getQuad() = groupCenterOfMass.getQuad();
	result.m_mass = groupMass;
	result.m_volume = groupVolume;
	result.m_inertiaTensor.setZero();
	for (i = 0; i < elements.getSize(); i++)
	{
		hkMatrix3 inertiaTensorInCommonSpace;
		inertiaTensorInCommonSpace.getColumn(0).getQuad() = elements[i].m_properties.m_inertiaTensor.getColumn(0).getQuad();
		inertiaTensorInCommonSpace.getColumn(1).getQuad() = elements[i].m_properties.m_inertiaTensor.getColumn(1).getQuad();
		inertiaTensorInCommonSpace.getColumn(2).getQuad() = elements[i].m_properties.m_inertiaTensor.getColumn(2).getQuad();
		inertiaTensorInCommonSpace.changeBasis(elements[i].m_transform.getRotation());
		hkVector4 shift;
		shift.setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
		shift.setSub4(shift, groupCenterOfMass);
		shiftInertiaFromCom(shift, elements[i].m_properties.m_mass, inertiaTensorInCommonSpace);
		result.m_inertiaTensor.add(inertiaTensorInCommonSpace);
	}
	return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B4020 XB1.2.1 0x827C3320 PC1.2 0x0070C440 PC1.1 0x0075B870 PC1.0 0x0075B8B0 XB1.0 ?.
void InternalInertiaTensorComputer::compVolumeIntegrals(
    const hkGeometry* geom, const hkVector4& shift)
{
    hkReal nx, ny, nz;
    int i;
    hkVector4 normal;
    hkVector4 verts[3];
    long numFaces;
    hkGeometry::Triangle tindices;
    hkVector4 sub1;
    hkVector4 sub2;
    numFaces = geom->m_triangles.getSize();
    hkReal area, invlength;

    T0 = T1[0] = T1[1] = T1[2]
        = T2[0] = T2[1] = T2[2]
        = TP[0] = TP[1] = TP[2] = 0;

    for (i = 0; i < numFaces; i++)
    {
        tindices = geom->m_triangles[i];
        verts[0].setAdd4(geom->m_vertices[tindices.m_a], shift);
        verts[1].setAdd4(geom->m_vertices[tindices.m_b], shift);
        verts[2].setAdd4(geom->m_vertices[tindices.m_c], shift);
        sub1.setSub4(verts[1], verts[0]);
        sub2.setSub4(verts[2], verts[0]);
        normal.setCross(sub1, sub2);

        area = normal.length3();

        if (area > 0)
        {
            invlength = 1.0f / area;
            normal.mul4(invlength);

            nx = hkMath::fabs(normal(0));
            ny = hkMath::fabs(normal(1));
            nz = hkMath::fabs(normal(2));
            if (nx > ny && nx > nz) C = 0;
            else C = (ny > nz) ? 1 : 2;
            A = (C + 1) % 3;
            B = (A + 1) % 3;

            compFaceIntegrals(verts, normal);

            T0 += normal(0) * ((A == 0) ? Fa : ((B == 0) ? Fb : Fc));

            T1[A] += normal(A) * Faa;
            T1[B] += normal(B) * Fbb;
            T1[C] += normal(C) * Fcc;
            T2[A] += normal(A) * Faaa;
            T2[B] += normal(B) * Fbbb;
            T2[C] += normal(C) * Fccc;
            TP[A] += normal(A) * Faab;
            TP[B] += normal(B) * Fbbc;
            TP[C] += normal(C) * Fcca;
        }
    }

    T1[0] /= 2; T1[1] /= 2; T1[2] /= 2;
    T2[0] /= 3; T2[1] /= 3; T2[2] /= 3;
    TP[0] /= 2; TP[1] /= 2; TP[2] /= 2;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008B4350 XB1.2.1 ? PC1.2 0x0070C770 PC1.1 0x0075BBA0 PC1.0 0x0075BBE0 XB1.0 ?.
hkVector4 HK_CALL InternalInertiaTensorComputer::compShift(const hkGeometry* geometry)
{
    const hkArray<hkVector4>& vertices = geometry->m_vertices;
    /* The target keeps the zero centre in XMM state and negates it once
       at the end (no early store through the result). */
    hkVector4 center;
    center.setZero4();

    hkVector4 minPoint;
    minPoint.setAll(3.402823466e+38f);
    hkVector4 maxPoint;
    maxPoint.setAll(-3.402823466e+38f);

    for (int i = 0; i < vertices.m_size; ++i)
    {
        minPoint.setMin4(vertices.m_data[i], minPoint);
        maxPoint.setMax4(vertices.m_data[i], maxPoint);
    }

    if (vertices.m_size != 0)
    {
        center.setAdd4(minPoint, maxPoint);
		center.mul4(0.5f);
    }
    hkVector4 shift;
    shift.setNeg4(center);
    return shift;
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008B3810 XB1.2.1 ? PC1.2 0x0070BC30 PC1.1 0x0075B060 PC1.0 0x0075B0A0 XB1.0 ?.
static void scaleMassProperties(hkReal scale, hkMassProperties& massProperties)
{
	massProperties.m_mass = massProperties.m_mass * scale;
	massProperties.m_inertiaTensor.mul(scale);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B43E0 XB1.2.1 0x827C37F8 PC1.2 0x0070C800 PC1.1 0x0075BC30 PC1.0 0x0075BC70 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeGeometryVolumeMassProperties(const hkGeometry* geometry, hkReal mass, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}
	hkVector4 shift = InternalInertiaTensorComputer::compShift(geometry);
	shift(3) = 0.0f;
	InternalInertiaTensorComputer computer;
	computer.compVolumeIntegrals(geometry, shift);
	result.m_volume = computer.T0;
	hkVector4 shiftedCenter;
	hkMatrix3 inertia;
	computer.computeInertialTensorInternal(mass, mass / result.m_volume, shiftedCenter, inertia);
	shiftedCenter.sub4(shift);
	result.m_centerOfMass.getQuad() = shiftedCenter.getQuad();
	result.m_inertiaTensor.getColumn(0).getQuad() = inertia.getColumn(0).getQuad();
	result.m_inertiaTensor.getColumn(1).getQuad() = inertia.getColumn(1).getQuad();
	result.m_inertiaTensor.getColumn(2).getQuad() = inertia.getColumn(2).getQuad();
	result.m_mass = mass;
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B4540 XB1.2.1 0x827C39B0 PC1.2 0x0070C960 PC1.1 0x0075BD90 PC1.0 0x0075BDD0 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeVertexHullVolumeMassProperties(const float* vertexIn, int striding, int numVertices, float mass, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}
	hkArray<hkVector4> verts;
	{
		const int cap = verts.getCapacity();
		if (cap < numVertices)
		{
			const int cap2 = cap + cap;
			const int newCapacity = (numVertices < cap2) ? cap2 : numVertices;
			hkArrayUtil::_reserve(&verts, newCapacity, sizeof(hkVector4));
		}
		verts.m_size = numVertices;
	}
	const float* ptr = vertexIn;
	for (int i = 0; i < numVertices; ++i)
	{
		verts[i](0) = ptr[0];
		verts[i](1) = ptr[1];
		verts[i](2) = ptr[2];
		ptr = reinterpret_cast<const float*>(reinterpret_cast<const char*>(ptr) + striding);
	}
	hkStridedVertices stridedVerts;
	stridedVerts.m_striding = sizeof(hkVector4);
	stridedVerts.m_numVertices = numVertices;
	stridedVerts.m_vertices = &verts[0](0);
	hkGeometry geometry;
	hkArray<hkVector4> planeEquations;
	hkGeometryUtility::createConvexGeometry(stridedVerts, geometry, planeEquations, HK_GEOM_CONVEXHULL_MODE_FAST);
	computeGeometryVolumeMassProperties(&geometry, mass, result);
	result.m_mass = mass;
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B4790 XB1.2.1 0x827C3B70 PC1.2 0x0070CBB0 PC1.1 0x0075BFE0 PC1.0 0x0075C020 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeCapsuleVolumeMassProperties(const hkVector4& startAxis, const hkVector4& endAxis, hkReal radius, hkReal mass, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}
	if (radius <= 0.0f)
	{
		return HK_FAILURE;
	}
	hkVector4 axis;
	axis.setSub4(endAxis, startAxis);
	hkReal height = axis.length3();
	hkTransform capsuleToLocal;
	if (height > 0.0f)
	{
		axis.normalize3();
		hkVector4 canonicalZ;
		canonicalZ.set(0, 0, 1);
		if (hkMath::fabs(axis.dot3(canonicalZ)) < 1 - 1e-5f)
		{
			hkVector4 rotAxis;
			rotAxis.setCross(canonicalZ, axis);
			rotAxis.normalize3();
			hkReal rotAngle = hkMath::acos(axis.dot3(canonicalZ));
			hkQuaternion q;
			q.setAxisAngle(rotAxis, rotAngle);
			capsuleToLocal.setRotation(q);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		capsuleToLocal.setIdentity();
	}
	{
		hkVector4 toCentre;
		toCentre.setAdd4(startAxis, endAxis);
		toCentre.mul4(0.5f);
		capsuleToLocal.setTranslation(toCentre);
	}
	const hkReal volumeOfCaps = 4.0f / 3.0f * 3.14159265358979323846f * radius * radius * radius;
	const hkReal volumeOfCylinder = HK_REAL_PI * radius * radius * height;
	const hkReal totalVolume = volumeOfCaps + volumeOfCylinder;
	const hkReal massOfCapsules = mass * volumeOfCaps / totalVolume;
	const hkReal massOfCylinder = mass * volumeOfCylinder / totalVolume;
	hkInplaceArray<hkMassElement, 3> elements;
	{
		hkMassElement cylinderElement;
		cylinderElement.m_transform = capsuleToLocal;
		cylinderElement.m_properties.m_centerOfMass.set(0, 0, 0);
		cylinderElement.m_properties.m_inertiaTensor.setIdentity();
		cylinderElement.m_properties.m_inertiaTensor(0, 0) = radius * radius * 0.25f + (height / 2 * height / 2) / 3.0f;
		cylinderElement.m_properties.m_inertiaTensor(1, 1) = cylinderElement.m_properties.m_inertiaTensor(0, 0);
		cylinderElement.m_properties.m_inertiaTensor(2, 2) = radius * radius * 0.5f;
		cylinderElement.m_properties.m_inertiaTensor.mul(massOfCylinder);
		cylinderElement.m_properties.m_centerOfMass.setZero4();
		cylinderElement.m_properties.m_volume = volumeOfCylinder;
		cylinderElement.m_properties.m_mass = massOfCylinder;
		elements.pushBack(cylinderElement);
	}
	hkMassElement topCapElement;
	{
		topCapElement.m_transform = capsuleToLocal;
		hkVector4 pos;
		pos.set(0, 0, (height / 2.0f));
		pos.setRotatedDir(capsuleToLocal.getRotation(), pos);
		pos.add4(topCapElement.m_transform.getTranslation());
		topCapElement.m_transform.setTranslation(pos);
		topCapElement.m_properties.m_centerOfMass.set(0, 0, 3.0f / 8.0f * radius);
		{
			hkMassProperties sphereResult;
			computeSphereVolumeMassProperties(radius, massOfCapsules, sphereResult);
			topCapElement.m_properties.m_inertiaTensor = sphereResult.m_inertiaTensor;
			topCapElement.m_properties.m_inertiaTensor.mul(0.5f);
			shiftInertiaToCom(topCapElement.m_properties.m_centerOfMass, massOfCapsules * 0.5f, topCapElement.m_properties.m_inertiaTensor);
		}
		topCapElement.m_properties.m_volume = volumeOfCaps * 0.5f;
		topCapElement.m_properties.m_mass = massOfCapsules * 0.5f;
		elements.pushBack(topCapElement);
	}
	hkMassElement bottomCapElement;
	{
		bottomCapElement.m_transform = capsuleToLocal;
		hkVector4 pos;
		pos.set(0, 0, -(height / 2.0f));
		pos.setRotatedDir(capsuleToLocal.getRotation(), pos);
		pos.add4(bottomCapElement.m_transform.getTranslation());
		bottomCapElement.m_transform.setTranslation(pos);
		bottomCapElement.m_properties.m_centerOfMass.set(0, 0, -3.0f / 8.0f * radius);
		{
			hkMassProperties sphereResult;
			computeSphereVolumeMassProperties(radius, massOfCapsules, sphereResult);
			bottomCapElement.m_properties.m_inertiaTensor = sphereResult.m_inertiaTensor;
			bottomCapElement.m_properties.m_inertiaTensor.mul(0.5f);
			shiftInertiaToCom(bottomCapElement.m_properties.m_centerOfMass, massOfCapsules * 0.5f, bottomCapElement.m_properties.m_inertiaTensor);
		}
		bottomCapElement.m_properties.m_volume = volumeOfCaps * 0.5f;
		bottomCapElement.m_properties.m_mass = massOfCapsules * 0.5f;
		elements.pushBack(bottomCapElement);
	}
	combineMassProperties(elements, result);
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B51C0 XB1.2.1 0x827C4358 PC1.2 0x0070D5E0 PC1.1 0x0075CA10 PC1.0 0x0075CA50 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeCylinderVolumeMassProperties(const hkVector4& startAxis, const hkVector4& endAxis, hkReal radius, hkReal mass, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}
	if (radius <= 0.0f)
	{
		return HK_FAILURE;
	}
	hkVector4 axis;
	axis.setSub4(endAxis, startAxis);
	hkReal height = axis.length3();
	hkTransform capsuleToLocal;
	if (height > 0.0f)
	{
		axis.normalize3();
		hkVector4 canonicalZ = hkTransform::getIdentity().getColumn(2);
		if (hkMath::fabs(axis.dot3(canonicalZ)) < 1 - 1e-5f)
		{
			hkVector4 rotAxis;
			rotAxis.setCross(canonicalZ, axis);
			rotAxis.normalize3();
			hkReal rotAngle = hkMath::acos(axis.dot3(canonicalZ));
			hkQuaternion q;
			q.setAxisAngle(rotAxis, rotAngle);
			capsuleToLocal.setRotation(q);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		return HK_FAILURE;
	}
	{
		hkVector4 toCentre;
		toCentre.setAdd4(startAxis, endAxis);
		toCentre.mul4(0.5f);
		capsuleToLocal.setTranslation(toCentre);
	}
	const hkReal volumeOfCylinder = HK_REAL_PI * radius * radius * height;
	const hkReal massOfCylinder = mass;
	hkInplaceArray<hkMassElement, 1> elements;
	{
		hkMassElement& cylinderElement = elements.expandOne();
		cylinderElement.m_transform = capsuleToLocal;
		cylinderElement.m_properties.m_centerOfMass.set(0, 0, 0);
		cylinderElement.m_properties.m_inertiaTensor.setIdentity();
		cylinderElement.m_properties.m_inertiaTensor(0, 0) = radius * radius * 0.25f + (height / 2 * height / 2) / 3.0f;
		cylinderElement.m_properties.m_inertiaTensor(1, 1) = cylinderElement.m_properties.m_inertiaTensor(0, 0);
		cylinderElement.m_properties.m_inertiaTensor(2, 2) = radius * radius * 0.5f;
		cylinderElement.m_properties.m_inertiaTensor.mul(massOfCylinder);
		cylinderElement.m_properties.m_centerOfMass.setZero4();
		cylinderElement.m_properties.m_volume = volumeOfCylinder;
		cylinderElement.m_properties.m_mass = massOfCylinder;
	}
	combineMassProperties(elements, result);
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B55D0 XB1.2.1 0x827C4718 PC1.2 0x0070D9F0 PC1.1 0x0075CE20 PC1.0 0x0075CE60 XB1.0 ?.
hkResult hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, hkReal mass, hkReal surfaceThickness, hkMassProperties& result)
{
	if (mass <= 0.0f)
	{
		return HK_FAILURE;
	}
	if (surfaceThickness < 0.0f)
	{
		return HK_FAILURE;
	}

	const hkReal minTwiceArea = 1e-5f;

	hkVector4 com;
	hkMatrix3 it;
	hkVector4 normal;
	{
		hkVector4 cb;
		hkVector4 ab;
		cb.setSub4(v2, v1);
		ab.setSub4(v0, v1);
		normal.setCross(cb, ab);
	}

	hkReal twiceArea = normal.length3();
	if (surfaceThickness < 1e-5f)
	{
		com = v0;
		com.add4(v1);
		com.add4(v2);
		com.setMul4(1.0f / 3.0f, com);

		hkReal Ixx = mass / 12.0f * (9.0f * (com(0) * com(0)) + v0(0) * v0(0) + v1(0) * v1(0) + v2(0) * v2(0));
		hkReal Iyy = mass / 12.0f * (9.0f * (com(1) * com(1)) + v0(1) * v0(1) + v1(1) * v1(1) + v2(1) * v2(1));
		hkReal Izz = mass / 12.0f * (9.0f * (com(2) * com(2)) + v0(2) * v0(2) + v1(2) * v1(2) + v2(2) * v2(2));
		hkReal Ixy = mass / 12.0f * (9.0f * (com(0) * com(1)) + v0(0) * v0(1) + v1(0) * v1(1) + v2(0) * v2(1));
		hkReal Ixz = mass / 12.0f * (9.0f * (com(0) * com(2)) + v0(0) * v0(2) + v1(0) * v1(2) + v2(0) * v2(2));
		hkReal Iyz = mass / 12.0f * (9.0f * (com(1) * com(2)) + v0(1) * v0(2) + v1(1) * v1(2) + v2(1) * v2(2));

		it(0, 0) = Iyy + Izz;
		it(1, 1) = Ixx + Izz;
		it(2, 2) = Ixx + Iyy;
		it(0, 1) = it(1, 0) = -Ixy;
		it(0, 2) = it(2, 0) = -Ixz;
		it(2, 1) = it(1, 2) = -Iyz;

		shiftInertiaToCom(com, mass, it);
	}
	else
	{
		if (twiceArea < minTwiceArea)
		{
			com = v0;
			com.add4(v1);
			com.add4(v2);
			com.setMul4(1.0f / 3.0f, com);

			hkReal rx = com(0);
			hkReal ry = com(1);
			hkReal rz = com(2);

			it(0, 0) = mass * (ry * ry + rz * rz);
			it(1, 1) = mass * (rx * rx + rz * rz);
			it(2, 2) = mass * (ry * ry + rx * rx);
			it(0, 1) = -mass * (ry * rx);
			it(1, 0) = -mass * (ry * rx);
			it(0, 2) = -mass * (rz * rx);
			it(2, 0) = -mass * (rz * rx);
			it(2, 1) = -mass * (ry * rz);
			it(1, 2) = -mass * (ry * rz);
		}
		else
		{
			normal.normalize3();

			hkInplaceArray<hkVector4, 6> verts;
			verts.setSize(6);

			verts[0] = v0;
			verts[1] = v0;
			verts[0].addMul4(surfaceThickness * 0.5f, normal);
			verts[1].addMul4(-surfaceThickness * 0.5f, normal);

			verts[2] = v1;
			verts[3] = v1;
			verts[2].addMul4(surfaceThickness * 0.5f, normal);
			verts[3].addMul4(-surfaceThickness * 0.5f, normal);

			verts[4] = v2;
			verts[5] = v2;
			verts[4].addMul4(surfaceThickness * 0.5f, normal);
			verts[5].addMul4(-surfaceThickness * 0.5f, normal);

			hkMassProperties properties;
			{
				hkGeometry triGeom;
				triGeom.m_vertices = verts;

				triGeom.m_triangles.expandBy(1)->set(0, 2, 4);
				triGeom.m_triangles.expandBy(1)->set(1, 5, 3);
				triGeom.m_triangles.expandBy(1)->set(0, 3, 2);
				triGeom.m_triangles.expandBy(1)->set(0, 1, 3);
				triGeom.m_triangles.expandBy(1)->set(1, 0, 4);
				triGeom.m_triangles.expandBy(1)->set(1, 4, 5);
				triGeom.m_triangles.expandBy(1)->set(2, 5, 4);
				triGeom.m_triangles.expandBy(1)->set(2, 3, 5);

				hkInertiaTensorComputer::computeGeometryVolumeMassProperties(&triGeom, mass, properties);
			}

			com = properties.m_centerOfMass;
			it = properties.m_inertiaTensor;
		}
	}

	result.m_mass = mass;
	result.m_inertiaTensor = it;
	result.m_centerOfMass = com;
	result.m_volume = twiceArea * 0.5f * surfaceThickness;

	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B6550 XB1.2.1 0x827C5680 PC1.2 0x0070E970 PC1.1 0x0075DDA0 PC1.0 0x0075DDE0 XB1.0 ?.
void hkInertiaTensorComputer::computeShapeVolumeMassProperties(const hkShape* shape, hkReal mass, hkMassProperties& result)
{
	hkMassElement element;

	element.m_properties.m_centerOfMass.setZero4();
	element.m_properties.m_inertiaTensor.setZero();
	element.m_properties.m_mass = 0.0f;
	element.m_properties.m_volume = 0.0f;
	element.m_transform.setIdentity();

	computeRecursiveShapeVolumeMassProperties(shape, element.m_transform, element.m_properties);

	if (element.m_properties.m_volume == 0.0f)
	{
		element.m_properties.m_centerOfMass.setZero4();
		element.m_properties.m_inertiaTensor.setZero();
		element.m_properties.m_mass = 0.0f;
		element.m_properties.m_volume = 0.0f;
		return;
	}

	hkReal scale = mass / element.m_properties.m_volume;
	element.m_properties.m_mass = element.m_properties.m_mass * scale;
	element.m_properties.m_inertiaTensor.mul(scale);

	result = element.m_properties;
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008B5E20 XB1.2.1 0x827C5010 PC1.2 0x0070E240 PC1.1 0x0075D670 PC1.0 0x0075D6B0 XB1.0 ?.
void computeRecursiveShapeVolumeMassProperties(const hkShape* shape, const hkTransform& transform, hkMassProperties& massPropertiesOut)
{
	hkMassProperties newMassProperties;

	switch (shape->getType())
	{
		case HK_SHAPE_SPHERE:
		{
			const hkSphereShape* sphereShape = static_cast<const hkSphereShape*>(shape);
			hkInertiaTensorComputer::computeSphereVolumeMassProperties(const_cast<hkSphereShape*>(sphereShape)->getRadius(), 1.0f, newMassProperties);
			break;
		}
		case HK_SHAPE_BOX:
		{
			const hkBoxShape* boxShape = static_cast<const hkBoxShape*>(shape);
			hkVector4 halfExtents = const_cast<hkBoxShape*>(boxShape)->getHalfExtents();
			hkInertiaTensorComputer::computeBoxVolumeMassProperties(halfExtents, 1.0f, newMassProperties);
			break;
		}
		case HK_SHAPE_CONVEX_VERTICES:
		{
			const hkConvexVerticesShape* cvs = static_cast<const hkConvexVerticesShape*>(shape);
			hkSphereRepShape::hkCollisionSpheresInfo info;
			cvs->getCollisionSpheresInfo(info);
			hkSphere* buffer = hkAllocateStack<hkSphere>(info.m_numSpheres);
			const hkSphere* spheres = cvs->getCollisionSpheres(buffer);
			hkInertiaTensorComputer::computeVertexHullVolumeMassProperties((float*)spheres, 16, info.m_numSpheres, 1.0f, newMassProperties);
			hkDeallocateStack(buffer);
			break;
		}
		case HK_SHAPE_TRIANGLE:
		{
			const hkTriangleShape* triangleShape = static_cast<const hkTriangleShape*>(shape);
			hkVector4 v0 = triangleShape->getVertex(0);
			hkVector4 v1 = triangleShape->getVertex(1);
			hkVector4 v2 = triangleShape->getVertex(2);
			hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(v0, v1, v2, 1.0f, const_cast<hkTriangleShape*>(triangleShape)->getRadius(), newMassProperties);
			break;
		}
		case HK_SHAPE_MULTI_RAY:
		{
			return;
		}
		case HK_SHAPE_BV:
		{
			const hkBvShape* bvShape = static_cast<const hkBvShape*>(shape);
			computeRecursiveShapeVolumeMassProperties(const_cast<hkBvShape*>(bvShape)->getChildShape(), transform, massPropertiesOut);
			return;
		}
		case HK_SHAPE_CONVEX_TRANSLATE:
		{
			const hkConvexTranslateShape* ts = static_cast<const hkConvexTranslateShape*>(shape);
			hkTransform tst; tst.setIdentity();
			tst.getTranslation() = ts->m_translation;
			hkTransform t; t.setMul(transform, tst);
			computeRecursiveShapeVolumeMassProperties(ts->m_childShape, t, massPropertiesOut);
			return;
		}
		case HK_SHAPE_CONVEX_TRANSFORM:
		{
			const hkConvexTransformShape* ts = static_cast<const hkConvexTransformShape*>(shape);
			hkTransform t;
			t.setMul(transform, ts->getTransform());
			computeRecursiveShapeVolumeMassProperties(ts->getChildShape(), t, massPropertiesOut);
			return;
		}
		case HK_SHAPE_TRANSFORM:
		{
			const hkTransformShape* ts = static_cast<const hkTransformShape*>(shape);
			hkTransform t;
			t.setMul(transform, const_cast<hkTransformShape*>(ts)->getTransform());
			computeRecursiveShapeVolumeMassProperties(const_cast<hkTransformShape*>(ts)->getChildShape(), t, massPropertiesOut);
			return;
		}
		case HK_SHAPE_MULTI_SPHERE:
		{
			const hkMultiSphereShape* multiSphere = static_cast<const hkMultiSphereShape*>(shape);
			for (int i = 0; i < multiSphere->getNumSpheres(); i++)
			{
				hkTransform t = transform;
				const hkVector4& sphere = multiSphere->getSpheres()[i];
				t.getTranslation().setTransformedPos(t, sphere);
				hkSphereShape sp(sphere(3));
				computeRecursiveShapeVolumeMassProperties(&sp, t, massPropertiesOut);
			}
			return;
		}
		case HK_SHAPE_TRIANGLE_COLLECTION:
		case HK_SHAPE_CONVEX_LIST:
		case HK_SHAPE_LIST:
		case HK_SHAPE_COLLECTION:
		case HK_SHAPE_BV_TREE:
		case HK_SHAPE_MOPP:
		{
			const hkShapeCollection* shapeContainer;
			if (shape->getType() == HK_SHAPE_BV_TREE || shape->getType() == HK_SHAPE_MOPP)
			{
				shapeContainer = const_cast<hkBvTreeShape*>(static_cast<const hkBvTreeShape*>(shape))->getShapeCollection();
			}
			else
			{
				shapeContainer = static_cast<const hkShapeCollection*>(shape);
			}
			{
				hkShapeCollection::ShapeBuffer buffer;
				for (hkShapeKey key = shapeContainer->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = shapeContainer->getNextKey(key))
				{
					const hkShape* childShape = shapeContainer->getChildShape(key, buffer);
					if (childShape != HK_NULL)
					{
						computeRecursiveShapeVolumeMassProperties(childShape, transform, massPropertiesOut);
					}
				}
			}
			return;
		}
		case HK_SHAPE_PLANE:
		{
			break;
		}
		case HK_SHAPE_CAPSULE:
		{
			const hkCapsuleShape* capsuleShape = static_cast<const hkCapsuleShape*>(shape);
			hkInertiaTensorComputer::computeCapsuleVolumeMassProperties(capsuleShape->getVertex(0), capsuleShape->getVertex(1), const_cast<hkCapsuleShape*>(capsuleShape)->getRadius(), 1.0f, newMassProperties);
			break;
		}
		case HK_SHAPE_CYLINDER:
		{
			const hkCylinderShape* cylinderShape = static_cast<const hkCylinderShape*>(shape);
			hkInertiaTensorComputer::computeCylinderVolumeMassProperties(cylinderShape->getVertex(0), cylinderShape->getVertex(1), cylinderShape->getCylinderRadius(), 1.0f, newMassProperties);
			break;
		}
		default:
		{
			return;
		}
	}

	if (newMassProperties.m_volume == 0.0f)
	{
		return;
	}

	scaleMassProperties(newMassProperties.m_volume / 1.0f, newMassProperties);

	{
		hkArray<hkMassElement> allElements;

		hkMassElement currentMassElement;
		currentMassElement.m_properties = massPropertiesOut;
		allElements.pushBack(currentMassElement);

		hkMassElement newMassElement;
		newMassElement.m_properties = newMassProperties;
		newMassElement.m_transform = transform;
		allElements.pushBack(newMassElement);
		hkInertiaTensorComputer::combineMassProperties(allElements, massPropertiesOut);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B3690 XB1.2.1 ? PC1.2 0x0070BAB0 PC1.1 0x0075AEE0 PC1.0 0x0075AF20 XB1.0 ?.

// FUNCTION PC1.2.1 0x008B3540 XB1.2.1 ? PC1.2 0x007ACB00 PC1.1 0x00758160 PC1.0 0x007A4020 XB1.0 ?.

/* Havok 3.1 hkGeometry (hkmath/basetypes/hkGeometry.h). */


// FUNCTION PC1.2.1 0x008B44A0 XB1.2.1 ? PC1.2 0x0070C8C0 PC1.1 0x0075BCF0 PC1.0 0x0075BD30 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B44C0 XB1.2.1 0x827C3900 PC1.2 0x0070C8E0 PC1.1 0x0075BD10 PC1.0 0x0075BD50 XB1.0 ?.
hkGeometry::~hkGeometry() {}
