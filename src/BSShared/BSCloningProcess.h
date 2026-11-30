// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSCloningProcess.h).
#ifndef BSSHARED_BSCLONINGPROCESS_H
#define BSSHARED_BSCLONINGPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Stack object used by the TES model-instancing code: the engine's 0x10-byte
// NiCloningProcess followed by a per-axis scale triple at +0x10.
// Type location src: OR PDB.
// CLASS BSCloningProcess. Name src: OR PDB
class BSCloningProcess : public NiCloningProcess
{
    friend class bhkBoxShape;
    friend class bhkCapsuleShape;
    friend class bhkConstraint;
    friend class bhkConvexTransformShape;
    friend class bhkConvexVerticesShape;
    friend class bhkCylinderShape;
    friend class bhkDashpotAction;
    friend class bhkMoppBvTreeShape;
    friend class bhkMultiSphereShape;
    friend class bhkNiTriStripsShape;
    friend class bhkPackedNiTriStripsShape;
    friend class bhkPlaneShape;
    friend class bhkRigidBody;
    friend class bhkRigidBodyT;
    friend class bhkSphereShape;
    friend class bhkSpringAction;
    friend class bhkTransformShape;
    friend class bhkTriangleShape;
    friend class hkBallAndSocketConstraintCinfo;
    friend class hkHingeConstraintCinfo;
    friend class hkLimitedHingeConstraintCinfo;
    friend class hkPointToPathConstraintCinfo;
    friend class hkPrismaticConstraintCinfo;
    friend class hkRagdollConstraintCinfo;
    friend class hkStiffSpringConstraintCinfo;
    friend class hkWheelConstraintCinfo;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478C80 XB1.2.1 ? PC1.2 0x00478AC0 PC1.1 0x00471B50 PC1.0 0x00471C10 XB1.0 ?.
    BSCloningProcess(float afScale)
    {
        Scale.x = Scale.y = Scale.z = afScale;
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScale(float afScale) { this->Scale.x = this->Scale.y = this->Scale.z = afScale; }
    // Name src: OR PDB
    void SetScale(NiPoint3&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QFull()
    {
        return Scale == NiPoint3::UNIT_ALL;
    }
    // Name src: OR PDB
    static bool QFull(NiCloningProcess&);

protected:
    NiPoint3 Scale;                                 // 10. Name src: OR PDB
};

#endif
