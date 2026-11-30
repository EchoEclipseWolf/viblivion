// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreatorObj.h).
#ifndef GAMEBRYO_NID3DSHADERPROGRAMCREATOROBJ_H
#define GAMEBRYO_NID3DSHADERPROGRAMCREATOROBJ_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorAsm.h"
#include "Types.h"

class NiD3DVertexShader;
class NiD3DPixelShader;

// Type location src: FNV PDB.
// CLASS NiD3DShaderProgramCreatorObj. Name src: EXE
class NiD3DShaderProgramCreatorObj : public NiD3DShaderProgramCreatorAsm
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0077BD50 XB1.2.1 ? PC1.2 F0x008BB520 PC1.1 0x006E0AD0 PC1.0 0x006E0B20 XB1.0 ?.
    virtual bool LoadShaderCodeFromFile(const char*, void*&, UInt32&,
        void*&, UInt32&);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782530 XB1.2.1 0x825E7150 PC1.2 0x008C35E0 PC1.1 0x006E7290 PC1.0 0x006E73F0 XB1.0 ?.
    virtual bool LoadShaderCodeFromBuffer(const void*, UInt32, void*&,
        UInt32&, void*&, UInt32&);

public:
    // Donor API declarations (NiD3DShaderProgramCreatorObj; Gamebryo 2.3.0.1 / 1.2.2.6).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DShaderProgramCreatorObj() {}
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077BCE0 XB1.2.1 0x825D9760 PC1.2 0x008BB4B0 PC1.1 0x006E0A20 PC1.0 0x006E0A70 XB1.0 ?.
    static void _SDMInit();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void _SDMShutdown();
    static NiD3DShaderProgramCreatorObj* GetInstance();
    static void Shutdown();
    static NiD3DShaderProgramCreatorObj* ms_pkCreator;
};

#endif
