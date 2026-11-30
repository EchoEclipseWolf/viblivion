// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgram.h).
#ifndef GAMEBRYO_NID3DSHADERPROGRAM_H
#define GAMEBRYO_NID3DSHADERPROGRAM_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Types.h"

class NiD3DRenderState;
class NiD3DShaderProgramCreator;
class NiD3DShaderConstantMapEntry;

// Type location src: FNV PDB.
// CLASS NiD3DShaderProgram. Name src: EXE
class NiD3DShaderProgram : public NiRefObject
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782C60 XB1.2.1 0x825EC740 PC1.2 0x008B43A0 PC1.1 0x006E7CC0 PC1.0 0x006E7E20 XB1.0 ?.
    explicit NiD3DShaderProgram(
        NiD3DRenderer* renderer = 0);
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00782CB0 XB1.2.1 0x825EC7D8 PC1.2 0x008B43F0 PC1.1 0x006E7D10 PC1.0 0x006E7E70 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DShaderProgram();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual const char* GetName() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00780BB0 XB1.2.1 0x825DC868 PC1.2 0x00810230 PC1.1 0x006E5A40 PC1.0 0x006E5BD0 XB1.0 ?.
    virtual void SetName(const char* pszName);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual const char* GetShaderProgramName() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00780C60 XB1.2.1 0x825DC970 PC1.2 0x008102E0 PC1.1 0x006E5AF0 PC1.0 0x006E5C80 XB1.0 ?.
    virtual void SetShaderProgramName(const char* pszName);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780D10 XB1.2.1 ? PC1.2 0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    virtual UInt32 GetCodeSize() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0095F870 XB1.2.1 ? PC1.2 F0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
    virtual void* GetCode() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780D20 XB1.2.1 ? PC1.2 0x008103A0 PC1.1 0x006E5BA0 PC1.0 0x006E5D30 XB1.0 ?.
    virtual void SetCode(UInt32 uiSize, void* pvCode);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
    virtual NiD3DShaderProgramCreator* GetCreator() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00629260 XB1.2.1 ? PC1.2 F0x004B20D0 PC1.1 F0x006E5BC0 PC1.0 F0x0061BB30 XB1.0 ?.
    virtual void SetCreator(NiD3DShaderProgramCreator* pkCreator);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
    virtual bool SetVertexShaderConstant(NiD3DShaderConstantMapEntry*, const void* = 0, UInt32 = 0);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00415FF0 XB1.2.1 ? PC1.2 F0x00415FC0 PC1.1 F0x006E7C50 PC1.0 F0x006E7DB0 XB1.0 ?.
    virtual bool SetVertexShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*, UInt32, UInt32, UInt16* = 0);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
    virtual bool SetPixelShaderConstant(NiD3DShaderConstantMapEntry*, const void* = 0, UInt32 = 0);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00415FF0 XB1.2.1 ? PC1.2 F0x00415FC0 PC1.1 F0x006E7C50 PC1.0 F0x006E7DB0 XB1.0 ?.
    virtual bool SetPixelShaderConstantArray(NiD3DShaderConstantMapEntry*, const void*, UInt32, UInt32, UInt16* = 0);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782BF0 XB1.2.1 0x825EC6B0 PC1.2 0x008B4330 PC1.1 0x006E7C60 PC1.0 0x006E7DC0 XB1.0 ?.
    __declspec(nothrow) void SetD3DRenderer(NiD3DRenderer* renderer);

    char* m_pszName;  // Name src: Gamebryo 1.2.2.6
    char* m_pszShaderProgramName;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCodeSize;  // Name src: Gamebryo 1.2.2.6
    void* m_pvCode;  // Name src: Gamebryo 1.2.2.6
    NiD3DShaderProgramCreator* m_pkCreator;  // Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;  // Name src: Gamebryo 1.2.2.6
    NiD3DRenderer* m_pkD3DRenderer;  // Name src: Gamebryo 1.2.2.6
    NiD3DRenderState* m_pkD3DRenderState;  // Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderProgram; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetD3DDevice(D3DDevicePtr pkD3DDevice)
    {
        if (m_pkD3DDevice)
            m_pkD3DDevice->Release();
        m_pkD3DDevice = pkD3DDevice;
        if (m_pkD3DDevice)
            m_pkD3DDevice->AddRef();
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetD3DRenderState(NiD3DRenderState* pkRS)
    {
        m_pkD3DRenderState = pkRS;
    }
};

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPixelShader.h"

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DHLSLPixelShader.h"

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DVertexShader.h"

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DHLSLVertexShader.h"

#endif
