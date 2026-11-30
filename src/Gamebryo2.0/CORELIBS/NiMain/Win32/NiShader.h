// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h).
#ifndef GAMEBRYO_NISHADER_H
#define GAMEBRYO_NISHADER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

class name;
class NiGeometry;

// Type location src: OR PDB.
// CLASS NiShader. Name src: EXE
class NiShader : public NiRefObject
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007385B0 XB1.2.1 0x82629558 PC1.2 0x009007E0 PC1.1 0x00772DD0 PC1.0 0x00773070 XB1.0 ?.
    NiShader();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738600 XB1.2.1 0x826295B8 PC1.2 0x00900830 PC1.1 0x00772E20 PC1.0 0x007730C0 XB1.0 ?.
    virtual ~NiShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007385F0 XB1.2.1 ? PC1.2 0x00900820 PC1.1 0x00772E10 PC1.0 0x007730B0 XB1.0 ?.
    NiDeclareRootRTTI(NiShader);
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiNode* IsNode() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiGeometry* IsGeometry() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiTriBasedGeom* IsTriBasedGeom() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiParticles* IsParticlesGeom() { return 0; }
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* pkGeometry) { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual SInt32 GetShaderType() { return -1; }
    // Shared with NiExtraData::GetName.
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    const char* GetName() const;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00738630 XB1.2.1 0x82629628 PC1.2 0x00900860 PC1.1 0x00772E50 PC1.0 0x007730F0 XB1.0 ?.
    void SetName(const char* kName);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007386E0 XB1.2.1 0x82629768 PC1.2 0x00900920 PC1.1 0x00772ED0 PC1.0 0x00773170 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738720 XB1.2.1 ? PC1.2 0x00900960 PC1.1 0x00772F10 PC1.0 0x007731B0 XB1.0 ?.
    void SaveBinary(NiStream& kStream);
    // Shared with other getters of a field at 0x0C.
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    UInt32 GetImplementation() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006A2FC0 XB1.2.1 ? PC1.2 0x009008D0 PC1.1 F0x0068B350 PC1.0 F0x00668AE0 XB1.0 ?.
    void SetImplementation(UInt32 uiImplementation);

protected:
    char* m_pszName;                    // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiImplementation;          // 0C. Name src: Gamebryo 1.2.2.6

public:
    enum { DEFAULT_IMPLEMENTATION = 0xFFFFFFFF };
    // Type location src: OR PDB.
    enum Platform
        {
            NISHADER_DX8        = 0x00000001,
            NISHADER_DX9        = 0x00000002,
            NISHADER_XBOX       = 0x00000004,
            NISHADER_AGNOSTIC   = NISHADER_DX8 | NISHADER_DX9 | NISHADER_XBOX
        };
};

#endif
