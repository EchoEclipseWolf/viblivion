// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/GeometryDecalShaderProperty.h).
#ifndef BSSHADER_GEOMETRYDECALSHADERPROPERTY_H
#define BSSHADER_GEOMETRYDECALSHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "BSShader/SkyShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS GeometryDecalShaderProperty. Name src: EXE
class GeometryDecalShaderProperty : public BSShaderLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00864770 XB1.2.1 0x8276E640 PC1.2 0x00873BD0 PC1.1 0x0090BCA0 PC1.0 0x0090B7D0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x00864750 XB1.2.1 0x8276E600 PC1.2 0x00873BB0 PC1.1 0x0090BC80 PC1.0 0x0090B7B0 XB1.0 ?.
    GeometryDecalShaderProperty();
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864900 XB1.2.1 0x8276E7C0 PC1.2 0x00873D60 PC1.1 0x0090BE30 PC1.0 0x0090B960 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864830 XB1.2.1 0x8276E710 PC1.2 0x00873C90 PC1.1 0x0090BD60 PC1.0 0x0090B890 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008647B0 XB1.2.1 0x8276E6B0 PC1.2 0x00873C10 PC1.1 0x0090BCE0 PC1.0 0x0090B810 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0090BCB0 PC1.0 0x0090B7E0 XB1.0 ?.
    virtual ~GeometryDecalShaderProperty() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
};

#endif
