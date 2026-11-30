// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/PrecipitationShaderProperty.h).
#ifndef BSSHADER_PRECIPITATIONSHADERPROPERTY_H
#define BSSHADER_PRECIPITATIONSHADERPROPERTY_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS PrecipitationShaderProperty. Name src: EXE
class PrecipitationShaderProperty : public BSShaderProperty
{
public:
    // Copies the velocity, the min and max extents and the rotation speed to the caller. Name inferred.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EF980 XB1.2.1 ? PC1.2 0x007FEBE0 PC1.1 0x00893C40 PC1.0 0x008939B0 XB1.0 ?.
    void GetParameters(NiPoint3& arVelocity, NiPoint3& arMin, NiPoint3& arMax, float& arRotationSpeed);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum PrecipitationType
    {
        PRECIPTYPE_RAIN = 0,
        PRECIPTYPE_SNOW = 1,
        PRECIPTYPE_MAX = 2,
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EFA50 XB1.2.1 0x82709EA8 PC1.2 0x007FECA0 PC1.1 0x00893D30 PC1.0 0x00893AA0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007EFA10 XB1.2.1 0x82709E40 PC1.2 0x007FEC60 PC1.1 0x00893CF0 PC1.0 0x00893A60 XB1.0 ?.
    PrecipitationShaderProperty();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFA80 XB1.2.1 0x82709EB8 PC1.2 0x007FECD0 PC1.1 0x00893D60 PC1.0 0x00893AD0 XB1.0 ?.
    PrecipitationShaderProperty(SInt32 aiParticleCount, float afRotationSpeed, NiPoint3& arVelocity, NiPoint3& arMin, NiPoint3& arMax, PrecipitationType aePrecipType, NiBillboardNode::FaceMode aeFaceMode);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFF80 XB1.2.1 0x8270A1D0 PC1.2 0x007FF1D0 PC1.1 0x00894270 PC1.0 0x00893FE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFE90 XB1.2.1 0x8270A3E0 PC1.2 0x007FF0E0 PC1.1 0x00894150 PC1.0 0x00893EC0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFDB0 XB1.2.1 0x8270A140 PC1.2 0x007FF000 PC1.1 0x00894070 PC1.0 0x00893DE0 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFA60 XB1.2.1 0x8270C1C8 PC1.2 0x00800CA0 PC1.1 0x00893D40 PC1.0 0x00893AB0 XB1.0 ?.
    virtual UInt32 GetClampD3D();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1A40 XB1.2.1 0x8270C1D0 PC1.2 0x007FECB0 PC1.1 0x00893D50 PC1.0 0x00893AC0 XB1.0 ?.
    virtual void SetClampD3D(UInt32 aClampMode);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007F23B0 XB1.2.1 ? PC1.2 0x007FEC40 PC1.1 0x00893CA0 PC1.0 0x00893A10 XB1.0 ?.
    virtual UInt32 GetClampNI();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EF9E0 XB1.2.1 ? PC1.2 F0x00801630 PC1.1 F0x00896400 PC1.0 F0x00896180 XB1.0 ?.
    virtual void SetClampNI(NiTexturingProperty::ClampMode aeClampMode);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFD10 XB1.2.1 0x8270A390 PC1.2 0x007FEF60 PC1.1 0x00893FD0 PC1.0 0x00893D40 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EFBF0 XB1.2.1 0x8270A088 PC1.2 0x007FEE40 PC1.1 0x00893EC0 PC1.0 0x00893C30 XB1.0 ?.
    void CopyMembers(PrecipitationShaderProperty* apDest, NiCloningProcess& arCloning);
    // FUNCTION PC1.2.1 0x007EFB30 XB1.2.1 0x82709F88 PC1.2 0x007FED80 PC1.1 0x00893E10 PC1.0 0x00893B80 XB1.0 ?.
    virtual ~PrecipitationShaderProperty();

    SInt32 iParticleCount;              // 6C. Name src: FNV PDB
    float fRenderPCT;                   // 70. Name src: FNV PDB
    float fRotationSpeed;               // 74. Name src: FNV PDB
    NiPoint3 kMin;                      // 78. Name src: FNV PDB
    NiPoint3 kMax;                      // 84. Name src: FNV PDB
    NiPoint3 kVelocity;                 // 90. Name src: FNV PDB
    NiPointer<NiRefObject> spBaseTexture; // 9C. Name src: FNV PDB
    UInt32 TextureClampMode;            // A0. Name src: FNV PDB
    NiBillboardNode::FaceMode eFaceMode; // A4. Name src: FNV PDB
    PrecipitationType ePrecipType;      // A8. Name src: FNV PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007EFA70 XB1.2.1 ? PC1.2 F0x007FECC0 PC1.1 F0x00809690 PC1.0 F0x00809560 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
};

#endif
