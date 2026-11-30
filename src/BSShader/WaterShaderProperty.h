// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/WaterShaderProperty.h).
#ifndef BSSHADER_WATERSHADERPROPERTY_H
#define BSSHADER_WATERSHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS WaterShaderProperty. Name src: EXE
class WaterShaderProperty : public BSShaderProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0085BC30 XB1.2.1 0x82765580 PC1.2 0x0086B060 PC1.1 0x00905690 PC1.0 0x009054D0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x0085BBE0 XB1.2.1 0x82765478 PC1.2 0x0086B010 PC1.1 0x00905630 PC1.0 0x00905470 XB1.0 ?.
    WaterShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BCE0 XB1.2.1 0x827655F0 PC1.2 0x0086B110 PC1.1 0x00905770 PC1.0 0x009055B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BD60 XB1.2.1 0x82765640 PC1.2 0x0086B190 PC1.1 0x009057E0 PC1.0 0x00905620 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BE50 XB1.2.1 0x827656F8 PC1.2 0x0086B280 PC1.1 0x009058D0 PC1.0 0x00905710 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x009056A0 PC1.0 0x009054E0 XB1.0 ?.
    virtual ~WaterShaderProperty() {}
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085BC40 XB1.2.1 0x827654F8 PC1.2 0x0086B070 PC1.1 0x009056B0 PC1.0 0x009054F0 XB1.0 ?.
    void CopyMembers(WaterShaderProperty* pDest, NiCloningProcess& arCloneData);

    class NiTexture* pDisplacementNormalMap;  // 6C. Name src: OR PDB
    bool bDisplacement;                    // 70. Name src: OR PDB
    bool bLOD;                    // 71. Name src: OR PDB
    bool bUseDepth;                    // 72. Name src: OR PDB
    UInt8 pad73;                        // 73. Name src: inferred
    SInt32 uwTexOffsetX;                   // 74. Name src: OR PDB
    SInt32 uwTexOffsetY;                   // 78. Name src: OR PDB
    float fBlendRadius;                     // 7C. Name src: OR PDB
    float fBlendNormalsAmount;                     // 80. Name src: OR PDB
    bool bIsMoving;                    // 84. Name src: OR PDB
    bool bInWater;                    // 85. Name src: OR PDB
    UInt8 pad86[2];                     // 86. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073D5D0 XB1.2.1 ? PC1.2 F0x0090AE30 PC1.1 F0x008024D0 PC1.0 F0x00802360 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
};

extern bool g_bWaterShaderFlag;

#endif
