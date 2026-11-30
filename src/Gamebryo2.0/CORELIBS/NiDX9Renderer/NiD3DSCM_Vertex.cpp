// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DSCM_Vertex.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include <math.h>
#include <string.h>

namespace
{
    // Type location src: inferred.
    struct Mapping { UInt32 id; const char* name; };  // Name src: inferred
    const Mapping s_vertexMappings[] = {
        {1,"Proj"},{1,"Projection"},{2,"InvProj"},{2,"InvProjection"},
        {3,"View"},{4,"InvView"},{5,"World"},{6,"InvWorld"},
        {7,"WorldView"},{8,"InvWorldView"},{9,"ViewProj"},{9,"ViewProjection"},
        {10,"InvViewProj"},{10,"InvViewProjection"},{11,"WorldViewProj"},
        {11,"WorldViewProjection"},{12,"InvWorldViewProj"},{12,"InvWorldViewProjection"},
        {13,"ProjTranspose"},{14,"InvProjTranspose"},{15,"ViewTranspose"},
        {16,"InvViewTranspose"},{17,"WorldTranspose"},{18,"InvWorldTranspose"},
        {19,"WorldViewTranspose"},{20,"InvWorldViewTranspose"},
        {21,"ViewProjTranspose"},{22,"InvViewProjTranspose"},
        {23,"WorldViewProjTranspose"},{24,"InvWorldViewProjTranspose"},
        {25,"SkinWorldView"},{26,"InvSkinWorldView"},{27,"SkinWorldViewTranspose"},
        {28,"InvSkinWorldViewTranspose"},{29,"SkinWorldViewProj"},
        {30,"InvSkinWorldViewProj"},{31,"SkinWorldViewProjTranspose"},
        {32,"InvSkinWorldViewProjTranspose"},{33,"BoneMatrix3"},{34,"BoneMatrix4"},
        {35,"SkinBoneMatrix3"},{36,"SkinBoneMatrix4"},
        {37,"TexTransformBase"},{38,"InvTexTransformBase"},
        {39,"TexTransformBaseTranspose"},{40,"InvTexTransformBaseTranspose"},
        {41,"TexTransformDark"},{42,"InvTexTransformDark"},
        {43,"TexTransformDarkTranspose"},{44,"InvTexTransformDarkTranspose"},
        {45,"TexTransformDetail"},{46,"InvTexTransformDetail"},
        {47,"TexTransformDetailTranspose"},{48,"InvTexTransformDetailTranspose"},
        {49,"TexTransformGloss"},{50,"InvTexTransformGloss"},
        {51,"TexTransformGlossTranspose"},{52,"InvTexTransformGlossTranspose"},
        {53,"TexTransformGlow"},{54,"InvTexTransformGlow"},
        {55,"TexTransformGlowTranspose"},{56,"InvTexTransformGlowTranspose"},
        {57,"TexTransformBump"},{58,"InvTexTransformBump"},
        {59,"TexTransformBumpTranspose"},{60,"InvTexTransformBumpTranspose"},
        {61,"TexTransformDecal"},{62,"InvTexTransformDecal"},
        {63,"TexTransformDecalTranspose"},{64,"InvTexTransformDecalTranspose"},
        {65,"TexTransformShader"},{66,"InvTexTransformShader"},
        {67,"TexTransformShaderTranspose"},{68,"InvTexTransformShaderTranspose"},
        {69,"LightPosWS"},{70,"LightDirWS"},{71,"LightPosOS"},{72,"LightDirOS"},
        {73,"MaterialDiffuse"},{73,"Diffuse"},{74,"MaterialAmbient"},{74,"Ambient"},
        {75,"MaterialSpecular"},{75,"Specular"},{76,"MaterialEmissive"},
        {77,"MaterialPower"},{77,"SpecularPower"},{78,"EyePos"},{79,"EyeDir"},
        {80,"TaylorSin"},{81,"TaylorCos"},{82,"time"},{83,"sin_time"},
        {84,"cos_time"},{85,"tan_time"},{86,"time_sin_cos_tan"}
    };

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ParseRegisterSuffix(const char* source, char* key, UInt32& registers)
    {
        NiStrcpy(key, 260, source);
        const char* underscore = strrchr(source, '_');
        if (!underscore || !underscore[1] || underscore[2]) return true;
        if (underscore[1] < '0' || underscore[1] > '9') return true;
        registers = underscore[1] - '0';
        key[underscore - source] = 0;
        return true;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 FindVertexMapping(const char* source, UInt32& registers)
    {
        char key[260]; ParseRegisterSuffix(source, key, registers);
        for (UInt32 i = 0; i < sizeof(s_vertexMappings)/sizeof(s_vertexMappings[0]); ++i)
            if (!_stricmp(key, s_vertexMappings[i].name)) return s_vertexMappings[i].id;
        return 0;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MatrixCopy(float* dest, const float* source)
    {
        memcpy(dest, source, 16 * sizeof(float));
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MatrixMultiply(float* result, const float* left, const float* right)
    {
        float temp[16];
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 4; ++column)
            {
                float value = 0.0f;
                for (UInt32 index = 0; index < 4; ++index)
                    value += left[row * 4 + index] * right[index * 4 + column];
                temp[row * 4 + column] = value;
            }
        MatrixCopy(result, temp);
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MatrixTranspose(float* matrix)
    {
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = row + 1; column < 4; ++column)
            {
                const float value = matrix[row * 4 + column];
                matrix[row * 4 + column] = matrix[column * 4 + row];
                matrix[column * 4 + row] = value;
            }
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool MatrixInverse(float* matrix)
    {
        float augmented[4][8];
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 8; ++column)
                augmented[row][column] = column < 4 ? matrix[row * 4 + column] :
                    (column - 4 == row ? 1.0f : 0.0f);

        for (UInt32 pivot = 0; pivot < 4; ++pivot)
        {
            UInt32 best = pivot;
            for (UInt32 row = pivot + 1; row < 4; ++row)
                if (fabs(augmented[row][pivot]) > fabs(augmented[best][pivot]))
                    best = row;
            if (fabs(augmented[best][pivot]) < 1.0e-8f) return false;
            if (best != pivot)
                for (UInt32 column = 0; column < 8; ++column)
                {
                    const float value = augmented[pivot][column];
                    augmented[pivot][column] = augmented[best][column];
                    augmented[best][column] = value;
                }
            const float divisor = augmented[pivot][pivot];
            for (UInt32 column = 0; column < 8; ++column)
                augmented[pivot][column] /= divisor;
            for (UInt32 row = 0; row < 4; ++row)
                if (row != pivot)
                {
                    const float factor = augmented[row][pivot];
                    for (UInt32 column = 0; column < 8; ++column)
                        augmented[row][column] -= factor * augmented[pivot][column];
                }
        }
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 4; ++column)
                matrix[row * 4 + column] = augmented[row][column + 4];
        return true;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetupTextureMatrix(float* result, const NiMatrix3* source,
        bool inverse, bool transpose)
    {
        memset(result, 0, 16 * sizeof(float));
        if (source)
        {
            result[0] = source->GetEntry(0, 0);
            result[4] = source->GetEntry(0, 1);
            result[12] = source->GetEntry(0, 2);
            result[1] = source->GetEntry(1, 0);
            result[5] = source->GetEntry(1, 1);
            result[13] = source->GetEntry(1, 2);
            if (inverse) MatrixInverse(result);
            if (transpose) MatrixTranspose(result);
        }
        else
            result[0] = result[5] = result[10] = result[15] = 1.0f;
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A8490 XB1.2.1 0x829D2F68 PC1.2 0x008B37A0 PC1.1 0x008B68E0 PC1.0 0x008B5EC0 XB1.0 ?.
NiD3DSCM_Vertex::NiD3DSCM_Vertex(NiD3DRenderer* pkRenderer) :
    NiD3DShaderConstantMap(pkRenderer)
{
}
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiD3DSCM_Vertex::~NiD3DSCM_Vertex() {}

// INIT PC1.2.1 0x00A163A0 XB1.2.1 ? PC1.2 0x00A05840 PC1.1 0x009EEB40 PC1.0 0x009DD4F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BAA920 XB1.2.1 ? PC1.2 0x00BA3BE0 PC1.1 0x00B6D7B8 PC1.0 0x00B53B30 XB1.0 ?. Name src: inferred
const NiRTTI NiD3DSCM_Vertex::ms_ucTypeToken("NiD3DSCM_Vertex", &NiD3DShaderConstantMap::ms_ucTypeToken);

// Name src: inferred.
// FUNCTION PC1.2.1 0x009A47D0 XB1.2.1 ? PC1.2 0x008AF3D0 PC1.1 F0x008B2720 PC1.0 F0x008B1BD0 XB1.0 ?.
const void* NiD3DSCM_Vertex::GetType() const { return &ms_ucTypeToken; }

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A49A0 XB1.2.1 0x829D1F08 PC1.2 0x008AF690 PC1.1 0x008B28B0 PC1.0 0x008B1E70 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetupPredefinedEntry(NiD3DShaderConstantMapEntry* pkEntry)
{
    // Look up the key.
    bool bFound = false;
    PredefinedMapping* pkMapping = 0;

    unsigned int uiRegCount = 4;
    unsigned int uiMappingID;

    if (!LookUpPredefinedMapping(pkEntry->GetKey(), uiMappingID, uiRegCount))
        return NID3DERR_INVALIDMAPPING;
    
    NiShaderAttributeDesc::AttributeType eAttribType = 
        LookUpPredefinedMappingType(uiMappingID, uiRegCount);
    unsigned int uiFlags = pkEntry->GetFlags();
    uiFlags &= ~NiD3DShaderConstantMapEntry::GetAttributeMask();
    uiFlags |= NiD3DShaderConstantMapEntry::GetAttributeFlags(eAttribType);
    pkEntry->SetFlags(uiFlags);

    if (uiMappingID != 0)
    {
        if (uiMappingID < SCMV_DEF_MATRIXTYPE_COUNT)
        {
            if ((uiMappingID == SCMV_DEF_BONE_MATRIX_3) ||
                (uiMappingID == SCMV_DEF_SKINBONE_MATRIX_3))
            {
                // Determine the register count from the bone count
                unsigned int uiBoneCount = (pkEntry->GetExtra() &
                    0xffff0000) >> 16;
                pkEntry->SetRegisterCount(uiBoneCount * 3);
            }
            else
            if ((uiMappingID == SCMV_DEF_BONE_MATRIX_4) ||
                (uiMappingID == SCMV_DEF_SKINBONE_MATRIX_4))
            {
                // Determine the register count from the bone count
                unsigned int uiBoneCount = (pkEntry->GetExtra() &
                    0xffff0000) >> 16;
                pkEntry->SetRegisterCount(uiBoneCount * 4);
            }
            else
            if ((uiMappingID == SCMV_DEF_SKINWORLDVIEW) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEW) ||
                (uiMappingID == SCMV_DEF_SKINWORLDVIEW_T) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEW_T) ||
                (uiMappingID == SCMV_DEF_SKINWORLDVIEWPROJ) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (uiMappingID == SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (uiMappingID == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                // We are NOT allowing the reg count to be selected on 
                // these!
                pkEntry->SetRegisterCount(4);
            }
            else
            {
                pkEntry->SetRegisterCount(uiRegCount);
            }
        }

        // FOUND IT!
        pkEntry->SetInternal(uiMappingID);

        switch (uiMappingID)
        {
            // Constants
            // We will just set these.
        case SCMV_DEF_CONSTS_TAYLOR_SIN:
            pkEntry->SetData(sizeof(D3DVECTOR4), sizeof(D3DVECTOR4), 
                (void*)&ms_vTaylorSin, false);
            break;
        case SCMV_DEF_CONSTS_TAYLOR_COS:
            pkEntry->SetData(sizeof(D3DVECTOR4), sizeof(D3DVECTOR4), 
                (void*)&ms_vTaylorCos, false);
            break;
        }
        bFound = true;
    }

    if (!bFound)
        return NID3DERR_INVALIDMAPPING;

    return NISHADERERR_OK;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A4AC0 XB1.2.1 0x829D1AE8 PC1.2 0x008AF7B0 PC1.1 0x008B29D0 PC1.0 0x008B1F90 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetConstantConstant(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, UInt32 uiPass)
{
    // Just set the data
    const void* pvData = MapConstantValue(pkEntry);
    if (!pvData)
        return NISHADERERR_UNKNOWN;

    if (pkShaderProgram->SetVertexShaderConstant(pkEntry, pvData))
        return NISHADERERR_OK;
    else
        return NID3DERR_SETCONSTANTFAILED;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A5510 XB1.2.1 0x829D2DB0 PC1.2 0x008B0200 PC1.1 0x008B3410 PC1.0 0x008B29D0 XB1.0 ?.
void NiD3DSCM_Vertex::SetupTextureTransformMatrix(D3DXMATRIX& kResult,
    const NiMatrix3* pkTexMatrix, bool bInv, bool bTrans)
{
    if (pkTexMatrix)
    {
        kResult._11 = pkTexMatrix->GetEntry(0, 0);
        kResult._21 = pkTexMatrix->GetEntry(0, 1);
        kResult._31 = 0.0f;
        kResult._41 = pkTexMatrix->GetEntry(0, 2);
        kResult._12 = pkTexMatrix->GetEntry(1, 0);
        kResult._22 = pkTexMatrix->GetEntry(1, 1);
        kResult._32 = 0.0f;
        kResult._42 = pkTexMatrix->GetEntry(1, 2);

        kResult._13 = kResult._23 =
            kResult._33 = kResult._43 = 0.0f;
        kResult._14 = kResult._24 =
            kResult._34 = kResult._44 = 0.0f;

        if (bInv)
            D3DXMatrixInverse(&kResult, 0, &kResult);
        if (bTrans)
            D3DXMatrixTranspose(&kResult, &kResult);
    }
    else
    {
        D3DXMatrixIdentity(&kResult);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A56D0 XB1.2.1 0x829D2FA8 PC1.2 0x008B03F0 PC1.1 0x008B3600 PC1.0 0x008B2BC0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetDefinedConstant(NiD3DShaderProgram* program,NiD3DShaderConstantMapEntry* entry,NiGeometry* geometry,const NiSkinInstance* skinValue,const void* partitionValue,NiGeometryBufferData* pkBuffData,const NiPropertyState* state,const NiDynamicEffectState* pkEffects,const void* kWorld,const void* kWorldBound,UInt32 uiPass)
{
    NiD3DError eResult = NISHADERERR_OK;
    unsigned int uiInternal = entry->GetInternal();
    switch (uiInternal)
    {
        // Transformations
    case SCMV_DEF_PROJ:
    case SCMV_DEF_INVPROJ:
    case SCMV_DEF_PROJ_T:
    case SCMV_DEF_INVPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVPROJ) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_PROJ_T) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = m_pkD3DRenderer->GetD3DProj();

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_VIEW:
    case SCMV_DEF_INVVIEW:
    case SCMV_DEF_VIEW_T:
    case SCMV_DEF_INVVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEW) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEW_T) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = m_pkD3DRenderer->GetD3DView();

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_WORLD:
    case SCMV_DEF_INVWORLD:
    case SCMV_DEF_WORLD_T:
    case SCMV_DEF_INVWORLD_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLD) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLD_T) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DMat = *(((const D3DXMATRIX*)m_pkD3DRenderer->GetD3DWorld()));
            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_WORLDVIEW:
    case SCMV_DEF_INVWORLDVIEW:
    case SCMV_DEF_WORLDVIEW_T:
    case SCMV_DEF_INVWORLDVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(((const D3DXMATRIX*)m_pkD3DRenderer->GetD3DWorld()));
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DMat = kD3DWorld * kD3DView;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_VIEWPROJ:
    case SCMV_DEF_INVVIEWPROJ:
    case SCMV_DEF_VIEWPROJ_T:
    case SCMV_DEF_INVVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DMat = kD3DView * kD3DProj;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_WORLDVIEWPROJ:
    case SCMV_DEF_INVWORLDVIEWPROJ:
    case SCMV_DEF_WORLDVIEWPROJ_T:
    case SCMV_DEF_INVWORLDVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *(((const D3DXMATRIX*)m_pkD3DRenderer->GetD3DWorld()));
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();
            D3DXALIGNEDMATRIX kD3DWorldView = kD3DWorld * kD3DView;
            D3DXALIGNEDMATRIX kD3DMat = kD3DWorldView * kD3DProj;

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
        // Bone matrices
    case SCMV_DEF_SKINWORLDVIEW:
    case SCMV_DEF_INVSKINWORLDVIEW:
    case SCMV_DEF_SKINWORLDVIEW_T:
    case SCMV_DEF_INVSKINWORLDVIEW_T:
    case SCMV_DEF_SKINWORLDVIEW_ALT:
        {
            if (!skinValue)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(skinValue->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            D3DXALIGNEDMATRIX kD3DMat = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;
            bool bView = true;

            if (uiInternal == SCMV_DEF_SKINWORLDVIEW_ALT)
            {
                bView = false;
            }
            else
            {
                if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEW) ||
                    (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
                {
                    bInv = true;
                }
                if ((uiInternal == SCMV_DEF_SKINWORLDVIEW_T) ||
                    (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
                {
                    bTrans = true;
                }
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the View part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();

            if (bView)
                D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DView);

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_SKINWORLDVIEWPROJ:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        {
            if (!skinValue)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(skinValue->GetSkinToWorldWorldToSkinMatrix());
            assert(pkD3DS2WW2S);

            D3DXALIGNEDMATRIX kD3DMat = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the ViewProjection part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = m_pkD3DRenderer->GetD3DView();
            D3DXALIGNEDMATRIX kD3DProj = m_pkD3DRenderer->GetD3DProj();

            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DView);
            D3DXMatrixMultiply(&kD3DMat, &kD3DMat, &kD3DProj);

            if (bInv)
                D3DXMatrixInverse(&kD3DMat, 0, &kD3DMat);
            if (bTrans)
                D3DXMatrixTranspose(&kD3DMat, &kD3DMat);

            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_BONE_MATRIX_3:
    case SCMV_DEF_BONE_MATRIX_4:
    case SCMV_DEF_SKINBONE_MATRIX_3:
    case SCMV_DEF_SKINBONE_MATRIX_4:
        {
            // Set the bone matrices - we are assuming they were already
            // updated in the PreProcessPipeline or UpdatePipeline call.
            if (!skinValue)
                break;

            assert(pkPartition);

            float* pfBoneMatrices = (float*)(skinValue->GetBoneMatrices());
            assert(pfBoneMatrices);

            // We need to re-map the bone matrices here.
            unsigned int uiBMRegs = skinValue->GetBoneMatrixRegisters();
            (void)(uiBMRegs == 3);

            if (!program->SetVertexShaderConstantArray(entry,
                pfBoneMatrices, ((const NiSkinPartition::Partition*)partitionValue)->m_usBones, uiBMRegs,
                ((const NiSkinPartition::Partition*)partitionValue)->m_pusBones))
            {
                eResult = NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
        // Texture transforms
    case SCMV_DEF_TEXTRANSFORMBASE:
    case SCMV_DEF_INVTEXTRANSFORMBASE:
    case SCMV_DEF_TEXTRANSFORMBASE_T:
    case SCMV_DEF_INVTEXTRANSFORMBASE_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBaseMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBASE_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDARK:
    case SCMV_DEF_INVTEXTRANSFORMDARK:
    case SCMV_DEF_TEXTRANSFORMDARK_T:
    case SCMV_DEF_INVTEXTRANSFORMDARK_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDARK_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDETAIL:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDetailMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDETAIL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOSS:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlossMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOSS_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOW:
    case SCMV_DEF_INVTEXTRANSFORMGLOW:
    case SCMV_DEF_TEXTRANSFORMGLOW_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOW_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlowMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOW_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMBUMP:
    case SCMV_DEF_INVTEXTRANSFORMBUMP:
    case SCMV_DEF_TEXTRANSFORMBUMP_T:
    case SCMV_DEF_INVTEXTRANSFORMBUMP_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBUMP_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDECAL:
    case SCMV_DEF_INVTEXTRANSFORMDECAL:
    case SCMV_DEF_TEXTRANSFORMDECAL_T:
    case SCMV_DEF_INVTEXTRANSFORMDECAL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDecalMap(entry->GetExtra());
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDECAL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMSHADER:
    case SCMV_DEF_INVTEXTRANSFORMSHADER:
    case SCMV_DEF_TEXTRANSFORMSHADER_T:
    case SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            NiTexturingProperty* pkTexProp = state->GetTexturing();
            if (pkTexProp)
            {
                NiTexturingProperty::Map* pkShaderMap = 
                    pkTexProp->GetShaderMap(entry->GetExtra());
                if (pkShaderMap)
                {
                    NiTextureTransform* pkTextureTransform = 
                        pkShaderMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMSHADER_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            D3DXALIGNEDMATRIX kD3DMat;
            SetupTextureTransformMatrix(kD3DMat, pkMatrix, bInv, bTrans);
            if (!program->SetVertexShaderConstant(entry, &kD3DMat))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
        // Lighting
    case SCMV_DEF_LIGHT_POS_WS:
    case SCMV_DEF_LIGHT_DIR_WS:
    case SCMV_DEF_LIGHT_POS_OS:
    case SCMV_DEF_LIGHT_DIR_OS:
        break;
        // Materials
    case SCMV_DEF_MATERIAL_DIFFUSE:
        {
            NiMaterialProperty* pkMaterial = state->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetDiffuseColor().r;
                kColor.y = pkMaterial->GetDiffuseColor().g;
                kColor.z = pkMaterial->GetDiffuseColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!program->SetVertexShaderConstant(entry, 
                    &kColor))
                {
                   eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_AMBIENT:
        {
            NiMaterialProperty* pkMaterial = state->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetAmbientColor().r;
                kColor.y = pkMaterial->GetAmbientColor().g;
                kColor.z = pkMaterial->GetAmbientColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!program->SetVertexShaderConstant(entry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_SPECULAR:
        {
            NiMaterialProperty* pkMaterial = state->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetSpecularColor().r;
                kColor.y = pkMaterial->GetSpecularColor().g;
                kColor.z = pkMaterial->GetSpecularColor().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!program->SetVertexShaderConstant(entry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_EMISSIVE:
        {
            NiMaterialProperty* pkMaterial = state->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetEmittance().r;
                kColor.y = pkMaterial->GetEmittance().g;
                kColor.z = pkMaterial->GetEmittance().b;
                kColor.w = pkMaterial->GetAlpha();

                if (!program->SetVertexShaderConstant(entry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
    case SCMV_DEF_MATERIAL_POWER:
        {
            NiMaterialProperty* pkMaterial = state->GetMaterial();
            if (pkMaterial)
            {
                D3DXVECTOR4 kColor;

                kColor.x = pkMaterial->GetShineness();
                kColor.y = pkMaterial->GetShineness();
                kColor.z = pkMaterial->GetShineness();
                kColor.w = pkMaterial->GetShineness();

                if (!program->SetVertexShaderConstant(entry, 
                    &kColor))
                {
                    eResult = NID3DERR_SETCONSTANTFAILED;
                }
            }
        }
        break;
        // Eye
    case SCMV_DEF_EYE_POS:
    case SCMV_DEF_EYE_DIR:
        break;
        // Constants
    case SCMV_DEF_CONSTS_TAYLOR_SIN:
    case SCMV_DEF_CONSTS_TAYLOR_COS:
        // Just set the data
        if (!program->SetVertexShaderConstant(entry))
            eResult = NID3DERR_SETCONSTANTFAILED;
        break;
        // Time
    case SCMV_DEF_CONSTS_TIME:
    case SCMV_DEF_CONSTS_SINTIME:
    case SCMV_DEF_CONSTS_COSTIME:
    case SCMV_DEF_CONSTS_TANTIME:
    case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribue from the geometry and set it
            NiFloatExtraData* pkFloatED = 
                (NiFloatExtraData*)geometry->GetExtraData(
                    NiD3DShaderConstantMap::ms_pcTimeExtraDataName);
            if (!pkFloatED)
            {
                // Flag this error
                eResult = NID3DERR_ENTRYNOTFOUND;
            }

            float fTime = pkFloatED->GetValue();
            float afData[4];

            switch (uiInternal)
            {
            case SCMV_DEF_CONSTS_TIME:
                {
                    afData[0] = fTime;
                    afData[1] = fTime;
                    afData[2] = fTime;
                    afData[3] = fTime;
                }
                break;
            case SCMV_DEF_CONSTS_SINTIME:
                {
                    float fSin = sinf(fTime);
                    afData[0] = fSin;
                    afData[1] = fSin;
                    afData[2] = fSin;
                    afData[3] = fSin;
                }
                break;
            case SCMV_DEF_CONSTS_COSTIME:
                {
                    float fCos = cosf(fTime);
                    afData[0] = fCos;
                    afData[1] = fCos;
                    afData[2] = fCos;
                    afData[3] = fCos;
                }
                break;
            case SCMV_DEF_CONSTS_TANTIME:
                {
                    float fTan = tanf(fTime);
                    afData[0] = fTan;
                    afData[1] = fTan;
                    afData[2] = fTan;
                    afData[3] = fTan;
                }
                break;
            case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
                {
                    afData[0] = fTime;
                    afData[1] = sinf(fTime);
                    afData[2] = cosf(fTime);
                    afData[3] = tanf(fTime);
                }
                break;
            default:
                assert(!"Time set --> Invalid case!");
                return NID3DERR_ENTRYNOTFOUND;
            }

            if (!program->SetVertexShaderConstant(entry, afData))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    case SCMV_DEF_AMBIENT_LIGHT_SUM:
        {
            // Bethesda: sum of the dimmed ambient light colors.
            NiColorA kAmbient(0.0f, 0.0f, 0.0f, 1.0f);
            if (pkEffects)
            {
                NiDynEffectStateIter pkPos =
                    pkEffects->GetLightHeadPos();
                while (pkPos)
                {
                    NiLight* pkLight = pkEffects->GetNextLight(pkPos);
                    NiAmbientLight* pkAmbient = (NiAmbientLight*)
                        NiObject::DynamicCast(&NiAmbientLight::ms_RTTI,
                        pkLight);
                    if (pkAmbient)
                    {
                        NiColor kColor = pkAmbient->GetAmbientColor() *
                            pkAmbient->GetDimmer();
                        kAmbient.r += kColor.r;
                        kAmbient.g += kColor.g;
                        kAmbient.b += kColor.b;
                    }
                }
            }
            if (!program->SetVertexShaderConstant(entry, &kAmbient.r))
                eResult = NID3DERR_SETCONSTANTFAILED;
        }
        break;
    }

    return eResult;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A61E0 XB1.2.1 0x829D3CE0 PC1.2 0x008B0F00 PC1.1 0x008B4200 PC1.0 0x008B37C0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetAttributeConstant(NiD3DShaderProgram* pkShaderProgram,NiD3DShaderConstantMapEntry* pkEntry,NiGeometry* pkGeometry,const NiSkinInstance*,const void*,NiGeometryBufferData*,const NiPropertyState*,const NiDynamicEffectState*,const void*,const void*,UInt32 uiPass,bool,NiExtraData* pkCache)
{
    if (pkGeometry == NULL)
        return NISHADERERR_UNKNOWN;

    NiExtraData* pkExtra = 0;
    NiSCMExtraData* pkShaderData = (NiSCMExtraData*)pkCache;
    if (pkShaderData)
    {
        pkExtra = pkShaderData->GetNextEntry20<NiSCMExtraData::VERTEX>(pkEntry->GetShaderRegister(), uiPass);
    }
    if (!pkExtra)
        pkExtra = pkGeometry->GetExtraData(pkEntry->GetKey());

    const void* pvValue;
    if (!pkExtra)
    {
        // Attribute not found - use default value
        pvValue = MapConstantValue(pkEntry);
        if (pvValue == NULL)
            return NID3DERR_ENTRYNOTFOUND;
    }
    else
    {
        pvValue = MapAttributeValue(pkEntry, pkExtra);
        if (!pvValue)
            return NID3DERR_INVALIDMAPPING;
    }
    assert (pvValue);

    if (pkEntry->IsMatrix4())
    {
        // We can 'cheat' here, since we know that it will fill all 4
        // components of the constant register!
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, pvValue, 4))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if ((pkEntry->IsPoint3()) || 
        (pkEntry->IsPoint4()) || 
        (pkEntry->IsPoint2()) || 
        (pkEntry->IsFloat()) || 
        (pkEntry->IsColor()) ||
        (pkEntry->IsUnsignedInt()) ||
        (pkEntry->IsBool()))
    {
        // Bools and ints have already been mapped to floats if necessary
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, pvValue))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if (pkEntry->IsMatrix3())
    {
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, pvValue, 3))
            return NID3DERR_SETCONSTANTFAILED;
    }
    else if (pkEntry->IsTexture())
    {
        // Textures are hooked up when setting the sampler states
    }

    return NISHADERERR_OK;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (defined(_DX9) -> 1; defined(_DX9) -> 1).
// FUNCTION PC1.2.1 0x009A6370 XB1.2.1 0x829D3F48 PC1.2 0x008B1090 PC1.1 0x008B4360 PC1.0 0x008B3920 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetGlobalConstant(NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, UInt32 uiPass)
{
    NiD3DError eResult = NISHADERERR_OK;
    if (pkEntry->IsBool())
    {
#if 1
        // The data is only a single bool...
        ms_bMappingValue = *((bool*)pkEntry->GetDataSource());
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            &ms_bMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#else //#if 1
        ms_vMappingValue[0] = 
            (*((const bool*)pkEntry->GetDataSource()) ? 1.0f : 0.0f);
        ms_vMappingValue[1] = ms_vMappingValue[0];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[0];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#endif //#if 1
    }
    else if (pkEntry->IsUnsignedInt())
    {
        // The data is only a single unsigned int...
#if 1
        ms_aiMappingValue[0] = *((const int*)pkEntry->GetDataSource());
        ms_aiMappingValue[1] = ms_aiMappingValue[0];
        ms_aiMappingValue[2] = ms_aiMappingValue[0];
        ms_aiMappingValue[3] = ms_aiMappingValue[0];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_aiMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#else //#if 1
        ms_vMappingValue[0] = 
            (float)(*((const int*)pkEntry->GetDataSource()));
        ms_vMappingValue[1] = ms_vMappingValue[0];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[0];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
#endif //#if 1
    }
    else if (pkEntry->IsFloat())
    {
        // Data is only a single float
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = ms_vMappingValue[0];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[0];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsPoint2())
    {
        // Data is only 2 floats
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = pfData[1];
        ms_vMappingValue[2] = ms_vMappingValue[0];
        ms_vMappingValue[3] = ms_vMappingValue[1];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsPoint3())
    {
        // Data is only 3 floats
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = pfData[1];
        ms_vMappingValue[2] = pfData[2];
        ms_vMappingValue[3] = 1.0f;

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsPoint4() || pkEntry->IsColor())
    {
        // Data is 4 floats
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_vMappingValue[0] = pfData[0];
        ms_vMappingValue[1] = pfData[1];
        ms_vMappingValue[2] = pfData[2];
        ms_vMappingValue[3] = pfData[3];

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_vMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsMatrix3())
    {
        // Data is a 3x3 matrix
        float* pfData = (float*)pkEntry->GetDataSource();
        ms_mMappingValue._11 = pfData[0];
        ms_mMappingValue._12 = pfData[1];
        ms_mMappingValue._13 = pfData[2];
        ms_mMappingValue._14 = 0.0f;
        ms_mMappingValue._21 = pfData[3];
        ms_mMappingValue._22 = pfData[4];
        ms_mMappingValue._23 = pfData[5];
        ms_mMappingValue._24 = 0.0f;
        ms_mMappingValue._31 = pfData[6];
        ms_mMappingValue._32 = pfData[7];
        ms_mMappingValue._33 = pfData[8];
        ms_mMappingValue._34 = 0.0f;

        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            ms_mMappingValue))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }
    else if (pkEntry->IsMatrix4())
    {
        // Data is a 4x4 matrix
        
        if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, 
            pkEntry->GetDataSource()))
        {
            eResult = NID3DERR_SETCONSTANTFAILED;
        }
    }

    return eResult;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A65B0 XB1.2.1 0x829D2070 PC1.2 0x008B12D0 PC1.1 0x008B45D0 PC1.0 0x008B3B90 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetupObjectEntry(
    NiD3DShaderConstantMapEntry* pkEntry)
{
    unsigned int uiLen = strlen(pkEntry->GetKey()) + 1;
    char* pcName = new char[uiLen];
    NiStrcpy(pcName, uiLen, pkEntry->GetKey());

    char* __restrict pcSeparator = strstr(pcName, "@@");
    if (!pcSeparator)
        return NID3DERR_INVALIDMAPPING;
    *pcSeparator = 0;

    unsigned int uiRegCount = 0;
    unsigned int uiID;
    {
        unsigned int uiMappingID;
        if (!LookUpObjectMapping(pcName, uiMappingID))
            return NID3DERR_INVALIDMAPPING;
        delete[] pcName;
        uiID = uiMappingID;
    }

    {
        unsigned int uiFloatCount;
        UInt32 eAttribType =
            LookUpObjectMappingType(uiID, uiRegCount, uiFloatCount);
        unsigned int uiFlags = pkEntry->GetFlags();
        uiFlags &= ~NiD3DShaderConstantMapEntry::GetAttributeMask();
        uiFlags |= NiD3DShaderConstantMapEntry::GetAttributeFlags(eAttribType);
        pkEntry->SetFlags(uiFlags);
    }

    if (uiID != 0)
    {
        pkEntry->SetInternal(uiID);
        pkEntry->SetRegisterCount(uiRegCount);
    }
    else
    {
        return NID3DERR_INVALIDMAPPING;
    }

    return NISHADERERR_OK;
}

float NiD3DSCM_Vertex::ms_afObjectData[16];

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A83B0 XB1.2.1 0x829D72D0 PC1.2 0x008B36C0 PC1.1 0x008B6720 PC1.0 0x008B5D00 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetObjectConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry,
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin,
    const void* pkPartition, NiGeometryBufferData* pkBuffData,
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const void* kWorld, const void* kWorldBound, UInt32 uiPass)
{
    NiD3DShaderConstantMap::Error eResult = NISHADERERR_OK;

    NiDynamicEffect* pkDynEffect = GetDynamicEffectForObject(pkEffects,
        pkEntry->GetObjectType(), pkEntry->GetExtra());

    UInt32 eMapping = pkEntry->GetInternal();
    {
        unsigned int uiRegCount, uiFloatCount;
        NiShaderAttributeDesc::AttributeType eType = LookUpObjectMappingType(eMapping, uiRegCount,
            uiFloatCount);
        if (eType == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED)
            return NID3DERR_ENTRYNOTFOUND;

        if (!GetDynamicEffectData((void*)&ms_afObjectData,
            uiRegCount * 4 * sizeof(float), eMapping, pkDynEffect,
            pkGeometry, pkSkin, pkPartition, pkBuffData, pkState, pkEffects,
            kWorld, kWorldBound, uiPass))
        {
            eResult = (NiD3DShaderConstantMap::Error)0x80000060;
        }
    }

    if (!pkShaderProgram->SetVertexShaderConstant(pkEntry, &ms_afObjectData))
        eResult = NID3DERR_SETCONSTANTFAILED;

    return eResult;
}

// FUNCTION PC1.2.1 0x009A56A0 XB1.2.1 0x829D1CD0 PC1.2 0x008B03C0 PC1.1 0x008B35D0 PC1.0 0x008B2B90 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x009A2480 XB1.2.1 ? PC1.2 0x008AF3E0 PC1.1 F0x008B6910 PC1.0 F0x008B1BE0 XB1.0 ?.
bool NiD3DSCM_Vertex::ParseKeyName(const char* pszOrigName,
    char* pszTrueName, unsigned int uiMaxLen, unsigned int& uiRegisterCount)
{
    if (uiMaxLen + 1 < _MAX_PATH)
        return false;

    char szFullKey[_MAX_PATH];
    NiStrcpy(szFullKey, _MAX_PATH, pszOrigName);
    NiStrcpy(pszTrueName, _MAX_PATH, pszOrigName);

    char* pszKey = strchr(szFullKey, '_');
    if (pszKey)
    {
        if (!isdigit(pszKey[1]) || pszKey[2] != 0)
            return true;

        char* pcContext;
        pszKey = strtok_s(szFullKey, "_", &pcContext);

        char* pszToken = strtok_s(NULL, "_", &pcContext);
        if (pszToken)
        {
            uiRegisterCount = atoi(pszToken);
            NiStrcpy(pszTrueName, uiMaxLen, pszKey);
        }
    }

    return true;
}

// GLOBAL PC1.2.1 0x00B32584 XB1.2.1 ? PC1.2 0x00B2A02C PC1.1 0x00AE7DC0 PC1.0 0x00AD27B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
unsigned int NiD3DSCM_Vertex::ms_uiNumMappings = 108;

// GLOBAL PC1.2.1 0x00B32590 XB1.2.1 ? PC1.2 0x00B2A038 PC1.1 0x00AE7DC8 PC1.0 0x00AD27B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DShaderConstantMap::PredefinedMapping NiD3DSCM_Vertex::ms_akPredefinedMappings[] =
{
    { SCMV_DEF_INVALID, "Invalid" },
    { SCMV_DEF_PROJ, "Proj" },
    { SCMV_DEF_PROJ, "Projection" },
    { SCMV_DEF_INVPROJ, "InvProj" },
    { SCMV_DEF_INVPROJ, "InvProjection" },
    { SCMV_DEF_VIEW, "View" },
    { SCMV_DEF_INVVIEW, "InvView" },
    { SCMV_DEF_WORLD, "World" },
    { SCMV_DEF_INVWORLD, "InvWorld" },
    { SCMV_DEF_WORLDVIEW, "WorldView" },
    { SCMV_DEF_INVWORLDVIEW, "InvWorldView" },
    { SCMV_DEF_VIEWPROJ, "ViewProj" },
    { SCMV_DEF_VIEWPROJ, "ViewProjection" },
    { SCMV_DEF_INVVIEWPROJ, "InvViewProj" },
    { SCMV_DEF_INVVIEWPROJ, "InvViewProjection" },
    { SCMV_DEF_WORLDVIEWPROJ, "WorldViewProj" },
    { SCMV_DEF_WORLDVIEWPROJ, "WorldViewProjection" },
    { SCMV_DEF_INVWORLDVIEWPROJ, "InvWorldViewProj" },
    { SCMV_DEF_INVWORLDVIEWPROJ, "InvWorldViewProjection" },
    { SCMV_DEF_PROJ_T, "ProjTranspose" },
    { SCMV_DEF_PROJ_T, "ProjectionTranspose" },
    { SCMV_DEF_INVPROJ_T, "InvProjTranspose" },
    { SCMV_DEF_INVPROJ_T, "InvProjectionTranspose" },
    { SCMV_DEF_VIEW_T, "ViewTranspose" },
    { SCMV_DEF_INVVIEW_T, "InvViewTranspose" },
    { SCMV_DEF_WORLD_T, "WorldTranspose" },
    { SCMV_DEF_INVWORLD_T, "InvWorldTranspose" },
    { SCMV_DEF_WORLDVIEW_T, "WorldViewTranspose" },
    { SCMV_DEF_INVWORLDVIEW_T, "InvWorldViewTranspose" },
    { SCMV_DEF_VIEWPROJ_T, "ViewProjTranspose" },
    { SCMV_DEF_VIEWPROJ_T, "ViewProjectionTranspose" },
    { SCMV_DEF_INVVIEWPROJ_T, "InvViewProjTranspose" },
    { SCMV_DEF_INVVIEWPROJ_T, "InvViewProjectionTranspose" },
    { SCMV_DEF_WORLDVIEWPROJ_T, "WorldViewProjTranspose" },
    { SCMV_DEF_WORLDVIEWPROJ_T, "WorldViewProjectionTranspose" },
    { SCMV_DEF_INVWORLDVIEWPROJ_T, "InvWorldViewProjTranspose" },
    { SCMV_DEF_INVWORLDVIEWPROJ_T, "InvWorldViewProjectionTranspose" },
    { SCMV_DEF_SKINWORLDVIEW, "SkinWorldView" },
    { SCMV_DEF_INVSKINWORLDVIEW, "InvSkinWorldView" },
    { SCMV_DEF_SKINWORLDVIEW_T, "SkinWorldViewTranspose" },
    { SCMV_DEF_INVSKINWORLDVIEW_T, "InvSkinWorldViewTranspose" },
    { SCMV_DEF_SKINWORLDVIEWPROJ, "SkinWorldViewProj" },
    { SCMV_DEF_SKINWORLDVIEWPROJ, "SkinWorldViewProjection" },
    { SCMV_DEF_INVSKINWORLDVIEWPROJ, "InvSkinWorldViewProj" },
    { SCMV_DEF_INVSKINWORLDVIEWPROJ, "InvSkinWorldViewProjection" },
    { SCMV_DEF_SKINWORLDVIEWPROJ_T, "SkinWorldViewProjTranspose" },
    { SCMV_DEF_SKINWORLDVIEWPROJ_T, "SkinWorldViewProjectionTranspose" },
    { SCMV_DEF_INVSKINWORLDVIEWPROJ_T, "InvSkinWorldViewProjTranspose" },
    { SCMV_DEF_INVSKINWORLDVIEWPROJ_T, "InvSkinWorldViewProjectionTranspose" },
    { SCMV_DEF_BONE_MATRIX_3, "BoneMatrix3" },
    { SCMV_DEF_BONE_MATRIX_4, "BoneMatrix4" },
    { SCMV_DEF_SKINBONE_MATRIX_3, "SkinBoneMatrix3" },
    { SCMV_DEF_SKINBONE_MATRIX_4, "SkinBoneMatrix4" },
    { SCMV_DEF_TEXTRANSFORMBASE, "TexTransformBase" },
    { SCMV_DEF_INVTEXTRANSFORMBASE, "InvTexTransformBase" },
    { SCMV_DEF_TEXTRANSFORMBASE_T, "TexTransformBaseTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMBASE_T, "InvTexTransformBaseTranspose" },
    { SCMV_DEF_TEXTRANSFORMDARK, "TexTransformDark" },
    { SCMV_DEF_INVTEXTRANSFORMDARK, "InvTexTransformDark" },
    { SCMV_DEF_TEXTRANSFORMDARK_T, "TexTransformDarkTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMDARK_T, "InvTexTransformDarkTranspose" },
    { SCMV_DEF_TEXTRANSFORMDETAIL, "TexTransformDetail" },
    { SCMV_DEF_INVTEXTRANSFORMDETAIL, "InvTexTransformDetail" },
    { SCMV_DEF_TEXTRANSFORMDETAIL_T, "TexTransformDetailTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMDETAIL_T, "InvTexTransformDetailTranspose" },
    { SCMV_DEF_TEXTRANSFORMGLOSS, "TexTransformGloss" },
    { SCMV_DEF_INVTEXTRANSFORMGLOSS, "InvTexTransformGloss" },
    { SCMV_DEF_TEXTRANSFORMGLOSS_T, "TexTransformGlossTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMGLOSS_T, "InvTexTransformGlossTranspose" },
    { SCMV_DEF_TEXTRANSFORMGLOW, "TexTransformGlow" },
    { SCMV_DEF_INVTEXTRANSFORMGLOW, "InvTexTransformGlow" },
    { SCMV_DEF_TEXTRANSFORMGLOW_T, "TexTransformGlowTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMGLOW_T, "InvTexTransformGlowTranspose" },
    { SCMV_DEF_TEXTRANSFORMBUMP, "TexTransformBump" },
    { SCMV_DEF_INVTEXTRANSFORMBUMP, "InvTexTransformBump" },
    { SCMV_DEF_TEXTRANSFORMBUMP_T, "TexTransformBumpTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMBUMP_T, "InvTexTransformBumpTranspose" },
    { SCMV_DEF_TEXTRANSFORMDECAL, "TexTransformDecal" },
    { SCMV_DEF_INVTEXTRANSFORMDECAL, "InvTexTransformDecal" },
    { SCMV_DEF_TEXTRANSFORMDECAL_T, "TexTransformDecalTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMDECAL_T, "InvTexTransformDecalTranspose" },
    { SCMV_DEF_TEXTRANSFORMSHADER, "TexTransformShader" },
    { SCMV_DEF_INVTEXTRANSFORMSHADER, "InvTexTransformShader" },
    { SCMV_DEF_TEXTRANSFORMSHADER_T, "TexTransformShaderTranspose" },
    { SCMV_DEF_INVTEXTRANSFORMSHADER_T, "InvTexTransformShaderTranspose" },
    { SCMV_DEF_MATRIXTYPE_COUNT, "LightPosWS" },
    { SCMV_DEF_LIGHT_DIR_WS, "LightDirWS" },
    { SCMV_DEF_LIGHT_POS_OS, "LightPosOS" },
    { SCMV_DEF_LIGHT_DIR_OS, "LightDirOS" },
    { SCMV_DEF_MATERIAL_DIFFUSE, "MaterialDiffuse" },
    { SCMV_DEF_MATERIAL_DIFFUSE, "Diffuse" },
    { SCMV_DEF_MATERIAL_AMBIENT, "MaterialAmbient" },
    { SCMV_DEF_MATERIAL_AMBIENT, "Ambient" },
    { SCMV_DEF_MATERIAL_SPECULAR, "MaterialSpecular" },
    { SCMV_DEF_MATERIAL_SPECULAR, "Specular" },
    { SCMV_DEF_MATERIAL_EMISSIVE, "MaterialEmissive" },
    { SCMV_DEF_MATERIAL_POWER, "MaterialPower" },
    { SCMV_DEF_MATERIAL_POWER, "SpecularPower" },
    { SCMV_DEF_EYE_POS, "EyePos" },
    { SCMV_DEF_EYE_DIR, "EyeDir" },
    { SCMV_DEF_CONSTS_TAYLOR_SIN, "TaylorSin" },
    { SCMV_DEF_CONSTS_TAYLOR_COS, "TaylorCos" },
    { SCMV_DEF_CONSTS_TIME, "time" },
    { SCMV_DEF_CONSTS_SINTIME, "sin_time" },
    { SCMV_DEF_CONSTS_COSTIME, "cos_time" },
    { SCMV_DEF_CONSTS_TANTIME, "tan_time" },
    { SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME, "time_sin_cos_tan" },
    { SCMV_DEF_AMBIENT_LIGHT_SUM, "AmbientLight" },
};

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A47E0 XB1.2.1 0x829D1E18 PC1.2 0x008AF4D0 PC1.1 0x008B2730 PC1.0 0x008B1CF0 XB1.0 ?.
bool NiD3DSCM_Vertex::LookUpPredefinedMapping(const char* pszMapping, unsigned int& uiMappingID, unsigned int& uiNumRegisters)
{
    char szTrueName[_MAX_PATH];

    if (!ParseKeyName(pszMapping, szTrueName, _MAX_PATH, uiNumRegisters))
        return false;

    PredefinedMapping* pkMapping;
    for (unsigned int ui = 0; ui < ms_uiNumMappings; ui++)
    {
        pkMapping = &ms_akPredefinedMappings[ui];

        if (stricmp(szTrueName, pkMapping->m_pszMappingName) == 0)
        {
            uiMappingID = pkMapping->m_uiMappingID;
            return true;
        }
    }
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A4B00 XB1.2.1 0x829D2168 PC1.2 0x008AF7F0 PC1.1 0x008B2A10 PC1.0 0x008B1FD0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::PerformOperatorMultiply(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            D3DXMatrixMultiply(&ms_kD3DMatResult, &ms_kD3DMat[0], 
                &ms_kD3DMat[1]);
            if (bInverse)
            {
                D3DXMatrixInverse(&ms_kD3DMatResult, 0, 
                    &ms_kD3DMatResult);
            }
            if (bTranspose)
            {
                D3DXMatrixTranspose(&ms_kD3DMatResult,
                    &ms_kD3DMatResult);
            }
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                &ms_kD3DMatResult))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DMatResult = ms_kD3DMat[0] * 
                ms_kD3DVector4[1].x;
            if (bInverse)
            {
                D3DXMatrixInverse(&ms_kD3DMatResult, 0, 
                    &ms_kD3DMatResult);
            }
            if (bTranspose)
            {
                D3DXMatrixTranspose(&ms_kD3DMatResult,
                    &ms_kD3DMatResult);
            }
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry, 
                &ms_kD3DMatResult))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            D3DXVec4Transform(&ms_kD3DVector4Result,
                &ms_kD3DVector4[1], &ms_kD3DMat[0]);
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            D3DXVec4Transform(&ms_kD3DVector4Result,
                &ms_kD3DVector4[0], &ms_kD3DMat[1]);
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            D3DXVec4Scale(&ms_kD3DVector4Result, 
                &ms_kD3DVector4[0], ms_kD3DVector4[1].x);
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x * ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y * ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z * ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w * ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A4E30 XB1.2.1 0x829D24D0 PC1.2 0x008AFB20 PC1.1 0x008B2D30 PC1.0 0x008B22F0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::PerformOperatorDivide(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DMatResult = ms_kD3DMat[0] / ms_kD3DVector4[1].x;
            if (bInverse)
            {
                D3DXMatrixInverse(&ms_kD3DMatResult, 0, 
                    &ms_kD3DMatResult);
            }
            if (bTranspose)
            {
                D3DXMatrixTranspose(&ms_kD3DMatResult,
                    &ms_kD3DMatResult);
            }
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DMatResult))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            D3DXVec4Scale(&ms_kD3DVector4Result, 
                &ms_kD3DVector4[0], 1.0f / ms_kD3DVector4[1].x);
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x / ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y / ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z / ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w / ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A50B0 XB1.2.1 0x829D28C0 PC1.2 0x008AFDA0 PC1.1 0x008B2F90 PC1.0 0x008B2550 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::PerformOperatorAdd(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result = ms_kD3DVector4[0] + 
                ms_kD3DVector4[1];
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[1].x + ms_kD3DVector4[0].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[1].y + ms_kD3DVector4[0].x;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[1].z + ms_kD3DVector4[0].x;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[1].w + ms_kD3DVector4[0].x;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result.x =  
                ms_kD3DVector4[0].x + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y =  
                ms_kD3DVector4[0].y + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.z =  
                ms_kD3DVector4[0].z + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.w =  
                ms_kD3DVector4[0].w + ms_kD3DVector4[1].x;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x + ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y + ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z + ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w + ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A52E0 XB1.2.1 0x829D2B38 PC1.2 0x008AFFD0 PC1.1 0x008B31D0 PC1.0 0x008B2790 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::PerformOperatorSubtract(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2, bool bInverse, 
    bool bTranspose)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result = ms_kD3DVector4[0] - 
                ms_kD3DVector4[1];
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        switch (eType2)
        {
        case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            ms_kD3DVector4Result.x =  
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y =  
                ms_kD3DVector4[0].y - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.z =  
                ms_kD3DVector4[0].z - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.w =  
                ms_kD3DVector4[0].w - ms_kD3DVector4[1].x;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            ms_kD3DVector4Result.x = 
                ms_kD3DVector4[0].x - ms_kD3DVector4[1].x;
            ms_kD3DVector4Result.y = 
                ms_kD3DVector4[0].y - ms_kD3DVector4[1].y;
            ms_kD3DVector4Result.z = 
                ms_kD3DVector4[0].z - ms_kD3DVector4[1].z;
            ms_kD3DVector4Result.w = 
                ms_kD3DVector4[0].w - ms_kD3DVector4[1].w;
            if (pkShaderProgram->SetVertexShaderConstant(pkEntry,
                &ms_kD3DVector4Result))
            {
                return NISHADERERR_OK;
            }
            else
            {
                return NID3DERR_SETCONSTANTFAILED;
            }
        }
        break;
    }
    return NISHADERERR_UNKNOWN;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const D3DXMATRIX* SCMVGetD3DWorld(const float* pfMatrix)
{
    return (const D3DXMATRIX*)pfMatrix;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const D3DMATRIX& SCMVGetD3DMatrix(const float* pfMatrix)
{
    return *(const D3DMATRIX*)pfMatrix;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A73C0 XB1.2.1 0x829D50A0 PC1.2 0x008B20E0 PC1.1 0x008B53D0 PC1.0 0x008B4990 XB1.0 ?.
unsigned int NiD3DSCM_Vertex::SetupDefinedConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const NiTransform& kWorld, const NiBound& kWorldBound)
{
    unsigned int uiInternal = pkEntry->GetInternal();
    switch (uiInternal)
    {
        // Transformations
    case SCMV_DEF_PROJ:
    case SCMV_DEF_INVPROJ:
    case SCMV_DEF_PROJ_T:
    case SCMV_DEF_INVPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVPROJ) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_PROJ_T) ||
                (uiInternal == SCMV_DEF_INVPROJ_T))
            {
                bTrans = true;
            }
            
            ms_kD3DMat[uiOperatorNum] = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DProj());

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_VIEW:
    case SCMV_DEF_INVVIEW:
    case SCMV_DEF_VIEW_T:
    case SCMV_DEF_INVVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEW) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEW_T) ||
                (uiInternal == SCMV_DEF_INVVIEW_T))
            {
                bTrans = true;
            }
            
            ms_kD3DMat[uiOperatorNum] = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DView());

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_WORLD:
    case SCMV_DEF_INVWORLD:
    case SCMV_DEF_WORLD_T:
    case SCMV_DEF_INVWORLD_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLD) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLD_T) ||
                (uiInternal == SCMV_DEF_INVWORLD_T))
            {
                bTrans = true;
            }
            
            ms_kD3DMat[uiOperatorNum] = *SCMVGetD3DWorld(m_pkD3DRenderer->GetD3DWorld());
            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_WORLDVIEW:
    case SCMV_DEF_INVWORLDVIEW:
    case SCMV_DEF_WORLDVIEW_T:
    case SCMV_DEF_INVWORLDVIEW_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEW_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *SCMVGetD3DWorld(m_pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DView());
            ms_kD3DMat[uiOperatorNum] = kD3DWorld * kD3DView;

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_VIEWPROJ:
    case SCMV_DEF_INVVIEWPROJ:
    case SCMV_DEF_VIEWPROJ_T:
    case SCMV_DEF_INVVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_VIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DView = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DView());
            D3DXALIGNEDMATRIX kD3DProj = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DProj());
            ms_kD3DMat[uiOperatorNum] = kD3DView * kD3DProj;

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_WORLDVIEWPROJ:
    case SCMV_DEF_INVWORLDVIEWPROJ:
    case SCMV_DEF_WORLDVIEWPROJ_T:
    case SCMV_DEF_INVWORLDVIEWPROJ_T:
        {
            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_WORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }
            
            D3DXALIGNEDMATRIX kD3DWorld = *SCMVGetD3DWorld(m_pkD3DRenderer->GetD3DWorld());
            D3DXALIGNEDMATRIX kD3DView = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DView());
            D3DXALIGNEDMATRIX kD3DProj = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DProj());
            D3DXALIGNEDMATRIX kD3DWorldView = kD3DWorld * kD3DView;
            ms_kD3DMat[uiOperatorNum] = kD3DWorldView * kD3DProj;

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
        // Bone matrices
    case SCMV_DEF_SKINWORLDVIEW:
    case SCMV_DEF_INVSKINWORLDVIEW:
    case SCMV_DEF_SKINWORLDVIEW_T:
    case SCMV_DEF_INVSKINWORLDVIEW_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            (void)(pkD3DS2WW2S);

            ms_kD3DMat[uiOperatorNum] = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEW) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEW_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEW_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the View part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DView());

            D3DXMatrixMultiply(&ms_kD3DMat[uiOperatorNum], 
                &ms_kD3DMat[uiOperatorNum], &kD3DView);

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_SKINWORLDVIEWPROJ:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        {
            if (!pkSkin)
                break;

            D3DMATRIX* pkD3DS2WW2S = 
                (D3DMATRIX*)(pkSkin->GetSkinToWorldWorldToSkinMatrix());
            (void)(pkD3DS2WW2S);

            ms_kD3DMat[uiOperatorNum] = *pkD3DS2WW2S;

            bool bInv = false;
            bool bTrans = false;

            if ((uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bInv = true;
            }
            if ((uiInternal == SCMV_DEF_SKINWORLDVIEWPROJ_T) ||
                (uiInternal == SCMV_DEF_INVSKINWORLDVIEWPROJ_T))
            {
                bTrans = true;
            }

            // Calculate the skin-world-view-projection matrix
            // Setup the ViewProjection part of the concatenation
            D3DXALIGNEDMATRIX kD3DView = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DView());
            D3DXALIGNEDMATRIX kD3DProj = SCMVGetD3DMatrix(m_pkD3DRenderer->GetD3DProj());

            D3DXMatrixMultiply(&ms_kD3DMat[uiOperatorNum], 
                &ms_kD3DMat[uiOperatorNum], &kD3DView);
            D3DXMatrixMultiply(&ms_kD3DMat[uiOperatorNum], 
                &ms_kD3DMat[uiOperatorNum], &kD3DProj);

            if (bInv)
            {
                D3DXMatrixInverse(&ms_kD3DMat[uiOperatorNum], 0, 
                    &ms_kD3DMat[uiOperatorNum]);
            }
            if (bTrans)
            {
                D3DXMatrixTranspose(&ms_kD3DMat[uiOperatorNum], 
                    &ms_kD3DMat[uiOperatorNum]);
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_BONE_MATRIX_3:
    case SCMV_DEF_SKINBONE_MATRIX_3:
    case SCMV_DEF_BONE_MATRIX_4:
    case SCMV_DEF_SKINBONE_MATRIX_4:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Texture transforms
    case SCMV_DEF_TEXTRANSFORMBASE:
    case SCMV_DEF_INVTEXTRANSFORMBASE:
    case SCMV_DEF_TEXTRANSFORMBASE_T:
    case SCMV_DEF_INVTEXTRANSFORMBASE_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBaseMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBASE_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBASE_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDARK:
    case SCMV_DEF_INVTEXTRANSFORMDARK:
    case SCMV_DEF_TEXTRANSFORMDARK_T:
    case SCMV_DEF_INVTEXTRANSFORMDARK_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDARK_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDARK_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDETAIL:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDetailMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDETAIL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDETAIL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOSS:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlossMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOSS_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOSS_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMGLOW:
    case SCMV_DEF_INVTEXTRANSFORMGLOW:
    case SCMV_DEF_TEXTRANSFORMGLOW_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOW_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetGlowMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMGLOW_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMGLOW_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMBUMP:
    case SCMV_DEF_INVTEXTRANSFORMBUMP:
    case SCMV_DEF_TEXTRANSFORMBUMP_T:
    case SCMV_DEF_INVTEXTRANSFORMBUMP_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetBumpMap();
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMBUMP_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMBUMP_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMDECAL:
    case SCMV_DEF_INVTEXTRANSFORMDECAL:
    case SCMV_DEF_TEXTRANSFORMDECAL_T:
    case SCMV_DEF_INVTEXTRANSFORMDECAL_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                const NiTexturingProperty::Map* pkMap = 
                    pkTexProp->GetDecalMap(pkEntry->GetExtra());
                if (pkMap)
                {
                    const NiTextureTransform* pkTextureTransform = 
                        pkMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMDECAL_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMDECAL_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }
        break;
    case SCMV_DEF_TEXTRANSFORMSHADER:
    case SCMV_DEF_INVTEXTRANSFORMSHADER:
    case SCMV_DEF_TEXTRANSFORMSHADER_T:
    case SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        {
            const NiMatrix3* pkMatrix = NULL;

            bool bInv = false;
            bool bTrans = false;

            NiTexturingProperty* pkTexProp = pkState->GetTexturing();
            if (pkTexProp)
            {
                NiTexturingProperty::Map* pkShaderMap = 
                    pkTexProp->GetShaderMap(pkEntry->GetExtra());
                if (pkShaderMap)
                {
                    NiTextureTransform* pkTextureTransform = 
                        pkShaderMap->GetTextureTransform();

                    if (pkTextureTransform)
                    {
                        pkMatrix = pkTextureTransform->GetMatrix();

                        if ((uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bInv = true;
                        }
                        if ((uiInternal == SCMV_DEF_TEXTRANSFORMSHADER_T) ||
                            (uiInternal == SCMV_DEF_INVTEXTRANSFORMSHADER_T))
                        {
                            bTrans = true;
                        }
                    }
                }
            }

            SetupTextureTransformMatrix(ms_kD3DMat[uiOperatorNum], pkMatrix, 
                bInv, bTrans);

            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
        }

        // Lighting
    case SCMV_DEF_LIGHT_POS_WS:
    case SCMV_DEF_LIGHT_DIR_WS:
    case SCMV_DEF_LIGHT_POS_OS:
    case SCMV_DEF_LIGHT_DIR_OS:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Materials
    case SCMV_DEF_MATERIAL_DIFFUSE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = 
                    pkMaterial->GetDiffuseColor().r;
                ms_kD3DVector4[uiOperatorNum].y = 
                    pkMaterial->GetDiffuseColor().g;
                ms_kD3DVector4[uiOperatorNum].z = 
                    pkMaterial->GetDiffuseColor().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMV_DEF_MATERIAL_AMBIENT:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = 
                    pkMaterial->GetAmbientColor().r;
                ms_kD3DVector4[uiOperatorNum].y = 
                    pkMaterial->GetAmbientColor().g;
                ms_kD3DVector4[uiOperatorNum].z = 
                    pkMaterial->GetAmbientColor().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMV_DEF_MATERIAL_SPECULAR:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = 
                    pkMaterial->GetSpecularColor().r;
                ms_kD3DVector4[uiOperatorNum].y = 
                    pkMaterial->GetSpecularColor().g;
                ms_kD3DVector4[uiOperatorNum].z = 
                    pkMaterial->GetSpecularColor().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMV_DEF_MATERIAL_EMISSIVE:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = pkMaterial->GetEmittance().r;
                ms_kD3DVector4[uiOperatorNum].y = pkMaterial->GetEmittance().g;
                ms_kD3DVector4[uiOperatorNum].z = pkMaterial->GetEmittance().b;
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetAlpha();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case SCMV_DEF_MATERIAL_POWER:
        {
            NiMaterialProperty* pkMaterial = pkState->GetMaterial();
            if (pkMaterial)
            {
                ms_kD3DVector4[uiOperatorNum].x = pkMaterial->GetShineness();
                ms_kD3DVector4[uiOperatorNum].y = pkMaterial->GetShineness();
                ms_kD3DVector4[uiOperatorNum].z = pkMaterial->GetShineness();
                ms_kD3DVector4[uiOperatorNum].w = pkMaterial->GetShineness();

                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
        // Eye
    case SCMV_DEF_EYE_POS:
    case SCMV_DEF_EYE_DIR:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Constants
    case SCMV_DEF_CONSTS_TAYLOR_SIN:
    case SCMV_DEF_CONSTS_TAYLOR_COS:
        // Not yet supported
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        // Time
    case SCMV_DEF_CONSTS_TIME:
    case SCMV_DEF_CONSTS_SINTIME:
    case SCMV_DEF_CONSTS_COSTIME:
    case SCMV_DEF_CONSTS_TANTIME:
    case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        {
            // Grab the attribute from the geometry and set it
            NiFloatExtraData* pkFloatED = 
                (NiFloatExtraData*)pkGeometry->GetExtraData(
                    ms_pcTimeExtraDataName);
            if (!pkFloatED)
            {
                // Flag this error
                return NID3DERR_ENTRYNOTFOUND;
            }

            float fTime = pkFloatED->GetValue();

            switch (uiInternal)
            {
            case SCMV_DEF_CONSTS_TIME:
                {
                    ms_kD3DVector4[uiOperatorNum].x = fTime;
                    ms_kD3DVector4[uiOperatorNum].y = fTime;
                    ms_kD3DVector4[uiOperatorNum].z = fTime;
                    ms_kD3DVector4[uiOperatorNum].w = fTime;
                }
                break;
            case SCMV_DEF_CONSTS_SINTIME:
                {
                    float fSin = sinf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fSin;
                    ms_kD3DVector4[uiOperatorNum].y = fSin;
                    ms_kD3DVector4[uiOperatorNum].z = fSin;
                    ms_kD3DVector4[uiOperatorNum].w = fSin;
                }
                break;
            case SCMV_DEF_CONSTS_COSTIME:
                {
                    float fCos = cosf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fCos;
                    ms_kD3DVector4[uiOperatorNum].y = fCos;
                    ms_kD3DVector4[uiOperatorNum].z = fCos;
                    ms_kD3DVector4[uiOperatorNum].w = fCos;
                }
                break;
            case SCMV_DEF_CONSTS_TANTIME:
                {
                    float fTan = tanf(fTime);
                    ms_kD3DVector4[uiOperatorNum].x = fTan;
                    ms_kD3DVector4[uiOperatorNum].y = fTan;
                    ms_kD3DVector4[uiOperatorNum].z = fTan;
                    ms_kD3DVector4[uiOperatorNum].w = fTan;
                }
                break;
            case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
                {
                    ms_kD3DVector4[uiOperatorNum].x = fTime;
                    ms_kD3DVector4[uiOperatorNum].y = sinf(fTime);
                    ms_kD3DVector4[uiOperatorNum].z = cosf(fTime);
                    ms_kD3DVector4[uiOperatorNum].w = tanf(fTime);
                }
                break;
            default:
                (void)(!"Time set --> Invalid case!");
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            }

            return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
        break;
    case SCMV_DEF_AMBIENT_LIGHT_SUM:
        {
            ms_kD3DVector4[uiOperatorNum].x = 0.0f;
            ms_kD3DVector4[uiOperatorNum].y = 0.0f;
            ms_kD3DVector4[uiOperatorNum].z = 0.0f;
            ms_kD3DVector4[uiOperatorNum].w = 1.0f;
            if (pkEffects)
            {
                NiDynEffectStateIter pkPos =
                    pkEffects->GetLightHeadPos();
                while (pkPos)
                {
                    NiLight* pkLight = pkEffects->GetNextLight(pkPos);
                    NiAmbientLight* pkAmbient = (NiAmbientLight*)
                        NiObject::DynamicCast(&NiAmbientLight::ms_RTTI,
                        pkLight);
                    if (pkAmbient)
                    {
                        NiColor kColor = pkAmbient->GetAmbientColor() *
                            pkAmbient->GetDimmer();
                        ms_kD3DVector4[uiOperatorNum].x += kColor.r;
                        ms_kD3DVector4[uiOperatorNum].y += kColor.g;
                        ms_kD3DVector4[uiOperatorNum].z += kColor.b;
                    }
                }
            }
            return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x009A48B0 XB1.2.1 ? PC1.2 0x008AF5A0 PC1.1 0x008B27C0 PC1.0 0x008B1D80 XB1.0 ?.
NiShaderAttributeDesc::AttributeType 
    NiD3DSCM_Vertex::LookUpPredefinedMappingType(unsigned int uiMappingID, 
    unsigned int uiNumRegisters)
{
    switch (uiMappingID)
    {
    case SCMV_DEF_PROJ:
    case SCMV_DEF_INVPROJ:
    case SCMV_DEF_VIEW:
    case SCMV_DEF_INVVIEW:
    case SCMV_DEF_WORLD:
    case SCMV_DEF_INVWORLD:
    case SCMV_DEF_WORLDVIEW:
    case SCMV_DEF_INVWORLDVIEW:
    case SCMV_DEF_VIEWPROJ:
    case SCMV_DEF_INVVIEWPROJ:
    case SCMV_DEF_WORLDVIEWPROJ:
    case SCMV_DEF_INVWORLDVIEWPROJ:
    case SCMV_DEF_PROJ_T:
    case SCMV_DEF_INVPROJ_T:
    case SCMV_DEF_VIEW_T:
    case SCMV_DEF_INVVIEW_T:
    case SCMV_DEF_WORLD_T:
    case SCMV_DEF_INVWORLD_T:
    case SCMV_DEF_WORLDVIEW_T:
    case SCMV_DEF_INVWORLDVIEW_T:
    case SCMV_DEF_VIEWPROJ_T:
    case SCMV_DEF_INVVIEWPROJ_T:
    case SCMV_DEF_WORLDVIEWPROJ_T:
    case SCMV_DEF_INVWORLDVIEWPROJ_T:
        if (uiNumRegisters == 3)
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
        else
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_SKINWORLDVIEW:
    case SCMV_DEF_INVSKINWORLDVIEW:
    case SCMV_DEF_SKINWORLDVIEW_T:
    case SCMV_DEF_INVSKINWORLDVIEW_T:
    case SCMV_DEF_SKINWORLDVIEWPROJ:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ:
    case SCMV_DEF_SKINWORLDVIEWPROJ_T:
    case SCMV_DEF_INVSKINWORLDVIEWPROJ_T:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_BONE_MATRIX_3:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;

    case SCMV_DEF_BONE_MATRIX_4:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_SKINBONE_MATRIX_3:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;

    case SCMV_DEF_SKINBONE_MATRIX_4:
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_TEXTRANSFORMBASE:
    case SCMV_DEF_INVTEXTRANSFORMBASE:
    case SCMV_DEF_TEXTRANSFORMBASE_T:
    case SCMV_DEF_INVTEXTRANSFORMBASE_T:
    case SCMV_DEF_TEXTRANSFORMDARK:
    case SCMV_DEF_INVTEXTRANSFORMDARK:
    case SCMV_DEF_TEXTRANSFORMDARK_T:
    case SCMV_DEF_INVTEXTRANSFORMDARK_T:
    case SCMV_DEF_TEXTRANSFORMDETAIL:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL:
    case SCMV_DEF_TEXTRANSFORMDETAIL_T:
    case SCMV_DEF_INVTEXTRANSFORMDETAIL_T:
    case SCMV_DEF_TEXTRANSFORMGLOSS:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS:
    case SCMV_DEF_TEXTRANSFORMGLOSS_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOSS_T:
    case SCMV_DEF_TEXTRANSFORMGLOW:
    case SCMV_DEF_INVTEXTRANSFORMGLOW:
    case SCMV_DEF_TEXTRANSFORMGLOW_T:
    case SCMV_DEF_INVTEXTRANSFORMGLOW_T:
    case SCMV_DEF_TEXTRANSFORMBUMP:
    case SCMV_DEF_INVTEXTRANSFORMBUMP:
    case SCMV_DEF_TEXTRANSFORMBUMP_T:
    case SCMV_DEF_INVTEXTRANSFORMBUMP_T:
    case SCMV_DEF_TEXTRANSFORMDECAL:
    case SCMV_DEF_INVTEXTRANSFORMDECAL:
    case SCMV_DEF_TEXTRANSFORMDECAL_T:
    case SCMV_DEF_INVTEXTRANSFORMDECAL_T:
    case SCMV_DEF_TEXTRANSFORMSHADER:
    case SCMV_DEF_INVTEXTRANSFORMSHADER:
    case SCMV_DEF_TEXTRANSFORMSHADER_T:
    case SCMV_DEF_INVTEXTRANSFORMSHADER_T:
        if (uiNumRegisters == 3)
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
        else
            return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    case SCMV_DEF_LIGHT_POS_WS:
    case SCMV_DEF_LIGHT_DIR_WS:
    case SCMV_DEF_LIGHT_POS_OS:
    case SCMV_DEF_LIGHT_DIR_OS:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_MATERIAL_DIFFUSE:
    case SCMV_DEF_MATERIAL_AMBIENT:
    case SCMV_DEF_MATERIAL_SPECULAR:
    case SCMV_DEF_MATERIAL_EMISSIVE:
    case SCMV_DEF_MATERIAL_POWER:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_EYE_POS:
    case SCMV_DEF_EYE_DIR:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_CONSTS_TAYLOR_SIN:
    case SCMV_DEF_CONSTS_TAYLOR_COS:
    case SCMV_DEF_CONSTS_TIME:           // RenderMonkey
    case SCMV_DEF_CONSTS_SINTIME:
    case SCMV_DEF_CONSTS_COSTIME:
    case SCMV_DEF_CONSTS_TANTIME:
    case SCMV_DEF_CONSTS_TIME_SINTIME_COSTIME_TANTIME:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;

    case SCMV_DEF_AMBIENT_LIGHT_SUM:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A4960 XB1.2.1 0x829D1EA8 PC1.2 0x008AF650 PC1.1 0x008B2870 PC1.0 0x008B1E30 XB1.0 ?.
NiShaderAttributeDesc::AttributeType 
    NiD3DSCM_Vertex::LookUpPredefinedMappingType(const char* pszMapping)
{
    unsigned int uiMappingID;
    unsigned int uiNumRegisters;
    if (LookUpPredefinedMapping(pszMapping, uiMappingID, uiNumRegisters) &&
        uiMappingID != 0)
    {
        return LookUpPredefinedMappingType(uiMappingID, uiNumRegisters);
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x009A3D20 XB1.2.1 ? PC1.2 F0x008B2CB0 PC1.1 0x008B5FE0 PC1.0 F0x008B7570 XB1.0 ?.
unsigned int NiD3DSCM_Vertex::SetupConstantConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    unsigned int uiPass)
{
    float* pfData = (float*)pkEntry->GetDataSource();
    if (pkEntry->IsUnsignedInt())
    {
        ms_kD3DVector4[uiOperatorNum].x = *pfData;
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
    }
    else
    if (pkEntry->IsFloat())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
    }
    else
    if (pkEntry->IsPoint2())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    }
    else
    if (pkEntry->IsPoint3())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        ms_kD3DVector4[uiOperatorNum].z = pfData[2];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    }
    else
    if (pkEntry->IsPoint4())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        ms_kD3DVector4[uiOperatorNum].z = pfData[2];
        ms_kD3DVector4[uiOperatorNum].w = pfData[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }
    else
    if (pkEntry->IsMatrix3())
    {
        ms_kD3DMat[uiOperatorNum]._11 = pfData[0];
        ms_kD3DMat[uiOperatorNum]._12 = pfData[1];
        ms_kD3DMat[uiOperatorNum]._13 = pfData[2];
        ms_kD3DMat[uiOperatorNum]._14 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._21 = pfData[3];
        ms_kD3DMat[uiOperatorNum]._22 = pfData[4];
        ms_kD3DMat[uiOperatorNum]._23 = pfData[5];
        ms_kD3DMat[uiOperatorNum]._24 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._31 = pfData[6];
        ms_kD3DMat[uiOperatorNum]._32 = pfData[7];
        ms_kD3DMat[uiOperatorNum]._33 = pfData[8];
        ms_kD3DMat[uiOperatorNum]._34 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._41 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._42 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._43 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._44 = 1.0f;
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    }
    else
    if (pkEntry->IsMatrix4())
    {
        ms_kD3DMat[uiOperatorNum]._11 = pfData[ 0];
        ms_kD3DMat[uiOperatorNum]._12 = pfData[ 1];
        ms_kD3DMat[uiOperatorNum]._13 = pfData[ 2];
        ms_kD3DMat[uiOperatorNum]._14 = pfData[ 3];
        ms_kD3DMat[uiOperatorNum]._21 = pfData[ 4];
        ms_kD3DMat[uiOperatorNum]._22 = pfData[ 5];
        ms_kD3DMat[uiOperatorNum]._23 = pfData[ 6];
        ms_kD3DMat[uiOperatorNum]._24 = pfData[ 7];
        ms_kD3DMat[uiOperatorNum]._31 = pfData[ 8];
        ms_kD3DMat[uiOperatorNum]._32 = pfData[ 9];
        ms_kD3DMat[uiOperatorNum]._33 = pfData[10];
        ms_kD3DMat[uiOperatorNum]._34 = pfData[11];
        ms_kD3DMat[uiOperatorNum]._41 = pfData[12];
        ms_kD3DMat[uiOperatorNum]._42 = pfData[13];
        ms_kD3DMat[uiOperatorNum]._43 = pfData[14];
        ms_kD3DMat[uiOperatorNum]._44 = pfData[15];
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    }
    else
    if (pkEntry->IsColor())
    {
        ms_kD3DVector4[uiOperatorNum].x = pfData[0];
        ms_kD3DVector4[uiOperatorNum].y = pfData[1];
        ms_kD3DVector4[uiOperatorNum].z = pfData[2];
        ms_kD3DVector4[uiOperatorNum].w = pfData[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x009A4010 XB1.2.1 ? PC1.2 F0x008B2FA0 PC1.1 F0x008B80A0 PC1.0 0x008B55A0 XB1.0 ?.
unsigned int NiD3DSCM_Vertex::SetupAttributeConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiTransform& kWorld, 
    const NiBound& kWorldBound, unsigned int uiPass)
{
    if (pkGeometry == NULL)
        return NISHADERERR_UNKNOWN;

    // Grab the attribue from the geometry and set it
    NiExtraData* pkExtra = 
        pkGeometry->GetExtraData(pkEntry->GetKey());
    if (!pkExtra)
        return NID3DERR_ENTRYNOTFOUND;

    unsigned int uiStartReg = pkEntry->GetShaderRegister();
    const void* pvData = MapAttributeValue(pkEntry, pkExtra);

    if (pkEntry->IsUnsignedInt())
    {
        ms_kD3DVector4[uiOperatorNum].x = (float)*((unsigned int*)pvData);
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
    }
    else
    if (pkEntry->IsFloat())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
    }
    else
    if (pkEntry->IsPoint2())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    }
    else
    if (pkEntry->IsPoint3())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        ms_kD3DVector4[uiOperatorNum].z = ((float*)pvData)[2];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    }
    else
    if (pkEntry->IsPoint4())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        ms_kD3DVector4[uiOperatorNum].z = ((float*)pvData)[2];
        ms_kD3DVector4[uiOperatorNum].w = ((float*)pvData)[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    }
    else
    if (pkEntry->IsMatrix3())
    {
        ms_kD3DMat[uiOperatorNum]._11 = ((float*)pvData)[0];
        ms_kD3DMat[uiOperatorNum]._12 = ((float*)pvData)[1];
        ms_kD3DMat[uiOperatorNum]._13 = ((float*)pvData)[2];
        ms_kD3DMat[uiOperatorNum]._14 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._21 = ((float*)pvData)[3];
        ms_kD3DMat[uiOperatorNum]._22 = ((float*)pvData)[4];
        ms_kD3DMat[uiOperatorNum]._23 = ((float*)pvData)[5];
        ms_kD3DMat[uiOperatorNum]._24 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._31 = ((float*)pvData)[6];
        ms_kD3DMat[uiOperatorNum]._32 = ((float*)pvData)[7];
        ms_kD3DMat[uiOperatorNum]._33 = ((float*)pvData)[8];
        ms_kD3DMat[uiOperatorNum]._34 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._41 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._42 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._43 = 0.0f;
        ms_kD3DMat[uiOperatorNum]._44 = 1.0f;
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    }
    else
    if (pkEntry->IsMatrix4())
    {
        ms_kD3DMat[uiOperatorNum]._11 = ((float*)pvData)[ 0];
        ms_kD3DMat[uiOperatorNum]._12 = ((float*)pvData)[ 1];
        ms_kD3DMat[uiOperatorNum]._13 = ((float*)pvData)[ 2];
        ms_kD3DMat[uiOperatorNum]._14 = ((float*)pvData)[ 3];
        ms_kD3DMat[uiOperatorNum]._21 = ((float*)pvData)[ 4];
        ms_kD3DMat[uiOperatorNum]._22 = ((float*)pvData)[ 5];
        ms_kD3DMat[uiOperatorNum]._23 = ((float*)pvData)[ 6];
        ms_kD3DMat[uiOperatorNum]._24 = ((float*)pvData)[ 7];
        ms_kD3DMat[uiOperatorNum]._31 = ((float*)pvData)[ 8];
        ms_kD3DMat[uiOperatorNum]._32 = ((float*)pvData)[ 9];
        ms_kD3DMat[uiOperatorNum]._33 = ((float*)pvData)[10];
        ms_kD3DMat[uiOperatorNum]._34 = ((float*)pvData)[11];
        ms_kD3DMat[uiOperatorNum]._41 = ((float*)pvData)[12];
        ms_kD3DMat[uiOperatorNum]._42 = ((float*)pvData)[13];
        ms_kD3DMat[uiOperatorNum]._43 = ((float*)pvData)[14];
        ms_kD3DMat[uiOperatorNum]._44 = ((float*)pvData)[15];
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    }
    else
    if (pkEntry->IsColor())
    {
        ms_kD3DVector4[uiOperatorNum].x = ((float*)pvData)[0];
        ms_kD3DVector4[uiOperatorNum].y = ((float*)pvData)[1];
        ms_kD3DVector4[uiOperatorNum].z = ((float*)pvData)[2];
        ms_kD3DVector4[uiOperatorNum].w = ((float*)pvData)[3];
        return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
    }

    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned int NiD3DSCM_Vertex::SetupGlobalConstantValue(
    unsigned int uiOperatorNum, NiD3DShaderConstantMapEntry* pkEntry, 
    unsigned int uiPass)
{
    return SetupConstantConstantValue(uiOperatorNum, pkEntry, uiPass);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A7F90 XB1.2.1 0x829D6DA8 PC1.2 0x008B32A0 PC1.1 0x008B6310 PC1.0 0x008B58F0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DSCM_Vertex::SetOperatorConstant(
    NiD3DShaderProgram* pkShaderProgram, NiD3DShaderConstantMapEntry* pkEntry, 
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, 
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const void* pvWorld, const void* pvWorldBound, unsigned int uiPass)
{
    const NiTransform& kWorld = *(const NiTransform*)pvWorld;
    const NiBound& kWorldBound = *(const NiBound*)pvWorldBound;

    unsigned int uiExtra = pkEntry->GetExtra();

    unsigned int uiEntry1 = 
        uiExtra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY1_MASK;
    unsigned int uiEntry2 = 
        (uiExtra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_MASK) >> 
        NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_SHIFT;
    unsigned int uiOperator = 
        uiExtra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_MASK;
    bool bTranspose = (uiExtra & 
        NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_TRANSPOSE) ? 
        true : false;
    bool bInverse = (uiExtra & 
        NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_INVERSE) ? 
        true : false;

    // Grab the two entries
    NiD3DShaderConstantMapEntry* pkEntry1 = GetEntryAtIndex(uiEntry1);
    NiD3DShaderConstantMapEntry* pkEntry2 = GetEntryAtIndex(uiEntry2);

    if (!pkEntry1 || !pkEntry2)
    {
        NiShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid entries in OperatorConstant\n");
        return NISHADERERR_UNKNOWN;
    }

    // Determine the results data type and set it in the flags
    unsigned int uiCheckType1;
    unsigned int uiCheckType2;
    NiShaderAttributeDesc::AttributeType eType1 = 
        (NiShaderAttributeDesc::AttributeType)pkEntry1->GetAttributeType();
    NiShaderAttributeDesc::AttributeType eType2 = 
        (NiShaderAttributeDesc::AttributeType)pkEntry2->GetAttributeType();

    // Setup entry 1s value
    if (pkEntry1->IsDefined())
    {
        eType1 = LookUpPredefinedMappingType(pkEntry1->GetKey());
        uiCheckType1 = SetupDefinedConstantValue(0, pkEntry1, pkGeometry, 
            pkSkin, pkState, pkEffects, kWorld, kWorldBound);
    }
    else
    if (pkEntry1->IsGlobal())
    {
        uiCheckType1 = SetupConstantConstantValue(0, pkEntry1, uiPass);
    }
    else
    if (pkEntry1->IsAttribute())
    {
        uiCheckType1 = SetupAttributeConstantValue(0, pkEntry1, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound, uiPass);
    }
    else
    if (pkEntry1->IsConstant())
    {
        uiCheckType1 = SetupAttributeConstantValue(0, pkEntry1, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound, uiPass);
    }

    // Setup entry 2s value
    if (pkEntry2->IsDefined())
    {
        eType2 = LookUpPredefinedMappingType(pkEntry2->GetKey());
        uiCheckType2 = SetupDefinedConstantValue(1, pkEntry2, pkGeometry, 
            pkSkin, pkState, pkEffects, kWorld, kWorldBound);
    }
    else
    if (pkEntry2->IsAttribute())
    {
        uiCheckType2 = SetupAttributeConstantValue(1, pkEntry2, pkGeometry, 
            pkSkin, pkState, kWorld, kWorldBound, uiPass);
    }
    else
    if (pkEntry2->IsGlobal())
    {
        uiCheckType2 = SetupGlobalConstantValue(1, pkEntry2, uiPass);
    }
    else
    if (pkEntry2->IsConstant())
    {
        uiCheckType2 = SetupConstantConstantValue(1, pkEntry2, uiPass);
    }

    if ((eType1 == 
        NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        (eType2 == 
        NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED))
    {
        NiShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid operands in OperatorConstant\n");
        return NISHADERERR_UNKNOWN;
    }

    // Perform the operation
    switch (uiOperator)
    {
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY:
        return PerformOperatorMultiply(pkShaderProgram, pkEntry, eType1, 
            eType2, bInverse, bTranspose);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE:
        return PerformOperatorDivide(pkShaderProgram, pkEntry, eType1, 
            eType2, bInverse, bTranspose);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD:
        return PerformOperatorAdd(pkShaderProgram, pkEntry, eType1, eType2, 
            bInverse, bTranspose);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT:
        return PerformOperatorSubtract(pkShaderProgram, pkEntry, eType1, 
            eType2, bInverse, bTranspose);
    default:
        return NISHADERERR_UNKNOWN;
    }

    return NISHADERERR_OK;
}
