// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticles.h).
#ifndef GAMEBRYO_NIPARTICLES_H
#define GAMEBRYO_NIPARTICLES_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiObject;

class NiRenderer;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiParticles. Name src: EXE
class NiParticles : public NiGeometry
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741FC0 XB1.2.1 0x8260B8A0 PC1.2 0x008FB3B0 PC1.1 0x007716A0 PC1.0 0x00771900 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741FA0 XB1.2.1 0x82628EC0 PC1.2 0x008FB390 PC1.1 0x00771670 PC1.0 0x007718D0 XB1.0 ?.
    NiParticles();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00741F90 XB1.2.1 0x82628F70 PC1.2 0x008FB370 PC1.1 0x00771660 PC1.0 0x007718C0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual NiParticles* IsParticlesGeom() { return this; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742130 XB1.2.1 0x82628FE8 PC1.2 0x008FB490 PC1.1 0x007717D0 PC1.0 0x00771A70 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00722700 XB1.2.1 ? PC1.2 F0x008EE020 PC1.1 0x00771690 PC1.0 0x007718F0 XB1.0 ?.
    void CopyMembers(NiParticles* dest, NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007178F0 XB1.2.1 ? PC1.2 F0x008E3240 PC1.1 F0x00771700 PC1.0 F0x0072C350 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717900 XB1.2.1 ? PC1.2 F0x008E3250 PC1.1 F0x00771710 PC1.0 F0x0072C360 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717910 XB1.2.1 ? PC1.2 F0x008FB410 PC1.1 F0x00771720 PC1.0 F0x0072C370 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00717920 XB1.2.1 ? PC1.2 F0x008EE030 PC1.1 F0x00771730 PC1.0 F0x0072C380 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00722710 XB1.2.1 ? PC1.2 F0x008FB420 PC1.1 F0x00771740 PC1.0 F0x0072C390 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00742060 XB1.2.1 0x8260B938 PC1.2 F0x008E32A0 PC1.1 F0x0072C080 PC1.0 0x007719A0 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* pkParentState);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742020 XB1.2.1 0x82629048 PC1.2 0x008FB430 PC1.1 0x00771770 PC1.0 0x00771960 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* pkRenderer);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007421B0 XB1.2.1 0x826290D8 PC1.2 0x008FB510 PC1.1 0x00771850 PC1.0 0x00771AF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00742110 XB1.2.1 0x82628FD0 PC1.2 0x008FB470 PC1.1 0x007717B0 PC1.0 0x00771A50 XB1.0 ?.
    virtual void CalculateConsistency(bool bTool = false);
    // FUNCTION PC1.2.1 F0x00722850 XB1.2.1 ? PC1.2 F0x008EE170 PC1.1 F0x007414F0 PC1.0 F0x00741680 XB1.0 ?.
    virtual ~NiParticles();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetRadii();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiQuaternion* GetRotations();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetSizes();
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* NiParticles::GetRadii()
{
    NiParticlesData* pkData =
        NiSmartPointerCast(NiParticlesData,m_spModelData);
    return pkData->GetRadii();
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiQuaternion* NiParticles::GetRotations()
{
    NiParticlesData* pkData =
        NiSmartPointerCast(NiParticlesData,m_spModelData);
    return pkData->GetRotations();
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* NiParticles::GetSizes()
{
    NiParticlesData* pkData =
        NiSmartPointerCast(NiParticlesData,m_spModelData);
    return pkData->GetSizes();
}

#endif
