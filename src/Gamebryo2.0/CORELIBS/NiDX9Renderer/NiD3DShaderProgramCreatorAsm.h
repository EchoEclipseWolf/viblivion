// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreatorAsm.h).
#ifndef GAMEBRYO_NID3DSHADERPROGRAMCREATORASM_H
#define GAMEBRYO_NID3DSHADERPROGRAMCREATORASM_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Types.h"

class NiD3DVertexShader;
class NiD3DPixelShader;

// Type location src: FNV PDB.
// CLASS NiD3DShaderProgramCreatorAsm. Name src: EXE
class NiD3DShaderProgramCreatorAsm : public NiD3DShaderProgramCreator
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006E09B0 PC1.0 0x006E0A00 XB1.0 ?.
    virtual ~NiD3DShaderProgramCreatorAsm()
    {
        operator delete(m_pvConstantBuffer);
    }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual unsigned int GetShaderCreationFlags() const
    { return m_uiShaderCreationFlags; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 F0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    virtual void SetShaderCreationFlags(unsigned int uiFlags)
    { m_uiShaderCreationFlags = uiFlags; }
    virtual NiD3DVertexShader* CreateVertexShaderFromFile(const char*, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool = false);
    virtual NiD3DVertexShader* CreateVertexShaderFromBuffer(const void*, UInt32, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00781DC0 XB1.2.1 0x825E68D8 PC1.2 0x008C2E70 PC1.1 0x006E6E80 PC1.0 0x006E6FE0 XB1.0 ?.
    virtual NiD3DPixelShader* CreatePixelShaderFromFile(const char*,
        const char*, const char*, const char*);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00781ED0 XB1.2.1 0x825E6A48 PC1.2 0x008C2F80 PC1.1 0x006E6F80 PC1.0 0x006E70E0 XB1.0 ?.
    virtual NiD3DPixelShader* CreatePixelShaderFromBuffer(const void*, UInt32,
        const char*, const char*, const char*);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00781FE0 XB1.2.1 0x825E63D0 PC1.2 0x008C3090 PC1.1 0x006E7080 PC1.0 0x006E71E0 XB1.0 ?.
    virtual bool RecreateVertexShader(NiD3DVertexShader* pkVertexShader);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782040 XB1.2.1 0x825E6488 PC1.2 0x008C30F0 PC1.1 0x006E70E0 PC1.0 0x006E7240 XB1.0 ?.
    virtual bool RecreatePixelShader(NiD3DPixelShader* pkPixelShader);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782080 XB1.2.1 0x825E6BC0 PC1.2 0x008C3130 PC1.1 0x006E68D0 PC1.0 0x006E6A30 XB1.0 ?.
    virtual bool LoadShaderCodeFromFile(const char*, void*&, UInt32&,
        void*&, UInt32&);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00782250 XB1.2.1 0x825E6DF0 PC1.2 0x008C3300 PC1.1 0x006E6AA0 PC1.0 0x006E6C00 XB1.0 ?.
    virtual bool LoadShaderCodeFromBuffer(const void*, UInt32, void*&,
        UInt32&, void*&, UInt32&);

    UInt32 m_uiShaderCreationFlags;       // 04. Name src: Gamebryo 1.2.2.6
    void* m_pvConstantBuffer;             // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiConstantBufferSize;        // 0C. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderProgramCreatorAsm; Gamebryo 2.3.0.1 / 1.2.2.6).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DShaderProgramCreatorAsm() : m_uiShaderCreationFlags(0), m_pvConstantBuffer(0), m_uiConstantBufferSize(0) {}
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077BC90 XB1.2.1 0x825D96D8 PC1.2 0x008BB460 PC1.1 0x006E09D0 PC1.0 0x006E0A20 XB1.0 ?.
    static void _SDMInit();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void _SDMShutdown();
    static NiD3DShaderProgramCreatorAsm* GetInstance();
    static void Shutdown();
    static NiD3DShaderProgramCreatorAsm* ms_pkCreator;
};

#endif
