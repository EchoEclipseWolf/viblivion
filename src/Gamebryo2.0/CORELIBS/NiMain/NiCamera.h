// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCamera.h).
#ifndef GAMEBRYO_NICAMERA_H
#define GAMEBRYO_NICAMERA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// CLASS NiCamera. Name src: EXE
class NiBound;
// Type location src: OR PDB.
class NiCamera : public NiAVObject
{
friend class SceneGraph;
    friend class TESWaterSystem;
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070C170 XB1.2.1 0x825FEED0 PC1.2 0x008D7880 PC1.1 0x00706920 PC1.0 0x00706B10 XB1.0 ?.
    virtual ~NiCamera();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070D730 XB1.2.1 0x826009D0 PC1.2 0x008D8E40 PC1.1 0x00707E80 PC1.0 0x00708060 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070D590 XB1.2.1 0x82600878 PC1.2 0x008D8CA0 PC1.1 0x00707D00 PC1.0 0x00707EE0 XB1.0 ?.
    NiCamera();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070C180 XB1.2.1 ? PC1.2 0x008D7890 PC1.1 0x00706930 PC1.0 0x00706B20 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070D6B0 XB1.2.1 0x82600980 PC1.2 0x008D8DC0 PC1.1 0x00707E10 PC1.0 0x00707FF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0070D7A0 XB1.2.1 0x826000D0 PC1.2 0x008D8EB0 PC1.1 0x00707EE0 PC1.0 0x007080C0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070D440 XB1.2.1 0x825FFDA0 PC1.2 0x008D8B50 PC1.1 0x00707BC0 PC1.0 0x00707DA0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00708B40 XB1.2.1 ? PC1.2 F0x008D41E0 PC1.1 F0x007078B0 PC1.0 F0x006FE850 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070D9F0 XB1.2.1 0x82600378 PC1.2 0x008D9100 PC1.1 0x00708110 PC1.0 0x007082F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070D110 XB1.2.1 0x825FEF48 PC1.2 0x008D8820 PC1.1 0x007078C0 PC1.0 0x00707AA0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070DC20 XB1.2.1 0x826005F0 PC1.2 0x008D9330 PC1.1 0x00708320 PC1.0 0x00708500 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070CC70 XB1.2.1 ? PC1.2 0x008D8380 PC1.1 0x00707420 PC1.0 0x00707610 XB1.0 ?.
    virtual void UpdateWorldBound();
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070D430 XB1.2.1 0x82600098 PC1.2 0x008D8B40 PC1.1 0x00707BB0 PC1.0 0x00707D90 XB1.0 ?.
    virtual void UpdateWorldData();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetWorldDirection() const
    {
        NiPoint3 kDVector;
        m_kWorld.m_Rotate.GetCol(0, kDVector);
        return kDVector;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004C0690 PC1.0 0x004C0570 XB1.0 ?.
    NiPoint3 GetWorldUpVector() const
    {
        NiPoint3 kUVector;
        m_kWorld.m_Rotate.GetCol(1, kUVector);
        return kUVector;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetWorldRightVector() const
    {
        NiPoint3 kRVector;
        m_kWorld.m_Rotate.GetCol(2, kRVector);
        return kRVector;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMinNearPlaneDist() const { return m_fMinNearPlaneDist; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMinNearPlaneDist(float v) { m_fMinNearPlaneDist = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaxFarNearRatio() const { return m_fMaxFarNearRatio; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxFarNearRatio(float v) { m_fMaxFarNearRatio = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00404D30 XB1.2.1 ? PC1.2 0x00404D40 PC1.1 0x00404500 PC1.0 0x00404470 XB1.0 ?.
    void SetViewPort(const NiRect<float>& kPort) { m_kPort = kPort; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLODAdjust(float v) { m_fLODAdjust = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLODAdjust() const { return m_fLODAdjust; }

    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-=NiMatrix3).
    // FUNCTION PC1.2.1 0x0070C340 XB1.2.1 0x825FF0D8 PC1.2 0x008D7A50 PC1.1 0x00706AD0 PC1.0 0x00706CC0 XB1.0 ?.
    bool LookAtWorldPoint(const NiPoint3& kWorldPt, const NiPoint3& kWorldUp);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070C720 XB1.2.1 0x825FF758 PC1.2 0x008D7E30 PC1.1 0x00706ED0 PC1.0 0x007070C0 XB1.0 ?.
    void ScreenSpaceBoundBound(const NiBound& kSBound, NiPoint3& kMinBound,
        NiPoint3& kMaxBound, float fZeroTolerance) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070C230 XB1.2.1 0x825FF440 PC1.2 0x008D7940 PC1.1 0x007069D0 PC1.0 0x00706BC0 XB1.0 ?.
    bool FitNearAndFarToBound(const NiBound& kBound);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070CC90 XB1.2.1 0x825FFB68 PC1.2 0x008D83A0 PC1.1 0x00707440 PC1.0 0x00707630 XB1.0 ?.
    void WorldToCameraMatrix();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070C4D0 XB1.2.1 ? PC1.2 0x008D7BE0 PC1.1 0x00706C50 PC1.0 0x00706E40 XB1.0 ?.
    void BuildRay(float x, float y, NiPoint3& origin, NiPoint3& direction) const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0070D300 XB1.2.1 ? PC1.2 0x008D8A10 PC1.1 0x00707AA0 PC1.0 0x00707C80 XB1.0 ?.
    bool WindowPointToRay(long lWx, long lWy, NiPoint3& kOrigin, NiPoint3& kDir) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070C190 XB1.2.1 0x825FEEE0 PC1.2 0x008D78A0 PC1.1 0x00706940 PC1.0 0x00706B30 XB1.0 ?.
    void SetViewFrustum(const NiFrustum& kFrustum);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

protected:
    float m_aafWorldToCam[4][4];        // AC..EB. Name src: Gamebryo 1.2.2.6
    NiFrustum m_kViewFrustum;           // EC..107. Name src: Gamebryo 1.2.2.6
    float m_fMinNearPlaneDist;          // 108. Name src: Gamebryo 2.3.0.1
    float m_fMaxFarNearRatio;           // 10C. Name src: Gamebryo 2.3.0.1
    NiRect<float> m_kPort;                // 110..11F. Name src: Gamebryo 1.2.2.6
    float m_fLODAdjust;                 // 120. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070D050 XB1.2.1 0x825FF2D8 PC1.2 0x008D8760 PC1.1 0x00707800 PC1.0 0x007079F0 XB1.0 ?.
    void CopyMembers(NiCamera* pkDest, NiCloningProcess& kCloning);

public:
    typedef NiFrustum Frustum;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetWorldToCameraMatrix() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ScreenSpaceBoundSize(const NiBound& kSBound, NiPoint2& kBoundSize,
            float fZeroTolerance = 1e-5f) const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const float* NiCamera::GetWorldToCameraMatrix() const
{
    return &m_aafWorldToCam[0][0];
}

class BSImageSpaceRenderer;

// CLASS BSCubeMapCamera. Name src: EXE
class BSRenderedTexture;
// Type location src: inferred.
class BSCubeMapCamera : public NiCamera
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008132F0 XB1.2.1 ? PC1.2 0x00822720 PC1.1 0x008BD6F0 PC1.0 0x008BD4E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00708B40 XB1.2.1 0x825F3408 PC1.2 0x008D41E0 PC1.1 0x007078B0 PC1.0 0x006FE850 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00814160 XB1.2.1 0x8272FF68 PC1.2 0x00823590 PC1.1 0x008BE570 PC1.0 0x008BE350 XB1.0 ?.
    BSCubeMapCamera(UInt32 aecubemaptype = 0);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline void* operator new(size_t uiSize) { return FormHeap_Allocate(uiSize); }
    // FUNCTION PC1.2.1 0x00813190 XB1.2.1 0x8272EB60 PC1.2 0x008225C0 PC1.1 0x008BD5A0 PC1.0 0x008BD390 XB1.0 ?.
    virtual ~BSCubeMapCamera();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00814340 XB1.2.1 0x82730188 PC1.2 0x00823770 PC1.1 0x008BE730 PC1.0 0x008BE510 XB1.0 ?.
    virtual void Click(UInt32 auiFace);
    // Aims the camera along the axis of a cube face.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812EF0 XB1.2.1 0x8272ED90 PC1.2 0x00822320 PC1.1 0x008BD300 PC1.0 0x008BD0F0 XB1.0 ?.
    void SetupTransformation(NiRenderedCubeMap::FaceID aeFace);
    // Culls and renders a scene into the cube map render target.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00813300 XB1.2.1 0x8272F100 PC1.2 0x00822730 PC1.1 0x008BD700 PC1.0 0x008BD4F0 XB1.0 ?.
    void RenderGeomForLight(NiAVObject* apLight);
    // Renders the six faces of the cube map.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00813510 XB1.2.1 0x8272F388 PC1.2 0x00822940 PC1.1 0x008BD990 PC1.0 0x008BD780 XB1.0 ?.
    void ClickCubeMap();
    // Renders one cube face (or all with -1) and applies the image space shaders.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00813960 XB1.2.1 0x8272F750 PC1.2 0x00822D90 PC1.1 0x008BDDD0 PC1.0 0x008BDBC0 XB1.0 ?.
    void ClickCubeMapWithMask(SInt32 aiFace);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5A60 XB1.2.1 ? PC1.2 0x007D44B0 PC1.1 0x00864630 PC1.0 0x00864380 XB1.0 ?.
    void SetRenderedCubeMap(BSRenderedTexture* apRenderedCubeMap);

    UInt32 eCubeMapType;                 // 124. Name src: FNV PDB
    NiPointer<NiObject> spRenderedTexture[6];      // 128. Name src: FNV PDB
    NiPointer<BSRenderedTexture> spRenderedCubeMap; // 140. Name src: FNV PDB
    class ShadowSceneLight* pShadowLight; // 144. Name src: FNV PDB
    NiPointer<NiAVObject> spCubeMapScene; // 148. Name src: FNV PDB
    BSImageSpaceRenderer* m_pData;        // 14C. Name src: inferred
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCamera::ScreenSpaceBoundSize(const NiBound& kSBound, 
    NiPoint2& kBoundSize, float fZeroTolerance) const
{
    // Unlike the 3d version of this function, this one does not clip
    // the results.
    float fBoundViewDist = (kSBound.GetCenter() - m_kWorld.m_Translate) * 
        GetWorldDirection();

    if (fBoundViewDist < fZeroTolerance)
    {
        if (fBoundViewDist > -fZeroTolerance)
        {
            kBoundSize.x = FLT_MAX;
            kBoundSize.y = FLT_MAX;
            return;
        }
        fBoundViewDist = -fBoundViewDist;
    }
    
    float fRatio;

    if (m_kViewFrustum.m_bOrtho)
    {
        fRatio = kSBound.GetRadius();
    }
    else
    {
        fRatio = kSBound.GetRadius() / fBoundViewDist;
    }

    kBoundSize.x = fRatio * 2.0f /
        (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);

    kBoundSize.y = fRatio * 2.0f /
        (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
}

#endif
