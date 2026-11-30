// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DHLSLPixelShader.h).
#ifndef GAMEBRYO_NID3DHLSLPIXELSHADER_H
#define GAMEBRYO_NID3DHLSLPIXELSHADER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPixelShader.h"

// Type location src: FNV PDB.
// CLASS NiD3DHLSLPixelShader. Name src: EXE
class NiD3DHLSLPixelShader : public NiD3DPixelShader
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) explicit NiD3DHLSLPixelShader(
        NiD3DRenderer* renderer = 0);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00783400 XB1.2.1 0x825ED238 PC1.2 0x008C3D80 PC1.1 0x006E81B0 PC1.0 0x006E8310 XB1.0 ?.
    virtual bool SetPixelShaderConstant(NiD3DShaderConstantMapEntry*, const void* = 0, UInt32 = 0);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x007835D0 XB1.2.1 0x825ED450 PC1.2 0x008C3F50 PC1.1 0x006E8390 PC1.0 0x006E84F0 XB1.0 ?.
    virtual bool SetPixelShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*, UInt32, UInt32, UInt16* = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783270 XB1.2.1 0x825ECF38 PC1.2 0x008C3D40 PC1.1 0x006E8030 PC1.0 0x006E8190 XB1.0 ?.
    virtual void DestroyRendererData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007832A0 XB1.2.1 0x825ECF90 PC1.2 0x008C3D70 PC1.1 0x006E8050 PC1.0 0x006E81B0 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00780E50 XB1.2.1 ? PC1.2 F0x00810450 PC1.1 F0x0061B8C0 PC1.0 F0x0061BB40 XB1.0 ?.
    virtual const char* GetEntryPoint() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00780E60 XB1.2.1 0x825DCC10 PC1.2 0x008C1F20 PC1.1 0x006E5CD0 PC1.0 0x006E5E30 XB1.0 ?.
    virtual void SetEntryPoint(const char* pcEntryPoint);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
    virtual const char* GetShaderTarget() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00780EC0 XB1.2.1 0x825DCCA8 PC1.2 0x008C1F80 PC1.1 0x006E5D30 PC1.0 0x006E5E90 XB1.0 ?.
    virtual void SetShaderTarget(const char* pcShaderTarget);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004EF1E0 XB1.2.1 ? PC1.2 F0x00643390 PC1.1 F0x00630A90 PC1.0 F0x00630CB0 XB1.0 ?.
    virtual void* GetConstantTable() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00780F20 XB1.2.1 0x825DCD38 PC1.2 0x008C1FE0 PC1.1 0x006E5D90 PC1.0 0x006E5EF0 XB1.0 ?.
    virtual void SetConstantTable(void* pkTable);
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00783230 XB1.2.1 0x825ECEC8 PC1.2 0x008C3D00 PC1.1 0x006E7FF0 PC1.0 0x006E8150 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DHLSLPixelShader();

    char* m_pcEntryPoint;  // Name src: Gamebryo 1.2.2.6
    char* m_pcShaderTarget;  // Name src: Gamebryo 1.2.2.6
    LPD3DXCONSTANTTABLE m_pkConstantTable;  // Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DHLSLPixelShader.inl"

#endif
