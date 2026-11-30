// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A580 XB1.2.1 ? PC1.2 0x00A066C0 PC1.1 0x009EA760 PC1.0 0x009D9110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40178 XB1.2.1 0x82A85A1C PC1.2 0x00BA50C4 PC1.1 0x00B67170 PC1.0 0x00B4D4E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTextureEffect, NiDynamicEffect);

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIdentity(NiMatrix3& matrix)
    {
        memset(&matrix, 0, sizeof(matrix));
        matrix.SetEntry(2, 2, 1.0f);
        matrix.SetEntry(1, 1, 1.0f);
        matrix.SetEntry(0, 0, 1.0f);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool MatrixEqual(const NiMatrix3& left, const NiMatrix3& right)
    { return memcmp(&left, &right, sizeof(left)) == 0; }
}

// FUNCTION PC1.2.1 0x0073BB90 XB1.2.1 0x826372D8 PC1.2 0x00909830 PC1.1 0x007E29F0 PC1.0 0x007E28A0 XB1.0 ?.
NiTextureEffect::NiTextureEffect() :
    m_kModelProjMat(NiMatrix3::IDENTITY),
    m_kModelProjTrans(0.0f, 0.0f, 0.0f),
    m_kWorldProjMat(NiMatrix3::IDENTITY),
    m_kWorldProjTrans(0.0f, 0.0f, 0.0f),
    m_kModelPlane(NiPoint3::UNIT_X, 0.0f),
    m_kWorldPlane(NiPoint3::UNIT_X, 0.0f)
{
    m_eFilter = NiTexturingProperty::FILTER_NEAREST;
    m_eClamp = NiTexturingProperty::WRAP_S_WRAP_T;
    m_eTextureMode = PROJECTED_LIGHT;
    m_eCoordMode = WORLD_PARALLEL;
    m_bPlaneEnable = false;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073BCA0 XB1.2.1 0x826373B0 PC1.2 0x00909950 PC1.1 0x007E2AE0 PC1.0 0x007E2990 XB1.0 ?.
NiTextureEffect::~NiTextureEffect()
{
    NiRenderer::RemoveEffect(this);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073BD30 XB1.2.1 0x82637990 PC1.2 0x009099E0 PC1.1 0x007E2B60 PC1.0 0x007E2A10 XB1.0 ?.
void NiTextureEffect::CopyMembers(NiTextureEffect* pDest, NiCloningProcess& kCloning)
{
    NiDynamicEffect::CopyMembers(pDest, kCloning);

    pDest->m_spTexture = m_spTexture;

    pDest->m_kModelProjMat = m_kModelProjMat;
    pDest->m_kModelProjTrans = m_kModelProjTrans;
    pDest->m_eFilter = m_eFilter;
    pDest->m_eClamp = m_eClamp;
    pDest->m_eTextureMode = m_eTextureMode;
    pDest->m_eCoordMode = m_eCoordMode;

    pDest->m_bPlaneEnable = m_bPlaneEnable;
    pDest->m_kModelPlane = m_kModelPlane;
    pDest->m_kWorldPlane = m_kWorldPlane;

    // The list m_illuminatedNodeList is not processed.  The application
    // has the responsibility for cloning the relationships between the
    // lights and nodes.
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073B7C0 XB1.2.1 0x82637440 PC1.2 0x00909460 PC1.1 0x007E2640 PC1.0 0x007E24F0 XB1.0 ?.
void NiTextureEffect::UpdateProjection()
{
    if (m_eCoordMode == SPHERE_MAP)
    {
        // Sphere map uses a fixed model-space projection matrix, so in this
        // case, m_kModelProjMat is ignored

        // There is no translation of a sphere map - it is at infinity
        m_kWorldProjTrans.x = 
            m_kWorldProjTrans.y = 0.5f;
        m_kWorldProjTrans.z = 0.0f;

        // must ignore scale - only rotation matters
        // sphere map is orthographic
        m_kWorldProjMat.SetCol( 0, 
            0.5f * m_kWorld.m_Rotate.GetEntry( 0,2 ),
            -0.5f * m_kWorld.m_Rotate.GetEntry( 0,1 ),
            0.0f );

        m_kWorldProjMat.SetCol( 1, 
            0.5f * m_kWorld.m_Rotate.GetEntry( 1,2 ),
            -0.5f * m_kWorld.m_Rotate.GetEntry( 1,1 ),
            0.0f ); 
        
        m_kWorldProjMat.SetCol( 2, 
            0.5f * m_kWorld.m_Rotate.GetEntry( 2,2 ),
            -0.5f * m_kWorld.m_Rotate.GetEntry( 2,1 ),
            0.0f );
    }
    else if (m_eCoordMode == SPECULAR_CUBE_MAP ||
        m_eCoordMode == DIFFUSE_CUBE_MAP)
    {
        // Cubic environment maps use a fixed model-space projection matrix, 
        // so in this case, m_kModelProjMat is largely ignored

        // There is no translation of a cube map - it is at infinity
        m_kWorldProjTrans.x = 
            m_kWorldProjTrans.y = 
            m_kWorldProjTrans.z = 0.0f;

        // must ignore scale - only rotation matters
        // cube map is orthographic
        m_kWorldProjMat = (m_kModelProjMat * m_kWorld.m_Rotate.Transpose());
    }
    else
    {
        // update the world-space projections
        float fInvScale = 1.0f/m_kWorld.m_fScale;
        m_kWorldProjMat 
            = (m_kModelProjMat * m_kWorld.m_Rotate.Transpose()) * fInvScale;
        m_kWorldProjTrans 
            = m_kModelProjTrans - m_kWorldProjMat * m_kWorld.m_Translate;
    }

    // The model plane has normal N0, constant C0 and is given by
    // Dot(N0,X) = C0.  If Y = s*R*X+T where s is world scale, R is world
    // rotation, and T is world translation for current node, then
    // X = (1/s)*R^t*(Y-T) and
    //     C0 = Dot(N0,X) = Dot(N0,(1/s)*R^t*(Y-T)) = (1/s)*Dot(R*N0,Y-T)
    // so
    //     Dot(R*N0,Y) = s*c0+Dot(R*N0,T)
    // The world plane has
    //     normal N1 = R*N0
    //     constant C1 = s*C0+Dot(R*N0,T) = s*C0+Dot(N1,T)

    NiPoint3 normal = m_kWorld.m_Rotate*m_kModelPlane.GetNormal();
    float fConstant = m_kWorld.m_fScale*m_kModelPlane.GetConstant() +
        normal*m_kWorld.m_Translate;
    m_kWorldPlane.SetNormal(normal);
    m_kWorldPlane.SetConstant(fConstant);

    IncRevisionID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073BA10 XB1.2.1 0x82637670 PC1.2 0x009096B0 PC1.1 0x007E2880 PC1.0 0x007E2730 XB1.0 ?.
void NiTextureEffect::UpdateWorldData()
{
    NiDynamicEffect::UpdateWorldData();

    UpdateProjection();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0073BA20 XB1.2.1 0x826377B0 PC1.2 0x009096C0 PC1.1 0x007E2890 PC1.0 0x007E2740 XB1.0 ?.
char* NiTextureEffect::GetViewerString(const char* pPrefix, TextureType eMode)
{
    unsigned int uiLen = strlen(pPrefix) + 25;
    char* pString = NiAlloc(char, uiLen);

    switch ( eMode )
    {
    case PROJECTED_LIGHT:
        NiSprintf(pString, uiLen, "%s = PROJECTED_LIGHT", pPrefix);
        break;
    case PROJECTED_SHADOW:
        NiSprintf(pString, uiLen, "%s = PROJECTED_SHADOW", pPrefix);
        break;
    case ENVIRONMENT_MAP:
        NiSprintf(pString, uiLen, "%s = ENVIRONMENT_MAP", pPrefix);
        break;
    case FOG_MAP:
        NiSprintf(pString, uiLen, "%s = FOG_MAP", pPrefix);
        break;
    default:
        assert(!"Unknown NiTextureEffect");
        break;
    }

    return pString;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073BAD0 XB1.2.1 0x82637870 PC1.2 0x00909770 PC1.1 0x007E2930 PC1.0 0x007E27E0 XB1.0 ?.
char* NiTextureEffect::GetViewerString(const char* pPrefix, CoordGenType eMode)
{
    UInt32 length = static_cast<UInt32>(strlen(pPrefix)) + 25;
    char* value = new char[length];
    switch (eMode)
    {
    case WORLD_PARALLEL:
        NiSprintf(value, length, "%s = WORLD_PARALLEL", pPrefix);
        break;
    case WORLD_PERSPECTIVE:
        NiSprintf(value, length, "%s = WORLD_PERSPECTIVE", pPrefix);
        break;
    case SPHERE_MAP:
        NiSprintf(value, length, "%s = SPHERE_MAP", pPrefix);
        break;
    case SPECULAR_CUBE_MAP:
        NiSprintf(value, length, "%s = SPECULAR_CUBE_MAP", pPrefix);
        break;
    case DIFFUSE_CUBE_MAP:
        NiSprintf(value, length, "%s = DIFFUSE_CUBE_MAP", pPrefix);
        break;
    }
    return value;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073C030 XB1.2.1 0x82637BA0 PC1.2 0x00909CE0 PC1.1 0x007E2E40 PC1.0 0x007E2CF0 XB1.0 ?.
NiObject* NiTextureEffect::CreateClone(NiCloningProcess& kCloning)
{
    NiTextureEffect* pEffect = new NiTextureEffect;
    assert( pEffect );
    CopyMembers(pEffect, kCloning);
    return pEffect;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0073C0B0 XB1.2.1 0x82637BF0 PC1.2 0x00909D60 PC1.1 0x007E2EB0 PC1.0 0x007E2D60 XB1.0 ?.
void NiTextureEffect::LoadBinary(NiStream& kStream)
{
    NiDynamicEffect::LoadBinary(kStream);

    m_kModelProjMat.LoadBinary(kStream);
    m_kModelProjTrans.LoadBinary(kStream);
    NiStreamLoadEnum(kStream,m_eFilter);
    NiStreamLoadEnum(kStream,m_eClamp);
    NiStreamLoadEnum(kStream,m_eTextureMode);
    NiStreamLoadEnum(kStream,m_eCoordMode);

    // load image
    kStream.ReadLinkID();    // m_spTexture
    
    NiBool bPlaneEnable;
    NiStreamLoadBinary(kStream, bPlaneEnable);
    m_bPlaneEnable = (bPlaneEnable != 0);
    m_kModelPlane.LoadBinary(kStream);
    
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 4))
    {
        short sLandK;
        NiStreamLoadBinary(kStream, sLandK);
        NiStreamLoadBinary(kStream, sLandK);
    }
    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 16))
    {
        short sLandK;
        NiStreamLoadBinary(kStream, sLandK);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073BED0 XB1.2.1 0x826376F0 PC1.2 0x00909B80 PC1.1 0x007E2CE0 PC1.0 0x007E2B90 XB1.0 ?.
void NiTextureEffect::LinkObject(NiStream& kStream)
{
    NiDynamicEffect::LinkObject(kStream);

    // link image
    m_spTexture = (NiTexture*)kStream.GetObjectFromLinkID();

    // Illuminated nodes will be linked by the nodes themselves.  They
    // should not be linked here (else you get a recursive loop).
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073BF30 XB1.2.1 0x82637740 PC1.2 0x00909BE0 PC1.1 0x007E2D40 PC1.0 0x007E2BF0 XB1.0 ?.
bool NiTextureEffect::RegisterStreamables(NiStream& kStream)
{
    if (!NiDynamicEffect::RegisterStreamables(kStream)) return false;
    if (m_spTexture) m_spTexture->RegisterStreamables(kStream);
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073C250 XB1.2.1 0x82637DC8 PC1.2 0x00909F00 PC1.1 0x007E3040 PC1.0 0x007E2EF0 XB1.0 ?.
void NiTextureEffect::SaveBinary(NiStream& kStream)
{
    NiDynamicEffect::SaveBinary(kStream);

    // attributes
    m_kModelProjMat.SaveBinary(kStream);
    m_kModelProjTrans.SaveBinary(kStream);
    NiStreamSaveEnum(kStream,m_eFilter);
    NiStreamSaveEnum(kStream,m_eClamp);
    NiStreamSaveEnum(kStream,m_eTextureMode);
    NiStreamSaveEnum(kStream,m_eCoordMode);

    kStream.SaveLinkID(m_spTexture);

    NiBool bPlaneEnable = m_bPlaneEnable;
    NiStreamSaveBinary(kStream, bPlaneEnable);
    m_kModelPlane.SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073BF60 XB1.2.1 0x82637A80 PC1.2 0x00909C10 PC1.1 0x007E2D70 PC1.0 0x007E2C20 XB1.0 ?.
bool NiTextureEffect::IsEqual(NiObject* pObject)
{
    if ( !NiDynamicEffect::IsEqual(pObject) )
        return false;

    NiTextureEffect* pEffect = (NiTextureEffect*) pObject;

    // attributes
    if ( pEffect->m_kModelProjMat != m_kModelProjMat ||
         pEffect->m_kModelProjTrans != m_kModelProjTrans ||
         pEffect->m_eFilter != m_eFilter ||
         pEffect->m_eClamp != m_eClamp ||
         pEffect->m_eTextureMode != m_eTextureMode ||
         pEffect->m_eCoordMode != m_eCoordMode ||
         pEffect->m_bPlaneEnable != m_bPlaneEnable ||
         pEffect->m_kModelPlane != m_kModelPlane)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073C350 XB1.2.1 0x82637EE8 PC1.2 0x0090A000 PC1.1 0x007E3140 PC1.0 0x007E2FF0 XB1.0 ?.
void NiTextureEffect::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiDynamicEffect::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiTextureEffect::ms_RTTI.GetName()));

    pStrings->Add(m_kModelProjMat.GetViewerString("m_kModelProjMat"));
    pStrings->Add(m_kModelProjTrans.GetViewerString("m_kModelProjTrans"));
    pStrings->Add(GetViewerString("m_eTextureMode", m_eTextureMode));
    pStrings->Add(NiTexturingProperty::GetViewerString("m_eFilter", 
        m_eFilter));
    pStrings->Add(NiTexturingProperty::GetViewerString("m_eClamp", 
        m_eClamp));
    pStrings->Add(GetViewerString("m_eTextureMode", m_eTextureMode));
    pStrings->Add(GetViewerString("m_eCoordMode", m_eCoordMode));
    pStrings->Add(NiGetViewerString("m_bPlaneEnable", m_bPlaneEnable));
    pStrings->Add(m_kModelPlane.GetViewerString("m_kModelPlane"));
}

// FUNCTION PC1.2.1 0x0073C010 XB1.2.1 0x82637940 PC1.2 0x00909CC0 PC1.1 0x007E2E20 PC1.0 0x007E2CD0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073BE60 XB1.2.1 0x826376A8 PC1.2 0x00909B10 PC1.1 0x007E2C80 PC1.0 0x007E2B30 XB1.0 ?.
NiObject* NiTextureEffect::CreateObject()
{
    return new NiTextureEffect;
}
