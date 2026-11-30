// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.h).
#ifndef GAMEBRYO_NITEXTUREEFFECT_H
#define GAMEBRYO_NITEXTUREEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// Type location src: OR PDB.
// CLASS NiTextureEffect. Name src: EXE
class NiTextureEffect : public NiDynamicEffect
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073BE60 XB1.2.1 0x826376A8 PC1.2 0x00909B10 PC1.1 0x007E2C80 PC1.0 0x007E2B30 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum TextureType { PROJECTED_LIGHT, PROJECTED_SHADOW,
        ENVIRONMENT_MAP, FOG_MAP };
    // Type location src: OR PDB.
    enum CoordGenType { WORLD_PARALLEL, WORLD_PERSPECTIVE, SPHERE_MAP,
        SPECULAR_CUBE_MAP, DIFFUSE_CUBE_MAP,
        NUM_COORD_GEN,
    };
    // CLASS Plane. Name src: FNV PDB
    typedef NiPlane Plane;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0073BA20 XB1.2.1 0x826377B0 PC1.2 0x009096C0 PC1.1 0x007E2890 PC1.0 0x007E2740 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, TextureType eMode);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073BAD0 XB1.2.1 0x82637870 PC1.2 0x00909770 PC1.1 0x007E2930 PC1.0 0x007E27E0 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, CoordGenType eMode);
    // FUNCTION PC1.2.1 0x0073BB90 XB1.2.1 0x826372D8 PC1.2 0x00909830 PC1.1 0x007E29F0 PC1.0 0x007E28A0 XB1.0 ?.
    NiTextureEffect();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073BC90 XB1.2.1 0x826373A0 PC1.2 0x00909930 PC1.1 0x007E2AD0 PC1.0 0x007E2980 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073BCA0 XB1.2.1 0x826373B0 PC1.2 0x00909950 PC1.1 0x007E2AE0 PC1.0 0x007E2990 XB1.0 ?.
    virtual ~NiTextureEffect();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073C030 XB1.2.1 0x82637BA0 PC1.2 0x00909CE0 PC1.1 0x007E2E40 PC1.0 0x007E2CF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0073C0B0 XB1.2.1 0x82637BF0 PC1.2 0x00909D60 PC1.1 0x007E2EB0 PC1.0 0x007E2D60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073BED0 XB1.2.1 0x826376F0 PC1.2 0x00909B80 PC1.1 0x007E2CE0 PC1.0 0x007E2B90 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073BF30 XB1.2.1 0x82637740 PC1.2 0x00909BE0 PC1.1 0x007E2D40 PC1.0 0x007E2BF0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073C250 XB1.2.1 0x82637DC8 PC1.2 0x00909F00 PC1.1 0x007E3040 PC1.0 0x007E2EF0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073BF60 XB1.2.1 0x82637A80 PC1.2 0x00909C10 PC1.1 0x007E2D70 PC1.0 0x007E2C20 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073C350 XB1.2.1 0x82637EE8 PC1.2 0x0090A000 PC1.1 0x007E3140 PC1.0 0x007E2FF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073BA10 XB1.2.1 0x82637670 PC1.2 0x009096B0 PC1.1 0x007E2880 PC1.0 0x007E2730 XB1.0 ?.
    virtual void UpdateWorldData();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual EffectType GetEffectType() const { return TEXTURE_EFFECT; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetEffectTexture() const { return m_spTexture; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEffectTexture(NiTexture* texture) { m_spTexture = texture; }
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073B7C0 XB1.2.1 0x82637440 PC1.2 0x00909460 PC1.1 0x007E2640 PC1.0 0x007E24F0 XB1.0 ?.
    void UpdateProjection();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiMatrix3& GetModelProjectionMatrix() const { return m_kModelProjMat; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetModelProjectionTranslation() const { return m_kModelProjTrans; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiMatrix3& GetWorldProjectionMatrix() const { return m_kWorldProjMat; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldProjectionTranslation() const { return m_kWorldProjTrans; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Plane& GetModelPlane() const { return m_kModelPlane; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Plane& GetWorldPlane() const { return m_kWorldPlane; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CoordGenType GetCoordGenType() const { return m_eCoordMode; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TextureType GetTextureType() const { return m_eTextureMode; }

protected:
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073BD30 XB1.2.1 0x82637990 PC1.2 0x009099E0 PC1.1 0x007E2B60 PC1.0 0x007E2A10 XB1.0 ?.
    void CopyMembers(NiTextureEffect* dest, NiCloningProcess& cloning);

    NiMatrix3 m_kModelProjMat;       // DC. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kModelProjTrans;      // 100. Name src: Gamebryo 1.2.2.6
    NiMatrix3 m_kWorldProjMat;       // 10C. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kWorldProjTrans;      // 130. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTexture> m_spTexture;// 13C. Name src: Gamebryo 1.2.2.6
    NiTexturingProperty::FilterMode m_eFilter; // 140. Name src: Gamebryo 1.2.2.6
    NiTexturingProperty::ClampMode m_eClamp;   // 144. Name src: Gamebryo 1.2.2.6
    TextureType m_eTextureMode;      // 148. Name src: Gamebryo 1.2.2.6
    CoordGenType m_eCoordMode;       // 14C. Name src: Gamebryo 1.2.2.6
    bool m_bPlaneEnable;             // 150. Name src: Gamebryo 1.2.2.6
    Plane m_kModelPlane;             // 154. Name src: Gamebryo 1.2.2.6
    Plane m_kWorldPlane;             // 164. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModelProjectionMatrix(const NiMatrix3& kMat);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureType(TextureType eTexType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureCoordGen(CoordGenType eGen);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetClippingPlaneEnable() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClippingPlaneEnable(bool bEnable);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPlane& GetModelClippingPlane() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModelClippingPlane(const NiPlane& kPlane);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPlane& GetWorldClippingPlane() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureEffect::SetModelProjectionMatrix(const NiMatrix3& kMat)
{
    m_kModelProjMat = kMat;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureEffect::SetTextureType(TextureType eTexType)
{
    m_eTextureMode = eTexType;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureEffect::SetTextureCoordGen(CoordGenType eGen)
{
    m_eCoordMode = eGen;

    // Texture coordinate generation may change the way the world projection
    // matrix is computed internally, so we must update it
    UpdateProjection();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiTextureEffect::GetClippingPlaneEnable() const
{
    return m_bPlaneEnable;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureEffect::SetClippingPlaneEnable(bool bEnable)
{
    m_bPlaneEnable = bEnable;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPlane& NiTextureEffect::GetModelClippingPlane() const
{
    return m_kModelPlane;    
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextureEffect::SetModelClippingPlane(const NiPlane& kPlane)
{
    m_kModelPlane = kPlane;    

    UpdateProjection();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPlane& NiTextureEffect::GetWorldClippingPlane() const
{
    return m_kWorldPlane;    
}

#endif
