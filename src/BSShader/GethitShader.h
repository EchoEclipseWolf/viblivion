// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/GethitShader.h).
#ifndef GAMEBRYO_GETHITSHADER_H
#define GAMEBRYO_GETHITSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: inferred.
// CLASS GethitShader. Name src: EXE
class GethitShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007EC950 XB1.2.1 0x827078B8 PC1.2 0x007FBB50 PC1.1 0x00892900 PC1.0 0x00892650 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EC5E0 XB1.2.1 0x82708810 PC1.2 0x007FB7E0 PC1.1 0x008925B0 PC1.0 0x00892300 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EBC80 XB1.2.1 0x827073A0 PC1.2 0x007FAE80 PC1.1 0x00891C40 PC1.0 0x00891990 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EBEE0 XB1.2.1 0x82708260 PC1.2 0x007FB0E0 PC1.1 0x00891EA0 PC1.0 0x00891BF0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EB250 XB1.2.1 0x827076C8 PC1.2 0x007FA450 PC1.1 0x008912C0 PC1.0 0x00891030 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EC7A0 XB1.2.1 0x827075B0 PC1.2 0x007FB9A0 PC1.1 0x00892760 PC1.0 0x008924B0 XB1.0 ?.
    virtual void ClearPassStages();
    // FUNCTION PC1.2.1 0x007EC7D0 XB1.2.1 0x82707608 PC1.2 0x007FB9D0 PC1.1 0x00892790 PC1.0 0x008924E0 XB1.0 ?.
    GethitShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EC890 XB1.2.1 0x827088A8 PC1.2 0x007FBA90 PC1.1 0x00892850 PC1.0 0x008925A0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007EB0E0 XB1.2.1 0x82707158 PC1.2 0x007FA2F0 PC1.1 0x00891160 PC1.0 0x00890ED0 XB1.0 ?.
    virtual bool IsActive() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007EB3D0 XB1.2.1 0x82707A20 PC1.2 0x007FA5D0 PC1.1 0x008914B0 PC1.0 0x00891200 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect) throw();
    // FUNCTION PC1.2.1 0x007EB110 XB1.2.1 0x82707198 PC1.2 0x007FA320 PC1.1 0x00891190 PC1.0 0x00890F00 XB1.0 ?.
    virtual ~GethitShader();

    UInt32 uiMode;                        // 90. Name src: inferred
    NiPointer<NiD3DVertexShader> apkVertexShaders[3]; // 94. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[3]; // A0. Name src: inferred
    NiD3DPassPtr spPass1;                 // AC. Name src: inferred
    NiD3DPassPtr spPass0;                 // B0. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007EB240 XB1.2.1 ? PC1.2 F0x00800CD0 PC1.1 F0x00405350 PC1.0 F0x00802580 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

// GLOBAL PC1.2.1 0x00B2D90C XB1.2.1 ? PC1.2 0x00B287BC PC1.1 0x00AE7BA0 PC1.0 0x00AD2590 XB1.0 ?. Name src: inferred
extern float g_afGethitDoubleVis[4];
// GLOBAL PC1.2.1 0x00B46114 XB1.2.1 ? PC1.2 0x00BA1C94 PC1.1 0x00B6C698 PC1.0 0x00B52A14 XB1.0 ?. Name src: inferred
extern float g_afGethitBlurParams[4];

class NiColorA;
// Name src: inferred.
// FUNCTION PC1.2.1 0x007ECAE0 XB1.2.1 0x82704F40 PC1.2 0x007FBCE0 PC1.1 0x0088DDD0 PC1.0 0x0087EA50 XB1.0 ?.
void SetLightColorSlot(UInt16 ausSlot, NiColorA akValue);

extern float g_fGethitIntensity;

#endif
