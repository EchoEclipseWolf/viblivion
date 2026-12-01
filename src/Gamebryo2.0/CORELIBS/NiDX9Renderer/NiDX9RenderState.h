// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9RenderState.h).
#ifndef GAMEBRYO_NIDX9RENDERSTATE_H
#define GAMEBRYO_NIDX9RENDERSTATE_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "SDK/DirectX9/D3D9Device.h"

class NiDX9Renderer;

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiDX9RenderState. Name src: EXE
class NiDX9RenderState : public NiD3DRenderState
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B390 XB1.2.1 ? PC1.2 0x008BAB50 PC1.1 0x006E0140 PC1.0 0x006E0190 XB1.0 ?.
    virtual NiD3DVertexShaderHandle GetVertexShader();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B6E0 XB1.2.1 ? PC1.2 0x008BAEB0 PC1.1 0x006E0470 PC1.0 0x006E04D0 XB1.0 ?.
    virtual void InitShaderState();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B710 XB1.2.1 ? PC1.2 0x008BAEE0 PC1.1 0x006E04A0 PC1.0 0x006E0500 XB1.0 ?.
    virtual void SaveShaderState();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B730 XB1.2.1 ? PC1.2 0x008BAF00 PC1.1 0x006E04C0 PC1.0 0x006E0520 XB1.0 ?.
    virtual void RestoreShaderState();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+((void)0);).
    // FUNCTION PC1.2.1 0x0077B350 XB1.2.1 ? PC1.2 0x008BAB10 PC1.1 0x006E0100 PC1.0 0x006E0150 XB1.0 ?.
    virtual void SetVertexShader(NiD3DVertexShaderHandle hShader, bool bSave = false);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B3A0 XB1.2.1 ? PC1.2 0x008BAB60 PC1.1 0x006E0150 PC1.0 0x006E01A0 XB1.0 ?.
    virtual void RestoreVertexShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B3C0 XB1.2.1 ? PC1.2 0x008BAB80 PC1.1 0x006E0170 PC1.0 0x006E01C0 XB1.0 ?.
    virtual void ClearVertexShader(NiD3DShaderBits value);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B410 XB1.2.1 ? PC1.2 0x008BABD0 PC1.1 0x006E01C0 PC1.0 0x006E0210 XB1.0 ?.
    virtual void SetFVF(UInt32 uiFVF, bool bSave = false);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B470 XB1.2.1 ? PC1.2 0x008BAC30 PC1.1 0x006E0220 PC1.0 0x006E0270 XB1.0 ?.
    virtual UInt32 GetFVF();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B490 XB1.2.1 ? PC1.2 0x008BAC50 PC1.1 0x006E0240 PC1.0 0x006E0290 XB1.0 ?.
    virtual void RestoreFVF();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B4B0 XB1.2.1 ? PC1.2 0x008BAC70 PC1.1 0x006E0260 PC1.0 0x006E02B0 XB1.0 ?.
    virtual void ClearFVF(UInt32 uiFVF);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B510 XB1.2.1 ? PC1.2 0x008BACD0 PC1.1 0x006E02B0 PC1.0 0x006E0300 XB1.0 ?.
    virtual void SetDeclaration(NiD3DVertexDeclaration hDeclaration, bool bSave = false);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B570 XB1.2.1 ? PC1.2 0x008BAD30 PC1.1 0x006E0310 PC1.0 0x006E0360 XB1.0 ?.
    virtual NiD3DVertexDeclaration GetDeclaration();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B590 XB1.2.1 ? PC1.2 0x008BAD50 PC1.1 0x006E0330 PC1.0 0x006E0380 XB1.0 ?.
    virtual void RestoreDeclaration();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B5B0 XB1.2.1 ? PC1.2 0x008BAD70 PC1.1 0x006E0350 PC1.0 0x006E03A0 XB1.0 ?.
    virtual void ClearDeclaration(NiD3DVertexDeclaration hDeclaration);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B610 XB1.2.1 ? PC1.2 0x008BADD0 PC1.1 0x006E03A0 PC1.0 0x006E03F0 XB1.0 ?.
    virtual void SetSamplerState(UInt32 sampler, UInt32 state, UInt32 value,
        bool save);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B670 XB1.2.1 ? PC1.2 0x008BAE30 PC1.1 0x006E0400 PC1.0 0x006E0450 XB1.0 ?.
    virtual UInt32 GetSamplerState(UInt32 sampler, UInt32 state);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B6A0 XB1.2.1 ? PC1.2 0x008BAE60 PC1.1 0x006E0430 PC1.0 0x006E0480 XB1.0 ?.
    virtual void RestoreSamplerState(UInt32 sampler, UInt32 state);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B750 XB1.2.1 ? PC1.2 0x008BAF20 PC1.1 0x006E04E0 PC1.0 0x006E0540 XB1.0 ?.
    virtual void SetSoftwareVertexProcessing(UInt8 value);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B7A0 XB1.2.1 ? PC1.2 0x008BAF70 PC1.1 0x006E0530 PC1.0 0x006E0590 XB1.0 ?.
    virtual UInt8 GetSoftwareVertexProcessing();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B7B0 XB1.2.1 ? PC1.2 0x008BAF80 PC1.1 0x006E0540 PC1.0 0x006E05A0 XB1.0 ?.
    virtual void InitRenderModes();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077BA10 XB1.2.1 ? PC1.2 0x008BB1E0 PC1.1 0x006E0710 PC1.0 0x006E0770 XB1.0 ?.
    virtual void ReadRenderStateCaps();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiDX9RenderState() {}

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9RenderState(NiDX9Renderer* renderer = 0, const void* caps = 0);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077BB00 XB1.2.1 ? PC1.2 0x008BB2D0 PC1.1 - PC1.0 - XB1.0 ?.
    static NiDX9RenderState* Create(NiDX9Renderer* renderer, const void* caps,
        bool saveRestore);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782D30 XB1.2.1 ? PC1.2 0x008B4470 PC1.1 0x006E7970 PC1.0 0x006E7AD0 XB1.0 ?.
    bool SetPixelShaderConstantB(UInt32 startRegister, const int* data, UInt32 count, bool save = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782D60 XB1.2.1 ? PC1.2 0x008B44A0 PC1.1 0x006E79A0 PC1.0 0x006E7B00 XB1.0 ?.
    bool SetPixelShaderConstantF(UInt32 uiStartRegister, const float* pfConstantData, UInt32 uiFloat4Count, bool bSave = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782D90 XB1.2.1 ? PC1.2 0x008B44D0 PC1.1 0x006E79D0 PC1.0 0x006E7B30 XB1.0 ?.
    bool SetPixelShaderConstantI(UInt32 uiStartRegister, const int* piConstantData, UInt32 uiInt4Count, bool bSave = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782FE0 XB1.2.1 ? PC1.2 0x008B46C0 PC1.1 0x006E7D90 PC1.0 0x006E7EF0 XB1.0 ?.
    bool SetVertexShaderConstantB(UInt32 startRegister, const int* data, UInt32 count, bool save = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00783010 XB1.2.1 ? PC1.2 0x008B46F0 PC1.1 0x006E7DC0 PC1.0 0x006E7F20 XB1.0 ?.
    bool SetVertexShaderConstantF(UInt32 uiStartRegister, const float* pfConstantData, UInt32 uiFloat4Count, bool bSave = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00783040 XB1.2.1 ? PC1.2 0x008B4720 PC1.1 0x006E7DF0 PC1.0 0x006E7F50 XB1.0 ?.
    bool SetVertexShaderConstantI(UInt32 uiStartRegister, const int* piConstantData, UInt32 uiInt4Count, bool bSave = false);

    UInt8 m_bDeclaration;               // 1000. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCurrentFVF;              // 1004. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPreviousFVF;              // 1008. Name src: Gamebryo 1.2.2.6
    NiD3DVertexDeclaration m_hCurrentVertexDeclaration;              // 100C. Name src: Gamebryo 1.2.2.6
    NiD3DVertexDeclaration m_hPreviousVertexDeclaration;              // 1010. Name src: Gamebryo 1.2.2.6
    UInt8 m_bUsingSoftwareVP;            // 1014. Name src: Gamebryo 1.2.2.6
    D3DCAPS9 m_kD3DCaps9;                  // 1018. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiDX9RenderState; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 2.3.0.1.
    enum NiD3DRenderStateCaps { CAPS_TABLE_FOG = 0x00000001, CAPS_ZBUFFER = 0x00000002, CAPS_IND_UV_WRAP = 0x00000004 };
    // Type location src: Gamebryo 2.3.0.1.
    enum NiD3DSamplerState { NISAMP_INVALID = -1, NISAMP_ADDRESSU = 0, NISAMP_ADDRESSV, NISAMP_ADDRESSW, NISAMP_BORDERCOLOR, NISAMP_MAGFILTER, NISAMP_MINFILTER, NISAMP_MIPFILTER, NISAMP_MIPMAPLODBIAS, NISAMP_MAXMIPLEVEL, NISAMP_MAXANISOTROPY, NISAMP_SRGBTEXTURE, NISAMP_ELEMENTINDEX, NISAMP_DMAPOFFSET, NISAMP_TOTAL_COUNT, };
    // Type location src: Gamebryo 2.3.0.1.
    enum VertexBlendModes { NIVBMODES_COUNT = 5 };
    enum { NI_MAX_RENDER_STATES = 256, NI_MAX_TEXTURE_STAGE_STATES = 33, NI_MAX_TEXTURE_STAGES = 16, NI_MAX_SAMPLER_STATES = 14 };
    void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    unsigned int GetSrcAlphaCaps();
    unsigned int GetDestAlphaCaps();
    float GetMaxFogFactor() const;
    void GetCameraNearAndFar(float& fNear, float& fFar);
    bool GetVertexShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestoreVertexShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    bool GetVertexShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestoreVertexShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool GetVertexShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestoreVertexShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    bool SetVertexShaderConstant(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetVertexShaderConstant(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestoreVertexShaderConstant(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool GetPixelShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestorePixelShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    bool GetPixelShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestorePixelShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool GetPixelShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestorePixelShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    bool SetPixelShaderConstant(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetPixelShaderConstant(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestorePixelShaderConstant(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    void FastOverwriteVertexShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount);
    void MarkVertexShaderConstantsDirtyB(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwriteVertexShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned uiFloat4Count);
    void MarkVertexShaderConstantsDirtyF(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwriteVertexShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count);
    void MarkVertexShaderConstantsDirtyI(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwritePixelShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount);
    void MarkPixelShaderConstantsDirtyB(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwritePixelShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned uiFloat4Count);
    void MarkPixelShaderConstantsDirtyF(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwritePixelShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count);
    void MarkPixelShaderConstantsDirtyI(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    const unsigned int GetFlags();
    static unsigned int GetSamplerStateMapping(unsigned int uiSamplerState);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CommitShaderConstants() { m_spShaderConstantManager->CommitChanges(); }
    void ClearFlags();
    void ClearFlag(unsigned int uiFlag);
    void SetFlag(unsigned int uiFlag);
    void ToggleFlag(unsigned int uiFlag);
    void CopyFlag(unsigned int uiFlag, bool bSet);
    bool IsFlag(unsigned int uiFlag);
    bool IsNotFlag(unsigned int uiFlag);
    static unsigned int ms_auiSamplesStateMappings[NISAMP_TOTAL_COUNT];
    static unsigned int ms_auiSamplesStatesRevMappings[14];
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782D30 XB1.2.1 ? PC1.2 0x008B4470 PC1.1 0x006E7970 PC1.0 0x006E7AD0 XB1.0 ?.
inline bool NiDX9RenderState::SetPixelShaderConstantB(UInt32 startRegister,
    const int* pbConstantData, UInt32 count, bool bSave)
{
    IDirect3DDevice9* device = static_cast<IDirect3DDevice9*>(m_pkD3DDevice);
    return device->SetPixelShaderConstantB(startRegister, pbConstantData,
        count) >= 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782D60 XB1.2.1 ? PC1.2 0x008B44A0 PC1.1 0x006E79A0 PC1.0 0x006E7B00 XB1.0 ?.
inline bool NiDX9RenderState::SetPixelShaderConstantF(UInt32 startRegister,
    const float* pfConstantData, UInt32 count, bool bSave)
{
    IDirect3DDevice9* device = static_cast<IDirect3DDevice9*>(m_pkD3DDevice);
    return device->SetPixelShaderConstantF(startRegister, pfConstantData,
        count) >= 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782D90 XB1.2.1 ? PC1.2 0x008B44D0 PC1.1 0x006E79D0 PC1.0 0x006E7B30 XB1.0 ?.
inline bool NiDX9RenderState::SetPixelShaderConstantI(UInt32 startRegister,
    const int* piConstantData, UInt32 count, bool bSave)
{
    IDirect3DDevice9* device = static_cast<IDirect3DDevice9*>(m_pkD3DDevice);
    return device->SetPixelShaderConstantI(startRegister, piConstantData,
        count) >= 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782FE0 XB1.2.1 ? PC1.2 0x008B46C0 PC1.1 0x006E7D90 PC1.0 0x006E7EF0 XB1.0 ?.
inline bool NiDX9RenderState::SetVertexShaderConstantB(UInt32 startRegister,
    const int* pbConstantData, UInt32 count, bool bSave)
{
    IDirect3DDevice9* device = static_cast<IDirect3DDevice9*>(m_pkD3DDevice);
    return device->SetVertexShaderConstantB(startRegister, pbConstantData,
        count) >= 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00783010 XB1.2.1 ? PC1.2 0x008B46F0 PC1.1 0x006E7DC0 PC1.0 0x006E7F20 XB1.0 ?.
inline bool NiDX9RenderState::SetVertexShaderConstantF(UInt32 startRegister,
    const float* pfConstantData, UInt32 count, bool bSave)
{
    IDirect3DDevice9* device = static_cast<IDirect3DDevice9*>(m_pkD3DDevice);
    return device->SetVertexShaderConstantF(startRegister, pfConstantData,
        count) >= 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00783040 XB1.2.1 ? PC1.2 0x008B4720 PC1.1 0x006E7DF0 PC1.0 0x006E7F50 XB1.0 ?.
inline bool NiDX9RenderState::SetVertexShaderConstantI(UInt32 startRegister,
    const int* piConstantData, UInt32 count, bool bSave)
{
    IDirect3DDevice9* device = static_cast<IDirect3DDevice9*>(m_pkD3DDevice);
    return device->SetVertexShaderConstantI(startRegister, piConstantData,
        count) >= 0;
}

#endif
