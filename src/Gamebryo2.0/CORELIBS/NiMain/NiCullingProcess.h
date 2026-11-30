// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h).
#ifndef GAMEBRYO_NICULLINGPROCESS_H
#define GAMEBRYO_NICULLINGPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

class NiAVObject;
class NiCamera;
class NiGeometry;

// Type location src: OR PDB.
// CLASS NiCullingProcess. Name src: EXE
class NiCullingProcess
{
    friend class NiAVObject;
    friend class NiGeometry;
    friend class ShadowSceneLight;
    friend class TESWaterSystem;
protected:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070E1A0 XB1.2.1 0x825FEE18 PC1.2 0x008D98B0 PC1.1 0x007088F0 PC1.0 0x00708AD0 XB1.0 ?.
    void Append(NiGeometry& kVisible);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCamera(const NiCamera* a) { m_pkCamera = a; }
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070DF30 XB1.2.1 0x825FEAE0 PC1.2 0x008D9640 PC1.1 0x00708670 PC1.0 0x00708850 XB1.0 ?.
    NiCullingProcess(NiVisibleArray* pkVisibleSet = 0);
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070DFA0 XB1.2.1 0x825FEA60 PC1.2 0x008D96B0 PC1.1 0x007086D0 PC1.0 0x007088B0 XB1.0 ?.
    virtual ~NiCullingProcess();
    // Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0070E0A0 XB1.2.1 0x825FED30 PC1.2 0x008D97B0 PC1.1 0x00708800 PC1.0 0x007089E0 XB1.0 ?.
    virtual void Process(const NiCamera* pkCamera, NiAVObject* pkScene,
        NiVisibleArray* pkVisibleSet);
protected:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070DFB0 XB1.2.1 0x825FEBB8 PC1.2 0x008D96C0 PC1.1 0x007086E0 PC1.0 0x007088C0 XB1.0 ?.
    virtual void Process(NiAVObject* pkObject);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void AppendVirtual(NiGeometry*) {}
public:
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0070E040 XB1.2.1 0x825FECB8 PC1.2 0x008D9750 PC1.1 0x007087A0 PC1.0 0x00708980 XB1.0 ?.
    void SetFrustum(const NiFrustum& frustum);

protected:
    const bool m_bUseVirtualAppend;      // 04. Name src: Gamebryo 2.3.0.1
    NiVisibleArray* m_pkVisibleSet;      // 08. Name src: Gamebryo 2.3.0.1
    const NiCamera* m_pkCamera;          // 0C. Name src: Gamebryo 2.3.0.1
    NiFrustum m_kFrustum;               // 10. Name src: Gamebryo 2.3.0.1
    NiFrustumPlanes m_kPlanes;          // 2C. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVisibleSet(NiVisibleArray* visibleSet) { m_pkVisibleSet = visibleSet; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVisibleArray* GetVisibleSet() { return m_pkVisibleSet; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiCamera* GetCamera() const { return m_pkCamera; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiFrustum& GetFrustum() const { return m_kFrustum; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiFrustumPlanes& GetFrustumPlanes() const { return m_kPlanes; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool UsesVirtualAppend() const { return m_bUseVirtualAppend; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiFrustumPlanes* GetPlanes() { return &m_kPlanes; }
};

#endif
