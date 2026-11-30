// File src: inferred.
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SpeedTreeShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007EF9E0 XB1.2.1 0x82709E18 PC1.2 0x00801630 PC1.1 0x00896400 PC1.0 0x00896180 XB1.0 ?.
void SpeedTreeShaderLightingProperty::SetClampNI(NiTexturingProperty::ClampMode aClampMode)
{
    switch (aClampMode)
    {
    case 0:
        TextureClampMode = D3DTADDRESS_CLAMP;
        break;
    case 1:
    case 2:
    case 3:
        TextureClampMode = D3DTADDRESS_WRAP;
        break;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007B2310 XB1.2.1 ? PC1.2 F0x007C0EA0 PC1.1 F0x0061BF00 PC1.0 F0x00895B60 XB1.0 ?.
STSPData* SpeedTreeShaderLightingProperty::GetData()
{
    return spDataA4;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007F1A40 XB1.2.1 ? PC1.2 F0x007FECB0 PC1.1 F0x00893D50 PC1.0 F0x00893AC0 XB1.0 ?.
void SpeedTreeShaderLightingProperty::SetClampD3D(UInt32 aClampMode)
{
    TextureClampMode = aClampMode;
}
