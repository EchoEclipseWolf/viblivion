// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DSCM_Vertex.h).
#ifndef GAMEBRYO_NID3DSCM_VERTEX_H
#define GAMEBRYO_NID3DSCM_VERTEX_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiD3DSCM_Vertex. Name src: EXE
class NiD3DSCM_Vertex : public NiD3DShaderConstantMap
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A8490 XB1.2.1 0x829D2F68 PC1.2 0x008B37A0 PC1.1 0x008B68E0 PC1.0 0x008B5EC0 XB1.0 ?.
    explicit NiD3DSCM_Vertex(NiD3DRenderer* renderer);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiD3DSCM_Vertex();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x009A47D0 XB1.2.1 ? PC1.2 0x008AF3D0 PC1.1 F0x008B2720 PC1.0 F0x008B1BD0 XB1.0 ?.
    virtual const void* GetType() const;
    static const NiRTTI ms_ucTypeToken;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A49A0 XB1.2.1 0x829D1F08 PC1.2 0x008AF690 PC1.1 0x008B28B0 PC1.0 0x008B1E70 XB1.0 ?.
    virtual Error SetupPredefinedEntry(NiD3DShaderConstantMapEntry*);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A56D0 XB1.2.1 0x829D2FA8 PC1.2 0x008B03F0 PC1.1 0x008B3600 PC1.0 0x008B2BC0 XB1.0 ?.
    virtual Error SetDefinedConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, NiGeometry* , const NiSkinInstance* , const void*, NiGeometryBufferData* , const NiPropertyState* , const NiDynamicEffectState* , const void*, const void*, UInt32);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A4AC0 XB1.2.1 0x829D1AE8 PC1.2 0x008AF7B0 PC1.1 0x008B29D0 PC1.0 0x008B1F90 XB1.0 ?.
    virtual Error SetConstantConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, UInt32);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A61E0 XB1.2.1 0x829D3CE0 PC1.2 0x008B0F00 PC1.1 0x008B4200 PC1.0 0x008B37C0 XB1.0 ?.
    virtual Error SetAttributeConstant(NiD3DShaderProgram*, NiD3DShaderConstantMapEntry*, NiGeometry*, const NiSkinInstance*, const void*, NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, const void*, const void*, UInt32, bool = false, NiExtraData* = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (defined(_DX9) -> 1; defined(_DX9) -> 1).
    // FUNCTION PC1.2.1 0x009A6370 XB1.2.1 0x829D3F48 PC1.2 0x008B1090 PC1.1 0x008B4360 PC1.0 0x008B3920 XB1.0 ?.
    virtual Error SetGlobalConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, UInt32);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A7F90 XB1.2.1 0x829D6DA8 PC1.2 0x008B32A0 PC1.1 0x008B6310 PC1.0 0x008B58F0 XB1.0 ?.
    virtual Error SetOperatorConstant(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const void* pvWorld, const void* pvWorldBound, UInt32 uiPass);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A65B0 XB1.2.1 0x829D2070 PC1.2 0x008B12D0 PC1.1 0x008B45D0 PC1.0 0x008B3B90 XB1.0 ?.
    virtual Error SetupObjectEntry(NiD3DShaderConstantMapEntry*);
    // GLOBAL PC1.2.1 0x00BAA8E0 XB1.2.1 ? PC1.2 0x00BA3BA0 PC1.1 0x00B6D778 PC1.0 0x00B53AF0 XB1.0 ?. Name src: inferred
    static float ms_afObjectData[16];
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A83B0 XB1.2.1 0x829D72D0 PC1.2 0x008B36C0 PC1.1 0x008B6720 PC1.0 0x008B5D00 XB1.0 ?.
    virtual Error SetObjectConstant(NiD3DShaderProgram*, NiD3DShaderConstantMapEntry*, NiGeometry*,
        const NiSkinInstance*, const void*, NiGeometryBufferData*, const NiPropertyState*,
        const NiDynamicEffectState*, const void*, const void*, UInt32);

public:
    // Type location src: Gamebryo 1.2.2.6.
    enum Vertex_DefinedMappings
        {
            SCMV_DEF_INVALID    = 0,
            // Common transforms
            SCMV_DEF_PROJ,
            SCMV_DEF_INVPROJ,
            SCMV_DEF_VIEW,
            SCMV_DEF_INVVIEW,
            SCMV_DEF_WORLD,
            SCMV_DEF_INVWORLD,
            SCMV_DEF_WORLDVIEW,
            SCMV_DEF_INVWORLDVIEW,
            SCMV_DEF_VIEWPROJ,
            SCMV_DEF_INVVIEWPROJ,
            SCMV_DEF_WORLDVIEWPROJ,
            SCMV_DEF_INVWORLDVIEWPROJ,
            // Transpose of common transforms
            SCMV_DEF_PROJ_T,
            SCMV_DEF_INVPROJ_T,
            SCMV_DEF_VIEW_T,
            SCMV_DEF_INVVIEW_T,
            SCMV_DEF_WORLD_T,
            SCMV_DEF_INVWORLD_T,
            SCMV_DEF_WORLDVIEW_T,
            SCMV_DEF_INVWORLDVIEW_T,
            SCMV_DEF_VIEWPROJ_T,
            SCMV_DEF_INVVIEWPROJ_T,
            SCMV_DEF_WORLDVIEWPROJ_T,
            SCMV_DEF_INVWORLDVIEWPROJ_T,
            // Bone matrices
            // These are used for matrix palette skinning. They supply the 
            // WorldViewProj matrix w/ the skin transform concated on as well.
            // This reduces the number of matrix operations that must be 
            // performed for each bone!
            SCMV_DEF_SKINWORLDVIEW,
            SCMV_DEF_INVSKINWORLDVIEW,
            SCMV_DEF_SKINWORLDVIEW_T,
            SCMV_DEF_INVSKINWORLDVIEW_T,
            SCMV_DEF_SKINWORLDVIEWPROJ,
            SCMV_DEF_INVSKINWORLDVIEWPROJ,
            SCMV_DEF_SKINWORLDVIEWPROJ_T,
            SCMV_DEF_INVSKINWORLDVIEWPROJ_T,
            SCMV_DEF_BONE_MATRIX_3,
            SCMV_DEF_BONE_MATRIX_4,
            SCMV_DEF_SKINBONE_MATRIX_3,
            SCMV_DEF_SKINBONE_MATRIX_4,
            // Texture matrices
            SCMV_DEF_TEXTRANSFORMBASE,
            SCMV_DEF_INVTEXTRANSFORMBASE,
            SCMV_DEF_TEXTRANSFORMBASE_T,
            SCMV_DEF_INVTEXTRANSFORMBASE_T,
            SCMV_DEF_TEXTRANSFORMDARK,
            SCMV_DEF_INVTEXTRANSFORMDARK,
            SCMV_DEF_TEXTRANSFORMDARK_T,
            SCMV_DEF_INVTEXTRANSFORMDARK_T,
            SCMV_DEF_TEXTRANSFORMDETAIL,
            SCMV_DEF_INVTEXTRANSFORMDETAIL,
            SCMV_DEF_TEXTRANSFORMDETAIL_T,
            SCMV_DEF_INVTEXTRANSFORMDETAIL_T,
            SCMV_DEF_TEXTRANSFORMGLOSS,
            SCMV_DEF_INVTEXTRANSFORMGLOSS,
            SCMV_DEF_TEXTRANSFORMGLOSS_T,
            SCMV_DEF_INVTEXTRANSFORMGLOSS_T,
            SCMV_DEF_TEXTRANSFORMGLOW,
            SCMV_DEF_INVTEXTRANSFORMGLOW,
            SCMV_DEF_TEXTRANSFORMGLOW_T,
            SCMV_DEF_INVTEXTRANSFORMGLOW_T,
            SCMV_DEF_TEXTRANSFORMBUMP,
            SCMV_DEF_INVTEXTRANSFORMBUMP,
            SCMV_DEF_TEXTRANSFORMBUMP_T,
            SCMV_DEF_INVTEXTRANSFORMBUMP_T,
            SCMV_DEF_TEXTRANSFORMDECAL,
            SCMV_DEF_INVTEXTRANSFORMDECAL,
            SCMV_DEF_TEXTRANSFORMDECAL_T,
            SCMV_DEF_INVTEXTRANSFORMDECAL_T,
            SCMV_DEF_TEXTRANSFORMSHADER,
            SCMV_DEF_INVTEXTRANSFORMSHADER,
            SCMV_DEF_TEXTRANSFORMSHADER_T,
            SCMV_DEF_INVTEXTRANSFORMSHADER_T,
            // Matrix count - used to quickly identify matrix-based entries
            SCMV_DEF_MATRIXTYPE_COUNT,
            // Lighting
            SCMV_DEF_LIGHT_POS_WS = SCMV_DEF_MATRIXTYPE_COUNT,
            SCMV_DEF_LIGHT_DIR_WS,
            SCMV_DEF_LIGHT_POS_OS,
            SCMV_DEF_LIGHT_DIR_OS,
            // Materials
            SCMV_DEF_MATERIAL_DIFFUSE,
            SCMV_DEF_MATERIAL_AMBIENT,
            SCMV_DEF_MATERIAL_SPECULAR,
            SCMV_DEF_MATERIAL_EMISSIVE,
            SCMV_DEF_MATERIAL_POWER,
            // Eye
            SCMV_DEF_EYE_POS,
            SCMV_DEF_EYE_DIR,
            // Constants
            SCMV_DEF_CONSTS_TAYLOR_SIN,
            SCMV_DEF_CONSTS_TAYLOR_COS,
            SCMV_DEF_CONSTS_TIME,           // RenderMonkey
            SCMV_DEF_CONSTS_SINTIME,
            SCMV_DEF_CONSTS_COSTIME,
            SCMV_DEF_CONSTS_TANTIME,
            SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME,
            // Bethesda additions (2.0). Name src: inferred
            SCMV_DEF_AMBIENT_LIGHT_SUM,
            SCMV_DEF_SKINWORLDVIEW_ALT,
            // Insert new predefines above here!
            SCMV_DEF_COUNT
        };

public:
    // Donor API declarations (NiD3DSCM_Vertex; Gamebryo 2.3.0.1 / 1.2.2.6).
    // GLOBAL PC1.2.1 0x00B32584 XB1.2.1 ? PC1.2 0x00B2A02C PC1.1 0x00AE7DC0 PC1.0 0x00AD27B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static unsigned int ms_uiNumMappings;
    // GLOBAL PC1.2.1 0x00B32590 XB1.2.1 ? PC1.2 0x00B2A038 PC1.1 0x00AE7DC8 PC1.0 0x00AD27B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static PredefinedMapping ms_akPredefinedMappings[];
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x009A2480 XB1.2.1 ? PC1.2 0x008AF3E0 PC1.1 F0x008B6910 PC1.0 F0x008B1BE0 XB1.0 ?.
    static bool ParseKeyName(const char* pszOrigName, char* pszTrueName, unsigned int uiMaxLen, unsigned int& uiRegisterCount);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A47E0 XB1.2.1 0x829D1E18 PC1.2 0x008AF4D0 PC1.1 0x008B2730 PC1.0 0x008B1CF0 XB1.0 ?.
    static bool LookUpPredefinedMapping(const char* pszMapping, unsigned int& uiMappingID, unsigned int& uiNumRegisters);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A5510 XB1.2.1 0x829D2DB0 PC1.2 0x008B0200 PC1.1 0x008B3410 PC1.0 0x008B29D0 XB1.0 ?.
    static void SetupTextureTransformMatrix(D3DXMATRIX& kResult, const NiMatrix3* pkTexMatrix = 0, bool bInv = false, bool bTrans = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A4B00 XB1.2.1 0x829D2168 PC1.2 0x008AF7F0 PC1.1 0x008B2A10 PC1.0 0x008B1FD0 XB1.0 ?.
    Error PerformOperatorMultiply(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A4E30 XB1.2.1 0x829D24D0 PC1.2 0x008AFB20 PC1.1 0x008B2D30 PC1.0 0x008B22F0 XB1.0 ?.
    Error PerformOperatorDivide(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A50B0 XB1.2.1 0x829D28C0 PC1.2 0x008AFDA0 PC1.1 0x008B2F90 PC1.0 0x008B2550 XB1.0 ?.
    Error PerformOperatorAdd(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A52E0 XB1.2.1 0x829D2B38 PC1.2 0x008AFFD0 PC1.1 0x008B31D0 PC1.0 0x008B2790 XB1.0 ?.
    Error PerformOperatorSubtract(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, NiShaderAttributeDesc::AttributeType eType1, NiShaderAttributeDesc::AttributeType eType2, bool bInverse, bool bTranspose);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A73C0 XB1.2.1 0x829D50A0 PC1.2 0x008B20E0 PC1.1 0x008B53D0 PC1.0 0x008B4990 XB1.0 ?.
    unsigned int SetupDefinedConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    static NiShaderAttributeDesc::AttributeType LookUpPredefinedMappingType(unsigned int uiMappingID, unsigned int uiNumRegisters);
    static NiShaderAttributeDesc::AttributeType LookUpPredefinedMappingType(const char* pszMapping);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x009A3D20 XB1.2.1 ? PC1.2 F0x008B2CB0 PC1.1 0x008B5FE0 PC1.0 F0x008B7570 XB1.0 ?.
    unsigned int SetupConstantConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, unsigned int uiPass);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x009A4010 XB1.2.1 ? PC1.2 F0x008B2FA0 PC1.1 F0x008B80A0 PC1.0 0x008B55A0 XB1.0 ?.
    unsigned int SetupAttributeConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiPropertyState* pkState, const NiTransform& kWorld, const NiBound& kWorldBound, unsigned int uiPass);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int SetupGlobalConstantValue(unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, unsigned int uiPass);
};

#endif
