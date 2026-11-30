// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BoltShader.h).
#ifndef GAMEBRYO_BOLTSHADER_H
#define GAMEBRYO_BOLTSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Types.h"

// CLASS BoltShader. Name src: EXE
class NiTriShape;
class NiNode;
class BoltShaderProperty;

// Type location src: FNV PDB.
class BoltShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3E00 XB1.2.1 0x8270D8F0 PC1.2 0x00803070 PC1.1 0x008972B0 PC1.0 0x00897050 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F4420 XB1.2.1 0x8270DDB8 PC1.2 0x00803690 PC1.1 0x008978B0 PC1.0 0x00897650 XB1.0 ?.
    static void Stop(NiNode* apNode, BoltShaderProperty* apProperty);
    // One point of a bolt.
    // Type location src: inferred.
    // CLASS BoltShader::SegmentData. Name src: FNV PDB
    struct SegmentData
    {
        float fXPos;                    // 00. Name src: FNV PDB
        float fYPos;                    // 04. Name src: FNV PDB
        float fZPos;                    // 08. Name src: FNV PDB
        float fUnused;                  // 0C. Name src: inferred
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F3B80 XB1.2.1 0x8270D508 PC1.2 0x00802DF0 PC1.1 0x00896FC0 PC1.0 0x00896D60 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3890 XB1.2.1 0x8270D2F0 PC1.2 0x00802B00 PC1.1 0x00896D20 PC1.0 0x00896AC0 XB1.0 ?.
    BoltShader(NiD3DShaderDeclaration* apDecl = 0);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F3B90 XB1.2.1 0x8270D518 PC1.2 0x00802E00 PC1.1 0x00896FD0 PC1.0 0x00896D70 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DF570 XB1.2.1 0x826FA768 PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 0x00888B00 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F3BE0 XB1.2.1 0x8270CEB0 PC1.2 0x00802E50 PC1.1 0x00897040 PC1.0 0x00896DE0 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F3610 XB1.2.1 0x8270D058 PC1.2 0x00802880 PC1.1 0x00896AE0 PC1.0 0x00896880 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F4C90 XB1.2.1 0x8270E570 PC1.2 0x00803F00 PC1.1 0x00898120 PC1.0 0x00897EC0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3C10 XB1.2.1 0x8270D670 PC1.2 0x00802E80 PC1.1 0x00897070 PC1.0 0x00896E10 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007F35F0 XB1.2.1 ? PC1.2 F0x007F1D60 PC1.1 0x00886FA0 PC1.0 F0x00896860 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F4540 XB1.2.1 ? PC1.2 0x008037B0 PC1.1 0x008979C0 PC1.0 0x00897760 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3FF0 XB1.2.1 0x8270CF18 PC1.2 0x00803260 PC1.1 0x00897480 PC1.0 0x00897220 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F46E0 XB1.2.1 0x8270DF60 PC1.2 0x00803950 PC1.1 0x00897B30 PC1.0 0x008978D0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F4790 XB1.2.1 0x8270DFF0 PC1.2 0x00803A00 PC1.1 0x00897BE0 PC1.0 0x00897980 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F4190 XB1.2.1 0x8270DB00 PC1.2 0x00803400 PC1.1 0x00897620 PC1.0 0x008973C0 XB1.0 ?.
    void PresetStages();
    // FUNCTION PC1.2.1 0x007F4560 XB1.2.1 0x8270D520 PC1.2 0x008037D0 PC1.1 0x008979D0 PC1.0 0x00897770 XB1.0 ?.
    virtual ~BoltShader();
    // Attaches a clone of the bolt geometry under a node and returns its bolt property.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F4D60 XB1.2.1 0x8270E630 PC1.2 0x00803FD0 PC1.1 0x008981E0 PC1.0 0x00897F80 XB1.0 ?.
    static class BoltShaderProperty* Start(NiNode* apNode, bool abStartFromPoint);

    UInt32 ePass;                       // 7C. Name src: FNV PDB
    void* pSegmentData;                     // 80. Name src: FNV PDB
    float fTimer;                           // 84. Name src: FNV PDB
    float fTortuosity[40];                  // 88. Name src: FNV PDB
    NiColorA EyePosition;                 // 128. Name src: FNV PDB
    float fVars[16];                     // 138. Name src: FNV PDB
    NiD3DPassPtr spBoltPass;                // 178. Name src: FNV PDB
    NiColorA CoreColor;                  // 17C. Name src: FNV PDB
    NiColorA GlowColor;                  // 18C. Name src: FNV PDB
    NiPointer<NiD3DVertexShader> spBoltVertexShader;    // 19C. Name src: FNV PDB
    NiPointer<NiD3DPixelShader> spBoltPixelShader;      // 1A0. Name src: FNV PDB
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007E30D0 XB1.2.1 ? PC1.2 F0x007F2100 PC1.1 0x00896FE0 PC1.0 0x00896D80 XB1.0 ?.
    virtual void SetCurrentPass(UInt32 value, UInt8 flag);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E2D40 XB1.2.1 0x8270CE08 PC1.2 0x007EE570 PC1.1 0x00886F90 PC1.0 0x00888AF0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F4970 XB1.2.1 0x8270E210 PC1.2 0x00803BE0 PC1.1 0x00897DB0 PC1.0 0x00897B50 XB1.0 ?.
    static NiGeometry* GetBoltGeometry();
public:
    // GLOBAL PC1.2.1 0x00B2DC90 XB1.2.1 0x82A50CB8 PC1.2 0x00B28B40 PC1.1 0x00AE7BB8 PC1.0 0x00AD25A8 XB1.0 ?. Name src: FNV PDB
    static UInt32 iSubSegments;
public:
    // GLOBAL PC1.2.1 0x00B468FC XB1.2.1 0x82A8B064 PC1.2 0x00BA247C PC1.1 0x00B6C8A4 PC1.0 0x00B52C1C XB1.0 ?. Name src: FNV PDB
    static UInt32 iMaxSegments;
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3760 XB1.2.1 0x8270D1B0 PC1.2 0x008029D0 PC1.1 0x00896C10 PC1.0 0x008969B0 XB1.0 ?.
    static UInt32 GetMaxSegments();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3870 XB1.2.1 0x8270CE60 PC1.2 0x00802AE0 PC1.1 0x00896D00 PC1.0 0x00896AA0 XB1.0 ?.
    static void ClearSegmentIndexArray();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3790 XB1.2.1 0x8270D1E0 PC1.2 0x00802A00 PC1.1 0x00896C40 PC1.0 0x008969E0 XB1.0 ?.
    static D3DXVECTOR4* GetSegmentIndices();
};

// Releases the shared atomic target held in a global and clears it.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F3BA0 XB1.2.1 ? PC1.2 0x00802E10 PC1.1 0x00897000 PC1.0 0x00896DA0 XB1.0 ?.
void FreeBoltGeometry();

#endif
