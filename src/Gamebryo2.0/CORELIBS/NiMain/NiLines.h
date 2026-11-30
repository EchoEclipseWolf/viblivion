// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLines.h).
#ifndef GAMEBRYO_NILINES_H
#define GAMEBRYO_NILINES_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLinesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiRenderer;

class NiCloningProcess;

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiLines. Name src: EXE
class NiLines : public NiGeometry
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717890 XB1.2.1 ? PC1.2 0x008E31E0 PC1.1 0x0072BFE0 PC1.0 0x0072C2F0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLines();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007177E0 XB1.2.1 0x8260B818 PC1.2 0x008E3130 PC1.1 0x0072BF40 PC1.0 0x0072C250 XB1.0 ?.
    NiLines(UInt16 usVertices, NiPoint3* pkVertex, NiColorA* pkColor,
        NiPoint2* pkTexture, UInt16 usNumTextureSets,
        NiGeometryData::DataFlags eNBTMethod, UInt8* pkFlags);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00717880 XB1.2.1 0x8260B928 PC1.2 0x008E31D0 PC1.1 0x0072BFD0 PC1.0 0x0072C2E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717970 XB1.2.1 0x8260BA58 PC1.2 0x008E3350 PC1.1 0x0072C130 PC1.0 0x0072C400 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007178F0 XB1.2.1 0x82617B68 PC1.2 0x008E3240 PC1.1 0x00771700 PC1.0 0x0072C350 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717900 XB1.2.1 0x8260B908 PC1.2 0x008E3250 PC1.1 0x00771710 PC1.0 0x0072C360 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717910 XB1.2.1 0x8260B910 PC1.2 0x008FB410 PC1.1 0x00771720 PC1.0 0x0072C370 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717920 XB1.2.1 0x8260B918 PC1.2 0x008EE030 PC1.1 0x00771730 PC1.0 0x0072C380 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722710 XB1.2.1 0x8260B920 PC1.2 0x008FB420 PC1.1 0x00771740 PC1.0 0x0072C390 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007179F0 XB1.2.1 0x8260BB48 PC1.2 0x008E33D0 PC1.1 0x0072C1B0 PC1.0 0x0072C480 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717930 XB1.2.1 0x8260BAB8 PC1.2 0x008E3260 PC1.1 0x0072C040 PC1.0 0x0072C3C0 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* pkRenderer);
    // FUNCTION PC1.2.1 F0x00722850 XB1.2.1 ? PC1.2 F0x008EE170 PC1.1 F0x007414F0 PC1.0 F0x00741680 XB1.0 ?.
    virtual ~NiLines();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00742060 XB1.2.1 ? PC1.2 0x008E32A0 PC1.1 0x0072C080 PC1.0 F0x007719A0 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* pkParentState);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiLines* pkDest, NiCloningProcess& kCloning);
};

#endif
