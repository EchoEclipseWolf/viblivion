// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/SpeedTreeBranchShaderProperty.h).
#ifndef BSSHADER_SPEEDTREEBRANCHSHADERPROPERTY_H
#define BSSHADER_SPEEDTREEBRANCHSHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS SpeedTreeBranchShaderProperty. Name src: EXE
class SpeedTreeBranchShaderProperty : public SpeedTreeShaderPPLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F2050 XB1.2.1 0x8270C4A0 PC1.2 0x008012D0 PC1.1 0x00896850 PC1.0 0x008965D0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2030 XB1.2.1 0x8270C3D8 PC1.2 0x008012B0 PC1.1 0x00896830 PC1.0 0x008965B0 XB1.0 ?.
    SpeedTreeBranchShaderProperty(STSPData* apData);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2060 XB1.2.1 0x8270C418 PC1.2 0x008012E0 PC1.1 0x00896870 PC1.0 0x008965F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2210 XB1.2.1 0x8270C588 PC1.2 0x00801490 PC1.1 0x00896990 PC1.0 0x00896710 XB1.0 ?.
    virtual NiAdditionalGeometryData* CreateRendererSpecificProperty(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2180 XB1.2.1 0x8270C510 PC1.2 0x00801400 PC1.1 0x00896910 PC1.0 0x00896690 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2070 XB1.2.1 0x8270C420 PC1.2 0x008012F0 PC1.1 0x00896880 PC1.0 0x00896600 XB1.0 ?.
    virtual SpeedTreeBranchShaderProperty* CreateCopy();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00896860 PC1.0 0x008965E0 XB1.0 ?.
    virtual ~SpeedTreeBranchShaderProperty() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
};

#endif
