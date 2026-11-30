// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/inertia/hkInertiaTensorComputer.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_INERTIA_HKINERTIATENSORCOMPUTER_H
#define HK_SDK_PHYSICS_HKUTILITIES_INERTIA_HKINERTIATENSORCOMPUTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkConstraintInstance;
struct hkGeometry;
struct hkMassElement;
struct hkMassProperties;
// Type location src: inferred.
struct hkMassProperties
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMassProperties();
    hkMassProperties& operator=(const hkMassProperties& other);
    float m_volume;  // +0x0. Name src: OR PDB
    float m_mass;  // +0x4. Name src: OR PDB
    hkVector4 m_centerOfMass;  // +0x10. Name src: OR PDB
    hkMatrix3 m_inertiaTensor;  // +0x20. Name src: OR PDB
};


/* hkMassElement: formerly an inferred header; the PDBs list only hkinertiatensorcomputer.h in inertia/ */
// Type location src: inferred.
struct hkMassElement
{
    hkMassElement(const hkMassProperties&, const hkTransform&);
    hkMassElement();
    hkMassProperties m_properties;  // +0x0. Name src: OR PDB
    hkTransform m_transform;  // +0x50. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMassProperties::hkMassProperties()
{
	m_volume = 0.0f;
	m_mass = 0.0f;
	m_centerOfMass.setZero4();
	m_inertiaTensor.setZero();
}
class hkRigidBody;
class hkRigidBodyCinfo;
class hkShape;

// Type location src: OR PDB.
// CLASS hkInertiaTensorComputer. Name src: TDU PDB
class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float, float, hkMassProperties&);
    static hkResult computeBoxVolumeMassProperties(const hkVector4&, float, hkMassProperties&);
    static hkResult computeCapsuleVolumeMassProperties(const hkVector4&, const hkVector4&, float, float, hkMassProperties&);
    static hkResult computeTriangleSurfaceMassProperties(const hkVector4&, const hkVector4&, const hkVector4&, float, float, hkMassProperties&);
    static hkResult computeCylinderVolumeMassProperties(const hkVector4&, const hkVector4&, float, float, hkMassProperties&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B4540 XB1.2.1 0x827C39B0 PC1.2 0x0070C960 PC1.1 0x0075BD90 PC1.0 0x0075BDD0 XB1.0 ?.
    static hkResult computeVertexHullVolumeMassProperties(const float*, int, int, float, hkMassProperties&);
    static hkResult computeGeometryVolumeMassProperties(const hkGeometry*, float, hkMassProperties&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B3E60 XB1.2.1 0x827C3128 PC1.2 0x0070C280 PC1.1 0x0075B6B0 PC1.0 0x0075B6F0 XB1.0 ?.
    static hkResult combineMassProperties(const hkArray<hkMassElement>&, hkMassProperties&);
    static void computeShapeVolumeMassProperties(const hkShape*, float, hkMassProperties&);
    static void shiftInertiaToCom(hkVector4&, float, hkMatrix3&);
    static void shiftInertiaFromCom(hkVector4&, float, hkMatrix3&);
};


#endif
