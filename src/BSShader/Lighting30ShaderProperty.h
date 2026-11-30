// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/Lighting30ShaderProperty.h).
#ifndef BSSHADER_LIGHTING30SHADERPROPERTY_H
#define BSSHADER_LIGHTING30SHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "BSShader/HairShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS Lighting30ShaderProperty. Name src: EXE
class Lighting30ShaderProperty : public BSShaderPPLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00863470 XB1.2.1 0x8276D448 PC1.2 0x008728A0 PC1.1 0x0090AC80 PC1.0 0x0090A760 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x00863430 XB1.2.1 0x8276D3E0 PC1.2 0x00872860 PC1.1 0x0090AC40 PC1.0 0x0090A720 XB1.0 ?.
    Lighting30ShaderProperty();
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008643B0 XB1.2.1 0x8276E4D8 PC1.2 0x008737F0 PC1.1 0x0090BC30 PC1.0 0x0090B730 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00863720 XB1.2.1 0x8276E550 PC1.2 0x00872B60 PC1.1 0x0090AF00 PC1.0 0x0090A9E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // FUNCTION PC1.2.1 0x00863480 XB1.2.1 0x8276D458 PC1.2 0x008728C0 PC1.1 0x0090AC90 PC1.0 0x0090A770 XB1.0 ?.
    virtual ~Lighting30ShaderProperty();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00863540 XB1.2.1 ? PC1.2 0x00872980 PC1.1 0x0090AD40 PC1.0 0x0090A820 XB1.0 ?.
    void CopyMembers(Lighting30ShaderProperty* pDest, NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864400 XB1.2.1 0x8278AB90 PC1.2 0x00873840 PC1.1 0x0092A980 PC1.0 0x0090B780 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00863400 XB1.2.1 0x8276D398 PC1.2 0x00872830 PC1.1 0x00929C20 PC1.0 0x00929750 XB1.0 ?.
    virtual UInt16 GetNumberofPasses(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008637D0 XB1.2.1 0x8276D550 PC1.2 0x00872C10 PC1.1 0x0090AFA0 PC1.0 0x0090AA80 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008635E0 XB1.2.1 0x8276E428 PC1.2 0x00872A20 PC1.1 0x0090ADD0 PC1.0 0x0090A8B0 XB1.0 ?.
    virtual void LoadTextures(const char* apDiffuse, bool abLoad, const char* apGlow);

    NiColorA kHairTintColor;                  // F0. Name src: inferred
    bool bLightsTransformed;              // 100. Name src: FNV PDB
    UInt8 aucPad101[3];               // 101. Name src: inferred
    NiPointer<NiTexture> spHairLayerMap;  // 104. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007F4F90 XB1.2.1 ? PC1.2 0x008728B0 PC1.1 F0x008427D0 PC1.0 F0x00803DE0 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
};

#endif
