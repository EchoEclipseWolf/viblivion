// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DSCM_Pixel.h).
#ifndef GAMEBRYO_NID3DSCM_PIXEL_H
#define GAMEBRYO_NID3DSCM_PIXEL_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiD3DSCM_Pixel. Name src: EXE
class NiD3DSCM_Pixel : public NiD3DShaderConstantMap
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A4750 XB1.2.1 0x829D0740 PC1.2 0x008AF350 PC1.1 0x008B8680 PC1.0 0x008B7B30 XB1.0 ?.
    explicit NiD3DSCM_Pixel(NiD3DRenderer* renderer);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiD3DSCM_Pixel();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x009A2470 XB1.2.1 ? PC1.2 0x008AD5A0 PC1.1 0x008B6900 PC1.0 0x008B5EE0 XB1.0 ?.
    virtual const void* GetType() const;
    static const NiRTTI ms_ucTypeToken;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A26F0 XB1.2.1 0x829CF788 PC1.2 0x008AD730 PC1.1 0x008B6B60 PC1.0 0x008B6030 XB1.0 ?.
    virtual Error SetupPredefinedEntry(NiD3DShaderConstantMapEntry*);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A3310 XB1.2.1 0x829D0780 PC1.2 0x008AE500 PC1.1 0x008B7770 PC1.0 0x008B6C40 XB1.0 ?.
    virtual Error SetDefinedConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, NiGeometry* , const NiSkinInstance* , const void*, NiGeometryBufferData* , const NiPropertyState* , const NiDynamicEffectState* , const void*, const void*, UInt32);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A27A0 XB1.2.1 0x829CF4E0 PC1.2 0x008AD7E0 PC1.1 0x008B6C10 PC1.0 0x008B60E0 XB1.0 ?.
    virtual Error SetConstantConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, UInt32);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A35A0 XB1.2.1 0x829D0AF0 PC1.2 0x008AE790 PC1.1 0x008B7990 PC1.0 0x008B6E60 XB1.0 ?.
    virtual Error SetAttributeConstant(NiD3DShaderProgram*, NiD3DShaderConstantMapEntry*, NiGeometry*, const NiSkinInstance*, const void*, NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, const void*, const void*, UInt32, bool = false, NiExtraData* = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (defined(_DX9) -> 1; defined(_DX9) -> 1).
    // FUNCTION PC1.2.1 0x009A3730 XB1.2.1 0x829D0D58 PC1.2 0x008AE920 PC1.1 0x008B7AF0 PC1.0 0x008B6FC0 XB1.0 ?.
    virtual Error SetGlobalConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, UInt32);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A4370 XB1.2.1 0x829D14E8 PC1.2 0x008AEF70 PC1.1 0x008B8390 PC1.0 0x008B7840 XB1.0 ?.
    virtual Error SetOperatorConstant(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const void* pvWorld, const void* pvWorldBound, UInt32 uiPass);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A27E0 XB1.2.1 0x829CF850 PC1.2 0x008AD820 PC1.1 0x008B6C50 PC1.0 0x008B6120 XB1.0 ?.
    virtual Error SetupObjectEntry(NiD3DShaderConstantMapEntry*);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A3970 XB1.2.1 0x829D1000 PC1.2 0x008AEB60 PC1.1 0x008B7D60 PC1.0 0x008B7230 XB1.0 ?.
    virtual Error SetObjectConstant(NiD3DShaderProgram*, NiD3DShaderConstantMapEntry*, NiGeometry*,
        const NiSkinInstance*, const void*, NiGeometryBufferData*, const NiPropertyState*,
        const NiDynamicEffectState*, const void*, const void*, UInt32);

public:
    // Type location src: Gamebryo 1.2.2.6.
    enum Pixel_DefinedMappings
        {
            SCMP_DEF_INVALID    = 0,
            // Constants
            SCMP_DEF_CONSTS_TAYLOR_SIN,
            SCMP_DEF_CONSTS_TAYLOR_COS,
            SCMP_DEF_CONSTS_TIME,           // RenderMonkey
            SCMP_DEF_CONSTS_SINTIME,
            SCMP_DEF_CONSTS_COSTIME,
            SCMP_DEF_CONSTS_TANTIME,
            SCMP_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME,
            // Materials
            SCMP_DEF_MATERIAL_DIFFUSE,
            SCMP_DEF_MATERIAL_AMBIENT,
            SCMP_DEF_MATERIAL_SPECULAR,
            SCMP_DEF_MATERIAL_EMISSIVE,
            SCMP_DEF_MATERIAL_POWER,
            // Insert new predefines above here!
            SCMP_DEF_COUNT
        };

public:
    // Donor API declarations (NiD3DSCM_Pixel; Gamebryo 2.3.0.1 / 1.2.2.6).
    // GLOBAL PC1.2.1 0x00B3245C XB1.2.1 ? PC1.2 0x00B29F04 PC1.1 0x00AE81D8 PC1.0 0x00AD2BC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static unsigned int ms_uiNumMappings;
    // GLOBAL PC1.2.1 0x00B32460 XB1.2.1 ? PC1.2 0x00B29F08 PC1.1 0x00AE81E0 PC1.0 0x00AD2BD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static PredefinedMapping ms_akPredefinedMappings[];
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A2480 XB1.2.1 0x829D1D30 PC1.2 F0x008AF3E0 PC1.1 0x008B6910 PC1.0 0x008B1BE0 XB1.0 ?.
    static bool ParseKeyName(const char* pszOrigName, char* pszTrueName, unsigned int uiMaxLen, unsigned int& uiRegisterCount);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A2570 XB1.2.1 0x829CF698 PC1.2 0x008AD5B0 PC1.1 0x008B6A20 PC1.0 0x008B5EF0 XB1.0 ?.
    static bool LookUpPredefinedMapping(const char* pszMapping, unsigned int& uiMappingID, unsigned int& uiNumRegisters);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A28A0 XB1.2.1 0x829CF948 PC1.2 0x008AD8E0 PC1.1 0x008B6D30 PC1.0 0x008B6200 XB1.0 ?.
    Error PerformOperatorMultiply(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A2BD0 XB1.2.1 0x829CFCB0 PC1.2 0x008ADC10 PC1.1 0x008B7060 PC1.0 0x008B6530 XB1.0 ?.
    Error PerformOperatorDivide(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A2E50 XB1.2.1 0x829D00A0 PC1.2 0x008ADE90 PC1.1 0x008B72C0 PC1.0 0x008B6790 XB1.0 ?.
    Error PerformOperatorAdd(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A3080 XB1.2.1 0x829D0318 PC1.2 0x008AE0C0 PC1.1 0x008B7500 PC1.0 0x008B69D0 XB1.0 ?.
    Error PerformOperatorSubtract(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x009A3A60 XB1.2.1 0x829D1140 PC1.2 0x008AEC50 PC1.1 0x008B7E50 PC1.0 0x008B7320 XB1.0 ?.
    unsigned int SetupDefinedConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A2640 XB1.2.1 0x829CF470 PC1.2 0x008AD680 PC1.1 0x008B6AB0 PC1.0 0x008B5F80 XB1.0 ?.
    static unsigned int LookUpPredefinedMapping(const char* pszMapping);
    static NiShaderAttributeDesc::AttributeType LookUpPredefinedMappingType(unsigned int uiMappingID, unsigned int uiNumRegisters);
    static NiShaderAttributeDesc::AttributeType LookUpPredefinedMappingType(const char* pszMapping);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A3D20 XB1.2.1 0x829D65E8 PC1.2 0x008B2CB0 PC1.1 F0x008B5FE0 PC1.0 0x008B7570 XB1.0 ?.
    unsigned int SetupConstantConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, unsigned int uiPass);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A4010 XB1.2.1 0x829D69C0 PC1.2 0x008B2FA0 PC1.1 0x008B80A0 PC1.0 F0x008B55A0 XB1.0 ?.
    unsigned int SetupAttributeConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiPropertyState* pkState, const NiTransform& kWorld, const NiBound& kWorldBound, unsigned int uiPass);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int SetupGlobalConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, unsigned int uiPass);
};

#endif
