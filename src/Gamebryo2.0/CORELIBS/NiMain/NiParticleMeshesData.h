// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshesData.h).
#ifndef GAMEBRYO_NIPARTICLEMESHESDATA_H
#define GAMEBRYO_NIPARTICLEMESHESDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiNode;

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiParticleMeshesData. Name src: EXE
class NiParticleMeshesData : public NiParticlesData
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740460 XB1.2.1 0x8263B2E8 PC1.2 0x0090C830 PC1.1 0x007E5CD0 PC1.0 0x007E5B40 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740040 XB1.2.1 0x8263AE98 PC1.2 0x0090C410 PC1.1 0x007E58E0 PC1.0 0x007E5750 XB1.0 ?.
    NiParticleMeshesData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00740030 XB1.2.1 ? PC1.2 0x0090C400 PC1.1 0x007E58D0 PC1.0 0x007E5740 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740010 XB1.2.1 0x8263AC48 PC1.2 0x0090C3E0 PC1.1 0x007E58B0 PC1.0 0x007E5720 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007404D0 XB1.2.1 0x8263B328 PC1.2 0x0090C8A0 PC1.1 0x007E5D30 PC1.0 0x007E5BA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740530 XB1.2.1 0x8263AD58 PC1.2 0x0090C900 PC1.1 0x007E5D90 PC1.0 0x007E5C00 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740560 XB1.2.1 0x8263ADC0 PC1.2 0x0090C930 PC1.1 0x007E5DC0 PC1.0 0x007E5C30 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740580 XB1.2.1 0x8263AE10 PC1.2 0x0090C950 PC1.1 0x007E5DE0 PC1.0 0x007E5C50 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x007405D0 XB1.2.1 0x8263B3C8 PC1.2 0x0090C9A0 PC1.1 0x007E5E30 PC1.0 0x007E5CA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007401C0 XB1.2.1 0x8263AC80 PC1.2 0x0090C590 PC1.1 0x007E5A40 PC1.0 0x007E58B0 XB1.0 ?.
    virtual void SetActiveVertexCount(UInt16 usActive);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x00740240 XB1.2.1 0x8263AFA8 PC1.2 0x0090C610 PC1.1 0x007E5AB0 PC1.0 0x007E5920 XB1.0 ?.
    virtual void RemoveParticle(UInt16 usParticle);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740110 XB1.2.1 0x8263AF00 PC1.2 0x0090C4E0 PC1.1 0x007E59A0 PC1.0 0x007E5810 XB1.0 ?.
    virtual ~NiParticleMeshesData();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetContainerNode() const { return m_spParticleMeshes; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetNeedPropertyEffectUpdate() const
    {
        return m_bNeedsPropertyEffectUpdate;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNeedPropertyEffectUpdate(bool value)
    {
        m_bNeedsPropertyEffectUpdate = value;
    }
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x007403B0 XB1.2.1 ? PC1.2 0x0090C780 PC1.1 0x007E5C20 PC1.0 0x007E5A90 XB1.0 ?.
    void UpdateParticles();

protected:
    NiPointer<NiNode> m_spParticleMeshes; // 5C. Name src: Gamebryo 1.2.2.6
    bool m_bNeedsPropertyEffectUpdate;    // 60. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetMeshAt(unsigned int uiIndex) const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiParticleMeshesData::GetMeshAt(unsigned int uiIndex)
    const
{
    return m_spParticleMeshes->GetAt(uiIndex);
}

#endif
