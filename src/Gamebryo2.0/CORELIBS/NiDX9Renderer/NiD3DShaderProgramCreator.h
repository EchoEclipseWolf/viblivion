// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreator.h).
#ifndef GAMEBRYO_NID3DSHADERPROGRAMCREATOR_H
#define GAMEBRYO_NID3DSHADERPROGRAMCREATOR_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Types.h"

class NiD3DVertexShader;
class NiD3DPixelShader;

// Type location src: FNV PDB.
// CLASS NiD3DShaderProgramCreator. Name src: EXE
class NiD3DShaderProgramCreator
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiD3DShaderProgramCreator() {}
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077F7E0 XB1.2.1 0x825E5460 PC1.2 0x008BD740 PC1.1 0x006E4740 PC1.0 0x006E48E0 XB1.0 ?.
    static void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    virtual unsigned int GetShaderCreationFlags() const = 0;
    virtual void SetShaderCreationFlags(unsigned int uiFlags) = 0;
    virtual NiD3DVertexShader* CreateVertexShaderFromFile(const char*, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool = false) = 0;
    virtual NiD3DVertexShader* CreateVertexShaderFromBuffer(const void*, UInt32, const char*, const char*, const char*, NiD3DVertexDeclaration, UInt32, bool = false) = 0;
    virtual NiD3DPixelShader* CreatePixelShaderFromFile(const char*,
        const char*, const char*, const char*) = 0;
    virtual NiD3DPixelShader* CreatePixelShaderFromBuffer(const void*, UInt32,
        const char*, const char*, const char*) = 0;
    virtual bool RecreateVertexShader(NiD3DVertexShader* pkVertexShader) = 0;
    virtual bool RecreatePixelShader(NiD3DPixelShader* pkPixelShader) = 0;

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783BF0 XB1.2.1 0x825EE628 PC1.2 0x008C4570 PC1.1 0x006E89A0 PC1.0 0x006E8B00 XB1.0 ?.
    NiD3DVertexShaderHandle CreateVertexShader(void* pvCode, NiD3DVertexDeclaration& hDecl, UInt32 uiUsage, void* pvConstantData = 0, UInt32 uiConstantSize = 0, bool bSoftwareVP = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783C30 XB1.2.1 0x825EE678 PC1.2 0x008C45B0 PC1.1 0x006E89E0 PC1.0 0x006E8B40 XB1.0 ?.
    NiD3DPixelShaderHandle CreatePixelShader(void* pvCode);

    static D3DDevicePtr ms_pkD3DDevice;
    static NiD3DRenderer* ms_pkD3DRenderer;
    static UInt32 ms_uiUniversalShaderCreationFlags;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetUniversalShaderCreationFlags(unsigned int uiFlags);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void _SDMInit();

public:
    // Donor API declarations (NiD3DShaderProgramCreator; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int GetUniversalShaderCreationFlags();
    static void _SDMShutdown();
    static void SetD3DDevice(D3DDevicePtr pkD3DDevice);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DShaderProgramCreator::GetUniversalShaderCreationFlags()
{
    return ms_uiUniversalShaderCreationFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderProgramCreator::SetUniversalShaderCreationFlags(
    unsigned int uiFlags)
{
    ms_uiUniversalShaderCreationFlags = uiFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderProgramCreator::_SDMInit()
{ /* */ }

#endif
