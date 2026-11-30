// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h).
#ifndef GAMEBRYO_NIPSYSDATA_H
#define GAMEBRYO_NIPSYSDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiCloningProcess;

class NiObject;

class NiParticleInfo;

class NiStream;

// Type location src: OR PDB.
// CLASS NiPSysData. Name src: EXE
class NiPSysData : public NiParticlesData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00759C50 XB1.2.1 0x8264DD30 PC1.2 0x0091F290 PC1.1 0x007AD390 PC1.0 0x007AD440 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007597F0 XB1.2.1 0x8264DB30 PC1.2 0x0091EE30 PC1.1 0x007ACED0 PC1.0 0x007ACF80 XB1.0 ?.
    __declspec(nothrow) NiPSysData();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00759820 XB1.2.1 0x8264DEA0 PC1.2 0x0091EE60 PC1.1 0x007ACF30 PC1.0 0x007ACFE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00759D80 XB1.2.1 0x8264E2C0 PC1.2 0x0091F3C0 PC1.1 0x007AD4C0 PC1.0 0x007AD590 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00759DE0 XB1.2.1 0x8264E330 PC1.2 0x0091F420 PC1.1 0x007AD520 PC1.0 0x007AD5F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FDC0 XB1.2.1 0x8264DDA8 PC1.2 0x008EB740 PC1.1 0x00731780 PC1.0 0x007AD480 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FDD0 XB1.2.1 0x8260D488 PC1.2 0x008EB750 PC1.1 0x00731790 PC1.0 0x007AD490 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00759FF0 XB1.2.1 0x8264E5B0 PC1.2 0x0091F630 PC1.1 0x007AD710 PC1.0 0x007AD7E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00759C90 XB1.2.1 0x8264DDB0 PC1.2 0x0091F2D0 PC1.1 0x007AD3D0 PC1.0 0x007AD4A0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075A0E0 XB1.2.1 0x8264E6C8 PC1.2 0x0091F720 PC1.1 0x007AD7F0 PC1.0 0x007AD8C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00759860 XB1.2.1 0x8264DBD0 PC1.2 0x0091EEA0 PC1.1 0x007ACF70 PC1.0 0x007AD020 XB1.0 ?.
    virtual void RemoveParticle(UInt16 usParticle);
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_usActive -> m_usActiveVertices).
    // FUNCTION PC1.2.1 0x007598C0 XB1.2.1 0x8264DC60 PC1.2 0x0091EF00 PC1.1 0x007ACFC0 PC1.0 0x007AD070 XB1.0 ?.
    virtual void ResolveAddedParticles();
    // FUNCTION PC1.2.1 0x00759830 XB1.2.1 0x8264DB80 PC1.2 0x0091EE70 PC1.1 0x007ACF40 PC1.0 0x007ACFF0 XB1.0 ?.
    virtual ~NiPSysData();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiParticleInfo* GetParticleInfo() { return m_pkParticleInfo; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetRotationSpeeds() { return m_pfRotationSpeeds; }
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074ED40 XB1.2.1 ? PC1.2 0x009141C0 PC1.1 - PC1.0 - XB1.0 ?.
    inline UInt16 AddParticle()
    {
        if (m_usNumAddedParticles == 0)
        {
            m_usAddedParticlesBase = m_usActive;
            if (m_usActive + m_usNumAddedParticles < m_usVertices)
                return static_cast<UInt16>(m_usActive +
                    m_usNumAddedParticles++);
        }
        else if (m_usAddedParticlesBase + m_usNumAddedParticles <
            m_usVertices)
        {
            return static_cast<UInt16>(m_usAddedParticlesBase +
                m_usNumAddedParticles++);
        }
        return INVALID_PARTICLE;
    }
    // GLOBAL PC1.2.1 0x00A877E8 XB1.2.1 ? PC1.2 0x00A9F850 PC1.1 0x00A5A364 PC1.0 0x00A497FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const UInt16 INVALID_PARTICLE;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearAllParticles()
    {
        SetActiveVertexCount(0);
        m_usNumAddedParticles = 0;
        m_usAddedParticlesBase = 0;
    }

protected:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00759940 XB1.2.1 0x8264DF20 PC1.2 0x0091EF80 PC1.1 0x007AD030 PC1.0 0x007AD0E0 XB1.0 ?.
    void CopyMembers(NiPSysData* dest, NiCloningProcess& cloning);

    NiParticleInfo* m_pkParticleInfo;    // 5C. Name src: Gamebryo 1.2.2.6
    float* m_pfRotationSpeeds;           // 60. Name src: Gamebryo 2.3.0.1
    UInt16 m_usNumAddedParticles;        // 64. Name src: Gamebryo 1.2.2.6
    UInt16 m_usAddedParticlesBase;       // 66. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Replace(NiParticleInfo* pkParticleInfo);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceRotationSpeeds(float* pfRotationSpeeds);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetMaxNumParticles() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetNumParticles() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetData(NiParticleInfo* pkParticleInfo);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotationSpeedsData(float* pfRotationSpeeds);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysData::Replace(
    NiParticleInfo* pkParticleInfo)
{
    delete[] m_pkParticleInfo;
    m_pkParticleInfo = pkParticleInfo;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysData::ReplaceRotationSpeeds(float* pfRotationSpeeds)
{
    delete[] m_pfRotationSpeeds;
    m_pfRotationSpeeds = pfRotationSpeeds;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiPSysData::GetMaxNumParticles() const
{
    return m_usVertices;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiPSysData::GetNumParticles() const
{
    return m_usActive;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysData::SetData(
    NiParticleInfo* pkParticleInfo)
{
    m_pkParticleInfo = pkParticleInfo;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysData::SetRotationSpeedsData(float* pfRotationSpeeds)
{
    m_pfRotationSpeeds = pfRotationSpeeds;
}

#endif
