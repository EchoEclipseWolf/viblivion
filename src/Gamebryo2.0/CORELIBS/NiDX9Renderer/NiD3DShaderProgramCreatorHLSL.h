// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreatorHLSL.h).
#ifndef GAMEBRYO_NID3DSHADERPROGRAMCREATORHLSL_H
#define GAMEBRYO_NID3DSHADERPROGRAMCREATORHLSL_H

#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Types.h"

class NiD3DVertexShader;
class NiD3DPixelShader;

// Type location src: FNV PDB.
// CLASS NiD3DShaderProgramCreatorHLSL. Name src: EXE
class NiD3DShaderProgramCreatorHLSL : public NiD3DShaderProgramCreator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual unsigned int GetShaderCreationFlags() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 F0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    virtual void SetShaderCreationFlags(unsigned int uiFlags);
    virtual NiD3DVertexShader* CreateVertexShaderFromFile(const char*, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool = false);
    virtual NiD3DVertexShader* CreateVertexShaderFromBuffer(const void*, UInt32, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool = false);
    virtual NiD3DPixelShader* CreatePixelShaderFromFile(const char*,
        const char*, const char*, const char*);
    virtual NiD3DPixelShader* CreatePixelShaderFromBuffer(const void*, UInt32,
        const char*, const char*, const char*);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00781070 XB1.2.1 0x825E54E8 PC1.2 0x008C2120 PC1.1 0x006E5ED0 PC1.0 0x006E6030 XB1.0 ?.
    virtual bool RecreateVertexShader(NiD3DVertexShader* pkVertexShader);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00781100 XB1.2.1 0x825E55E8 PC1.2 0x008C21B0 PC1.1 0x006E5F60 PC1.0 0x006E60C0 XB1.0 ?.
    virtual bool RecreatePixelShader(NiD3DPixelShader* pkPixelShader);

protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00781170 XB1.2.1 0x825E56A8 PC1.2 0x008C2220 PC1.1 0x006E5FD0 PC1.0 0x006E6130 XB1.0 ?.
    bool LoadShaderCodeFromFile(const char* pcFileName,
        const char* pcEntryPoint, const char* pcShaderTarget, void*& pvCode,
        unsigned int& uiCodeSize, LPD3DXCONSTANTTABLE& pkConstantTable);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00781350 XB1.2.1 0x825E58F0 PC1.2 0x008C2400 PC1.1 0x006E61A0 PC1.0 0x006E6300 XB1.0 ?.
    bool LoadShaderCodeFromBuffer(const void* pvBuffer,
        unsigned int uiBufferSize, const char* pcEntryPoint,
        const char* pcShaderTarget, void*& pvCode, unsigned int& uiCodeSize,
        LPD3DXCONSTANTTABLE& pkConstantTable);

    UInt32 m_uiShaderCreationFlags;       // 04. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderProgramCreatorHLSL; Gamebryo 2.3.0.1 / 1.2.2.6).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DShaderProgramCreatorHLSL() : m_uiShaderCreationFlags(0) {}
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077BC40 XB1.2.1 0x825D9670 PC1.2 0x008BB410 PC1.1 0x006E0960 PC1.0 0x006E09B0 XB1.0 ?.
    static void _SDMInit();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void _SDMShutdown();
    static NiD3DShaderProgramCreatorHLSL* GetInstance();
    static void Shutdown();
    static NiD3DShaderProgramCreatorHLSL* ms_pkCreator;
};

#endif
