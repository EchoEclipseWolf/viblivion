// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/SkyShaderProperty.h).
#ifndef BSSHADER_SKYSHADERPROPERTY_H
#define BSSHADER_SKYSHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS SkyShaderProperty. Name src: EXE
class SkyShaderProperty : public BSShaderProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C5260 XB1.2.1 0x826CF118 PC1.2 0x007D3C80 PC1.1 0x00863CB0 PC1.0 0x00863B80 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007C5190 XB1.2.1 0x826CF060 PC1.2 0x007D3BB0 PC1.1 0x00863BD0 PC1.0 0x00863AA0 XB1.0 ?.
    SkyShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5460 XB1.2.1 0x826CF500 PC1.2 0x007D3E90 PC1.1 0x00863EB0 PC1.0 0x00863D80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C5340 XB1.2.1 ? PC1.2 0x007D3D70 PC1.1 0x00863D80 PC1.0 0x00863C50 XB1.0 ?.
    void CopyMembers(SkyShaderProperty* pDest, NiCloningProcess& arCloneData);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5600 XB1.2.1 0x826CF3B8 PC1.2 0x007D4030 PC1.1 0x00864040 PC1.0 0x00863F10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C53B0 XB1.2.1 0x826CF240 PC1.2 0x007D3DE0 PC1.1 0x00863E00 PC1.0 0x00863CD0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C54E0 XB1.2.1 0x826CF328 PC1.2 0x007D3F10 PC1.1 0x00863F20 PC1.0 0x00863DF0 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // FUNCTION PC1.2.1 0x007C5270 XB1.2.1 0x826CF128 PC1.2 0x007D3CA0 PC1.1 0x00863CC0 PC1.0 0x00863B90 XB1.0 ?.
    virtual ~SkyShaderProperty();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00802890 XB1.2.1 ? PC1.2 F0x00811D80 PC1.1 F0x008BC830 PC1.0 F0x008BC620 XB1.0 ?.
    void SetBaseMap(NiRefObject* apObject);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetSOType() const { return soType; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBlendValue() const { return fBlendValue; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetCloudLayer() const { return usCloudLayer; }

    NiColorA VertexColor;                  // 6C. Name src: OR PDB
    NiPointer<NiRefObject> spBaseMap;   // 7C. Name src: FNV PDB
    float fBlendValue;                     // 80. Name src: FNV PDB
    UInt16 usCloudLayer;                   // 84. Name src: FNV PDB
    UInt8 aucPad86[2];                // 86. Name src: inferred
    UInt32 soType;                   // 88. Name src: FNV PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00741360 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
public:
    enum
    {
        SO_SUN = 0,
        SO_SUN_GLARE = 1,
        SO_ATMOSPHERE = 2,
        SO_CLOUDS = 3,
        SO_SKYQUAD = 4,
        SO_STARS = 5,
        SO_MOON = 6,
        SO_MOON_SHADOW = 7,
        SO_OTHER = 8,
    };
};

#endif
