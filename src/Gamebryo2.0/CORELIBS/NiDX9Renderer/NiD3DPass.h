// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DPass.h).
#ifndef GAMEBRYO_NID3DPASS_H
#define GAMEBRYO_NID3DPASS_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <stddef.h>
#include "Types.h"

class NiD3DRenderStateGroup;
class NiGeometry;
class NiGeometryBufferData;
class NiD3DSCM_Pixel;
class NiD3DSCM_Vertex;
class NiD3DPixelShader;
class NiD3DVertexShader;

template <> NiTArray<NiPointer<NiD3DTextureStage> >::~NiTArray();

// Type location src: FNV PDB.
// CLASS NiD3DPass. Name src: EXE
class NiD3DPass
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCurrentStage() const { return m_uiCurrentStage; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DSCM_Pixel* GetPixelConstantMap() const { return m_spPixelConstantMap; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DPixelShader* GetPixelShader() const { return m_spPixelShader; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DRenderStateGroup* GetRenderStateGroup() const { return m_pkRenderStateGroup; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetStageCount() const { return m_uiStageCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DSCM_Vertex* GetVertexConstantMap() const { return m_spVertexConstantMap; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DVertexShader* GetVertexShader() const { return m_spVertexShader; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererOwned(UInt8 v) { m_bRendererOwned = v; }
    enum { NID3DPASS_NAME_LEN = 16 };

    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0075FB30 XB1.2.1 ? PC1.2 0x00898950 PC1.1 0x006C4540 PC1.0 0x006C4420 XB1.0 ?.
    static void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075FA40 XB1.2.1 ? PC1.2 0x00898920 PC1.1 0x006C4440 PC1.0 0x006C42C0 XB1.0 ?.
    static void SetMaxTextureBlendStages(UInt32 uiMaxTextureBlendStages);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075FA50 XB1.2.1 ? PC1.2 0x00898930 PC1.1 0x006C4450 PC1.0 0x006C42D0 XB1.0 ?.
    static void SetMaxSimultaneousTextures(UInt32 uiMaxSimultaneousTextures);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075FA60 XB1.2.1 ? PC1.2 0x00898940 PC1.1 0x006C4460 PC1.0 0x006C42E0 XB1.0 ?.
    static void SetMaxSamplers(UInt32 uiMaxSamplers);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075FFD0 XB1.2.1 0x825B2668 PC1.2 0x00898E50 PC1.1 0x006C49C0 PC1.0 0x006C48A0 XB1.0 ?.
    static void InitializePools();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007603D0 XB1.2.1 0x825B2E80 PC1.2 0x00899250 PC1.1 0x006C4DB0 PC1.0 0x006C4C90 XB1.0 ?.
    static void ShutdownPools();
    static __declspec(nothrow) NiPointer<NiD3DPass> CreateNewPass();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererOwned()
    {
        if (!m_bRendererOwned)
            m_bRendererOwned = true;
    }

    // FUNCTION PC1.2.1 0x007601E0 XB1.2.1 0x825B2DE0 PC1.2 0x00899060 PC1.1 0x006C4BD0 PC1.0 0x006C4AB0 XB1.0 ?.
    NiD3DPass();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00760240 XB1.2.1 0x825B3240 PC1.2 0x008990C0 PC1.1 0x006C4C30 PC1.0 0x006C4B10 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DPass();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0075FBA0 XB1.2.1 0x825B26D8 PC1.2 0x008989C0 PC1.1 0x006C45B0 PC1.0 0x006C4490 XB1.0 ?.
    virtual UInt32 SetupShaderPrograms(NiGeometry* geometry, const NiSkinInstance* skin, NiSkinPartition::Partition* partition, NiGeometryBufferData* bufferData, const NiPropertyState* state, const NiDynamicEffectState* effects, void* world, void* worldBound, UInt32 pass = 0);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075FD90 XB1.2.1 0x825B2978 PC1.2 0x00898BB0 PC1.1 0x006C4780 PC1.0 0x006C4660 XB1.0 ?.
    virtual UInt32 SetupRenderingPass(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, void*, void*, UInt32 = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F9E0 XB1.2.1 0x825B2418 PC1.2 0x008988C0 PC1.1 0x006C43E0 PC1.0 0x006C4260 XB1.0 ?.
    virtual UInt32 PostProcessRenderingPass(UInt32 uiPass = 0);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRefCount() { ++m_uiRefCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecRefCount()
    {
        if (!--m_uiRefCount)
            DeleteThis();
    }
    // Name src: Gamebryo 2.6.0.0.
    // FUNCTION PC1.2.1 0x007604D0 XB1.2.1 0x825B3440 PC1.2 0x00899350 PC1.1 0x006C4EA0 PC1.0 0x006C4D80 XB1.0 ?.
    void DeleteThis();

    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00760010 XB1.2.1 0x825B2EE0 PC1.2 0x00898E90 PC1.1 0x006C4A00 PC1.0 0x006C48E0 XB1.0 ?.
    UInt32 SetStage(UInt32 uiStageNum, NiD3DTextureStage* pkStage);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 AppendStage(NiD3DTextureStage* pkStage) { return SetStage(m_uiCurrentStage, pkStage); }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseTextureStages();

    char m_szName[16];                       // 04. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCurrentStage;                 // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiStageCount;                   // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTexturesPerPass;              // 1C. Name src: Gamebryo 1.2.2.6
    NiTArray<NiPointer<NiD3DTextureStage> > m_kStages; // 20. Name src: Gamebryo 1.2.2.6
    NiD3DRenderStateGroup* m_pkRenderStateGroup; // 30. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DSCM_Pixel> m_spPixelConstantMap; // 34. Name src: Gamebryo 1.2.2.6
    char* m_pcPixelShaderProgramFile;        // 38. Name src: Gamebryo 1.2.2.6
    char* m_pcPixelShaderEntryPoint;         // 3C. Name src: Gamebryo 1.2.2.6
    char* m_pcPixelShaderTarget;             // 40. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DPixelShader> m_spPixelShader; // 44. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DSCM_Vertex> m_spVertexConstantMap; // 48. Name src: Gamebryo 1.2.2.6
    char* m_pcVertexShaderProgramFile;       // 4C. Name src: Gamebryo 1.2.2.6
    char* m_pcVertexShaderEntryPoint;        // 50. Name src: Gamebryo 1.2.2.6
    char* m_pcVertexShaderTarget;            // 54. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DVertexShader> m_spVertexShader; // 58. Name src: Gamebryo 1.2.2.6
    UInt8 m_bSoftwareVP;                     // 5C. Name src: Gamebryo 1.2.2.6
    UInt8 m_bRendererOwned;                  // 5D. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRefCount;                     // 60. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B28CB0 XB1.2.1 0x82A4DB18 PC1.2 0x00B2923C PC1.1 0x00AE4348 PC1.0 0x00ACED38 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiMaxTextureBlendStages;
    // GLOBAL PC1.2.1 0x00B28CB4 XB1.2.1 0x82A4DB1C PC1.2 0x00B29240 PC1.1 0x00AE434C PC1.0 0x00ACED3C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiMaxSimultaneousTextures;
    // GLOBAL PC1.2.1 0x00B28CB8 XB1.2.1 ? PC1.2 0x00B29244 PC1.1 0x00AE4350 PC1.0 0x00ACED40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiMaxSamplers;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetName(char* pcName);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRenderStateGroup(NiD3DRenderStateGroup* pkRenderStateGroup);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076C730 XB1.2.1 ? PC1.2 0x007BD5C0 PC1.1 0x006D13E0 PC1.0 0x006D13B0 XB1.0 ?.
    void SetRenderState(unsigned int uiRenderState, unsigned int uiValue, bool bSave = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRenderState(unsigned int uiRenderState, unsigned int& uiValue,
            bool& bSave) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPixelConstantMap(NiD3DSCM_Pixel* pkSCMPixel);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetPixelShaderProgramFileName() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetPixelShaderProgramEntryPoint() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetPixelShaderProgramShaderTarget() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVertexConstantMap(NiD3DSCM_Vertex* pkSCMVertex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetVertexShaderProgramFileName() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetVertexShaderProgramEntryPoint() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetVertexShaderProgramShaderTarget() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSoftwareVertexProcessing() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoftwareVertexProcessing(bool bSoftwareVP);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetTextureCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPassEmpty() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetAvailableStages() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetAvailableTextures() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetTotalAvailableStages() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPassContiguous() const;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007AEC60 XB1.2.1 ? PC1.2 0x007BD720 PC1.1 0x008548A0 PC1.0 0x008525C0 XB1.0 ?.
    void SetPixelShader(NiD3DPixelShader* pkPixelShader);

public:
    // Donor API declarations (NiD3DPass; Gamebryo 2.3.0.1 / 1.2.2.6).
    static D3DDevicePtr ms_pkD3DDevice;
    static NiD3DRenderer* ms_pkD3DRenderer;
    static NiD3DRenderState* ms_pkD3DRenderState;
    static void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    static void SetD3DRenderState(NiD3DRenderState* pkRS);
    D3DDevicePtr GetD3DDevice();
    NiD3DRenderer* GetD3DRenderer();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075F9D0 XB1.2.1 ? PC1.2 0x008988B0 PC1.1 0x006C43D0 PC1.0 0x006C4250 XB1.0 ?.
    NiD3DRenderState* GetD3DRenderState();
    bool RemoveRenderState(unsigned int uiRenderState);
    void SetPixelShaderProgramFileName(const char* pcProgramFile);
    void SetPixelShaderProgramEntryPoint(const char* pcEntryPoint);
    void SetPixelShaderProgramShaderTarget(const char* pcShaderTarget);
    void SetVertexShaderProgramFileName(const char* pcProgramFile);
    void SetVertexShaderProgramEntryPoint(const char* pcEntryPoint);
    void SetVertexShaderProgramShaderTarget(const char* pcShaderTarget);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007AECB0 XB1.2.1 ? PC1.2 0x007BD770 PC1.1 0x008548F0 PC1.0 0x00852610 XB1.0 ?.
    void SetVertexShader(NiD3DVertexShader* pkVertexShader);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DTextureStage* GetStage(unsigned int uiStageNum) const;
    unsigned int ValidatePass();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0075FA00 XB1.2.1 ? PC1.2 0x008988E0 PC1.1 0x006C4400 PC1.0 0x006C4280 XB1.0 ?.
    bool CheckFreeStages(unsigned int uiStages = 1, unsigned int uiTextures = 1) const;
    bool IsRendererOwned() const;
    void ReturnPassToPool();
    static NiCriticalSection ms_kPassPoolCriticalSection;
    static NiTObjectPool<NiD3DPass>* ms_pkPassPool;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetName() const
{
    return m_szName;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DPass::SetName(char* pcName)
{
    if (pcName)
        strncpy(m_szName, pcName, NID3DPASS_NAME_LEN);
    else
        strcpy(m_szName, "");
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DPass::SetRenderStateGroup(
    NiD3DRenderStateGroup* pkRenderStateGroup)
{
    if (m_pkRenderStateGroup != pkRenderStateGroup)
        NiD3DRenderStateGroup::ReleaseRenderStateGroup(m_pkRenderStateGroup);

    m_pkRenderStateGroup = pkRenderStateGroup;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076C730 XB1.2.1 ? PC1.2 0x007BD5C0 PC1.1 0x006D13E0 PC1.0 0x006D13B0 XB1.0 ?.
inline void NiD3DPass::SetRenderState(unsigned int uiRenderState, 
    unsigned int uiValue, bool bSave)
{
    if (m_pkRenderStateGroup == NULL)
    {
        m_pkRenderStateGroup = 
            NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    }
    m_pkRenderStateGroup->SetRenderState(uiRenderState, uiValue, bSave);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DPass::GetRenderState(unsigned int uiRenderState, 
    unsigned int& uiValue, bool& bSave) const
{
    bool bReturn = false;
    if (m_pkRenderStateGroup != NULL)
    {
        m_pkRenderStateGroup->GetRenderState(uiRenderState, uiValue, bSave);
        bReturn = true;
    }
    return bReturn;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007AEC60 XB1.2.1 ? PC1.2 0x007BD720 PC1.1 0x008548A0 PC1.0 0x008525C0 XB1.0 ?.
inline void NiD3DPass::SetPixelShader(NiD3DPixelShader* pkPixelShader)
{
    m_spPixelShader = pkPixelShader;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007AECB0 XB1.2.1 ? PC1.2 0x007BD770 PC1.1 0x008548F0 PC1.0 0x00852610 XB1.0 ?.
inline void NiD3DPass::SetVertexShader(NiD3DVertexShader* pkVertexShader)
{
    m_spVertexShader = pkVertexShader;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DPass::SetPixelConstantMap(NiD3DSCM_Pixel* pkSCMPixel)
{
    m_spPixelConstantMap = pkSCMPixel;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetPixelShaderProgramFileName() const
{
    return m_pcPixelShaderProgramFile;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetPixelShaderProgramEntryPoint() const
{
    return m_pcPixelShaderEntryPoint;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetPixelShaderProgramShaderTarget() const
{
    return m_pcPixelShaderTarget;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DPass::SetVertexConstantMap(NiD3DSCM_Vertex* pkSCMVertex)
{
    m_spVertexConstantMap = pkSCMVertex;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetVertexShaderProgramFileName() const
{
    return m_pcVertexShaderProgramFile;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetVertexShaderProgramEntryPoint() const
{
    return m_pcVertexShaderEntryPoint;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiD3DPass::GetVertexShaderProgramShaderTarget() const
{
    return m_pcVertexShaderTarget;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DPass::GetSoftwareVertexProcessing() const
{
    return m_bSoftwareVP;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DPass::SetSoftwareVertexProcessing(bool bSoftwareVP)
{
    m_bSoftwareVP = bSoftwareVP;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DPass::GetTextureCount() const
{
    return m_uiTexturesPerPass;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DPass::IsPassEmpty() const
{
    return (m_uiStageCount == 0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DPass::GetAvailableStages() const
{
    return ms_uiMaxTextureBlendStages - m_uiCurrentStage;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DPass::GetAvailableTextures() const
{
    return ms_uiMaxSimultaneousTextures - m_uiTexturesPerPass;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DPass::GetTotalAvailableStages() const
{
    return ms_uiMaxTextureBlendStages - m_uiStageCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DPass::IsPassContiguous() const
{
    return (m_uiStageCount == m_uiCurrentStage);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiD3DTextureStage* NiD3DPass::GetStage(unsigned int uiStageNum) const
{
    return m_kStages.GetAt(uiStageNum);
}

typedef NiPointer<NiD3DPass> NiD3DPassPtr;

#endif
