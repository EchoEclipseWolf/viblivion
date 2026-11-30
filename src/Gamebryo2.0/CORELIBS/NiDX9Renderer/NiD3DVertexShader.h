// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DVertexShader.h).
#ifndef GAMEBRYO_NID3DVERTEXSHADER_H
#define GAMEBRYO_NID3DVERTEXSHADER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"

// Type location src: FNV PDB.
// CLASS NiD3DVertexShader. Name src: EXE
class NiD3DVertexShader : public NiD3DShaderProgram
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780D80 XB1.2.1 0x8271DEF0 PC1.2 0x00810400 PC1.1 0x006E5C10 PC1.0 0x006E5D80 XB1.0 ?.
    explicit NiD3DVertexShader(
        NiD3DRenderer* renderer = 0);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007830C0 XB1.2.1 0x825ECCB0 PC1.2 0x008B47A0 PC1.1 0x006E7E80 PC1.0 0x006E7FE0 XB1.0 ?.
    virtual bool SetVertexShaderConstant(NiD3DShaderConstantMapEntry*, const void* = 0, UInt32 = 0);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783180 XB1.2.1 0x825ECDA8 PC1.2 0x008B4860 PC1.1 0x006E7F40 PC1.0 0x006E80A0 XB1.0 ?.
    virtual bool SetVertexShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*, UInt32, UInt32, UInt16* = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780E50 XB1.2.1 0x825DCC08 PC1.2 0x00810450 PC1.1 0x0061B8C0 PC1.0 0x0061BB40 XB1.0 ?.
    virtual UInt32 GetUsage() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780DD0 XB1.2.1 ? PC1.2 0x00810460 PC1.1 0x006E5C60 PC1.0 0x006E5DD0 XB1.0 ?.
    virtual void SetUsage(UInt32 uiUsage);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780DE0 XB1.2.1 0x827B93B0 PC1.2 0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
    virtual NiD3DVertexShaderHandle GetShaderHandle() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780DF0 XB1.2.1 0x825DCB98 PC1.2 0x006290B0 PC1.1 0x006E5C70 PC1.0 0x0061BBD0 XB1.0 ?.
    virtual void SetShaderHandle(NiD3DVertexShaderHandle hShader);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004EF1E0 XB1.2.1 ? PC1.2 F0x00643390 PC1.1 F0x00630A90 PC1.0 F0x00630CB0 XB1.0 ?.
    virtual NiD3DVertexDeclaration GetVertexDeclaration() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780E00 XB1.2.1 ? PC1.2 0x00810470 PC1.1 0x006E5C80 PC1.0 0x006E5DE0 XB1.0 ?.
    virtual void SetVertexDeclaration(NiD3DVertexDeclaration hDecl);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780E10 XB1.2.1 ? PC1.2 0x00810480 PC1.1 0x006E5C90 PC1.0 0x006E5DF0 XB1.0 ?.
    virtual bool GetSoftwareVertexProcessing() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780E20 XB1.2.1 ? PC1.2 0x00810490 PC1.1 0x006E5CA0 PC1.0 0x006E5E00 XB1.0 ?.
    virtual void SetSoftwareVertexProcessing(bool bSoftwareVP);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783070 XB1.2.1 0x825ECC30 PC1.2 0x008B4750 PC1.1 0x006E7E20 PC1.0 0x006E7F80 XB1.0 ?.
    virtual void DestroyRendererData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783080 XB1.2.1 0x825ECC50 PC1.2 0x008B4760 PC1.1 0x006E7E40 PC1.0 0x006E7FA0 XB1.0 ?.
    virtual void RecreateRendererData();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00783090 XB1.2.1 0x825ECC58 PC1.2 0x008B4770 PC1.1 0x006E7E50 PC1.0 0x006E7FB0 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DVertexShader();

    bool m_bSoftwareVP;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiUsage;  // Name src: Gamebryo 1.2.2.6
    NiD3DVertexShaderHandle m_hShader;  // Name src: Gamebryo 1.2.2.6
    NiD3DVertexDeclaration m_hDecl;  // Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DVertexShader.inl"

#endif
