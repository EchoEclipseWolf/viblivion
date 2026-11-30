// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstraintDrawer.obj).
/* Havok 3.1 hkConstraintDrawer: common state and helpers of the per-constraint visual-debugger drawers. Size 0xD0, 16-byte aligned:
   scalars +0x00..+0x18, positions/pivots +0x20..+0x5F, body rotations +0x60/+0x90, primitive drawer +0xC0 (ctor 0x94CEF0).
   Name src: Havok 5.1; 3.1 values from the ctor. */
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKCONSTRAINTDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKCONSTRAINTDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPrimitiveDrawer.h>

class hkConstraintInstance;
class hkDebugDisplayHandler;

HK_CLASSALIGN16(class) hkConstraintDrawer
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB, hkConstraintDrawer)
    hkConstraintDrawer();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setLineLength(hkReal lineLength) { m_lineLength = lineLength; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setArcRadius(hkReal arcRadius) { m_arcRadius = arcRadius; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setNumSegments(int numSegments) { m_numSegments = numSegments; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setPivotSize(hkReal size) { m_pivotSize = size; }
    void drawPivots(int tag);
    void drawBodyFrames(int tag);
    void updateCommonParameters(hkConstraintInstance* constraint, hkTransform& refLocalToWorld, hkTransform& attLocalToWorld);

    hkReal m_lineLength;   // +0x00
    hkReal m_arcRadius;    // +0x04
    hkReal m_pivotSize;    // +0x08
    hkReal m_arrowSize;    // +0x0C
    hkReal m_coneSize;     // +0x10
    hkReal m_planeSize;    // +0x14
    int m_numSegments;     // +0x18
    hkVector4 m_bodyAWPos;    // +0x20
    hkVector4 m_bodyBWPos;    // +0x30
    hkVector4 m_bodyAWPivot;  // +0x40
    hkVector4 m_bodyBWPivot;  // +0x50
    hkRotation m_RA;          // +0x60
    hkRotation m_RB;          // +0x90
    hkPrimitiveDrawer m_primitiveDrawer;  // +0xC0
};

#endif
