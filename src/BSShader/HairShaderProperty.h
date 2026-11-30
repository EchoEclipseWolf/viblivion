// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/HairShaderProperty.h).
#ifndef BSSHADER_HAIRSHADERPROPERTY_H
#define BSSHADER_HAIRSHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS HairShaderProperty. Name src: EXE
class HairShaderProperty : public BSShaderPPLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008825D0 XB1.2.1 0x82789FC0 PC1.2 0x00891A30 PC1.1 0x00929DF0 PC1.0 0x00929920 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x008823F0 XB1.2.1 0x82789EB8 PC1.2 0x00891850 PC1.1 0x00929C50 PC1.0 0x00929780 XB1.0 ?.
    HairShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00882A60 XB1.2.1 0x8278AB40 PC1.2 0x00891EC0 PC1.1 0x0092A230 PC1.0 0x00929D60 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00882FC0 XB1.2.1 0x8278A9A0 PC1.2 0x00892420 PC1.1 0x0092A820 PC1.0 0x0092A350 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008825E0 XB1.2.1 0x82789FD0 PC1.2 0x00891A40 PC1.1 0x00929E00 PC1.0 0x00929930 XB1.0 ?.
    virtual ~HairShaderProperty();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00882AE0 XB1.2.1 0x8278A238 PC1.2 0x00891F40 PC1.1 0x0092A2A0 PC1.0 0x00929DD0 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeometry, SInt32 aiEnabledPasses, UInt32* apuiPassCount,
        bool abUpdateList);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00864400 XB1.2.1 ? PC1.2 F0x00873840 PC1.1 F0x0092A980 PC1.0 F0x0090B780 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00863400 XB1.2.1 ? PC1.2 F0x00872830 PC1.1 F0x00929C20 PC1.0 F0x00929750 XB1.0 ?.
    virtual UInt16 GetNumberofPasses(NiGeometry* apGeometry);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008828C0 XB1.2.1 0x8278A828 PC1.2 0x00891D20 PC1.1 0x0092A0A0 PC1.0 0x00929BD0 XB1.0 ?.
    virtual void LoadTextures(const char* apDiffuse, bool abLoad, const char* apGlow);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008827E0 XB1.2.1 0x8278A1C0 PC1.2 0x00891C40 PC1.1 0x00929FD0 PC1.0 0x00929B00 XB1.0 ?.
    void CopyMembers(HairShaderProperty* pDest, NiCloningProcess& arCloneData);

public:
    NiPointer<NiRefObject> spPrimaryLight;   // F0. Name src: FNV PDB
    NiPointer<NiRefObject> spPreviousPrimaryLight;   // F4. Name src: FNV PDB
    NiPoint3 pHairLightPos[3];              // F8. Name src: FNV PDB
    float fHairLightRadius[3];                // 11C. Name src: FNV PDB
    NiColorA pHairLightColor[3];             // 128. Name src: FNV PDB
    NiColorA pHairTintColor;             // 158 hair shader low/high parameters. Name src: FNV PDB
    NiPointer<NiTexture> spHeightMap;  // 168. Name + type src: FNV PDB
    NiPointer<NiTexture> spHairLayerMap;  // 16C. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
};

#endif
