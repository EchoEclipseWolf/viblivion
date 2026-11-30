// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshEmitter.h).
#ifndef GAMEBRYO_NIPSYSMESHEMITTER_H
#define GAMEBRYO_NIPSYSMESHEMITTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiGeometry;
class NiTriBasedGeom;
class NiSkinInstance;

// Type location src: OR PDB.
// CLASS NiPSysMeshEmitter. Name src: EXE
class NiPSysMeshEmitter : public NiPSysEmitter
{
    friend class Precipitation;
public:
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum MeshEmissionType
    {
        NI_EMIT_FROM_VERTICES,
        NI_EMIT_FROM_FACE_CENTER,
        NI_EMIT_FROM_EDGE_CENTER,
        NI_EMIT_FROM_FACE_SURFACE,
        NI_EMIT_FROM_EDGE_SURFACE,
        NI_EMIT_MAX
    };
    // Type location src: OR PDB.
    enum InitialVelocityType
    {
        NI_VELOCITY_USE_NORMALS = 0,
        NI_VELOCITY_USE_RANDOM,
        NI_VELOCITY_USE_DIRECTION,
        NI_VELOCITY_MAX
    };

    // Type location src: FNV PDB.
    // CLASS NiSkinnedEmitterData. Name src: Gamebryo 1.2.2.6
    class NiSkinnedEmitterData : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 0x0074A750 XB1.2.1 ? PC1.2 0x0090FE10 PC1.1 0x0075FDE0 PC1.0 0x0075FD10 XB1.0 ?.
        __declspec(nothrow) NiSkinnedEmitterData();
        // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
        // FUNCTION PC1.2.1 0x0074A2D0 XB1.2.1 0x826445A0 PC1.2 0x0090F990 PC1.1 0x0075F950 PC1.0 0x0075F880 XB1.0 ?.
        bool CreatePartition(NiGeometry* pkGeom);
        NiPointer<NiSkinPartition> m_spSkinPartition;  // Name src: Gamebryo 1.2.2.6
    };

protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074ACC0 XB1.2.1 0x82644F38 PC1.2 0x00910180 PC1.1 0x007600E0 PC1.0 0x007601E0 XB1.0 ?.
    __declspec(nothrow) NiPSysMeshEmitter();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074AD20 XB1.2.1 0x82644FC8 PC1.2 0x009101E0 PC1.1 0x00760180 PC1.0 0x00760280 XB1.0 ?.
    NiDeclareRTTI;
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void ComputeInitialPositionAndVelocity(
        NiPoint3& kPosition, NiPoint3& kVelocity);

    void AddGeometryEmitter(NiGeometry* pkGeomEmitter);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPrecacheAttributes(NiGeometry* pkObj);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSkinnedEmitterDataCount() { return m_kSkinnedEmitterData.GetEffectiveSize(); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinnedEmitterData* GetSkinnedEmitterData(UInt32 index)
    {
        return index < GetSkinnedEmitterDataCount() ? m_kSkinnedEmitterData.GetAt(index).m_pObject : 0;
    }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetGeometryEmitterCount()
    {
        return m_kGeomEmitterArray.GetEffectiveSize();
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometry* GetGeometryEmitter(UInt32 index)
    {
        if (index < GetGeometryEmitterCount())
            return m_kGeomEmitterArray.GetAt(index).m_pObject;
        return 0;
    }

protected:
    void CopyMembers(NiPSysMeshEmitter* dest, NiCloningProcess& cloning);
    bool EmitFromVertex(NiGeometry* pkGeomEmitter, NiPoint3& kPosition,
        NiPoint3& kVelocity);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0074AE30 XB1.2.1 0x82645370 PC1.2 0x009102F0 PC1.1 0x00760290 PC1.0 0x00760390 XB1.0 ?.
    bool EmitFromEdge(NiGeometry* pkGeomEmitter, NiPoint3& kPosition,
        NiPoint3& kVelocity);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0074BCD0 XB1.2.1 0x82646B90 PC1.2 0x00911190 PC1.1 0x00760F60 PC1.0 0x00761060 XB1.0 ?.
    bool EmitFromFace(NiGeometry* pkGeomEmitter, NiPoint3& kPosition,
        NiPoint3& kVelocity);
    bool EmitFromSkinnedVertex(NiSkinnedEmitterData* pkSkinEmitterData, NiGeometry* pkGeomEmitter,
        NiPoint3& kPosition, NiPoint3& kVelocity);
    bool EmitFromSkinnedFace(NiSkinnedEmitterData* pkSkinEmitterData, NiGeometry* pkGeomEmitter,
        NiPoint3& kPosition, NiPoint3& kVelocity);
    bool EmitFromSkinnedEdge(NiSkinnedEmitterData* pkSkinEmitterData, NiGeometry* pkGeomEmitter,
        NiPoint3& kPosition, NiPoint3& kVelocity);
    void DeformBySkin(NiPoint3& kVert, NiPoint3& kNormal, NiTriBasedGeom* pkGeom,
        NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPart, unsigned int uiWhichIndex);
    void TransformIntoCoordinateSpace(NiAVObject* geometry,
        NiPoint3& position, NiPoint3& velocity);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    InitialVelocityType GetInitialVelocityType() { return m_eInitVelocityType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitialVelocityType(InitialVelocityType v) { m_eInitVelocityType = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MeshEmissionType GetMeshEmissionType() { return m_eEmissionType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMeshEmissionType(MeshEmissionType v) { m_eEmissionType = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetEmitAxis() { return m_kEmitAxis; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitAxis(const NiPoint3& v) { m_kEmitAxis = v; }
protected:
    NiTArray<NiPointer<NiGeometry> > m_kGeomEmitterArray; // 50. Name src: Gamebryo 1.2.2.6
    NiTArray<NiPointer<NiSkinnedEmitterData> > m_kSkinnedEmitterData; // 60. Name src: Gamebryo 1.2.2.6
    InitialVelocityType m_eInitVelocityType; // 70. Name src: Gamebryo 1.2.2.6
    MeshEmissionType m_eEmissionType;           // 74. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kEmitAxis;                       // 78. Name src: Gamebryo 1.2.2.6
public:
    typedef NiPointer<NiSkinnedEmitterData> NiSkinnedEmitterDataPtr;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetGeometryEmitterArrayCount();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAllGeometryEmitters();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveGeometryEmitter(unsigned int uiWhichEmitter);

protected:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void TransformIntoSkinnedCoordinateSpace(NiSkinInstance* pkSkin,
            NiPoint3& kPosition, NiPoint3& kVelocity);
public:
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiPSysMeshEmitter::GetGeometryEmitterArrayCount()
{
    return m_kGeomEmitterArray.GetSize();
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysMeshEmitter::RemoveAllGeometryEmitters()
{
    m_kGeomEmitterArray.RemoveAll();
    m_kSkinnedEmitterData.RemoveAll();
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysMeshEmitter::RemoveGeometryEmitter(
    unsigned int uiWhichEmitter)
{
    if (uiWhichEmitter < GetGeometryEmitterCount())
    {
        m_kGeomEmitterArray.RemoveAtAndFill(uiWhichEmitter);
        m_kSkinnedEmitterData.RemoveAtAndFill(uiWhichEmitter);
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysMeshEmitter::TransformIntoSkinnedCoordinateSpace(
    NiSkinInstance* pkSkin, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    NiAVObject* pkRoot = pkSkin->GetRootParent();
    if (pkRoot)
    {
        NiTransform kEmitter = pkRoot->GetWorldTransform();
        NiTransform kPSys = m_pkTarget->GetWorldTransform();
        NiTransform kInvPSys;
        kPSys.Invert(kInvPSys);
        NiTransform kEmitterToPSys = kInvPSys * kEmitter;

        // Update position.
        kPosition = kEmitterToPSys * kPosition;
        
        // Update velocity
        if (m_eInitVelocityType == NI_VELOCITY_USE_DIRECTION)
        {
            // Emit along a specific axis relative to the emitter
            NiPoint3 kDirection = kEmitterToPSys.m_Rotate * m_kEmitAxis;
            float fSpeed = m_fSpeed + m_fSpeedVar * (NiUnitRandom() - 0.5f);
            kDirection.Unitize();
            kVelocity = kDirection * fSpeed;
        }

    }

}

#endif
