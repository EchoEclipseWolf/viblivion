// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DPixelShader.h).
#ifndef GAMEBRYO_NID3DPIXELSHADER_H
#define GAMEBRYO_NID3DPIXELSHADER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"

// Type location src: FNV PDB.
// CLASS NiD3DPixelShader. Name src: EXE
class NiD3DPixelShader : public NiD3DShaderProgram
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780B90 XB1.2.1 ? PC1.2 0x00810210 PC1.1 0x006E5A20 PC1.0 0x006E5BB0 XB1.0 ?.
    explicit NiD3DPixelShader(
        NiD3DRenderer* renderer = 0);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782E70 XB1.2.1 0x825ECA18 PC1.2 0x008B4550 PC1.1 0x006E7AD0 PC1.0 0x006E7C30 XB1.0 ?.
    virtual bool SetPixelShaderConstant(NiD3DShaderConstantMapEntry*, const void* = 0, UInt32 = 0);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782F30 XB1.2.1 0x825ECB10 PC1.2 0x008B4610 PC1.1 0x006E7B90 PC1.0 0x006E7CF0 XB1.0 ?.
    virtual bool SetPixelShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*, UInt32, UInt32, UInt16* = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780D60 XB1.2.1 ? PC1.2 0x008103E0 PC1.1 0x006E5BF0 PC1.0 0x006E5D70 XB1.0 ?.
    virtual NiD3DPixelShaderHandle GetShaderHandle() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780D70 XB1.2.1 ? PC1.2 0x008103F0 PC1.1 F0x006E5C00 PC1.0 F0x0061BB80 XB1.0 ?.
    virtual void SetShaderHandle(NiD3DPixelShaderHandle hShader);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782DC0 XB1.2.1 0x825EC8D0 PC1.2 0x008B4500 PC1.1 0x006E7A00 PC1.0 0x006E7B60 XB1.0 ?.
    virtual void DestroyRendererData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782DD0 XB1.2.1 0x825EC8F0 PC1.2 0x008B4510 PC1.1 0x006E7A20 PC1.0 0x006E7B80 XB1.0 ?.
    virtual void RecreateRendererData();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782E40 XB1.2.1 0x825EC8F8 PC1.2 0x008B4520 PC1.1 0x006E7A90 PC1.0 0x006E7BF0 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DPixelShader();

    NiD3DPixelShaderHandle m_hShader;  // Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPixelShader.inl"

#endif
