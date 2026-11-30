// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h).
#ifndef GAMEBRYO_NIFRUSTUMPLANES_H
#define GAMEBRYO_NIFRUSTUMPLANES_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

class NiFrustum;
class NiTransform;

// CLASS NiFrustumPlanes. Name src: Gamebryo 2.3.0.1
class NiCamera;
// Type location src: OR PDB.
class NiFrustumPlanes
{
    friend bool NodeInFrustum(NiNode* apNode, UInt32 apCamera);
public:
    enum { NEAR_PLANE, FAR_PLANE, LEFT_PLANE, RIGHT_PLANE, TOP_PLANE,
        BOTTOM_PLANE, MAX_PLANES };
    enum { ALL_PLANES_SET = 0x3F };
protected:
    NiPlane m_akCullingPlanes[MAX_PLANES];  // Name src: Gamebryo 2.3.0.1
    UInt32 m_uiActivePlanes;  // Name src: Gamebryo 2.3.0.1

public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0047DCA0 XB1.2.1 ? PC1.2 0x0047DAD0 PC1.1 0x00476360 PC1.0 0x004763F0 XB1.0 ?.
    NiFrustumPlanes() { m_uiActivePlanes = ALL_PLANES_SET; }

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPlane& GetPlane(UInt32 plane) const { return m_akCullingPlanes[plane]; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlane(UInt32 plane, const NiPlane& value) { m_akCullingPlanes[plane] = value; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPlaneActive(UInt32 plane) const { return (m_uiActivePlanes & (1u << plane)) != 0; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsAnyPlaneActive() const { return m_uiActivePlanes != 0; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool AreAllPlanesActive() const { return m_uiActivePlanes == ALL_PLANES_SET; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void EnablePlane(UInt32 plane) { m_uiActivePlanes |= 1u << plane; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DisablePlane(UInt32 plane) { m_uiActivePlanes &= ~(1u << plane); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void EnableAllPlanes() { m_uiActivePlanes = ALL_PLANES_SET; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DisableAllPlanes() { m_uiActivePlanes = 0; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetActivePlaneState() const { return m_uiActivePlanes; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActivePlaneState(UInt32 state) { m_uiActivePlanes = state; }
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00717A40 XB1.2.1 0x8260C380 PC1.2 0x008E3420 PC1.1 0x0072C200 PC1.0 0x0072C4D0 XB1.0 ?.
    void Set(const NiFrustum& kFrust, const NiTransform& kXform);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00718200 XB1.2.1 ? PC1.2 0x008E3BE0 PC1.1 0x0072C880 PC1.0 0x0072CB50 XB1.0 ?.
    void Set(const NiCamera& kCam);
};

#endif
