// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DHLSLVertexShader.h).
#ifndef GAMEBRYO_NID3DHLSLVERTEXSHADER_H
#define GAMEBRYO_NID3DHLSLVERTEXSHADER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DVertexShader.h"

// Type location src: FNV PDB.
// CLASS NiD3DHLSLVertexShader. Name src: EXE
class NiD3DHLSLVertexShader : public NiD3DVertexShader
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) explicit NiD3DHLSLVertexShader(
        NiD3DRenderer* renderer = 0);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x007837F0 XB1.2.1 0x825ED6F8 PC1.2 0x008C4170 PC1.1 0x006E8580 PC1.0 0x006E86E0 XB1.0 ?.
    virtual bool SetVertexShaderConstant(NiD3DShaderConstantMapEntry*, const void* = 0, UInt32 = 0);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x007839C0 XB1.2.1 0x825ED910 PC1.2 0x008C4340 PC1.1 0x006E8760 PC1.0 0x006E88C0 XB1.0 ?.
    virtual bool SetVertexShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*, UInt32, UInt32, UInt16* = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007837B0 XB1.2.1 0x825ED698 PC1.2 0x008C4130 PC1.1 0x006E8550 PC1.0 0x006E86B0 XB1.0 ?.
    virtual void DestroyRendererData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007837E0 XB1.2.1 0x825ED6F0 PC1.2 0x008C4160 PC1.1 0x006E8570 PC1.0 0x006E86D0 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00780F70 XB1.2.1 ? PC1.2 F0x0093BAE0 PC1.1 F0x0061B910 PC1.0 F0x00948F80 XB1.0 ?.
    virtual const char* GetEntryPoint() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00780F80 XB1.2.1 0x825DCE08 PC1.2 0x008C2030 PC1.1 0x006E5DE0 PC1.0 0x006E5F40 XB1.0 ?.
    virtual void SetEntryPoint(const char* pcEntryPoint);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00422DE0 XB1.2.1 ? PC1.2 F0x008B8BE0 PC1.1 F0x0041FB30 PC1.0 F0x0041FCA0 XB1.0 ?.
    virtual const char* GetShaderTarget() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00780FE0 XB1.2.1 0x825DCEA0 PC1.2 0x008C2090 PC1.1 0x006E5E40 PC1.0 0x006E5FA0 XB1.0 ?.
    virtual void SetShaderTarget(const char* pcShaderTarget);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
    virtual void* GetConstantTable() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00781040 XB1.2.1 0x825DCF28 PC1.2 0x008C20F0 PC1.1 0x006E5EA0 PC1.0 0x006E6000 XB1.0 ?.
    virtual void SetConstantTable(void* pkTable);
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00783770 XB1.2.1 0x825ED628 PC1.2 0x008C40F0 PC1.1 0x006E8510 PC1.0 0x006E8670 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DHLSLVertexShader();

    char* m_pcEntryPoint;  // Name src: Gamebryo 1.2.2.6
    char* m_pcShaderTarget;  // Name src: Gamebryo 1.2.2.6
    LPD3DXCONSTANTTABLE m_pkConstantTable;  // Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DHLSLVertexShader.inl"

#endif
