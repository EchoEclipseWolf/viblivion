// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderConstantMap.h).
#ifndef GAMEBRYO_NID3DSHADERCONSTANTMAP_H
#define GAMEBRYO_NID3DSHADERCONSTANTMAP_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

class NiDynamicEffect;
class NiDynamicEffectState;
class NiGeometry;
class NiSkinInstance;
class NiGeometryBufferData;
class NiPropertyState;

// Type location src: FNV PDB.
// CLASS NiD3DShaderConstantMap. Name src: EXE
class NiD3DShaderConstantMap : public NiRefObject
{
public:
    // Type location src: Gamebryo 2.3.0.1.
    enum Usage { SCM_USAGE_PIXEL = 1, SCM_USAGE_VERTEX = 2 };
    typedef UInt32 Error;

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A46A0 XB1.2.1 0x829D05F0 PC1.2 0x008AF2A0 PC1.1 0x008B6830 PC1.0 0x008B5E10 XB1.0 ?.
    explicit NiD3DShaderConstantMap(NiD3DRenderer* renderer);
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A9900 XB1.2.1 0x829D8278 PC1.2 0x008BEFC0 PC1.1 0x00934A40 PC1.0 0x00934540 XB1.0 ?.
    virtual ~NiD3DShaderConstantMap();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x009A4720 XB1.2.1 ? PC1.2 0x008AF320 PC1.1 0x008B2720 PC1.0 0x008B1BD0 XB1.0 ?.
    virtual const void* GetType() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00435CC0 XB1.2.1 ? PC1.2 F0x008BE070 PC1.1 F0x00933CD0 PC1.0 F0x009337D0 XB1.0 ?.
    static inline bool IsExactType(const void* type,
        const NiD3DShaderConstantMap* map)
    {
        if (!map)
            return false;
        return map->GetType() == type;
    }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiNode* IsNode() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiGeometry* IsGeometry() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiTriBasedGeom* IsTriBasedGeom() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiParticles* IsParticlesGeom() { return 0; }

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A8660 XB1.2.1 0x829D83A0 PC1.2 0x008BDB00 PC1.1 0x009337C0 PC1.0 0x009332C0 XB1.0 ?.
    virtual Error AddEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName = 0, UInt32 uiDataSize = 0, UInt32 uiDataStride = 0, const void* pvDataSource = 0, bool bCopyData = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A8800 XB1.2.1 0x829D8668 PC1.2 0x008BDCA0 PC1.1 0x00933950 PC1.0 0x00933450 XB1.0 ?.
    virtual Error AddPredefinedEntry(const char* pszKey, UInt32 uiExtra,
        UInt32 uiShaderRegister, const char* pszVariableName);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A8890 XB1.2.1 0x829D8740 PC1.2 0x008BDD30 PC1.1 0x009339D0 PC1.0 0x009334D0 XB1.0 ?.
    virtual Error AddAttributeEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride, const void* pvDataSource, bool bCopyData = true);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A8C40 XB1.2.1 0x829D91D8 PC1.2 0x008BE100 PC1.1 0x00933D50 PC1.0 0x00933850 XB1.0 ?.
    virtual Error AddConstantEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride, const void* pvDataSource, bool bCopyData = true);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A8940 XB1.2.1 0x829D8828 PC1.2 0x008BDDE0 PC1.1 0x00933A70 PC1.0 0x00933570 XB1.0 ?.
    virtual Error AddGlobalEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride, const void* pvDataSource, bool bCopyData = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A8A50 XB1.2.1 0x829D8988 PC1.2 0x008BDEF0 PC1.1 0x00933B50 PC1.0 0x00933650 XB1.0 ?.
    virtual Error AddOperatorEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra,
        UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A8AE0 XB1.2.1 0x829D8A48 PC1.2 0x008BDF80 PC1.1 0x00933BD0 PC1.0 0x009336D0 XB1.0 ?.
    virtual Error AddObjectEntry(const char* pszKey, UInt32 uiShaderRegister,
        const char* pszVariableName, UInt32 uiObjectIndex, UInt32 eObjectType);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A9740 XB1.2.1 0x829D8B38 PC1.2 0x008BEE00 PC1.1 0x00934880 PC1.0 0x00934380 XB1.0 ?.
    virtual Error RemoveEntry(const char* pszKey);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A8DD0 XB1.2.1 0x829D8BE0 PC1.2 0x008BE290 PC1.1 0x00933EA0 PC1.0 0x009339A0 XB1.0 ?.
    virtual NiD3DShaderConstantMapEntry* GetEntry(const char* pszKey);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A8E20 XB1.2.1 0x829D8C68 PC1.2 0x008BE2E0 PC1.1 0x00933EF0 PC1.0 0x009339F0 XB1.0 ?.
    virtual NiD3DShaderConstantMapEntry* GetEntryAtIndex(UInt32 uiIndex);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A8E30 XB1.2.1 0x829D8C78 PC1.2 0x008BE2F0 PC1.1 0x00933F00 PC1.0 0x00933A00 XB1.0 ?.
    virtual Error SetShaderConstants(NiD3DShaderProgram* pkShaderProgram, NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const void* pkPartition, NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const void* kWorld, const void* kWorldBound, UInt32 uiPass = 0, bool bGlobal = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A9620 XB1.2.1 0x829D8FA8 PC1.2 0x008BEAE0 PC1.1 0x00934760 PC1.0 0x00934260 XB1.0 ?.
    virtual UInt32 GetEntryIndex(const char* pszKey);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x009A97B0 XB1.2.1 ? PC1.2 0x008BEE70 PC1.1 0x009348F0 PC1.0 0x009343F0 XB1.0 ?.
    virtual void SortByEnabled();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A9AD0 XB1.2.1 ? PC1.2 0x008BF190 PC1.1 0x00934BF0 PC1.0 0x009346F0 XB1.0 ?.
    virtual Error InsertEntry(NiD3DShaderConstantMapEntry* entry);
    virtual Error SetupPredefinedEntry(NiD3DShaderConstantMapEntry*) = 0;
    virtual Error SetDefinedConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, NiGeometry* , const NiSkinInstance* , const void*, NiGeometryBufferData* , const NiPropertyState* , const NiDynamicEffectState* , const void*, const void*, UInt32) = 0;
    virtual Error SetConstantConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, UInt32) = 0;
    virtual Error SetAttributeConstant(NiD3DShaderProgram*, NiD3DShaderConstantMapEntry*, NiGeometry*, const NiSkinInstance*, const void*, NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, const void*, const void*, UInt32, bool = false, NiExtraData* = 0) = 0;
    virtual Error SetGlobalConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, UInt32) = 0;
    virtual Error SetOperatorConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, NiGeometry* , const NiSkinInstance* , const NiPropertyState* , const NiDynamicEffectState* , const void*, const void*, UInt32) = 0;
    virtual Error SetupObjectEntry(NiD3DShaderConstantMapEntry*) = 0;
    virtual Error SetObjectConstant(NiD3DShaderProgram* , NiD3DShaderConstantMapEntry*, NiGeometry* , const NiSkinInstance* , const void*, NiGeometryBufferData* , const NiPropertyState* , const NiDynamicEffectState* , const void*, const void*, UInt32) = 0;

protected:
    // GLOBAL PC1.2.1 0x00BAA944 XB1.2.1 ? PC1.2 0x00BA3D74 PC1.1 0x00B6D9A0 PC1.0 0x00B53D00 XB1.0 ?. Name src: inferred
    static const NiRTTI ms_ucTypeToken;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A92E0 XB1.2.1 0x829D96B8 PC1.2 0x008BE7A0 PC1.1 0x009343C0 PC1.0 0x00933EC0 XB1.0 ?.
    const void* MapConstantValue(NiD3DShaderConstantMapEntry* pkEntry);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A9040 XB1.2.1 0x829D93D0 PC1.2 0x008BE500 PC1.1 0x00934130 PC1.0 0x00933C30 XB1.0 ?.
    const void* MapAttributeValue(NiD3DShaderConstantMapEntry* pkEntry, NiExtraData* pkExtra);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Error EvaluateOperator(NiD3DShaderConstantMapEntry* entry, void* geometry,
        const void* skin, const void* state, float* result, UInt32& resultCount);
    // Type location src: Gamebryo 2.3.0.1.
    enum ObjectMappings
    {
        SCM_OBJ_INVALID = 0,
        SCM_OBJ_DIMMER,
        SCM_OBJ_UNDIMMEDAMBIENT,
        SCM_OBJ_UNDIMMEDDIFFUSE,
        SCM_OBJ_UNDIMMEDSPECULAR,
        SCM_OBJ_AMBIENT,
        SCM_OBJ_DIFFUSE,
        SCM_OBJ_SPECULAR,
        SCM_OBJ_WORLDPOSITION,
        SCM_OBJ_MODELPOSITION,
        SCM_OBJ_WORLDDIRECTION,
        SCM_OBJ_MODELDIRECTION,
        SCM_OBJ_WORLDTRANSFORM,
        SCM_OBJ_MODELTRANSFORM,
        SCM_OBJ_SPOTATTENUATION,
        SCM_OBJ_ATTENUATION,
        SCM_OBJ_WORLDPROJECTIONMATRIX,
        SCM_OBJ_MODELPROJECTIONMATRIX,
        SCM_OBJ_WORLDPROJECTIONTRANSLATION,
        SCM_OBJ_MODELPROJECTIONTRANSLATION,
        SCM_OBJ_WORLDCLIPPINGPLANE,
        SCM_OBJ_MODELCLIPPINGPLANE,
        SCM_OBJ_TEXCOORDGEN,
        SCM_OBJ_COUNT
    };
    // Type location src: inferred.
    // CLASS NiD3DShaderConstantMap::PredefinedMapping. Name src: Gamebryo 1.2.2.6
    struct PredefinedMapping
    {
        UInt32 m_uiMappingID;  // Name src: Gamebryo 1.2.2.6
        const char* m_pszMappingName;  // Name src: Gamebryo 1.2.2.6
    };
    // GLOBAL PC1.2.1 0x00B32588 XB1.2.1 ? PC1.2 0x00B2A030 PC1.1 0x00AE7DC4 PC1.0 0x00AD27B4 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static UInt32 ms_uiObjectMappingCount;
    // GLOBAL PC1.2.1 0x00B328F0 XB1.2.1 ? PC1.2 0x00B2A398 PC1.1 0x00AE8128 PC1.0 0x00AD2B18 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static PredefinedMapping ms_akObjectMappings[22];
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A55C0 XB1.2.1 0x829D1B70 PC1.2 0x008B02B0 PC1.1 0x008B34C0 PC1.0 0x008B2A80 XB1.0 ?.
    static bool LookUpObjectMapping(const char* pcMapping, unsigned int& uiMappingID);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A5610 XB1.2.1 0x829D1BE8 PC1.2 0x008B0300 PC1.1 0x008B3510 PC1.0 0x008B2AD0 XB1.0 ?.
    static NiShaderAttributeDesc::AttributeType LookUpObjectMappingType(unsigned int uiMapping,
        unsigned int& uiRegCount, unsigned int& uiFloatCount);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A8290 XB1.2.1 0x829D7168 PC1.2 0x008B35A0 PC1.1 0x008B6600 PC1.0 0x008B5BE0 XB1.0 ?.
    static NiDynamicEffect* GetDynamicEffectForObject(
        const NiDynamicEffectState* pkEffectState, UInt32 eObjectType,
        unsigned int uiObjectIndex);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A66F0 XB1.2.1 0x829D42E8 PC1.2 0x008B1410 PC1.1 0x008B4730 PC1.0 0x008B3CF0 XB1.0 ?.
    static bool GetDynamicEffectData(void* pvData, unsigned int uiDataSize,
        UInt32 eMapping, NiDynamicEffect* pkDynEffect, NiGeometry* pkGeometry,
        const NiSkinInstance* pkSkin, const void* pkPartition,
        NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState,
        const NiDynamicEffectState* pkEffects, const void* kWorld,
        const void* kWorldBound, unsigned int uiPass);

    Usage m_eUsage;             // 08. Name src: Gamebryo 1.2.2.6
    NiTArray<NiPointer<NiD3DShaderConstantMapEntry> > m_aspEntries; // 0C. Name src: Gamebryo 1.2.2.6
    bool m_bModified;           // 1C. Name src: Gamebryo 1.2.2.6
    NiD3DShaderProgram* m_pkLastShaderProgram;// 20. Name src: Gamebryo 1.2.2.6
    Error m_eLastError;         // 24. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;        // 28. Name src: Gamebryo 1.2.2.6
    NiD3DRenderer* m_pkD3DRenderer;      // 2C. Name src: Gamebryo 1.2.2.6
    NiD3DRenderState* m_pkD3DRenderState;   // 30. Name src: Gamebryo 1.2.2.6
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Error GetLastError() const { return m_eLastError; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetModified() const { return m_bModified; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModified(bool v) { m_bModified = v; }

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Usage GetUsage();

public:
    // Donor API declarations (NiD3DShaderConstantMap; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetEntryCount() { return m_aspEntries.GetEffectiveSize(); }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A8BD0 XB1.2.1 0x829D81F0 PC1.2 0x008BE090 PC1.1 0x00933CF0 PC1.0 0x009337F0 XB1.0 ?.
    void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    static void SetupTextureTransformMatrix(D3DXMATRIX& kResult, const NiMatrix3* pkTexMatrix = 0, bool bInv = false, bool bTrans = false, unsigned int uiTexCoordSize = 4);
    void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    void SetD3DRenderState(NiD3DRenderState* pkRS);
    // GLOBAL PC1.2.1 0x00B329C4 XB1.2.1 ? PC1.2 0x00B2BD90 PC1.1 0x00AE8270 PC1.0 0x00AD2C60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static float ms_vTaylorSin[4];
    // GLOBAL PC1.2.1 0x00B329D4 XB1.2.1 ? PC1.2 0x00B2BDA0 PC1.1 0x00AE8280 PC1.0 0x00AD2C70 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static float ms_vTaylorCos[4];
    // GLOBAL PC1.2.1 0x00BAA990 XB1.2.1 ? PC1.2 0x00BA3DC0 PC1.1 0x00B6D8B0 PC1.0 0x00B53C10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static float ms_vMappingValue[4];
    // GLOBAL PC1.2.1 0x00BAA9A0 XB1.2.1 ? PC1.2 0x00BA3DD0 PC1.1 0x00B6D960 PC1.0 0x00B53CC0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static D3DXMATRIX ms_mMappingValue;
    // GLOBAL PC1.2.1 0x00BAA930 XB1.2.1 ? PC1.2 0x00BA3D60 PC1.1 0x00B6D850 PC1.0 0x00B53BB0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static BOOL ms_bMappingValue;
    // GLOBAL PC1.2.1 0x00BAA934 XB1.2.1 ? PC1.2 0x00BA3D64 PC1.1 0x00B6D854 PC1.0 0x00B53BB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static int ms_aiMappingValue[4];
    static D3DXALIGNEDMATRIX ms_kMatrices[2];
    static float ms_afVector4[2][4];
    static D3DXALIGNEDMATRIX ms_kMatrixResult;
    static float ms_fVector4Result[4];
    // GLOBAL PC1.2.1 0x00AB2C20 XB1.2.1 ? PC1.2 0x00A92FE0 PC1.1 0x00A6E354 PC1.0 0x00A5D6FC XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static const float ms_fDirLightDistance;
    static float ms_afObjectData[16];
    // GLOBAL PC1.2.1 0x00B329E4 XB1.2.1 0x82A664F0 PC1.2 0x00B2BDB0 PC1.1 0x00AE8290 PC1.0 0x00AD2C80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const char* ms_pcTimeExtraDataName;
    static D3DXALIGNEDMATRIX ms_kD3DMat[2];
    static D3DXVECTOR4 ms_kD3DVector4[2];
    static D3DXALIGNEDMATRIX ms_kD3DMatResult;
    static D3DXVECTOR4 ms_kD3DVector4Result;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiD3DShaderConstantMap::Usage NiD3DShaderConstantMap::GetUsage()
{
    return m_eUsage;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x009A6670 XB1.2.1 0x829D41F0 PC1.2 0x008B1390 PC1.1 0x008B46B0 PC1.0 0x008B3C70 XB1.0 ?.
bool IsObjectLightType(NiDynamicEffect* effect, UInt32 type);

#endif
